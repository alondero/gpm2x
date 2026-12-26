/* Games against other players, over TCP/IP. The game uses Windows DirectPlay (the interface IDirectPlay2A), which today's
 * Windows does not have any more. This file is that interface: the functions the game calls, in the places where it looks
 * for them. The rest of the game's network code runs unchanged.
 *
 * One computer hosts: it listens on PORT and passes messages on between the others, who connect only to it. A search for
 * games is a question by UDP to the whole local network, to this computer, and to the addresses in gpm2x.ini
 * ([network] hosts=...), which is how to play over the internet.
 *
 * A thread of its own moves the bytes. It shares the queues with the game under a lock. A message on the wire is a
 * struct frame and its data. The numbers in it are little-endian, as on every computer that runs the game.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include "network.h"
#include "options.h"

#define PORT 47630
#define PEERS 8               /* more than the game takes, because it tells the others itself that it is full */
#define LARGEST_MESSAGE 24000 /* the game receives into 25000 bytes and does not check */
#define MOST_WAITING (32 << 20) /* bytes that a player may be behind before the connection counts as lost */
#define PLACES 32             /* addresses to look for games at */
#define MARK 0x32584D47       /* "GMX2", raised when the messages change */
#define HOST_PLAYER 1

#define DPERR_BUFFERTOOSMALL 0x8877001E
#define DPERR_NOMESSAGES 0x887700BE
#define DPERR_NOCONNECTION 0x887700AA
#define DPERR_SENDTOOBIG 0x887700E6
#define DPERR_INVALIDPLAYER 0x88770096
#define DPSYS_CREATED 3
#define DPSYS_DESTROYED 5
#define DPSYS_SESSION_LOST 0x31

enum kind { KIND_WELCOME, KIND_NAME, KIND_DATA };

struct frame {
    unsigned int mark, kind, size, from, to;
};

struct answer { /* to a search */
    unsigned int mark;
    unsigned char instance[16];
    char name[64];
};

struct bytes { /* a queue: size bytes from first on */
    unsigned char *start;
    unsigned int first, size, room;
};

struct message {
    struct message *next;
    unsigned int from, to, size;
    unsigned char data[1];
};

struct peer {
    SOCKET socket;
    unsigned int player; /* 0: the place is free */
    int is_known;        /* its name came, and the game was told */
    char name[64];
    struct bytes in, out;
};

/* The first member is what the game sees. */
struct direct_play {
    const void *const *functions;
    long users;
    CRITICAL_SECTION lock;
    HANDLE thread;
    volatile LONG is_ending;
    int is_host, is_open, is_lost;
    SOCKET listener, search;
    unsigned int own_player, next_player;
    char own_name[64], session_name[64];
    unsigned char instance[16];
    struct peer peers[PEERS]; /* a guest uses only the first */
    struct message *first, **last;
};

struct player_name { /* DPNAME */
    int size, flags;
    char *short_name, *long_name;
};

struct session { /* DPSESSIONDESC2 */
    int size, flags;
    unsigned char instance[16], application[16];
    int most_players, players;
    char *name, *password;
    int rest[6];
};

struct created { /* DPMSG_CREATEPLAYERORGROUP, as the game reads it (src/game/include/direct_play.h) */
    int type, player_type;
    unsigned int player;
    int data, data_size;
    int name_size, name_flags;
    char *names[3];
};

static volatile int is_out_of_memory; /* only in tests */

void network_test_no_memory(int is_out)
{
    is_out_of_memory = is_out;
}

static int start_sockets(void)
{
    static int is_started;
    WSADATA data;

    if (!is_started) {
        is_started = WSAStartup(MAKEWORD(2, 2), &data) == 0;
    }
    return is_started;
}

static void copy_text(char *target, const char *text, int size)
{
    snprintf(target, size, "%s", text ? text : "");
}

/* Makes room for size more bytes. If there is no memory, the queue stays as it is. */
static int reserve(struct bytes *bytes, unsigned int size)
{
    unsigned char *larger;

    if (bytes->first + bytes->size + size <= bytes->room) {
        return 1;
    }
    if (bytes->size + size > bytes->room || bytes->first < bytes->size) { /* else moving would cost more than it frees */
        larger = is_out_of_memory ? NULL : malloc((bytes->size + size) * 2);
        if (larger == NULL) {
            return 0;
        }
        if (bytes->size > 0) {
            memcpy(larger, bytes->start + bytes->first, bytes->size);
        }
        free(bytes->start);
        bytes->start = larger;
        bytes->room = (bytes->size + size) * 2;
    } else {
        memcpy(bytes->start, bytes->start + bytes->first, bytes->size);
    }
    bytes->first = 0;
    return 1;
}

static int append(struct bytes *bytes, const void *data, unsigned int size)
{
    if (!reserve(bytes, size)) {
        return 0;
    }
    memcpy(bytes->start + bytes->first + bytes->size, data, size);
    bytes->size += size;
    return 1;
}

static void drop_front(struct bytes *bytes, unsigned int size)
{
    bytes->size -= size;
    bytes->first = bytes->size > 0 ? bytes->first + size : 0;
}

/* Queues; the caller holds the lock ------------------------------------------------------------------------------- */

static int put(struct direct_play *play, unsigned int from, unsigned int to, const void *data, unsigned int size)
{
    struct message *message = malloc(sizeof(*message) + size);

    if (message == NULL) {
        return 0;
    }
    message->next = NULL;
    message->from = from;
    message->to = to;
    message->size = size;
    memcpy(message->data, data, size);
    *play->last = message;
    play->last = &message->next;
    return 1;
}

/* A system message: from nobody, with a name behind it. Receive sets the addresses of the name. */
static void put_event(struct direct_play *play, int type, unsigned int player, const char *name)
{
    struct { struct created created; char name[64]; } event;

    memset(&event, 0, sizeof(event));
    event.created.type = type;
    event.created.player_type = 1;
    event.created.player = player;
    event.created.name_size = sizeof(struct player_name);
    copy_text(event.name, name, sizeof(event.name));
    put(play, 0, 0, &event, sizeof(event));
}

/* The whole frame or nothing: half of one would ruin everything behind it. */
static int send_frame(struct peer *peer, enum kind kind, unsigned int from, unsigned int to, const void *data,
                       unsigned int size)
{
    struct frame frame = {MARK, kind, size, from, to};

    return reserve(&peer->out, sizeof(frame) + size) && append(&peer->out, &frame, sizeof(frame))
        && append(&peer->out, data, size);
}

static void close_peer(struct direct_play *play, struct peer *peer)
{
    if (peer->player == 0) {
        return;
    }
    closesocket(peer->socket);
    free(peer->in.start);
    free(peer->out.start);
    if (play->is_host) {
        if (peer->is_known) {
            put_event(play, DPSYS_DESTROYED, peer->player, peer->name);
        }
    } else if (!play->is_lost) { /* the game closes its dialog at the first and stops the network game at the second */
        play->is_lost = 1;
        put_event(play, DPSYS_DESTROYED, HOST_PLAYER, peer->name);
        put_event(play, DPSYS_SESSION_LOST, 0, "");
    }
    memset(peer, 0, sizeof(*peer));
}

/* What another computer says is checked here; it could be anybody. Returns 0 when its connection has to end. */
static int take_frame(struct direct_play *play, struct peer *peer, const struct frame *frame, const unsigned char *data)
{
    int i;

    if (!play->is_host) {
        return frame->kind != KIND_DATA || put(play, frame->from, frame->to, data, frame->size);
    }
    if (frame->kind == KIND_NAME && !peer->is_known && frame->size > 0 && frame->size <= sizeof(peer->name)) {
        memcpy(peer->name, data, frame->size);
        peer->name[min(frame->size, sizeof(peer->name) - 1)] = 0;
        peer->name[19] = 0; /* the game copies it into 20 letters */
        peer->is_known = 1;
        put_event(play, DPSYS_CREATED, peer->player, peer->name);
        return 1;
    }
    if (frame->kind != KIND_DATA || !peer->is_known) {
        return 0;
    }
    if (frame->to == 0 || frame->to == play->own_player) {
        if (!put(play, peer->player, frame->to, data, frame->size)) {
            return 0;
        }
    }
    for (i = 0; i < PEERS; i++) {
        if (play->peers[i].is_known && &play->peers[i] != peer && (frame->to == 0 || frame->to == play->peers[i].player)) {
            if (!send_frame(&play->peers[i], KIND_DATA, peer->player, frame->to, data, frame->size)) {
                close_peer(play, &play->peers[i]); /* the game relies on every message, so better none than a gap */
            }
        }
    }
    return 1;
}

static int read_peer(struct direct_play *play, struct peer *peer)
{
    char part[16384];
    struct frame frame;
    int count = recv(peer->socket, part, sizeof(part), 0);

    if (count <= 0) {
        return count < 0 && WSAGetLastError() == WSAEWOULDBLOCK;
    }
    if (!append(&peer->in, part, count)) {
        return 0;
    }
    while (peer->in.size >= sizeof(frame)) {
        memcpy(&frame, peer->in.start + peer->in.first, sizeof(frame));
        if (frame.mark != MARK || frame.size > LARGEST_MESSAGE) {
            return 0;
        }
        if (peer->in.size < sizeof(frame) + frame.size) {
            break;
        }
        if (!take_frame(play, peer, &frame, peer->in.start + peer->in.first + sizeof(frame))) {
            return 0;
        }
        drop_front(&peer->in, sizeof(frame) + frame.size);
    }
    return 1;
}

static int write_peer(struct peer *peer)
{
    int count;

    while (peer->out.size > 0) {
        count = send(peer->socket, (char *)peer->out.start + peer->out.first, min(peer->out.size, 65536), 0);
        if (count < 0) {
            return WSAGetLastError() == WSAEWOULDBLOCK && peer->out.size < MOST_WAITING;
        }
        drop_front(&peer->out, count);
    }
    return 1;
}

static void accept_peer(struct direct_play *play)
{
    SOCKET socket = accept(play->listener, NULL, NULL);
    u_long nonblocking = 1;
    BOOL yes = TRUE;
    int i;

    if (socket == INVALID_SOCKET) {
        return;
    }
    for (i = 0; i < PEERS; i++) {
        if (play->peers[i].player == 0) {
            ioctlsocket(socket, FIONBIO, &nonblocking);
            setsockopt(socket, IPPROTO_TCP, TCP_NODELAY, (char *)&yes, sizeof(yes));
            setsockopt(socket, SOL_SOCKET, SO_KEEPALIVE, (char *)&yes, sizeof(yes));
            play->peers[i].socket = socket;
            play->peers[i].player = play->next_player++;
            if (!send_frame(&play->peers[i], KIND_WELCOME, HOST_PLAYER, play->peers[i].player, play->session_name,
                            sizeof(play->session_name))) {
                close_peer(play, &play->peers[i]);
            }
            return;
        }
    }
    closesocket(socket);
}

static void answer_search(struct direct_play *play)
{
    struct sockaddr_in from;
    int from_size = sizeof(from);
    unsigned int question = 0;
    struct answer answer = {MARK};

    if (recvfrom(play->search, (char *)&question, sizeof(question), 0, (struct sockaddr *)&from, &from_size)
            == sizeof(question) && question == MARK) {
        memcpy(answer.instance, play->instance, sizeof(answer.instance));
        copy_text(answer.name, play->session_name, sizeof(answer.name));
        sendto(play->search, (char *)&answer, sizeof(answer), 0, (struct sockaddr *)&from, from_size);
    }
}

static DWORD WINAPI move_bytes(void *object)
{
    struct direct_play *play = object;
    struct timeval wait = {0, 10000};
    fd_set readable, writable;
    int i;

    while (!play->is_ending) {
        FD_ZERO(&readable);
        FD_ZERO(&writable);
        EnterCriticalSection(&play->lock);
        if (play->is_host) {
            FD_SET(play->listener, &readable);
            if (play->search != INVALID_SOCKET) {
                FD_SET(play->search, &readable);
            }
        }
        for (i = 0; i < PEERS; i++) {
            if (play->peers[i].player && !write_peer(&play->peers[i])) {
                close_peer(play, &play->peers[i]);
            }
            if (play->peers[i].player) {
                FD_SET(play->peers[i].socket, &readable);
                if (play->peers[i].out.size > 0) {
                    FD_SET(play->peers[i].socket, &writable);
                }
            }
        }
        LeaveCriticalSection(&play->lock);
        if (readable.fd_count == 0) {
            Sleep(10);
            continue;
        }
        if (select(0, &readable, &writable, NULL, &wait) <= 0) {
            continue;
        }
        EnterCriticalSection(&play->lock);
        if (play->is_host && FD_ISSET(play->listener, &readable)) {
            accept_peer(play);
        }
        if (play->is_host && play->search != INVALID_SOCKET && FD_ISSET(play->search, &readable)) {
            answer_search(play);
        }
        for (i = 0; i < PEERS; i++) {
            if (play->peers[i].player && FD_ISSET(play->peers[i].socket, &readable) && !read_peer(play, &play->peers[i])) {
                close_peer(play, &play->peers[i]);
            }
        }
        LeaveCriticalSection(&play->lock);
    }
    return 0;
}

/* Opening --------------------------------------------------------------------------------------------------------- */

static int port(void)
{
    return GetPrivateProfileIntA("network", "port", PORT, settings_file()) & 0xFFFF;
}

static int host_session(struct direct_play *play)
{
    struct sockaddr_in place = {AF_INET};
    BOOL yes = TRUE;

    place.sin_port = htons((u_short)port());
    place.sin_addr.s_addr = htonl(INADDR_ANY);
    play->listener = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(play->listener, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (char *)&yes, sizeof(yes));
    if (bind(play->listener, (struct sockaddr *)&place, sizeof(place)) != 0 || listen(play->listener, 4) != 0) {
        closesocket(play->listener);
        return 0;
    }
    play->search = socket(AF_INET, SOCK_DGRAM, 0);
    if (bind(play->search, (struct sockaddr *)&place, sizeof(place)) != 0) {
        closesocket(play->search); /* the game can still be reached, only not found */
        play->search = INVALID_SOCKET;
    }
    play->own_player = HOST_PLAYER;
    play->next_player = HOST_PLAYER + 1;
    return 1;
}

static int receive_all(SOCKET socket, void *target, int size)
{
    char *place = target;
    int count;

    for (; size > 0; size -= count, place += count) {
        count = recv(socket, place, size, 0);
        if (count <= 0) {
            return 0;
        }
    }
    return 1;
}

/* instance is the answer to a search: the address, the port and what makes the game different from an earlier one. */
static int join_session(struct direct_play *play)
{
    struct sockaddr_in place = {AF_INET};
    struct peer *host = &play->peers[0];
    struct timeval five_seconds = {5, 0};
    DWORD patience = 5000, forever = 0;
    u_long nonblocking = 1, blocking = 0;
    fd_set connected, failed;
    BOOL yes = TRUE;
    struct frame frame;
    SOCKET connection = socket(AF_INET, SOCK_STREAM, 0);

    memcpy(&place.sin_addr, play->instance, 4);
    memcpy(&place.sin_port, play->instance + 4, 2);
    ioctlsocket(connection, FIONBIO, &nonblocking);
    connect(connection, (struct sockaddr *)&place, sizeof(place));
    FD_ZERO(&connected);
    FD_SET(connection, &connected);
    FD_ZERO(&failed);
    FD_SET(connection, &failed); /* Windows reports a refusal here, not in connected */
    if (select(0, NULL, &connected, &failed, &five_seconds) <= 0 || FD_ISSET(connection, &failed)) {
        closesocket(connection);
        return 0;
    }
    ioctlsocket(connection, FIONBIO, &blocking);
    setsockopt(connection, SOL_SOCKET, SO_RCVTIMEO, (char *)&patience, sizeof(patience));
    if (!receive_all(connection, &frame, sizeof(frame)) || frame.mark != MARK || frame.kind != KIND_WELCOME
        || frame.size != sizeof(play->session_name) || !receive_all(connection, play->session_name, frame.size)) {
        closesocket(connection);
        return 0;
    }
    play->session_name[sizeof(play->session_name) - 1] = 0;
    setsockopt(connection, SOL_SOCKET, SO_RCVTIMEO, (char *)&forever, sizeof(forever));
    ioctlsocket(connection, FIONBIO, &nonblocking);
    setsockopt(connection, IPPROTO_TCP, TCP_NODELAY, (char *)&yes, sizeof(yes));
    setsockopt(connection, SOL_SOCKET, SO_KEEPALIVE, (char *)&yes, sizeof(yes));
    host->socket = connection;
    host->player = HOST_PLAYER;
    host->is_known = 1;
    play->own_player = frame.to;
    return 1;
}

/* The interface --------------------------------------------------------------------------------------------------- */

static void close_all(struct direct_play *play)
{
    struct message *message;
    int i, tries, waiting;

    if (!play->is_open) {
        return;
    }
    /* The last words, such as "the game is full", still have to go out. */
    for (tries = 0, waiting = 1; tries < 50 && waiting; tries++) {
        EnterCriticalSection(&play->lock);
        for (i = 0, waiting = 0; i < PEERS; i++) {
            waiting |= play->peers[i].player && play->peers[i].out.size > 0;
        }
        LeaveCriticalSection(&play->lock);
        if (waiting) {
            Sleep(10);
        }
    }
    play->is_ending = 1;
    WaitForSingleObject(play->thread, INFINITE);
    CloseHandle(play->thread);
    play->thread = NULL;
    play->is_lost = 1; /* by the wish of the player, so nothing to report */
    for (i = 0; i < PEERS; i++) {
        if (play->peers[i].player) {
            shutdown(play->peers[i].socket, SD_SEND);
        }
        close_peer(play, &play->peers[i]);
    }
    if (play->is_host) {
        closesocket(play->listener);
        if (play->search != INVALID_SOCKET) {
            closesocket(play->search);
        }
    }
    while ((message = play->first) != NULL) {
        play->first = message->next;
        free(message);
    }
    play->last = &play->first;
    play->is_open = 0;
}

static HRESULT WINAPI play_query(struct direct_play *play, const void *interface_id, void **result)
{
    (void)interface_id; /* the game asks only for IDirectPlay2A */
    play->users++;
    *result = play;
    return S_OK;
}

static ULONG WINAPI play_add_user(struct direct_play *play)
{
    return ++play->users;
}

static ULONG WINAPI play_release(struct direct_play *play)
{
    ULONG users = --play->users;

    if (users == 0) {
        close_all(play);
        DeleteCriticalSection(&play->lock);
        free(play);
    }
    return users;
}

static HRESULT WINAPI play_close(struct direct_play *play)
{
    close_all(play);
    return S_OK;
}

static HRESULT WINAPI play_open(struct direct_play *play, const struct session *session, int flags)
{
    LARGE_INTEGER now;

    if (play->is_open || !start_sockets()) {
        return DPERR_NOCONNECTION;
    }
    play->is_host = (flags & 2) != 0;
    play->is_ending = play->is_lost = 0;
    if (play->is_host) {
        QueryPerformanceCounter(&now);
        copy_text(play->session_name, session->name, sizeof(play->session_name));
        memset(play->instance, 0, sizeof(play->instance));
        *(DWORD *)(play->instance + 8) = GetTickCount();
        *(DWORD *)(play->instance + 12) = now.LowPart;
    } else {
        memcpy(play->instance, session->instance, sizeof(play->instance));
    }
    if (!(play->is_host ? host_session(play) : join_session(play))) {
        return DPERR_NOCONNECTION;
    }
    play->is_open = 1;
    play->thread = CreateThread(NULL, 0, move_bytes, play, 0, NULL);
    return S_OK;
}

static HRESULT WINAPI play_create_player(struct direct_play *play, unsigned int *player, const struct player_name *name,
                                         HANDLE event, void *data, int size, int flags)
{
    HRESULT result = S_OK;

    (void)event;
    (void)data;
    (void)size;
    (void)flags;
    if (!play->is_open) {
        return DPERR_NOCONNECTION;
    }
    EnterCriticalSection(&play->lock);
    *player = play->own_player;
    copy_text(play->own_name, name ? name->short_name : "", sizeof(play->own_name));
    if (!play->is_host && play->peers[0].player) {
        result = send_frame(&play->peers[0], KIND_NAME, play->own_player, HOST_PLAYER, play->own_name,
                            sizeof(play->own_name)) ? S_OK : E_OUTOFMEMORY;
    }
    LeaveCriticalSection(&play->lock);
    return result;
}

static HRESULT WINAPI play_destroy_player(struct direct_play *play, unsigned int player)
{
    (void)play;
    (void)player; /* the game closes the session right after it, and then the others notice */
    return S_OK;
}

/* Every address that may have a game: in gpm2x.ini, this computer, and the local network. */
static int find_places(struct sockaddr_in *places)
{
    struct sockaddr_in place = {AF_INET};
    struct addrinfo hint = {0}, *found;
    char hosts[500], *host, *colon;
    int count = 0;

    place.sin_port = htons((u_short)port());
    place.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    places[count++] = place;
    place.sin_addr.s_addr = htonl(INADDR_BROADCAST);
    places[count++] = place;
    GetPrivateProfileStringA("network", "hosts", "", hosts, sizeof(hosts), settings_file());
    hint.ai_family = AF_INET;
    hint.ai_socktype = SOCK_DGRAM;
    for (host = strtok(hosts, ", "); host != NULL && count < PLACES; host = strtok(NULL, ", ")) {
        place.sin_port = htons((u_short)port());
        colon = strchr(host, ':');
        if (colon) {
            *colon = 0;
            place.sin_port = htons((u_short)atoi(colon + 1));
        }
        if (getaddrinfo(host, NULL, &hint, &found) == 0) {
            place.sin_addr = ((struct sockaddr_in *)found->ai_addr)->sin_addr;
            freeaddrinfo(found);
            places[count++] = place;
        }
    }
    return count;
}

typedef BOOL(CALLBACK *session_call)(const struct session *session, DWORD *timeout, DWORD flags, void *context);

static HRESULT WINAPI play_list_sessions(struct direct_play *play, const struct session *wanted, DWORD timeout,
                                         session_call call, void *context, DWORD flags)
{
    struct sockaddr_in places[PLACES];
    unsigned int question = MARK;
    unsigned char seen[16][8];
    struct session session = {sizeof(session)};
    struct sockaddr_in from;
    struct answer answer;
    struct timeval wait;
    BOOL yes = TRUE;
    DWORD start, passed;
    int count = 0, asked = 0, from_size, place_count, i;
    fd_set readable;
    SOCKET search;

    (void)play;
    (void)wanted;
    (void)flags;
    if (!start_sockets()) {
        return DPERR_NOCONNECTION;
    }
    search = socket(AF_INET, SOCK_DGRAM, 0);
    setsockopt(search, SOL_SOCKET, SO_BROADCAST, (char *)&yes, sizeof(yes));
    place_count = find_places(places); /* once, because a name that nobody knows takes seconds */
    start = GetTickCount();
    while ((passed = GetTickCount() - start) < 1200) {
        if (asked <= (int)(passed / 400)) { /* three times, since a question may get lost */
            for (i = 0; i < place_count; i++) {
                sendto(search, (char *)&question, sizeof(question), 0, (struct sockaddr *)&places[i], sizeof(places[i]));
            }
            asked++;
        }
        FD_ZERO(&readable);
        FD_SET(search, &readable);
        wait.tv_sec = 0;
        wait.tv_usec = 50000;
        from_size = sizeof(from);
        if (select(0, &readable, NULL, NULL, &wait) != 1
            || recvfrom(search, (char *)&answer, sizeof(answer), 0, (struct sockaddr *)&from, &from_size) != sizeof(answer)
            || answer.mark != MARK) {
            continue;
        }
        for (i = 0; i < count && memcmp(seen[i], answer.instance + 8, 8) != 0; i++) {
        }
        if (i < count || count == 16) { /* the same game can answer on several ways */
            continue;
        }
        memcpy(seen[count++], answer.instance + 8, 8);
        memcpy(session.instance, answer.instance, 16);
        memcpy(session.instance, &from.sin_addr, 4);
        memcpy(session.instance + 4, &from.sin_port, 2);
        answer.name[sizeof(answer.name) - 1] = 0;
        session.name = answer.name;
        if (!call(&session, &timeout, 0, context)) {
            break;
        }
    }
    closesocket(search);
    call(NULL, &timeout, 1, context);
    return S_OK;
}

static HRESULT WINAPI play_list_players(struct direct_play *play, const void *instance, void *call, void *context, DWORD flags)
{
    (void)play;
    (void)instance;
    (void)call;
    (void)context;
    (void)flags;
    return S_OK; /* nothing in the game asks */
}

static HRESULT WINAPI play_limits(struct direct_play *play, int *limits, DWORD flags)
{
    (void)play;
    (void)flags;
    memset(limits + 1, 0, limits[0] - sizeof(int));
    limits[2] = LARGEST_MESSAGE;
    return S_OK;
}

static HRESULT WINAPI play_player_name(struct direct_play *play, unsigned int player, struct player_name *name, DWORD *size)
{
    const char *text = player == play->own_player ? play->own_name : NULL;
    DWORD needed;
    int i;

    EnterCriticalSection(&play->lock);
    for (i = 0; i < PEERS && text == NULL; i++) {
        if (play->peers[i].player == player && player != 0) {
            text = play->peers[i].name;
        }
    }
    text = text ? text : ""; /* start_link_game copies it without looking at the result */
    needed = sizeof(*name) + (DWORD)strlen(text) + 1;
    if (name == NULL || *size < needed) {
        *size = needed;
        LeaveCriticalSection(&play->lock);
        return DPERR_BUFFERTOOSMALL;
    }
    name->size = sizeof(*name);
    name->flags = 0;
    name->short_name = name->long_name = strcpy((char *)(name + 1), text);
    *size = needed;
    LeaveCriticalSection(&play->lock);
    return S_OK;
}

static HRESULT WINAPI play_session(struct direct_play *play, struct session *session, DWORD *size)
{
    DWORD needed = sizeof(*session) + (DWORD)strlen(play->session_name) + 1;

    if (!play->is_open) {
        return DPERR_NOCONNECTION;
    }
    if (session == NULL || *size < needed) {
        *size = needed;
        return DPERR_BUFFERTOOSMALL;
    }
    memset(session, 0, sizeof(*session));
    session->size = sizeof(*session);
    memcpy(session->instance, play->instance, sizeof(session->instance));
    session->most_players = 4;
    session->name = strcpy((char *)(session + 1), play->session_name);
    *size = needed;
    return S_OK;
}

static HRESULT WINAPI play_receive(struct direct_play *play, unsigned int *from, unsigned int *to, DWORD flags, void *data,
                                   DWORD *size)
{
    struct message *message;
    struct created *created = data;
    HRESULT result = S_OK;
    int i;

    (void)flags; /* always the next message */
    EnterCriticalSection(&play->lock);
    message = play->first;
    if (message == NULL) {
        result = DPERR_NOMESSAGES;
    } else if (data == NULL || *size < message->size) {
        *size = message->size;
        result = DPERR_BUFFERTOOSMALL;
    } else {
        *from = message->from;
        *to = message->to;
        *size = message->size;
        memcpy(data, message->data, message->size);
        if (message->from == 0) {
            for (i = 0; i < 3; i++) {
                created->names[i] = (char *)(created + 1);
            }
        }
        play->first = message->next;
        if (play->first == NULL) {
            play->last = &play->first;
        }
        free(message);
    }
    LeaveCriticalSection(&play->lock);
    return result;
}

/* A guest sends everything to the host, who passes it on. */
static int is_receiver(const struct direct_play *play, const struct peer *peer, unsigned int to)
{
    return peer->is_known && (!play->is_host || to == 0 || peer->player == to);
}

static HRESULT WINAPI play_send(struct direct_play *play, unsigned int from, unsigned int to, DWORD flags, const void *data,
                                DWORD size)
{
    HRESULT result = to == 0 ? S_OK : DPERR_INVALIDPLAYER;
    int i;

    (void)from;
    (void)flags; /* every message arrives, asked for or not */
    if (size > LARGEST_MESSAGE) {
        return DPERR_SENDTOOBIG;
    }
    EnterCriticalSection(&play->lock);
    if (!play->is_open || play->is_lost) {
        result = DPERR_NOCONNECTION;
    } else if (to == play->own_player) {
        result = put(play, play->own_player, to, data, size) ? S_OK : E_OUTOFMEMORY;
    } else {
        /* First room for all: the game repeats a message that failed, and then nobody may have it yet. */
        for (i = 0; i < PEERS; i++) {
            if (is_receiver(play, &play->peers[i], to)) {
                result = S_OK;
                if (!reserve(&play->peers[i].out, sizeof(struct frame) + size)) {
                    result = E_OUTOFMEMORY;
                    break;
                }
            }
        }
        for (i = 0; i < PEERS && result == S_OK; i++) {
            if (is_receiver(play, &play->peers[i], to)) {
                send_frame(&play->peers[i], KIND_DATA, play->own_player, to, data, size);
            }
        }
    }
    LeaveCriticalSection(&play->lock);
    return result;
}

/* The functions that the game never calls. They take different numbers of values, so returning from one shared function
 * would ruin the stack; stop where the mistake is instead. */
static void not_there(void)
{
    MessageBoxA(NULL, "The game called a DirectPlay function that gpm2x does not have.", "gpm2x", MB_ICONERROR);
    ExitProcess(3);
}

/* In the order of IDirectPlay2. */
static const void *const functions[32] = {
    play_query, play_add_user, play_release, not_there /* AddPlayerToGroup */, play_close, not_there /* CreateGroup */,
    play_create_player, not_there /* DeletePlayerFromGroup */, not_there /* DestroyGroup */, play_destroy_player,
    not_there /* EnumGroupPlayers */, not_there /* EnumGroups */, play_list_players, play_list_sessions, play_limits,
    not_there /* GetGroupData */, not_there /* GetGroupName */, not_there /* GetMessageCount */,
    not_there /* GetPlayerAddress */, not_there /* GetPlayerCaps */, not_there /* GetPlayerData */, play_player_name,
    play_session, not_there /* Initialize */, play_open, play_receive, play_send, not_there /* SetGroupData */,
    not_there /* SetGroupName */, not_there /* SetPlayerData */, not_there /* SetPlayerName */,
    not_there /* SetSessionDesc */
};

HRESULT WINAPI DirectPlayCreate(void *provider, void **result, void *outer)
{
    struct direct_play *play;

    (void)provider;
    (void)outer;
    *result = NULL;
    if (!option(OPTION_NETWORK)) {
        return E_NOTIMPL;
    }
    play = calloc(1, sizeof(*play));
    if (play == NULL) {
        return E_OUTOFMEMORY;
    }
    play->functions = functions;
    play->users = 1;
    play->last = &play->first;
    play->search = INVALID_SOCKET;
    InitializeCriticalSection(&play->lock);
    *result = play;
    return S_OK;
}

typedef BOOL(CALLBACK *service_call)(const void *id, const char *name, DWORD major, DWORD minor, void *context);

/* The game calls it by this name. There is one kind of connection. */
HRESULT WINAPI DirectPlayEnumerateA_0053a048(void *call, void *context)
{
    static const unsigned char id[16] = "gpm2x TCP/IP";

    if (option(OPTION_NETWORK)) {
        ((service_call)call)(id, "TCP/IP", 2, 0, context);
    }
    return S_OK;
}

/* The serial port and the modem of the original: every attempt fails, as on a computer without them. -------------- */

int __fastcall read_serial_buffer(void *port, void *buffer, int count, int milliseconds)
{
    (void)port;
    (void)buffer;
    (void)count;
    (void)milliseconds;
    return 0;
}

int __fastcall write_serial_buffer(void *port, void *buffer, int count, int milliseconds)
{
    (void)port;
    (void)buffer;
    (void)count;
    (void)milliseconds;
    return 0;
}

int send_by_zmodem(void *port, const char *name, void *message, void *progress, int unused)
{
    (void)port;
    (void)name;
    (void)message;
    (void)progress;
    (void)unused;
    return -1;
}

int receive_by_zmodem(void *port, void *message, void *progress, int unused)
{
    (void)port;
    (void)message;
    (void)progress;
    (void)unused;
    return -1;
}

void __fastcall set_transfer_idle_call(void *call)
{
    (void)call;
}

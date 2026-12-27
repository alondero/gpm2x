#include <string.h>

#include "session.h"

#define LARGEST_FROM_GUEST ((size_t)64 << 10)
#define LARGEST_FROM_HOST ((size_t)64 << 20)

enum message { MESSAGE_JOIN = 1, MESSAGE_ACT, MESSAGE_SEND_ALL, /* from a guest */
               MESSAGE_REFUSE = 16, MESSAGE_WELCOME, MESSAGE_ALL, MESSAGE_CHANGES, MESSAGE_ANSWER, MESSAGE_CONTROL };

/* Packets: a byte that says whether more of the message follows, then a part of the message. */
static void send_message(send_function send, void *context, int connection, const struct bytes *message)
{
    unsigned char packet[PACKET_SIZE];
    size_t place = 0, part;

    do {
        part = message->size - place;
        if (part > PACKET_SIZE - 1) {
            part = PACKET_SIZE - 1;
        }
        packet[0] = place + part < message->size;
        memcpy(packet + 1, message->data + place, part);
        send(context, connection, packet, part + 1);
        place += part;
    } while (place < message->size);
}

/* 1: the message is complete, 0: more to come, -1: not allowed. */
static int take_packet(struct incoming *incoming, const void *packet, size_t size, size_t largest)
{
    const unsigned char *bytes = packet;

    if (size < 2 || size > PACKET_SIZE || bytes[0] > 1 || incoming->message.size + size > largest) {
        return -1;
    }
    put_data(&incoming->message, bytes + 1, size - 1);
    return incoming->message.has_failed ? -1 : !bytes[0];
}

static int get_text(struct reader *reader, char target[TEXT_SIZE])
{
    struct reader text = get_block(reader);

    memset(target, 0, TEXT_SIZE);
    if (text.has_failed || text.size >= TEXT_SIZE) {
        reader->has_failed = 1;
        return 0;
    }
    if (text.size != 0) {
        memcpy(target, text.data, text.size);
    }
    return 1;
}

void setup_start(struct setup *setup, uint64_t features, uint64_t rules, const struct model *packs_from)
{
    int i;

    memset(setup, 0, sizeof(*setup));
    setup->protocol = PROTOCOL;
    setup->schema = MODEL_SCHEMA;
    setup->features = features;
    setup->rules = rules;
    for (i = 0; packs_from != NULL && i < model_count(packs_from, TABLE_PACK) && i < MOST_PACKS; i++) {
        const struct pack_row *pack = model_at(packs_from, TABLE_PACK, i);

        set_text(setup->packs[i].name, pack->name);
        set_text(setup->packs[i].version, pack->version);
        setup->packs[i].digest = (uint64_t)pack->digest;
        setup->pack_count++;
    }
}

static void put_setup(struct bytes *bytes, const struct setup *setup)
{
    int i;

    put_number(bytes, setup->protocol); /* first, and the same in every version of the protocol */
    put_number(bytes, setup->schema);
    put_u64(bytes, setup->features);
    put_u64(bytes, setup->rules);
    put_number(bytes, setup->pack_count);
    for (i = 0; i < setup->pack_count; i++) {
        put_block(bytes, setup->packs[i].name, strlen(setup->packs[i].name));
        put_block(bytes, setup->packs[i].version, strlen(setup->packs[i].version));
        put_u64(bytes, setup->packs[i].digest);
    }
}

static enum refusal compare_setup(const struct setup *own, struct reader *reader, char detail[TEXT_SIZE])
{
    char name[TEXT_SIZE], version[TEXT_SIZE];
    uint64_t count, digest;
    enum refusal refusal = REFUSED_NOT;
    int i;

    memset(detail, 0, TEXT_SIZE);
    if (get_number(reader) != own->protocol || get_number(reader) != own->schema || get_u64(reader) != own->features) {
        return REFUSED_VERSION;
    }
    if (get_u64(reader) != own->rules) {
        return REFUSED_RULES;
    }
    count = get_number(reader);
    if (count > MOST_PACKS) {
        reader->has_failed = 1;
        return REFUSED_PACKS;
    }
    /* In the same order: with mods, the first one that has a file wins. */
    for (i = 0; i < (int)count && !reader->has_failed; i++) {
        get_text(reader, name);
        get_text(reader, version);
        digest = get_u64(reader);
        if (refusal == REFUSED_NOT && (i >= own->pack_count || strcmp(name, own->packs[i].name) != 0
                                       || strcmp(version, own->packs[i].version) != 0 || digest != own->packs[i].digest)) {
            refusal = REFUSED_PACKS;
            set_text(detail, i < own->pack_count ? own->packs[i].name : name);
        }
    }
    if (refusal == REFUSED_NOT && i < own->pack_count) {
        refusal = REFUSED_PACKS;
        set_text(detail, own->packs[i].name);
    }
    return refusal;
}

/* The host ------------------------------------------------------------------------------------------------------ */

static int copy_model(const struct model *from, struct model *to)
{
    struct bytes bytes = {0};
    int is_good;

    model_free(to);
    model_write(from, &bytes);
    is_good = !bytes.has_failed && model_read(to, read_from(bytes.data, bytes.size));
    bytes_free(&bytes);
    return is_good;
}

int host_start(struct host *host, struct model *model, const struct setup *setup, int most_guests, uint64_t secret,
               send_function send, void *context)
{
    memset(host, 0, sizeof(*host));
    host->model = model;
    host->setup = *setup;
    host->most_guests = most_guests < MOST_GUESTS ? most_guests : MOST_GUESTS;
    host->is_open = 1;
    host->control.speed = 100;
    host->token_state = secret;
    host->send = send;
    host->context = context;
    return copy_model(model, &host->copy);
}

void host_free(struct host *host)
{
    int i;

    for (i = 0; i < MOST_GUESTS; i++) {
        bytes_free(&host->seats[i].incoming.message);
    }
    model_free(&host->copy);
}

static void send_to_seat(struct host *host, const struct seat *seat, struct bytes *message)
{
    if (!message->has_failed && seat->is_connected) {
        send_message(host->send, host->context, seat->connection, message);
    }
}

static void send_all(struct host *host, const struct seat *seat)
{
    struct bytes message = {0};

    put_byte(&message, MESSAGE_ALL);
    put_u32(&message, host->number);
    put_u64(&message, model_digest(&host->copy));
    model_write(&host->copy, &message);
    send_to_seat(host, seat, &message);
    bytes_free(&message);
}

static void send_control(struct host *host, const struct seat *seat)
{
    struct bytes message = {0};

    put_byte(&message, MESSAGE_CONTROL);
    put_byte(&message, host->control.is_paused != 0);
    put_number(&message, host->control.speed);
    put_byte(&message, host->control.is_saving != 0);
    send_to_seat(host, seat, &message);
    bytes_free(&message);
}

static void refuse(struct host *host, int connection, enum refusal refusal, const char *detail)
{
    struct bytes message = {0};

    put_byte(&message, MESSAGE_REFUSE);
    put_byte(&message, refusal);
    put_block(&message, detail, strlen(detail));
    if (!message.has_failed) {
        send_message(host->send, host->context, connection, &message);
    }
    bytes_free(&message);
}

static uint64_t next_token(struct host *host)
{
    uint64_t token;

    do {
        host->token_state += 0x9e3779b97f4a7c15ull;
        token = digest_of(&host->token_state, sizeof(host->token_state));
    } while (token == 0);
    return token;
}

static struct seat *seat_of(struct host *host, int connection)
{
    int i;

    for (i = 0; i < MOST_GUESTS; i++) {
        if (host->seats[i].is_connected && host->seats[i].connection == connection) {
            return &host->seats[i];
        }
    }
    return NULL;
}

static int receive_join(struct host *host, int connection, struct reader *reader)
{
    char detail[TEXT_SIZE], name[TEXT_SIZE];
    struct bytes message = {0};
    struct seat *seat = NULL;
    enum refusal refusal;
    uint64_t token;
    int i;

    refusal = compare_setup(&host->setup, reader, detail);
    if (refusal == REFUSED_VERSION || refusal == REFUSED_RULES) { /* the rest may look different */
        refuse(host, connection, refusal, detail);
        return 0;
    }
    get_text(reader, name);
    token = get_u64(reader);
    if (reader->has_failed || bytes_left(reader) != 0) {
        return 0;
    }
    if (refusal == REFUSED_NOT) {
        for (i = 0; i < host->most_guests && token != 0 && seat == NULL; i++) {
            if (host->seats[i].is_taken && host->seats[i].token == token) {
                seat = &host->seats[i];
            }
        }
        for (i = 0; i < host->most_guests && seat == NULL && host->is_open; i++) {
            if (!host->seats[i].is_taken) {
                seat = &host->seats[i];
                seat->token = next_token(host);
            }
        }
        if (seat == NULL) {
            refusal = host->is_open ? REFUSED_FULL : REFUSED_CLOSED;
        }
    }
    if (refusal != REFUSED_NOT) {
        refuse(host, connection, refusal, detail);
        return 0;
    }
    /* A guest that comes back may be here before the host noticed that the old connection is gone. */
    seat->is_taken = seat->is_connected = 1;
    seat->connection = connection;
    set_text(seat->name, name);
    bytes_free(&seat->incoming.message);
    put_byte(&message, MESSAGE_WELCOME);
    put_byte(&message, (unsigned int)(seat - host->seats) + 1);
    put_u64(&message, seat->token);
    send_to_seat(host, seat, &message);
    bytes_free(&message);
    send_control(host, seat);
    send_all(host, seat);
    return 1;
}

static int receive_act(struct host *host, struct seat *seat, struct reader *reader)
{
    struct bytes message = {0};
    uint32_t number = get_u32(reader), kind = get_u32(reader);
    size_t size = bytes_left(reader);
    const unsigned char *data = get_data(reader, size);
    int is_allowed;

    if (reader->has_failed) {
        return 0;
    }
    is_allowed = host->act != NULL
              && host->act(host->context, host->model, (int)(seat - host->seats) + 1, kind, data, size) != 0;
    if (is_allowed) {
        host_publish(host); /* first the changes, so that they are there when the answer comes */
    }
    put_byte(&message, MESSAGE_ANSWER);
    put_u32(&message, number);
    put_byte(&message, is_allowed);
    send_to_seat(host, seat, &message);
    bytes_free(&message);
    return 1;
}

int host_receive(struct host *host, int connection, const void *packet, size_t size)
{
    struct seat *seat = seat_of(host, connection);
    struct incoming first = {{0}};
    struct incoming *incoming = seat ? &seat->incoming : &first;
    int state = take_packet(incoming, packet, size, LARGEST_FROM_GUEST), is_good = state >= 0;
    struct bytes message;
    struct reader reader;
    unsigned int kind;

    if (state == 0 && seat != NULL) {
        return 1;
    }
    message = incoming->message;
    memset(incoming, 0, sizeof(*incoming)); /* a message that is handled can change the seats */
    if (state == 1) {
        reader = read_from(message.data, message.size);
        kind = get_byte(&reader);
        if (seat == NULL) {
            is_good = kind == MESSAGE_JOIN && receive_join(host, connection, &reader);
        } else if (kind == MESSAGE_ACT) {
            is_good = receive_act(host, seat, &reader);
        } else if (kind == MESSAGE_SEND_ALL && bytes_left(&reader) == 0) {
            send_all(host, seat);
        } else {
            is_good = 0;
        }
    } else {
        is_good = 0; /* damaged, or a first message that does not fit into one packet */
    }
    bytes_free(&message);
    if (!is_good) {
        host_lost(host, connection);
    }
    return is_good;
}

void host_lost(struct host *host, int connection)
{
    struct seat *seat = seat_of(host, connection);

    if (seat != NULL) {
        seat->is_connected = 0;
        bytes_free(&seat->incoming.message);
    }
}

void host_dismiss(struct host *host, int player)
{
    if (player >= 1 && player <= MOST_GUESTS) {
        bytes_free(&host->seats[player - 1].incoming.message);
        memset(&host->seats[player - 1], 0, sizeof(host->seats[player - 1]));
    }
}

int host_publish(struct host *host)
{
    struct bytes changes = {0}, message = {0};
    int i, is_good;

    model_write_changes(&host->copy, host->model, &changes);
    if (changes.size == 1 && !changes.has_failed) { /* only the end mark */
        bytes_free(&changes);
        return 1;
    }
    is_good = !changes.has_failed && model_apply_changes(&host->copy, read_from(changes.data, changes.size));
    if (is_good) {
        host->number++;
        put_byte(&message, MESSAGE_CHANGES);
        put_u32(&message, host->number);
        put_u64(&message, model_digest(&host->copy));
        put_data(&message, changes.data, changes.size);
        for (i = 0; i < MOST_GUESTS; i++) {
            send_to_seat(host, &host->seats[i], &message);
        }
    }
    bytes_free(&changes);
    is_good &= !message.has_failed;
    bytes_free(&message);
    return is_good;
}

void host_set_control(struct host *host, const struct shared_control *control)
{
    int i;

    host->control = *control;
    for (i = 0; i < MOST_GUESTS; i++) {
        send_control(host, &host->seats[i]);
    }
}

/* A guest ------------------------------------------------------------------------------------------------------- */

void guest_start(struct guest *guest, const struct setup *setup, const char *name, uint64_t token, send_function send,
                 void *context)
{
    memset(guest, 0, sizeof(*guest));
    guest->setup = *setup;
    set_text(guest->name, name);
    guest->token = token;
    guest->send = send;
    guest->context = context;
}

void guest_free(struct guest *guest)
{
    model_free(&guest->model);
    bytes_free(&guest->incoming.message);
}

static void send_to_host(struct guest *guest, struct bytes *message)
{
    if (!message->has_failed) {
        send_message(guest->send, guest->context, 0, message);
    }
    bytes_free(message);
}

void guest_join(struct guest *guest)
{
    struct bytes message = {0};

    bytes_free(&guest->incoming.message);
    guest->state = GUEST_JOINING;
    guest->is_waiting_for_all = 1;
    put_byte(&message, MESSAGE_JOIN);
    put_setup(&message, &guest->setup);
    put_block(&message, guest->name, strlen(guest->name));
    put_u64(&message, guest->token);
    send_to_host(guest, &message);
}

uint32_t guest_act(struct guest *guest, uint32_t kind, const void *data, size_t size)
{
    struct bytes message = {0};

    if (guest->state != GUEST_PLAYING || size > LARGEST_FROM_GUEST - PACKET_SIZE) {
        return 0;
    }
    guest->next_action = guest->next_action == UINT32_MAX ? 1 : guest->next_action + 1;
    put_byte(&message, MESSAGE_ACT);
    put_u32(&message, guest->next_action);
    put_u32(&message, kind);
    put_data(&message, data, size);
    send_to_host(guest, &message);
    return guest->next_action;
}

static int receive_all(struct guest *guest, struct reader *reader)
{
    struct model model = {0};
    uint32_t number = get_u32(reader);
    uint64_t digest = get_u64(reader);
    char why[80];

    if (reader->has_failed || !model_read(&model, *reader) || model_digest(&model) != digest
        || !model_check(&model, why, sizeof(why))) {
        model_free(&model);
        return 0;
    }
    model_free(&guest->model);
    guest->model = model;
    guest->number = number;
    guest->is_waiting_for_all = 0;
    guest->state = GUEST_PLAYING;
    return 1;
}

static void receive_changes(struct guest *guest, struct reader *reader)
{
    struct bytes message = {0};
    uint32_t number = get_u32(reader);
    uint64_t digest = get_u64(reader);

    if (guest->is_waiting_for_all) {
        return; /* the whole career is on its way and has these changes */
    }
    if (number == guest->number + 1 && !reader->has_failed && model_apply_changes(&guest->model, *reader)
        && model_digest(&guest->model) == digest) {
        guest->number = number;
        return;
    }
    guest->repairs++;
    guest->is_waiting_for_all = 1;
    put_byte(&message, MESSAGE_SEND_ALL);
    send_to_host(guest, &message);
}

/* Nothing is missing and nothing is left over. */
static int is_whole(const struct reader *reader)
{
    return !reader->has_failed && bytes_left(reader) == 0;
}

int guest_receive(struct guest *guest, const void *packet, size_t size)
{
    int state = take_packet(&guest->incoming, packet, size, LARGEST_FROM_HOST), is_good = 1;
    struct bytes message;
    struct reader reader;
    struct shared_control control;
    char detail[TEXT_SIZE];
    unsigned int value;
    uint64_t token;
    uint32_t action;

    if (state <= 0) {
        return state == 0;
    }
    message = guest->incoming.message;
    memset(&guest->incoming, 0, sizeof(guest->incoming));
    reader = read_from(message.data, message.size);
    switch (get_byte(&reader)) {
    case MESSAGE_REFUSE:
        value = get_byte(&reader);
        get_text(&reader, detail);
        is_good = is_whole(&reader);
        if (is_good) {
            guest->refusal = value > REFUSED_NOT && value < REFUSED_COUNT ? (enum refusal)value : REFUSED_VERSION;
            memcpy(guest->refusal_detail, detail, sizeof(detail));
            guest->state = GUEST_REFUSED;
        }
        break;
    case MESSAGE_WELCOME:
        value = get_byte(&reader);
        token = get_u64(&reader);
        is_good = is_whole(&reader);
        if (is_good) {
            guest->player = value;
            guest->token = token;
        }
        break;
    case MESSAGE_ALL:
        is_good = receive_all(guest, &reader);
        break;
    case MESSAGE_CHANGES:
        receive_changes(guest, &reader);
        break;
    case MESSAGE_ANSWER:
        action = get_u32(&reader);
        value = get_byte(&reader);
        is_good = is_whole(&reader);
        if (is_good) {
            guest->answered_action = action;
            guest->last_action_was_allowed = value;
        }
        break;
    case MESSAGE_CONTROL:
        control.is_paused = get_byte(&reader);
        control.speed = (int)get_number(&reader);
        control.is_saving = get_byte(&reader);
        is_good = is_whole(&reader);
        if (is_good) {
            guest->control = control;
        }
        break;
    default:
        is_good = 0;
    }
    bytes_free(&message);
    return is_good;
}

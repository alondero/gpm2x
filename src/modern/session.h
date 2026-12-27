/* Network games of the modern career. One computer, the host, has the career. The others, the guests, have a copy: they send
 * what their player wants to do, the host decides, and then sends the records that changed. A digest with every change
 * shows a copy that went wrong, and the guest asks for the whole career again.
 *
 * This file knows no sockets. It gives finished packets to send() and takes those that arrive, in order and complete, as
 * TCP brings them. No packet is larger than PACKET_SIZE, which fits through src/platform/network.c. Nothing is encrypted
 * or signed: packets that are damaged or not allowed are refused, but a guest can lie about its name. Play with people you
 * know.
 */
#ifndef GPM2X_SESSION_H
#define GPM2X_SESSION_H

#include "model.h"

#pragma pack(push, 8) /* the files of the game are compiled with 2 (CMakeLists.txt) */

#define PROTOCOL 1        /* raised when the messages change */
#define PACKET_SIZE 16384
#define MOST_GUESTS 15
#define MOST_PACKS 32

/* What has to be the same on all computers. */
struct setup {
    uint32_t protocol, schema;
    uint64_t features;    /* save.h */
    uint64_t rules;       /* a digest of the options that change how the game plays */
    int pack_count;
    struct { char name[TEXT_SIZE], version[TEXT_SIZE]; uint64_t digest; } packs[MOST_PACKS];
};

enum refusal { REFUSED_NOT, REFUSED_VERSION, REFUSED_RULES, REFUSED_PACKS, REFUSED_FULL, REFUSED_CLOSED, REFUSED_COUNT };

/* What the host sets for everybody and what is not part of the career. */
struct shared_control {
    int is_paused;
    int speed;            /* percent */
    int is_saving;
};

typedef void (*send_function)(void *context, int connection, const void *packet, size_t size);

struct incoming { struct bytes message; }; /* the packets of a message so far */

struct seat {             /* of a guest. It stays when the connection breaks, and the same guest gets it back. */
    int is_taken, is_connected, connection;
    uint64_t token;       /* what the guest shows to come back */
    char name[TEXT_SIZE];
    struct incoming incoming;
};

struct host {
    struct model *model;  /* the career itself. The game changes it and then calls host_publish. */
    struct model copy;    /* as the guests know it */
    struct setup setup;
    struct seat seats[MOST_GUESTS];
    int most_guests, is_open;
    uint32_t number;      /* of the last change */
    struct shared_control control;
    uint64_t token_state;
    send_function send;
    void *context;
    /* Changes the model and gives 1, or gives 0 and leaves it alone. player is 1 to MOST_GUESTS; the host is 0. */
    int (*act)(void *context, struct model *model, int player, uint32_t kind, const void *data, size_t size);
};

int host_start(struct host *host, struct model *model, const struct setup *setup, int most_guests, uint64_t secret,
               send_function send, void *context);
void host_free(struct host *host);
/* A packet from this connection. 0: it was damaged or not allowed; close the connection. */
int host_receive(struct host *host, int connection, const void *packet, size_t size);
void host_lost(struct host *host, int connection);
void host_dismiss(struct host *host, int player); /* the seat is free for somebody else */
int host_publish(struct host *host);              /* sends what changed; 0 if memory ran out */
void host_set_control(struct host *host, const struct shared_control *control);

enum guest_state { GUEST_NEW, GUEST_JOINING, GUEST_PLAYING, GUEST_REFUSED };

struct guest {
    struct model model;   /* read it, do not change it */
    struct setup setup;
    enum guest_state state;
    enum refusal refusal;
    char refusal_detail[TEXT_SIZE]; /* the pack that is missing or different */
    char name[TEXT_SIZE];
    int player, is_waiting_for_all;
    uint64_t token;       /* keep it to come back after a lost connection; 0 is none */
    uint32_t number, next_action, answered_action;
    int last_action_was_allowed;
    int repairs;          /* how often the copy had gone wrong */
    struct shared_control control;
    struct incoming incoming;
    send_function send;
    void *context;
};

void guest_start(struct guest *guest, const struct setup *setup, const char *name, uint64_t token, send_function send,
                 void *context);
void guest_free(struct guest *guest);
void guest_join(struct guest *guest);             /* once there is a connection, also a new one after a lost one */
int guest_receive(struct guest *guest, const void *packet, size_t size); /* 0: close the connection */
uint32_t guest_act(struct guest *guest, uint32_t kind, const void *data, size_t size); /* its number; 0 if not playing */

void setup_start(struct setup *setup, uint64_t features, uint64_t rules, const struct model *packs_from);

#pragma pack(pop)

#endif

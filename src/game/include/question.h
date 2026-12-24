/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Questions to the other players of a network game, and their answers.
 *
 * start_network_transfer (0x00506b90) copies a question into outgoing_transfer and sends all 0x84 bytes to each
 * player. link_event (0x005072d0) lets answer_player_question (0x00502a10) fill in an answer there, sends it back and
 * keeps it in the row of the player who sent it. When every answer is in, it calls the function in finished.
 * ask_other_players (0x00507f10) sends a question without a transfer; its answer comes with data of its own.
 */
#ifndef QUESTION_H
#define QUESTION_H

/* network_question.kind, as answer_player_question handles it. Most have the number of an older message. */
#define QUESTION_NOTHING 0              /* the answer is 1; nothing asks it */
#define QUESTION_ARE_YOU_THERE 1        /* the answer is question_data, and it closes a timed notice */
#define QUESTION_TEAM_IS_TAKEN 2        /* and takes the team when it was free */
#define QUESTION_CHOOSE_TEAM 3          /* to the host: player wants the team in value */
#define QUESTION_CLOSE_NOTICE 4         /* the host has set up the game */
#define QUESTION_TEAM_TO_SAVE 0x19      /* send your team back as MSG_TEAM_TO_SAVE */
#define QUESTION_TEAM_FILE 0x1f         /* the same as MSG_TEAM_FILE; nothing asks it */
#define QUESTION_CAN_RACE_START 0x32    /* is the host at the announcement or transport page? */
#define QUESTION_RACE_HAS_STARTED 0x3a  /* enter_race_answered; ask_to_enter_race asks QUESTION_ARE_YOU_THERE instead */
#define QUESTION_IS_NEGOTIATING 0x47    /* with the driver or staff member in person */
#define QUESTION_IS_AT_SPONSORS 0x4d    /* is the sponsor zones page open? */
#define QUESTION_IS_BUSY 0x75           /* is a player not ready for the race to go on? */

struct network_question {
    int value;                          /* +0x00 kinds 2 and 3: the team; kind 0x47: staff_kind */
    int player;                         /* +0x04 kind 3: who wants the team */
    int person;                         /* +0x08 kind 0x47: the driver or staff member */
    int unknown_0c;                     /* +0x0c */
    int kind;                           /* +0x10 what is asked: QUESTION_... */
    int unknown_14;                     /* +0x14 */
};

struct network_answer {
    int value;                          /* +0x00 most kinds: 1 is yes; kind 1: how many bytes data has */
    int unknown_04;                     /* +0x04 */
    int detail;                         /* +0x08 kind 0x32: stages_to_play; kind 0x47: the team that is negotiating */
    int data;                           /* +0x0c kind 1: address of what goes back to the player who asked */
    int kind;                           /* +0x10 link_event copies it from the question */
    int came;                           /* +0x14 link_event sets it to 1 */
};

struct network_transfer {
    struct network_question question;   /* +0x00 */
    int sent;                           /* +0x18 send_packet counts the players it goes to */
    int done;                           /* +0x1c link_event counts the answers */
    struct network_answer answers[4];   /* +0x20 one for each player */
    int finished;                       /* +0x80 function that takes the whole transfer; 0 when no answer is wanted */
};

struct asked_question {
    int answered;                       /* +0x00 function that takes the packet, the question and the data of the answer */
    struct network_question question;   /* +0x04 */
};

extern struct network_transfer outgoing_transfer;
extern struct network_transfer arriving_transfer;       /* send_packet copies outgoing_transfer here */
extern struct asked_question player_question;           /* ask_other_players */

#endif

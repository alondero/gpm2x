/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Types of the messages of a network game, as send_packet (0x00506c40) puts them in packet_header.type.
 *
 * Names that start with SM_MSG_ are the developers' own: receive_game_packet (0x004fceb0) still holds them as text.
 * Names that start with MSG_ say what the receiver does with the message. link_event (0x005072d0) handles the
 * types up to 0x0a and receive_game_packet all others. Types 1, 9 and 0x0a carry nothing that the game uses.
 *
 * These are macros, because an enum takes room in the compiler's symbol table and moves the order of operands.
 */
#ifndef MESSAGE_TYPE_H
#define MESSAGE_TYPE_H

/* Who a message goes to; any smaller number is one player. */
#define TO_EVERYONE 0xfb                /* this computer too */
#define TO_HOST 0xfc
#define TO_GUESTS 0xfd                  /* everyone but the host */
#define TO_OTHERS 0xfe                  /* everyone but this computer */
#define TO_SELF 0xff

/* The link itself */
#define MSG_CHAT_LINE 0x00
#define MSG_QUESTION 0x03               /* start_network_transfer; every player answers */
#define MSG_ANSWER 0x04
#define MSG_PLAYER_QUESTION 0x05        /* ask_other_players */
#define MSG_PLAYER_ANSWER 0x06
#define MSG_REQUEST 0x07                /* as MSG_QUESTION, but nobody answers */
#define MSG_KEPT_PACKET_ANSWERED 0x08   /* link_event counts the answers to a kept packet; nothing sends it */
#define MSG_PACKET_SENT 0x0c            /* a note to this computer: the type in value has gone out */

/* Leaving */
#define MSG_HOST_RESTARTS 0x0f          /* "The master machine has closed down the game!" */
#define MSG_PLAYER_LEFT 0x12            /* tell_players_leaving */
#define MSG_PLAYER_LEAVES 0x13          /* leave_link_game */
#define MSG_HOST_LEFT 0x14              /* "The master machine has left the game."; nothing sends it */
#define MSG_HOST_LEFT_PROGRAM 0x15      /* the same; nothing sends it */
#define MSG_CAREER_END 0x6e             /* show_own_career_end; nothing sends it */
#define MSG_LOAD_FAILED 0x73            /* read_link_game; the same text as MSG_HOST_RESTARTS */
#define MSG_CAREERS_ENDED 0x81          /* show_career_end_page; nothing sends it */
#define MSG_WANTS_TO_LEAVE 0x83         /* to the host, which passes it on as MSG_PLAYER_IS_LEAVING */
#define MSG_PLAYER_IS_LEAVING 0x84
#define MSG_LEFT_FOR_MENU 0x85          /* each player's answer to 0x84 */
#define MSG_LEFT_PROGRAM 0x86           /* the same from the player who closes the program */

/* Starting and loading */
#define MSG_TEAM_TO_SAVE 0x10           /* a team file for a shared saved game */
#define MSG_LOAD_AND_RESUME 0x11        /* a saved game; nothing sends it */
#define MSG_PLAYER_NUMBER 0x16          /* value: the number, and the number of players << 8 */
#define SM_MSG_LOAD_NET_FILE 0x17
#define MSG_HOST_LOADED_GAME 0x20       /* "The master player has loaded a saved game." */
#define MSG_TEAM_FILE 0x21
#define MSG_EVENTS 0x40                 /* the event queue (event.h) */
#define MSG_LOAD_BEFORE_EVENTS 0x41     /* next_event sends the saved game that all go on from */
#define MSG_LOAD_GAME 0x46              /* GpGame.mod for a player who asked for it */
#define MSG_TEAM_BEFORE_RACE 0x4f       /* send_own_team_to_master */
#define MSG_LOAD_BEFORE_RACE 0x58       /* the answer to MSG_READY_FOR_RACE */
#define MSG_LOAD_AFTER_RACE 0x59        /* the answer to MSG_READY_AFTER_RACE */
#define MSG_LOAD_NOTICE 0x60            /* send_save_choice; the first word says which text to show */
#define SM_MSG_LOAD_START_FILE 0x62
#define SM_MSG_LOAD_FILE_PROMPT 0x63
#define MSG_PLAYER_NAMES 0x67           /* "Players in the game:" */
#define MSG_LOAD_AND_GO_ON 0x6f         /* a saved game; nothing sends it */
#define MSG_LOAD_AFTER_SEASON 0x70      /* the answer to MSG_READY_AFTER_SEASON */
#define MSG_DIFFICULTY 0x72
#define MSG_LOAD_IS_COMING 0x76         /* save_or_load */
#define SM_MSG_LOADED_GAME 0x79         /* nothing sends it */
#define SM_MSG_LOADED_GAME_MODAL 0x7a   /* nothing sends it */
#define SM_MSG_LOADED_GAME_QUEUE 0x7b
#define SM_MSG_LOADED_GAME_TYPE 0x7c
#define MSG_ALL_LOADED_TYPE 0x7d        /* the host's answer once every player has sent 0x7c */
#define MSG_ALL_LOADED_QUEUE 0x7e       /* the same for 0x7b */
#define SM_MSG_LOADED_GAME_START 0x82

/* Waiting for each other */
#define MSG_START_SESSION 0x18
#define MSG_ON_RESULTS 0x37             /* wait_to_enter_race; the host counts them */
#define MSG_ALL_ON_RESULTS 0x38
#define MSG_READY_FOR_RACE 0x57
#define MSG_READY_AFTER_RACE 0x5a       /* nothing sends it */
#define MSG_READY_AFTER_SEASON 0x71
#define MSG_PACKETS_ANSWERED 0x78       /* answer_arrived_packets */
#define MSG_AT_ANNOUNCEMENT 0x7f        /* show_race_announcement_page */
#define MSG_START_TIMER 0xfa            /* timer 0x1e on the guests */
#define MSG_STOP_TIMER 0xfb

/* Between races */
#define MSG_CONTRACT_OFFER 0x48         /* sign_contract: the first four bytes of a contract */
#define MSG_CONTRACT 0x4a               /* a whole contract */
#define MSG_CONTRACT_AND_DRIVER 0x4b
#define MSG_SPONSOR 0x4e
#define MSG_SUPPLIER_OR_DRIVERS 0x50    /* the second byte says which */
#define MSG_NEWS 0x51
#define MSG_EVENT 0x53                  /* send_event */
#define MSG_ENDED_CONTRACTS 0x54
#define MSG_STAND_IN_DRIVERS 0x55
#define MSG_TEAM_DETAILS 0x56
#define MSG_TEAM_CHOICE 0x5e            /* the team another player points at on the team selection panel */
#define MSG_TEAM_CHOICE_TURN 0x5f       /* the player whose turn it is; 0x64 opens the panel */
#define MSG_LINE_PROGRESS 0x65          /* one product line of a team */
#define MSG_NEW_PARTS 0x66              /* "Another player has made a technology deal with you!" */
#define MSG_FITTED_PARTS 0x68
#define MSG_HIGH_SCORE 0x69
#define MSG_WING_ANGLES 0x6a
#define MSG_TYRE_PRESSURE 0x6c
#define MSG_GEAR_RATIOS 0x6d
#define MSG_SETUP_KNOWN 0x77
#define MSG_TRANSPORT_PLAN 0x8b

/* The session at the track */
#define MSG_QUALIFYING_TIMES 0x1a
#define MSG_STAGES_TO_PLAY 0x1b         /* nothing sends it */
#define MSG_FAILED_TO_QUALIFY 0x1c
#define MSG_SHOW_PAGE 0x1d              /* the first word is a PAGE_... number */
#define MSG_CAR_SETUP 0x1e              /* send_car */
#define MSG_CAR_ACTION 0x33             /* run_race_action */
#define MSG_RACE_TEXT 0x34
#define MSG_DRIVER_ATTRIBUTE 0x35       /* send_three_numbers */
#define MSG_RACE_MESSAGE 0x36
#define MSG_WATCHED_CAR_OUT 0x39
#define MSG_RACE_DRIVERS 0x3b
#define MSG_WAITING_CARS 0x3c
#define MSG_COVERAGE 0x3d
#define MSG_TEAM_CARS 0x3e
#define MSG_ALL_POSITIONS 0x3f          /* nothing sends it */
#define MSG_TV_EVENTS 0x42
#define MSG_LAP_TIMES 0x43              /* send_lap_times */
#define MSG_CAR_PLACES 0x4c
#define MSG_COMMENTARY 0x52
#define MSG_POSITIONS 0x5b              /* the cars whose position changed */
#define MSG_RUNNING_CARS 0x61
#define MSG_BACK_TO_RACE 0x64
#define MSG_CAR_STATE 0x6b
#define MSG_PIT_STOP 0x74
#define MSG_SESSION_STARTED 0x88
#define MSG_KEPT_CAR_ACTION 0x89        /* as MSG_CAR_ACTION, but the queue never drops it */
#define MSG_KEPT_CAR_PLACES 0x8a        /* the same for MSG_CAR_PLACES */

/* The pages of the race list: MSG_RACE_ORDER + page_choice_1 */
#define MSG_RACE_ORDER 0x22
#define MSG_RETIREMENTS 0x23
#define MSG_LIVE_RESULTS 0x24
#define MSG_QUALIFYING_LIST 0x25
#define MSG_CAR_LAP_TIMES 0x26
#define MSG_LAP_CHART 0x27
#define MSG_CAR_DATA 0x28
#define MSG_CARS_ON_TRACK 0x29
#define MSG_CAR_POSITIONS 0x2a
#define MSG_FASTEST_PIT_TIMES 0x2b
#define MSG_COVERAGE_LIST 0x2c
#define MSG_NEW_LAP_TIMES 0x2d          /* as MSG_CAR_LAP_TIMES, for a page that is open */

/* The tag game, and a picture */
#define MSG_TAG_INPUT 0xfc
#define MSG_BACKDROP 0xfd
#define MSG_TAG_PLAYERS 0xfe

/* The first word of MSG_SHOW_PAGE. The next words belong to the page. */
#define PAGE_RACE 0                     /* the positions of the player's cars, session_type */
#define PAGE_LIVE_RESULTS 1             /* show_live_results_page; the guests see the race order */
#define PAGE_PIT_STOPS 2                /* show_pit_stops */
#define PAGE_SCRUTINEERING 3            /* the first three cars */
#define PAGE_START_LIGHTS 4             /* session_type */
#define PAGE_WAIT_FOR_TEAM 5            /* the race stands still; the player of the team awaits data from the host */
#define PAGE_GO_ON 6                    /* ends the wait: the host starts the race clock again */
#define PAGE_RACE_LIST 7                /* to the host: list, car; it answers with send_race_panel */
#define PAGE_QUALIFYING_TIMES 8
#define PAGE_WAIT 9                     /* "Waiting for another player..." */
#define PAGE_WAIT_FOR_PLAYER 10         /* the same for all but the player in the next word */
#define PAGE_TRANSPORT 0x0b
#define PAGE_BANNED_TEAMS 0x0c

#endif

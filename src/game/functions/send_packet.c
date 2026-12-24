/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00506c40.

#include "packet.h"
#include "network_state.h"
#include "network.h"
#include "question.h"
#include "message_type.h"
#include "kept_packet.h"
#include "serial_link.h"

extern int outgoing_data;
extern char unread_packet_bytes[];
extern char outgoing_blocks[];
extern int transfer_was_cancelled;
extern int packet_count;
extern struct packet_header outgoing_event;
extern int link_is_blocked;
extern int send_packet_is_running;
extern int link_event();
extern int clear_shown_transfer();
extern int no_action();
extern int send_direct_play();
__declspec(dllimport) int __stdcall GlobalUnlock(int);
extern int memcpy();
extern int memset();
extern int sprintf();
extern int strlen();

int send_packet(int type, int send_options, int target, int flags, int data)
{
    struct packet_header report;
    int result_o;
    char unused_8[8];
    int *next_argument_3;
    int packet_data;
    int value;
    struct packet_header this_header;
    struct network_transfer *transfer;
    struct serial_link *serial_2;
    int the_unread;
    int kept_packet;
    char unused_1[4];
    int this_lparam;
    int the_other_player;
    char unused_14[4];
    int text_9;
    int p;
    int the_player;

    the_unread = network.window;
    if (link_is_blocked == 0 && network.mode == 1) {
        return 0;
    }
    if (send_packet_is_running == 0) {
        send_packet_is_running = 1;
        goto LAB_00506c8e;
    }
LAB_00506c8e:
    ;
    if (network.mode == 0x63 || network.mode == 1) {
        serial_2 = (struct serial_link *)network.app;
        if (serial_2 == 0) {
            return 0;
        }
        else {
            if (serial_2->port == 0) {
                return 0;
            }
        }
        if (send_options == 2 && packet_count > 0x1e) {
            return 0;
        }
    }
    else {
        if (network.mode == 2) {
        }
    }
    next_argument_3 = (int *)&data;
    clear_shown_transfer();
    if (network.mode == 0x63 || network.mode == 1) {
        serial_2->port->before_packet(serial_2->port);
    }
    transfer_was_cancelled = 0;
    switch (target) {
    case TO_EVERYONE:
    case TO_OTHERS:
        the_other_player = 0;
        the_player = network.players - 1;
        break;
    case TO_GUESTS:
        the_other_player = 1;
        the_player = network.players - 1;
        break;
    case TO_HOST:
        the_player = 0;
        the_other_player = the_player;
        break;
    case TO_SELF:
        the_player = network.player;
        the_other_player = the_player;
        break;
    default:
        the_player = target;
        the_other_player = the_player;
        if (target < 0 || network.players <= target) {
            return 0;
        }
        break;
    }
    this_header.mark = 0x1f;
    this_header.type = type;
    this_header.player = network.player;
    switch (type) {
    case MSG_CHAT_LINE:
        next_argument_3++;
        text_9 = next_argument_3[-1];
        this_lparam = text_9;
        this_header.size = strlen(text_9) + 1;
        break;
    case 9:
        flags |= 8;
        break;
    case 0xa:
        next_argument_3++;
        value = next_argument_3[-1];
        this_lparam = (int)&value;
        this_header.size = 4;
        break;
    case 1:
        next_argument_3++;
        this_lparam = next_argument_3[-1];
        this_header.size = 0;
        break;
    case MSG_KEPT_PACKET_ANSWERED:
        next_argument_3++;
        value = next_argument_3[-1];
        this_lparam = (int)&value;
        this_header.size = 4;
        break;
    case MSG_QUESTION:
    case MSG_REQUEST:
        next_argument_3++;
        transfer = (struct network_transfer *)next_argument_3[-1];
        this_lparam = (int)transfer;
        this_header.size = 0x84;
        break;
    case MSG_ANSWER:
        next_argument_3++;
        packet_data = next_argument_3[-1];
        this_lparam = packet_data;
        this_header.size = 0x18;
        break;
    case MSG_PLAYER_QUESTION:
        next_argument_3++;
        this_lparam = next_argument_3[-1];
        this_header.size = 0x1c;
        break;
    case MSG_PLAYER_ANSWER:
        next_argument_3++;
        this_lparam = next_argument_3[-1];
        next_argument_3++;
        this_header.size = next_argument_3[-1];
        break;
    default:
        next_argument_3++;
        this_lparam = next_argument_3[-1];
        next_argument_3++;
        this_header.size = next_argument_3[-1];
        break;
    }
    outgoing_event = this_header;
    outgoing_data = this_lparam;
    if (type == MSG_QUESTION) {
        for (p = the_other_player; the_player >= p; p++) {
            if ((network.player == p && target != TO_OTHERS) || network.player != p) {
                transfer->sent++;
                if (transfer != &outgoing_transfer) {
                    outgoing_transfer.sent++;
                }
            }
        }
        arriving_transfer = outgoing_transfer;
    }
    else {
        arriving_transfer.sent = 0;
        arriving_transfer.done = 0;
    }
    memset((int)unread_packet_bytes, 0, 0x10);
    for (p = the_other_player; the_player >= p; p++) {
        if (network.player == p) {
            if (target != TO_OTHERS) {
                no_action("Self-Process msg:");
                link_event((int)&this_header, this_lparam);
            }
        }
        else {
            outgoing_event = this_header;
            outgoing_data = this_lparam;
            sprintf((int)outgoing_blocks, "chunk size=%d  type=%d", this_header.size, this_header.type);
            no_action((int)outgoing_blocks);
            *(char *)outgoing_blocks = 0;
            memcpy((int)(outgoing_blocks + 1), (int)&this_header, 0x12);
            memcpy((int)(outgoing_blocks + 0x13), outgoing_data, this_header.size);
            if (this_header.type == SM_MSG_LOAD_NET_FILE) {
                no_action("Send SM_MSG_LOAD_NET_FILE");
            }
            result_o = send_direct_play(link_players[network.player].connection, link_players[p].connection, 1, (int)outgoing_blocks, this_header.size + 0x13);
            goto LAB_005071e3;
            result_o = send_direct_play(link_players[network.player].connection, link_players[p].connection, 0, (int)outgoing_blocks, this_header.size + 0x13);
        LAB_005071e3:
            ;
            if (result_o >= 0) {
                report = *(struct packet_header *)(outgoing_blocks + 1);
                report.value = report.type;
                report.type = MSG_PACKET_SENT;
                report.mark = 1;
                if (network.player == 0) {
                    report.player = 1;
                }
                else {
                    report.player = 0;
                }
                network.packet_handler(&report, 0);
            }
            else {
                no_action("Failed to DPlaySend");
            }
        }
    }
    next_argument_3 = 0;
    send_packet_is_running = 0;
    if ((flags & 8) != 0) {
        GlobalUnlock(kept_packets[kept_packet].memory);
    }
    if ((send_options & 1) != 0) {
    }
    return this_header.value;
}

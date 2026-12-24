/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005072d0.

#include "question.h"
#include "message_type.h"
#include "packet.h"
#include "kept_packet.h"
#include "network_state.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int chat_centre_on_message;
extern int chat_to_top_on_message;
extern int chat_ping_on_message;
extern int main_window;
extern int centre_window();
extern int release_kept_packet();
extern int send_packet();
extern int end_closing_dialog();
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall MessageBeep(int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void link_event(struct packet_header *packet, int *data)
{
    int list_row;
    int unread_text;
    struct network_answer this_answer;
    struct asked_question *asked;
    int unread_data;
    struct network_answer *their_answer;
    int question;

    unread_text = (int)data;
    question = (int)data;
    asked = (struct asked_question *)data;
    unread_data = question;
    their_answer = (struct network_answer *)question;
    switch (packet->type) {
    case MSG_CHAT_LINE:
        list_row = SendMessageA(network.log_list, 0x180, 0, data);
        SendMessageA(network.log_list, 0x186, list_row, 0);
        if (network.player != packet->player) {
            if (chat_to_top_on_message != 0) {
                MessageBeep(0);
            }
            if (chat_ping_on_message != 0) {
                BringWindowToTop(network.chat_window);
            }
            if (chat_centre_on_message != 0) {
                centre_window(network.chat_window, main_window);
            }
        }
        return;
    case MSG_KEPT_PACKET_ANSWERED:
        kept_packets[*data].answered[packet->player] = 1;
        kept_packets[*data].waiting--;
        if (kept_packets[*data].waiting == 0) {
            release_kept_packet(*data);
            if ((kept_packets[*data].flags & 1) != 0) {
                end_closing_dialog();
            }
        }
        return;
    case 0xa:
        send_packet(9, 0, packet->player, 0, *data);
        return;
    case 9:
        return;
    case 1:
        return;
    case MSG_QUESTION:
        if (network.event_handler != 0) {
            network.event_handler(question, (int)&this_answer);
        }
        send_packet(MSG_ANSWER, 0, packet->player, 0, (int)&this_answer);
        return;
    case MSG_ANSWER:
        their_answer->came = 1;
        their_answer->kind = outgoing_transfer.question.kind;
        outgoing_transfer.answers[packet->player] = *their_answer;
        outgoing_transfer.done++;
        if (outgoing_transfer.done >= outgoing_transfer.sent && outgoing_transfer.finished != 0 && outgoing_transfer.sent != 0) {
            (*(int (*)())outgoing_transfer.finished)((int)&outgoing_transfer);
        }
        return;
    case MSG_PLAYER_QUESTION:
        if (network.extra_handler != 0) {
            network.extra_handler(packet, &asked->question, (int)&this_answer);
        }
        send_packet(MSG_PLAYER_ANSWER, 0, packet->player, 0, this_answer.data, this_answer.value);
        return;
    case MSG_PLAYER_ANSWER:
        if (player_question.answered != 0) {
            (*(int (*)())player_question.answered)(packet, (int)&player_question.question, data);
        }
        return;
    case MSG_REQUEST:
        if (network.event_handler != 0) {
            network.event_handler(question, (int)&this_answer);
        }
        return;
    default:
        if (network.packet_handler != 0) {
            network.packet_handler(packet, data);
        }
        return;
    }
}

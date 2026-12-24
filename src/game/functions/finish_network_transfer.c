/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00502670.

#include "network_state.h"
#include "text.h"
#include "question.h"
#include "settings.h"

extern char app_title[];
extern char draw_illegal_car_letter_page[];
extern int packet_count;
extern int page_draw;
extern int illegal_letter_number;
extern char text_buffer[];
extern short player_team;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int show_main_page();
extern int open_offer_after_transfer();
extern int show_message();
extern int show_sponsor_zones_page();
extern int stop_go_to_race_timer();
extern int show_race_announcement_page();
extern int close_waiting_notice();
extern int stop_notice_timer();
extern int send_go_on();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void finish_network_transfer(struct network_transfer *transfer)
{
    int file_kind;
    int k;
    int transfer_came;
    struct network_answer *answer;

    k = 0;
    transfer_came = 1;
    file_kind = transfer->question.kind;
    answer = transfer->answers;
    for (; k < 4; k++) {
        if (answer->came != 0) {
            switch (file_kind) {
            case QUESTION_NOTHING:
                break;
            case QUESTION_IS_NEGOTIATING:
                if (answer->value == 1) {
                    transfer_came = 0;
                }
                break;
            case QUESTION_IS_AT_SPONSORS:
                if (answer->value == 1) {
                    transfer_came = 0;
                }
                break;
            case QUESTION_CAN_RACE_START:
                if (answer->value == 1) {
                    transfer_came = 0;
                }
                break;
            case QUESTION_IS_BUSY:
                if (answer->value == 0) {
                    transfer_came = 0;
                }
                break;
            }
        }
        answer++;
    }
    if (transfer->sent < transfer->done) {
        packet_count = 0;
    }
    if (transfer->sent == transfer->done) {
        arriving_transfer.sent = 0;
        arriving_transfer.done = 0;
        switch (file_kind) {
        case QUESTION_NOTHING:
            switch (transfer_came) {
                break;
            }
            return;
        case QUESTION_IS_NEGOTIATING:
            close_waiting_notice();
            open_offer_after_transfer(transfer_came == 0 ? 0 : 1);
            return;
        case QUESTION_IS_AT_SPONSORS:
            close_waiting_notice();
            show_sponsor_zones_page(transfer_came);
            return;
        case QUESTION_CAN_RACE_START:
            close_waiting_notice();
            stop_go_to_race_timer();
            if (transfer_came != 0) {
                show_message(main_window, load_text(0x3b26), app_title, 0);
                if (ui_mode == 0xb && page_draw == (int)draw_illegal_car_letter_page && illegal_letter_number == 0xa) {
                    player_team = network.player;
                    show_main_page();
                }
            }
            else {
                settings.stages_to_play = transfer->answers[0].detail;
                show_race_announcement_page();
            }
            return;
        case QUESTION_IS_BUSY:
            if (transfer_came != 0) {
                close_waiting_notice();
                send_go_on();
                stop_notice_timer();
            }
            else {
                return;
            }
            return;
        }
    }
}

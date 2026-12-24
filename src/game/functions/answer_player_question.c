/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00502a10.

#include "network_state.h"
#include "text.h"
#include "network.h"
#include "window.h"
#include "team.h"
#include "question.h"
#include "message_type.h"
#include "settings.h"

extern char app_title[];
extern char draw_driver_offer_page[];
extern char draw_staff_offer_page[];
extern char draw_sponsor_zones_page[];
extern char draw_race_page[];
extern char draw_race_announcement_page[];
extern char draw_transport_page[];
extern int player_random_seeds[];
extern int shared_random_seed;
extern int players_connected;
extern char question_data[];
extern unsigned char session_type;
extern int page_draw;
extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern char game_folder[];
extern int main_window;
extern int app_instance;
extern int set_up_new_game();
extern int show_message();
extern int control_is_disabled();
extern int control_is_dimmed();
extern int save_or_load();
extern int swap_player_teams();
extern int send_team_file();
extern int send_file();
extern int start_network_transfer();
extern int send_packet();
extern int notice_is_open();
extern int close_notice();
extern int wait_for_network();
extern int close_timed_notice();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void answer_player_question(struct network_question *question, struct network_answer *answer)
{
    struct {
        int player;
        int team;
    } packet;
    char the_file_name[200];
    int i;
    struct network_question next_question;

    switch (question->kind) {
    case QUESTION_NOTHING:
        answer->value = 1;
        return;
    case QUESTION_TEAM_FILE:
        wait_for_network(0x3e8);
        send_team_file(TO_HOST, player_team, MSG_TEAM_FILE);
        wait_for_network(0x3e8);
        return;
    case QUESTION_TEAM_TO_SAVE:
        send_team_file(TO_HOST, player_team, MSG_TEAM_TO_SAVE);
        wait_for_network(0x3e8);
        return;
    case QUESTION_TEAM_IS_TAKEN:
        if (teams[question->value].control == 1) {
            answer->value = 1;
        }
        else {
            answer->value = 0;
        }
        teams[question->value].control = 1;
        return;
    case QUESTION_IS_BUSY:
        if (session_type == 0) {
            answer->value = 0;
        }
        else {
            if (notice_is_open() != 0 || control_is_disabled(1) != 0 || control_is_dimmed(1) != 0) {
                if (windows[0].page_draw == (int)draw_race_page && control_is_disabled(1) != 0) {
                    answer->value = 0;
                }
                else {
                    answer->value = 1;
                }
            }
            else {
                answer->value = 0;
            }
        }
        return;
    case QUESTION_CHOOSE_TEAM:
        if (link_players[network.player].is_host == 1) {
            teams[question->value].control = 1;
            player_random_seeds[question->player] = question->value;
            packet.team = question->value;
            packet.player = question->player;
            send_packet(MSG_TEAM_CHOICE, 0, TO_EVERYONE, 0, (int)&packet.player, 8);
            players_connected++;
            if (network.players == players_connected) {
                close_notice();
                for (i = 0; network.players > i; i++) {
                    swap_player_teams(player_random_seeds[i], i);
                    if (shared_random_seed == 0) {
                        shared_random_seed = player_random_seeds[0];
                    }
                }
                set_up_new_game();
                next_question.kind = QUESTION_CLOSE_NOTICE;
                start_network_transfer(TO_OTHERS, 0, (int)&next_question, 0);
                sprintf((int)the_file_name, "%s\\%s", (int)game_folder, "GpGame.mod");
                save_or_load(1, (int)the_file_name);
                send_file(TO_EVERYONE, "GpGame.mod", MSG_LOAD_GAME);
            }
        }
        return;
    case QUESTION_CLOSE_NOTICE:
        close_notice();
        return;
    case QUESTION_ARE_YOU_THERE:
        answer->value = 1;
        answer->data = (int)question_data;
        close_timed_notice();
        return;
    case QUESTION_IS_NEGOTIATING:
        answer->value = 0;
        answer->detail = player_team;
        if (question->value == 8) {
            if (page_draw == (int)draw_driver_offer_page && question->person == page_choice_1) {
                answer->value = 1;
            }
        }
        else {
            if (page_draw == (int)draw_staff_offer_page && question->person == page_choice_1) {
                answer->value = 1;
            }
        }
        return;
    case QUESTION_IS_AT_SPONSORS:
        if (page_draw == (int)draw_sponsor_zones_page) {
            answer->value = 1;
        }
        else {
            answer->value = 0;
        }
        return;
    case QUESTION_CAN_RACE_START:
        if ((page_draw == (int)draw_race_announcement_page && page_choice_1 == 0) || page_draw == (int)draw_transport_page) {
            answer->value = 1;
            answer->detail = settings.stages_to_play;
        }
        else {
            answer->value = 0;
            show_message(main_window, load_text(0x3b27), app_title, 0);
        }
        return;
    }
}

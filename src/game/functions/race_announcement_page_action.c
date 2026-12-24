/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a4c90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "track.h"

extern unsigned char player_at_announcement[];
extern unsigned char session_type;
extern unsigned short race_flags;
extern int page_choice_1;
extern short race_index;
extern unsigned short player_team;
extern unsigned int main_window;
extern int active_control;
int show_main_page(void);
int start_time_limit(void);
int draw_control(int control, unsigned int flags);
int toggle_control(int control, int style);
int show_banned_teams_page(void);
int show_diary_page(void);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int send_race_action(int must_be_kept, int car, int action, int param_4, int param_5);

// Below the declarations, because above them it would change the operand order.
#include "rules.h"
#include "message_type.h"
#include "race_action.h"
#include "settings.h"

void race_announcement_page_action(void)
{
    int target;
    unsigned int the_data [8];
    int session;

    session = 0;
    switch (active_control) {
    case 0:
        break;
    case 1:
        if (page_choice_1 == 1) {
            session_type = 0;
            if (network.mode != 0) {
                player_team = (unsigned short)network.player;
            }
            start_time_limit();
            show_main_page();
        }
        else if (page_choice_1 == 2) {
            current_track = tracks[rules.season_tracks[race_index]];
            show_diary_page();
        }
        else {
            if (network.mode != 0) {
                if (network.player == 0) {
                    send_race_action(1, 0, ACTION_STAGES, settings.stages_to_play, session_type);
                }
                else if ((network.mode == 2) && (network.player != 0)) {
                    SetTimer(main_window, 0x1e, 4000, (TIMERPROC)0x0);
                }
            }
            show_banned_teams_page();
            session_type = 1;
        }
        break;
    case 2:
        start_time_limit();
        show_main_page();
        break;
    default:
        session = active_control - 3;
        settings.stages_to_play = settings.stages_to_play ^ (1 << session);
        toggle_control(active_control, 2);
        draw_control(active_control, 0);
        if (((network.mode != 0) && (network.player == 0)) && ((race_flags & 8) == 0)) {
            the_data[0] = 0;
            the_data[1] = ACTION_STAGES_AND_DRAW;
            the_data[2] = (unsigned int)settings.stages_to_play;
            the_data[3] = (unsigned int)session_type;
            for (target = 1; target < network.players; target = target + 1) {
                if (player_at_announcement[target] != 0) {
                    send_packet(MSG_CAR_ACTION, 0, target, 0, the_data, 0x20);
                }
            }
        }
        break;
    }
}

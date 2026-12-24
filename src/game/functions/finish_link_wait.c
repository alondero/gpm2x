/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00502130.

#include "network_state.h"
#include "text.h"
#include "message_type.h"

extern char app_title[];
extern short player_team;
extern unsigned char text_buffer[];
extern int app_instance;
extern int main_window;
extern unsigned char page_background;
void reset_serial_link();
void load_team_logo();
void close_notice();
void next_event();
int find_ended_team();
void end_careers();
void announce_next_race();
void resume_saved_session();
int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void finish_link_wait(int command)
{

    reset_serial_link();
    player_team = network.player;
    load_team_logo();
    close_notice();
    switch (command) {
    case MSG_LOAD_BEFORE_RACE:
        next_event();
    case MSG_LOAD_AFTER_RACE:
        close_notice();
        break;
    case MSG_LOAD_AND_GO_ON:
        break;
    case MSG_HOST_LOADED_GAME:
        if (network.player != 0) {
            show_message(main_window, load_text(0x3b5e), app_title, 0);
        }
        page_background = 0xff;
        resume_saved_session();
        break;
    case MSG_LOAD_AFTER_SEASON:
        close_notice();
        if (find_ended_team() != -1) {
            end_careers();
        } else {
            announce_next_race();
        }
        break;
    default:
        page_background = 0xff;
        resume_saved_session();
        break;
    }
}

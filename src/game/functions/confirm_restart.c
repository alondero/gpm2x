/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004117b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "text.h"

typedef int code();

extern unsigned char session_type;
extern char session_started;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
int no_key_action(void);
int palette_is_black(void);
int leave_link_game(int is_leaving_program);
int load_backdrop(char *name, unsigned int flags);
int reset_game_data(void);
int show_career_options_page(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int resume_race_clock(void);
int fade_to_black(code *callback);
int close_windows(void);

void confirm_restart(void)
{
    int was_black;

    if (show_message(main_window, load_text(0x12ec), load_title(0x12ed), 0x31) == 1) {
        if (network.mode != 0) {
            leave_link_game(0);
        }
        else {
            close_windows();
            GetSystemMenu(main_window, 1);
            was_black = palette_is_black();
            if (was_black != 0) {
                fade_to_black(no_key_action);
            }
            reset_game_data();
            show_career_options_page();
            if (was_black != 0) {
                load_backdrop("dumgame.pcx", 0x104);
            }
        }
    }
    else if ((session_type != 0) && (session_started == 1)) {
        resume_race_clock();
    }
}

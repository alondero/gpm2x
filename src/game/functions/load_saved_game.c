/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004114f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "message_type.h"

extern unsigned int loading_link_game;
extern unsigned char players_ready;
extern unsigned char unsaved_changes;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern char app_title[];
int load_team_logo(void);
int send_saved_game(unsigned int kind);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int save_or_load(int mode, char *name);
int show_waiting_notice(void);
int wait_for_network(unsigned int timeout);

void load_saved_game(unsigned char *name)
{
    struct { int string_ptr; unsigned char empty_name [4]; } f;

    f.empty_name[0] = 0;
    if (name == (unsigned char *)0x0) {
        name = f.empty_name;
    }
    if ((network.mode != 0) && (network.player != 0)) {
        LoadStringA(app_instance, 0x3b20, &text_buffer, 0xff);
        *(int *)&f.string_ptr = (int)&text_buffer;
        show_message(main_window, *(int *)&f.string_ptr, app_title, 0);
    }
    else {
        loading_link_game = 1;
        if (save_or_load(8, name) == 0) {
            if ((network.mode != 0) && (network.player == 0)) {
                players_ready = 1;
                wait_for_network(2000);
                send_saved_game(MSG_HOST_LOADED_GAME);
                if (network.mode == 2) {
                    wait_for_network(2000);
                    show_waiting_notice();
                }
                else {
                }
            }
            load_team_logo();
            unsaved_changes = 0;
        }
        loading_link_game = 0;
    }
}

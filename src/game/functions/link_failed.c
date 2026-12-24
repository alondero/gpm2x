/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a530.

#include "text.h"

extern char app_title[];
extern int packet_count;
extern unsigned char text_buffer[];
extern int app_instance;
extern int main_window;
void close_chat_window();
void leave_network_game();
void close_notice();
void show_message();
void show_career_options_page();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void link_failed(char reason)
{

    close_chat_window();
    packet_count = 0;
    leave_network_game();
    close_notice();
    switch (reason) {
    case 2:
        show_message(main_window, load_text(0x3b64), app_title, 0);
        break;
    case 1:
        show_message(main_window, load_text(0x3b65), app_title, 0);
        break;
    case 3:
        show_message(main_window, load_text(0x3b66), app_title, 0);
        break;
    default:
        show_message(main_window, load_text(0x3b60), app_title, 0);
        break;
    }
    show_career_options_page();
}

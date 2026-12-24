/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044bad0.

#include "control.h"
#include "text.h"
#include "link_settings.h"

extern int page_choice_1;
extern int link_service_ids[];
extern int panel_y;
extern char link_service_names[];
extern char text_buffer[];
extern char app_title[];
extern int panel_control;
extern char chosen_game_identifier[];
extern char window_title_prefix[];
extern int main_window;
extern int link_service_count;
extern char ui_mode;
extern int game_identifier;
extern int app_instance;
extern int active_control;
struct block_16 { char bytes[16]; };
extern int close_panel();
extern int show_career_options_page();
extern int draw_link_service_button();
extern int wait_for_link_players();
extern int show_message();
extern int use_game_link_handlers();
extern int set_cursor();
extern int hold_input();
extern int release_input();
extern int direct_play_packet_limit();
extern int start_direct_play();
extern int stop_link_play();
extern int open_direct_play();
__declspec(dllimport) int __stdcall GetComputerNameA(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int _strnicmp();
extern int free();
extern int strchr();
extern int strcpy();
extern int strlen();
extern int strstr();

void link_play_panel_action(void)
{
    int packet_limit_6;
    int p;
    char session_name_6[200];
    int service_6;
    int letters_left;

    if (chosen_value() == 0xa) {
        p = page_choice_1;
        p++;
        if (p >= link_service_count) {
            p = 0;
        }
        panel_control = p + 5;
        link_play_panel_action();
        page_choice_1 = p;
    }
    else {
        if (panel_control >= 0 && panel_control <= 2) {
            if (panel_control != 0 && link_service_ids[page_choice_1] != 0) {
                *(struct block_16 *)chosen_game_identifier = *(struct block_16 *)(link_service_ids[page_choice_1]);
                game_identifier = (int)chosen_game_identifier;
                link_settings.kind = page_choice_1;
                if (_strnicmp((int)(link_service_names + page_choice_1 * 0x32), "Modem", 3) == 0) {
                    link_settings.service_kind = 0;
                }
                else {
                    if (_strnicmp((int)(link_service_names + page_choice_1 * 0x32), "Serial", 3) == 0) {
                        link_settings.service_kind = 1;
                    }
                    else {
                        if (_strnicmp((int)(link_service_names + page_choice_1 * 0x32), "IPX", 3) == 0) {
                            link_settings.service_kind = 2;
                        }
                        else {
                            if (strstr((int)(link_service_names + page_choice_1 * 0x32), "TCP", 3) != 0) {
                                link_settings.service_kind = 3;
                            }
                        }
                    }
                }
                link_settings.file_block_size = 0x7530;
            }
            for (p = 0; p < link_service_count; p++) {
                free(link_service_ids[p]);
            }
        }
        switch (panel_control) {
        case 0:
            close_panel(4);
            show_career_options_page();
            return;
        case 1:
            p = 0;
            set_cursor(0x7f02);
            hold_input();
            if (start_direct_play() != 0) {
                packet_limit_6 = direct_play_packet_limit();
                packet_limit_6 -= 0x12;
                packet_limit_6 -= 0xa;
                if ((unsigned int)link_settings.file_block_size > packet_limit_6) {
                    link_settings.file_block_size = packet_limit_6;
                }
                set_cursor(0x7f02);
                if (open_direct_play("", 0) != 0) {
                    use_game_link_handlers();
                    p = 1;
                }
                else {
                    stop_link_play();
                    release_input();
                    set_cursor(0x7f00);
                }
            }
            else {
                release_input();
                stop_link_play();
                close_panel(4);
                show_career_options_page();
            }
            if (p == 0) {
                show_message(main_window, load_text(0x3e99), app_title, 0);
            }
            return;
        case 2:
            p = 0;
            strcpy((int)session_name_6, window_title_prefix);
            letters_left = 0xc8 - strlen((int)session_name_6);
            GetComputerNameA(strchr((int)session_name_6, 0), (int)&letters_left);
            if (start_direct_play() != 0) {
                packet_limit_6 = direct_play_packet_limit();
                packet_limit_6 -= 0x12;
                packet_limit_6 -= 0xa;
                if ((unsigned int)link_settings.file_block_size > packet_limit_6) {
                    link_settings.file_block_size = packet_limit_6;
                }
                if (open_direct_play((int)session_name_6, 1) != 0) {
                    use_game_link_handlers();
                    wait_for_link_players();
                    p = 1;
                }
            }
            else {
                close_panel(4);
                show_career_options_page();
            }
            if (p == 0) {
                show_message(main_window, load_text(0x3e99), app_title, 0);
                stop_link_play();
            }
            return;
        default:
            if (panel_control - 5 != page_choice_1) {
                service_6 = page_choice_1;
                page_choice_1 = panel_control - 5;
                draw_link_service_button(panel_controls[service_6 + 5].left, service_6 * 0x1e + panel_y + 0x20, 5, 0, 0x3a9a, service_6, 1);
                draw_link_service_button(panel_controls[page_choice_1 + 5].left, page_choice_1 * 0x1e + panel_y + 0x20, 5, 1, 0x3a9a, page_choice_1, 1);
            }
            return;
        }
    }
}

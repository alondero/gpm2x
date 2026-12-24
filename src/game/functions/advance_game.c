/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00409dc0.

#include "network_state.h"
#include "team.h"
#include "text.h"

extern char new_game_is_open;
extern short race_index;
extern int menu_last_line;
extern unsigned char developer_mode;
extern char menus_are_on;
extern int highlighted_line;
extern int app_instance;
extern char title_buffer[];
extern char text_buffer[];
extern int main_window;
extern short current_year;
extern char open_menu_number;
extern int menu_needs_redraw;
extern unsigned char team_bar_shown;
extern int menu_title_at_mouse();
extern int open_menu(char);
extern int show_help();
extern int show_about_message();
extern int close_menu();
extern int menu_line_at_mouse();
extern int restore_menu_area();
extern int highlight_menu_line();
extern int show_race_news_options_panel();
extern int show_sound_options_panel();
extern int show_toolbar_options_page();
extern int show_credits_panel();
extern int load_saved_game();
extern int ask_to_save_or_load();
extern int ask_to_restart();
extern int ask_to_leave_race();
extern int save_screen();
extern int show_customise_game_panel();
extern int show_main_picture_page();
extern int refresh_area();
extern int show_message();
extern int count_human_teams();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void advance_game(char key)
{
    char menu;
    int flag;
    int answer;

    answer = 0x270f;
    flag = 0;
    menu = 0;
    if (team_bar_shown == 0) {
    }
    else {
        if (key == 0 && menu_title_at_mouse() != 0) {
            flag = 1;
        }
        switch (key) {
        case 0x25:
            if (open_menu_number == 2) {
                menu = 1;
                flag = 1;
            }
            else {
                if (open_menu_number == 3) {
                    menu = 2;
                    flag = 1;
                }
                else {
                    return;
                }
            }
            break;
        case 0x27:
            if (open_menu_number == 1) {
                menu = 2;
                flag = 1;
            }
            else {
                if (open_menu_number == 2) {
                    menu = 3;
                    flag = 1;
                }
                else {
                    return;
                }
            }
            break;
        case 0x26:
            if (highlighted_line > 0) {
                highlighted_line--;
                highlight_menu_line(highlighted_line);
            }
            return;
        case 0x28:
            if (highlighted_line == 0x270f) {
                highlighted_line = 0;
                highlight_menu_line(highlighted_line);
            }
            else {
                if (highlighted_line < menu_last_line) {
                    highlighted_line++;
                    highlight_menu_line(highlighted_line);
                }
            }
            return;
        case 0xd:
            if (highlighted_line == 0x270f) {
                return;
            }
            key = highlighted_line + 1;
            break;
        }
        if (flag == 1) {
            restore_menu_area();
            refresh_area(0, 0x14, 0x280, 0x10e);
            open_menu(menu);
            menu_needs_redraw = 0;
        }
        else {
            if (key == 0x20) {
                close_menu();
            }
            switch (open_menu_number) {
            case 1:
                if (key == 0) {
                    highlighted_line = menu_line_at_mouse();
                }
                else {
                    answer = 0x270f;
                    switch (key) {
                    case 1:
                    case 0x4f:
                    case 0x6f:
                        answer = 0;
                        break;
                    case 2:
                    case 0x53:
                    case 0x73:
                        answer = 1;
                        break;
                    case 3:
                    case 0x41:
                    case 0x61:
                        answer = 2;
                        break;
                    case 4:
                    case 0x52:
                    case 0x72:
                        answer = 3;
                        break;
                    case 5:
                    case 0x58:
                    case 0x78:
                        answer = 4;
                        break;
                    }
                }
                switch (answer) {
                case 0:
                    close_menu();
                    menus_are_on = 0;
                    load_saved_game(0);
                    menus_are_on = 1;
                    break;
                case 1:
                    close_menu();
                    ask_to_save_or_load(4);
                    menus_are_on = 1;
                    break;
                case 2:
                    close_menu();
                    menus_are_on = 0;
                    ask_to_save_or_load(1);
                    menus_are_on = 1;
                    break;
                case 3:
                    close_menu();
                    ask_to_restart();
                    break;
                case 4:
                    close_menu();
                    menus_are_on = 0;
                    ask_to_leave_race();
                    break;
                default:
                    break;
                }
                break;
            case 2:
                if (key == 0) {
                    highlighted_line = menu_line_at_mouse();
                }
                else {
                    answer = 0x270f;
                    switch (key) {
                    case 1:
                    case 0x53:
                    case 0x73:
                        answer = 0;
                        break;
                    case 2:
                    case 0x43:
                    case 0x63:
                        answer = 1;
                        break;
                    case 3:
                    case 0x48:
                    case 0x68:
                        answer = 2;
                        break;
                    case 4:
                    case 0x4d:
                    case 0x6d:
                        answer = 3;
                        break;
                    case 5:
                    case 0x4e:
                    case 0x6e:
                        answer = 4;
                        break;
                    }
                }
                switch (answer) {
                case 0:
                    close_menu();
                    show_sound_options_panel(0);
                    break;
                case 1:
                    close_menu();
                    if (network.mode != 0) {
                        show_message(main_window, load_text(0x3aa5), load_title(0x2404), 0);
                    }
                    else {
                        if (teams[0].scenario != 0 || count_human_teams() != 1) {
                            show_message(main_window, load_text(0x2433), load_title(0x2404), 0);
                        }
                        else {
                            if (developer_mode != 0 || (race_index == 0 && current_year == 0x7cc)) {
                                save_screen();
                                new_game_is_open = 0;
                                show_customise_game_panel();
                            }
                            else {
                                show_message(main_window, load_text(0x23a2), load_title(0x2404), 0);
                            }
                        }
                    }
                    break;
                case 2:
                    close_menu();
                    show_toolbar_options_page();
                    break;
                case 3:
                    close_menu();
                    show_main_picture_page();
                    break;
                case 4:
                    close_menu();
                    show_race_news_options_panel();
                    break;
                default:
                    break;
                }
                break;
            case 3:
                if (key == 0) {
                    highlighted_line = menu_line_at_mouse();
                }
                else {
                    answer = 0x270f;
                    switch (key) {
                    case 1:
                    case 0x48:
                    case 0x68:
                        answer = 0;
                        break;
                    case 2:
                    case 0x43:
                    case 0x63:
                        answer = 1;
                        break;
                    case 3:
                    case 0x41:
                    case 0x61:
                        answer = 2;
                        break;
                    }
                }
                switch (answer) {
                case 0:
                    close_menu();
                    show_help();
                    break;
                case 2:
                    close_menu();
                    show_about_message();
                    break;
                case 1:
                    close_menu();
                    show_credits_panel();
                    break;
                default:
                    break;
                }
                break;
            default:
                close_menu();
            }
            if (highlighted_line == 0x270f && answer == 0x270f) {
                close_menu();
            }
        }
    }
}

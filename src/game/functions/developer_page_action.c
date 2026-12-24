/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d2690.

#include "control.h"

extern char show_next_test_picture[];
extern char page_text[];
extern char test_picture_number;
extern int page_choice_1;
extern char ui_mode;
extern int page_choice_2;
extern int page_choice_3;
extern int main_window;
extern int timer_periods;
extern int panel_control;
extern int active_control;
extern int test_picture_handle;
extern int test_picture;
extern int load_file();
extern int start_page_timer();
extern int stop_page_timer();
extern int draw_picture();
extern int show_main_page();
extern int make_colour_maps();
extern int fill_area();
extern int show_area();
extern int show_message();
extern int show_page();
extern int next_page_text_field();
extern int show_developer_page();
extern int track_developer_button();
extern int show_developer_row();
extern int blink_incorrect_password();
extern int draw_developer_values();
extern int edit_drivers();
extern int edit_tracks();
extern int start_tag_game();
extern int FUN_004d6ed0();
__declspec(dllimport) int __stdcall GlobalAlloc(int, int);
__declspec(dllimport) int __stdcall GlobalFree(int);
__declspec(dllimport) int __stdcall GlobalLock(int);
__declspec(dllimport) int __stdcall GlobalUnlock(int);
__declspec(dllimport) int __stdcall MessageBeep(int);
extern int _stricmp();
extern int atoi();
extern int sprintf();

void developer_page_action(void)
{
    char this_name[16];
    int entered_3;
    int k;
    int unread_9;
    int flag_2;
    int entered_2;
    int i;
    int entered_c;
    int the_count;

    flag_2 = 0;
    unread_9 = 0;
    switch (active_control) {
    case 0:
        return;
    }
    if (timer_periods != 0 && test_picture_handle != 0) {
        stop_page_timer();
        GlobalUnlock(test_picture_handle);
        test_picture_handle = GlobalFree(test_picture_handle);
    }
    if (active_control >= 0) {
        switch (chosen_value()) {
        case 0x66:
            show_main_page();
            return;
        case 0x64:
        case 0x65:
            track_developer_button(0x65 - chosen_value());
            return;
        }
    }
    switch (page_choice_1) {
    case 0:
        if (active_control == 1) {
            if (_stricmp("win", (int)(page_text + 0x32)) == 0) {
                page_choice_1 = 1;
            }
            else {
                if (_stricmp("debug", (int)(page_text + 0x32)) == 0) {
                    page_choice_1 = 0xa;
                    page_choice_2 = 0;
                }
                else {
                    if (_stricmp("import", (int)(page_text + 0x32)) == 0) {
                        page_choice_1 = 0xb;
                        page_choice_2 = 0;
                    }
                    else {
                        if (_stricmp("drivers", (int)(page_text + 0x32)) == 0) {
                            edit_drivers();
                        }
                        else {
                            if (_stricmp("tracks", (int)(page_text + 0x32)) == 0) {
                                edit_tracks();
                            }
                            else {
                                if (_stricmp("spin", (int)(page_text + 0x32)) == 0) {
                                    FUN_004d6ed0();
                                }
                                else {
                                    if (_stricmp("wash", (int)(page_text + 0x32)) == 0) {
                                        make_colour_maps();
                                    }
                                    else {
                                        if (_stricmp("it", (int)(page_text + 0x32)) == 0) {
                                            stop_page_timer();
                                            start_tag_game();
                                            return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (page_choice_1 != 0) {
                stop_page_timer();
                show_developer_page();
            }
            else {
                ui_mode = 0xb;
                blink_incorrect_password();
                start_page_timer((int)blink_incorrect_password, 3);
            }
        }
        return;
    case 1:
        switch (active_control) {
        case 1:
            page_choice_1 = 2;
            break;
        case 2:
            page_choice_1 = 3;
            break;
        case 3:
            page_choice_1 = 4;
            break;
        case 4:
            show_main_page();
            return;
        }
        show_developer_page();
        return;
    case 2:
        if (active_control == 0xa) {
            flag_2 = 1;
            goto LAB_004d2a28;
        }
    LAB_004d2a28:
        ;
        break;
    case 3:
        if (active_control == 0xc) {
            flag_2 = 1;
        }
        else {
            if (active_control == 0xb) {
                goto LAB_004d2a58;
            }
        }
    LAB_004d2a58:
        ;
        break;
    case 4:
        if (active_control == 7) {
            flag_2 = 1;
            goto LAB_004d2a76;
        }
    LAB_004d2a76:
        ;
        break;
    case 0xa:
        if (active_control == 0xe) {
            if (page_choice_2 >= 7) {
                page_choice_2 = 0;
            }
            else {
                page_choice_2++;
            }
            show_page(0);
        }
        else {
            page_choice_3 = active_control - 1;
            draw_developer_values();
        }
        return;
    case 0xb:
        if (active_control == 5 || active_control == 6) {
            the_count = 0;
            entered_2 = atoi((int)(page_text + 0x64));
            entered_c = atoi((int)(page_text + 0x96));
            entered_3 = atoi((int)(page_text + 0xc8));
            test_picture_handle = GlobalAlloc(0, (int)((unsigned int)(entered_3) * entered_c) * entered_2);
            test_picture = GlobalLock(test_picture_handle);
            if (entered_2 == 0 || entered_c == 0 || entered_3 == 0) {
                MessageBeep(0);
            }
            else {
                if (test_picture_handle == 0) {
                    show_message(main_window, "Out of memory, can't load gfx!", "Alloc fail", 0);
                }
                else {
                    fill_area(0xe6, 0x3c, 0x168, 0xfa, 0xb);
                    sprintf((int)this_name, "%s.edy", (int)(page_text + 0x32));
                    load_file((int)this_name, test_picture, (int)((unsigned int)(entered_3) * entered_c) * entered_2);
                    for (i = 0; (int)((unsigned int)0xfa / entered_c) > i && (unsigned int)(the_count & 0xffff) < entered_3; i++) {
                        for (k = 0; (int)((unsigned int)0x140 / entered_2) > k && (unsigned int)(the_count & 0xffff) < entered_3; k++) {
                            draw_picture(the_count++, entered_2 * k + 0xe6, entered_c * i + 0x3c, entered_2, entered_c, test_picture);
                        }
                    }
                    show_area(0xe6, 0x3c, 0x168, 0xfa);
                    if (active_control == 5) {
                        GlobalUnlock(test_picture_handle);
                        test_picture_handle = GlobalFree(test_picture_handle);
                    }
                    else {
                        test_picture_number = 0;
                        start_page_timer((int)show_next_test_picture, atoi((int)(page_text + 0x15e)));
                    }
                }
            }
        }
        else {
            if (active_control == -1) {
                next_page_text_field(1, 4);
            }
        }
        return;
    }
    if (flag_2 != 0) {
        page_choice_1 = 1;
        show_developer_page();
    }
    else {
        show_developer_row(active_control - 1, 1);
    }
}

/* Replaces src/game/functions/main_window_message.c.
 *
 * Changed: the window keeps the size that its picture of 640 by 460 needs. The original kept 640 by 480 with the frame,
 * which cuts off the right and lower edge now that the frames of Windows are wider.
 * With the option image_files, a PNG, JPEG, BMP, TGA or GIF dropped onto the window is a backdrop as a PCX is.
 */
#include "network_state.h"
#include "rect.h"
#include "text.h"
#include "window.h"
#include "message_type.h"
#include "window_message.h"
#include "settings.h"
#include "../../platform/image.h"
#include "../../platform/options.h"

extern int unused_0;
extern int unused_1;
extern char app_title[];
extern char no_key_action[];
extern char draw_car_setup_page[];
extern char draw_tag_page[];
extern int activate_flag;
extern int movie_loops;
extern int current_music;
extern char music_is_paused;
extern char commentary_text[];
extern int sound_is_playing;
extern int restart_sound;
extern int page_right_click;
extern int page_draw;
extern int mouse_x;
extern int mouse_y;
extern int window_dc;
extern char text_buffer[];
extern int game_is_active;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int memory_dc;
extern int palette;
extern int window_handle;
extern unsigned char game_is_starting;
extern int shutting_down;
extern int pressed_key;
extern int message_box_state;
extern int page_is_opening;
extern int movie;
extern int current_window;
extern int chat_key;
extern int chat_key_is_on;
extern int chat_is_centred;
extern int menu_key_pressed();
extern int __stdcall movie_window_message(int, int, int, int);
extern int quit_game();
extern int run_timer();
extern int panel_mouse_down();
extern int panel_mouse_up();
extern int panel_mouse_move();
extern int panel_key_up();
extern int panel_key_down();
extern int lock_buffers();
extern int unlock_buffers();
extern int use_palette();
extern int advance_game();
extern int close_menu();
extern int menu_mouse_move();
extern int clear_screen();
extern int load_saved_game();
extern int ask_to_leave_race();
extern int load_backdrop();
extern int save_screen();
extern int show_message();
extern int switch_system_colours();
extern int show_page_busy();
extern int page_mouse_down();
extern int page_mouse_up();
extern int page_mouse_move();
extern int page_key_up();
extern int page_key_down();
extern int text_field_key();
extern int place_text_cursor();
extern int save_or_load();
extern int play_speech();
extern int pause_music();
extern int resume_music();
extern int sound_finished();
extern int pause_for_sound();
extern int draw_text_file();
extern int play_movie();
extern int hide_windows();
extern int show_windows();
extern int store_window();
extern int restore_window();
extern int centre_window();
extern int show_message_window();
extern int create_chat_window();
extern int chat_window_is_open();
extern int send_file();
extern int poll_serial_link();
extern int release_input();
extern int get_input_is_held();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
extern int __stdcall DragFinish(int);
extern int __stdcall DragQueryFileA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDesktopWindow(void);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall AdjustWindowRect(int *, int, int);
__declspec(dllimport) int __stdcall SetRect(int *, int, int, int, int);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall MoveWindow(int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
extern int _stricmp();
extern int free();
extern int strchr();
extern int strcpy();
extern int strlen();

int __stdcall main_window_message(int handle, int message, int wparam, int lparam)
{
    int title_k;
    int the_dc;
    struct window_creation *the_lparam;
    struct rect window_rect;
    struct rect desktop_area;
    int wparam_2;
    int the_extension;
    char the_dropped_file[200];
    int a;
    struct window_limits *lparam_3;
    int frame[4];
    int dc_9;
    int result_2;
    char *found_6;
    char paint_7[64];
    int lparam_2;

    if (movie != 0 && movie_loops == 0) {
        return movie_window_message(handle, message, wparam, lparam);
    }
    switch (message & 0xffff) {
    case 0x200:
        if (handle == window_handle) {
            mouse_x = lparam & 0xffff;
            mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
            if (ui_mode == 0xa) {
                panel_mouse_move();
            }
            else {
                if (ui_mode == 0xb) {
                    page_mouse_move();
                }
                else {
                    if (ui_mode == 2) {
                        menu_mouse_move();
                    }
                }
            }
        }
        return 0;
    case 0x204:
        if (get_input_is_held() != 0) {
            return 0;
        }
        mouse_x = lparam & 0xffff;
        mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
        (*(int (*)())page_right_click)();
        return 0;
    case 0x44:
        if (network.mode == 0x63 || network.mode == 1) {
            poll_serial_link();
        }
        break;
    case 0x233:
        wparam_2 = wparam;
        DragQueryFileA(wparam_2, 0, (int)the_dropped_file, 0xc8);
        the_extension = strlen((int)the_dropped_file) - 4;
        if (_stricmp((int)(the_dropped_file + the_extension), ".csu") == 0) {
            if (page_draw == (int)draw_car_setup_page) {
                save_or_load(0x200, (int)the_dropped_file);
                show_page_busy(0);
            }
            else {
                show_message(main_window, load_text(0x3b02), app_title, 0);
            }
        }
        else {
            if (_stricmp((int)(the_dropped_file + the_extension), ".pcx") == 0
                || (option(OPTION_IMAGE_FILES) && image_is_common_name(the_dropped_file))) {
                load_backdrop((int)the_dropped_file, 0);
                if (page_draw == (int)draw_tag_page) {
                    save_screen();
                    send_file(TO_OTHERS, (int)the_dropped_file, MSG_BACKDROP);
                }
                else {
                    save_screen();
                }
            }
            else {
                if (_stricmp((int)(the_dropped_file + the_extension), ".fli") == 0) {
                    play_movie((int)the_dropped_file, "NULL", 0xa, 0x9b, 0x7e, 0, (int)no_key_action);
                }
                else {
                    if (_stricmp((int)(the_dropped_file + the_extension), ".wav") == 0) {
                        strcpy((int)commentary_text, (int)the_dropped_file);
                        found_6 = (char *)strchr((int)commentary_text, 0);
                        *found_6 = 0x21;
                        found_6++;
                        *found_6 = 0;
                        for (a = 0; a < 0x14; a++) {
                            commentary_text[a] = *(char *)((commentary_text + 16) + a);
                        }
                        current_music = 0;
                        play_speech(0x32, 0);
                    }
                    else {
                        if (_stricmp((int)(the_dropped_file + the_extension), ".txt") == 0 || _stricmp((int)(the_dropped_file + (the_extension + 2)), ".c") == 0) {
                            clear_screen(0xb);
                            draw_text_file((int)the_dropped_file, 0xa, 0xa, 0, 0xa);
                        }
                        else {
                            if (_stricmp((int)(the_dropped_file + the_extension), ".cht") == 0) {
                            }
                            else {
                                load_saved_game((int)the_dropped_file);
                            }
                        }
                    }
                }
            }
        }
        DragFinish(wparam_2);
        break;
    case 0x48:
        switch ((unsigned int)wparam) {
        case 1:
            return -1;
        case 2:
        case 3:
            return 0;
        }
        break;
    case 0x202:
        if (get_input_is_held() != 0) {
            return 0;
        }
        mouse_x = lparam & 0xffff;
        mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
        switch (ui_mode) {
        case 2:
            advance_game(0xd);
            break;
        case 0xb:
            page_mouse_up();
            break;
        case 0xa:
            panel_mouse_up();
            break;
        }
        return 0;
    case 0x201:
        mouse_x = lparam & 0xffff;
        mouse_y = (unsigned int)lparam >> 0x10 & 0xffff;
        if (get_input_is_held() != 0) {
            return 0;
        }
        switch (ui_mode) {
        case 2:
            advance_game(0);
            break;
        case 0xc:
            place_text_cursor();
            break;
        case 0xb:
            page_mouse_down();
            break;
        case 0xa:
            panel_mouse_down();
            break;
        }
        return 0;
    case 0x102:
        return 0;
    case 0x101:
        if (get_input_is_held() != 0) {
            return 0;
        }
        switch (ui_mode) {
        case 0xa:
            panel_key_up();
            break;
        case 0xb:
            page_key_up();
            break;
        }
        return 0;
    case 0x100:
        if (get_input_is_held() != 0) {
            return 0;
        }
        switch (ui_mode) {
        case 0xc:
            pressed_key = wparam;
            text_field_key();
            break;
        case 2:
            if (wparam != 0) {
                advance_game(wparam);
            }
            break;
        case 0xb:
            pressed_key = wparam;
            page_key_down();
            break;
        case 0xa:
            pressed_key = wparam;
            panel_key_down();
            break;
        }
        if (network.mode != 0 && chat_key_is_on != 0 && chat_key == wparam) {
            if (chat_window_is_open() == 0) {
                create_chat_window();
            }
            if (chat_is_centred != 0) {
                centre_window(network.chat_window, main_window);
            }
            BringWindowToTop(network.chat_window);
            pressed_key = 0;
        }
        return 0;
    case 1:
        app_instance = ((struct window_creation *)lparam)->instance;
        GetWindowRect(handle, (int)&window_rect);
        GetWindowRect(GetDesktopWindow(), (int)&desktop_area);
        if (desktop_area.right > 0x280) {
            desktop_area.bottom -= 0x26;
        }
        MoveWindow(handle, desktop_area.right - 0x280 >> 1, desktop_area.bottom - (window_rect.bottom - window_rect.top) >> 1, window_rect.right - window_rect.left, window_rect.bottom - window_rect.top, 0);
        if (message_box_state == 1) {
            the_lparam = (struct window_creation *)lparam;
            if (the_lparam->width < 0x258) {
                the_lparam->width = 0xc8;
            }
        }
        return 0;
    case 0x3b9:
        if (wparam == 1) {
            sound_is_playing = 0;
        }
        sound_finished(lparam & 0xffff);
        break;
    case 0x113:
        run_timer(wparam);
        return 0;
    case 0x14:
        return 0;
    case 6:
        if (game_is_starting == 1 || page_is_opening != 0) {
            return 0;
        }
        switch (message_box_state) {
        default:
            if (wparam == 1 || wparam == 2) {
                restore_window(0);
                SetFocus(handle);
            }
            else {
                if (handle == window_handle) {
                    store_window(0, main_window);
                    window_handle = 0;
                    current_window = 0;
                }
            }
            break;
        }
        break;
    case 0x112:
        if (menu_key_pressed(lparam, wparam) != 0) {
            break;
        }
        else {
            return 0;
        }
        break;
    case 0x1c:
        activate_flag = wparam;
        if (activate_flag == 0) {
            game_is_active = 0;
            hide_windows();
            if (ui_mode == 2) {
                close_menu();
            }
            if ((settings.game_options & 1) != 0) {
                pause_music();
                sound_is_playing = 1;
            }
            unlock_buffers();
        }
        else {
            if (game_is_starting == 0) {
                show_windows();
            }
            lock_buffers();
            SetFocus(main_window);
            if (shutting_down == 0) {
                switch_system_colours(activate_flag);
                if (palette != 0) {
                    the_dc = GetDC(handle);
                    use_palette(the_dc, palette, 0);
                    ReleaseDC(handle, the_dc);
                }
            }
            if ((settings.game_options & 1) != 0 && music_is_paused == 1) {
                sound_is_playing = 0;
                restart_sound = 0;
                current_music = 0;
                pause_for_sound("ACTIVATEAPP");
                resume_music();
            }
            game_is_active = 1;
        }
        break;
    case 5:
        if (wparam == 1) {
            hide_windows();
        }
        return 0;
    case 2:
        quit_game();
        release_input();
        return 0;
    case 0x10:
        if (ui_mode == 2) {
            close_menu();
        }
        ask_to_leave_race();
        return 0;
    case 0x311:
        if (handle == wparam) {
            break;
        }
    case 0x46:
        lparam_2 = lparam;
        break;
    case 0x24:
        lparam_3 = (struct window_limits *)lparam;
        SetRect(frame, 0, 0, 0x280, 0x1cc);
        AdjustWindowRect(frame, GetWindowLongA(handle, -16), 0);
        lparam_3->smallest_width = frame[2] - frame[0];
        lparam_3->largest_width = lparam_3->smallest_width;
        lparam_3->smallest_height = frame[3] - frame[1];
        lparam_3->largest_height = lparam_3->smallest_height;
        return 0;
    case 0x30f:
        dc_9 = GetDC(handle);
        result_2 = use_palette(window_dc, palette, 0);
        ReleaseDC(handle, dc_9);
        if (result_2 != 0) {
            InvalidateRect(handle, 0, 1);
        }
        return result_2;
    case 0xf:
        dc_9 = BeginPaint(handle, (int)paint_7);
        if (palette != 0) {
            use_palette(dc_9, palette, 0);
        }
        if (memory_dc != 0) {
            WinGBitBlt(window_dc, 0, 0, 0x280, 0x1cc, windows[0].memory_dc, 0, 0);
        }
        EndPaint(handle, (int)paint_7);
        return 0;
    case 0x46b:
        title_k = strchr(lparam, 0) + 1;
        show_message_window(lparam, title_k);
        free(lparam);
        return 0;
    case 0x84:
        ;
    case 0x85:
        ;
    }
    return DefWindowProcA(handle, message & 0xffff, wparam, lparam);
}

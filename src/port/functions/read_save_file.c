/* Replaces src/game/functions/read_save_file.c.
 *
 * Changed: keeps the name of a set-up with keep_setup_name (src/port/setup_names.c), like write_save_file.
 */
#include "text.h"
#include "team.h"
#include "../setup_names.h"

extern char last_custom_file_name[];
extern char last_file_name[];
extern unsigned char session_type;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
extern int read_game();
extern int read_link_game();
extern int read_game_data();
extern int read_best_lap();
extern int read_race_state();
extern int read_car_setup();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int strcmp();
extern int strcpy();
extern int strlen();
extern int strncmp();
struct block_63 { char bytes[63]; };

int read_save_file(int name, int mode, int show_errors)
{
    int was_read;
    char the_buffer[100];
    int the_file;
    char text[64];

    *(struct block_63 *)text = *(struct block_63 *)"GPM: Written by Steven Goodwin - (C) 1995 Edcom Ltd/Microprose";
    was_read = 0;
    the_file = _lopen(name, 0x10);
    if (the_file == -1) {
        return 1;
    }
    if (mode == 8) {
        was_read = read_link_game(the_file);
        if (was_read == 1) {
            read_game_data(the_file);
            _lread(the_file, (int)the_buffer, 3);
            if (strncmp((int)the_buffer, (int)text, 3) == 0) {
                session_type = 0;
            }
            _llseek(the_file, -3, 1);
            if (session_type != 0) {
                read_race_state(the_file);
            }
            if (show_errors != 0) {
                strcpy(last_file_name, name);
            }
        }
    }
    else {
        if (mode == 0x10) {
            was_read = read_game(the_file);
            if (was_read != 0 && show_errors != 0) {
                strcpy(last_custom_file_name, name);
            }
        }
        else {
            if (mode == 0x20) {
                was_read = read_best_lap(the_file);
            }
            else {
                if (mode == 0x200) {
                    was_read = read_car_setup(the_file);
                    if (was_read != 0) {
                        keep_setup_name(player_team, page_choice_2, (const char *)name);
                    }
                }
            }
        }
    }
    if (was_read == 0) {
        _lclose(the_file);
        return 2;
    }
    if (mode != 0x20 && mode != 0x200) {
        _lread(the_file, (int)the_buffer, strlen((int)text) + 1);
        if (strcmp((int)the_buffer, (int)text) != 0) {
            show_message(main_window, load_text(0x17b1), load_title(0x17b2), 0);
            _lclose(the_file);
            return 2;
        }
    }
    if (_lclose(the_file) == -1) {
        return 2;
    }
    return 0;
}

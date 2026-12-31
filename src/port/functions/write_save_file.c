/* Replaces src/game/functions/write_save_file.c.
 *
 * Changed: keeps the name of a set-up with keep_setup_name (src/port/setup_names.c). The original copied the whole path into
 * a room for 65 letters, so a long one ran on into the names of the next cars.
 */
#include "team.h"
#include "../setup_names.h"

extern char last_custom_file_name[];
extern char last_file_name[];
extern unsigned char session_type;
extern int page_choice_2;
extern short player_team;
extern int write_game();
extern int write_link_game();
extern int write_game_data();
extern int FUN_004b07a0();
extern int write_race_state();
extern int write_car_setup();
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lcreat(int, int);
__declspec(dllimport) int __stdcall _lwrite(int, int, int);
extern int strcpy();
extern int strlen();
struct block_63 { char bytes[63]; };

int write_save_file(int name, int mode, int show_errors)
{
    char signature[64];
    int succeeded;
    int the_file;

    *(struct block_63 *)signature = *(struct block_63 *)"GPM: Written by Steven Goodwin - (C) 1995 Edcom Ltd/Microprose";
    the_file = _lcreat(name, 0);
    if (the_file == -1) {
        return 1;
    }
    if (mode == 0x100) {
        succeeded = write_car_setup(the_file);
        keep_setup_name(player_team, page_choice_2, (const char *)name);
    }
    else {
        if (session_type == 0 && (mode == 1 || mode == 0x80 || mode == 4)) {
            if (write_link_game(the_file) != 0) {
                succeeded = write_game_data(the_file);
            }
            if (show_errors != 0) {
                strcpy(last_file_name, name);
            }
        }
        else {
            if (mode == 2) {
                succeeded = write_game(the_file);
                if (show_errors != 0) {
                    strcpy(last_custom_file_name, name);
                }
            }
            else {
                if (mode == 0x40) {
                    FUN_004b07a0(the_file);
                }
                else {
                    if (mode == 0x80 || session_type != 0) {
                        succeeded = 0;
                        if (write_link_game(the_file) != 0 && write_game_data(the_file) != 0 && write_race_state(the_file) != 0) {
                            if (show_errors != 0) {
                                strcpy(last_file_name, name);
                            }
                            succeeded = 1;
                        }
                    }
                }
            }
        }
    }
    if (succeeded == 0 || _lwrite(the_file, (int)signature, strlen((int)signature) + 1) == -1) {
        _lclose(the_file);
        return 2;
    }
    if (_lclose(the_file) == -1) {
        return 2;
    }
    return 0;
}

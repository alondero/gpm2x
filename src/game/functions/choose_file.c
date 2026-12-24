/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004acee0.

#define WIN32_LEAN_AND_MEAN
#define _chdir _chdir_hidden
#define _chdrive _chdrive_hidden
#define strcmp strcmp_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _chdir
#undef _chdrive
#undef strcmp
#undef strcpy

extern unsigned char chosen_short_name;
extern unsigned char game_folder;
extern unsigned int game_drive;
extern unsigned int main_window;
extern unsigned char last_file_name;
extern char last_custom_file_name[];
extern char wanted_file_name[];
int set_file_filters(unsigned int handle, int mode);
int ask_open_name(unsigned int handle, unsigned int unused_name, unsigned int short_name);
unsigned int read_save_file(LPCSTR name, int mode, int show_errors);
unsigned int write_save_file(LPCSTR name, int mode, int show_errors);
int _chdir();
int _chdrive();
int strcmp();
int strcpy();

int choose_file(int mode)
{
    int result;

    result = 4;
    if (mode == 8) {
        if (strcmp(&last_file_name, "none") != 0) {
            strcpy(wanted_file_name, &last_file_name);
        }
        else {
            strcpy(wanted_file_name, "*.gps");
        }
    }
    else {
        strcpy(wanted_file_name, last_custom_file_name);
    }
    if (mode != 2) {
        _chdrive(game_drive);
        _chdir(&last_file_name);
    }
    else {
        _chdrive(game_drive);
        _chdir(last_custom_file_name);
    }
    set_file_filters(main_window, mode);
    if (ask_open_name(main_window, wanted_file_name, &chosen_short_name) != 0) {
        write_save_file("tmp_back.zzz", 1, 0);
        result = read_save_file(wanted_file_name, mode, 0);
        if (result != 0) {
            _chdrive(game_drive);
            _chdir(&game_folder);
            result = read_save_file("tmp_back.zzz", 8, 0);
            if (result != 0) {
                MessageBeep(0);
            }
        }
    }
    else {
        result = 2;
    }
    _chdrive(game_drive);
    _chdir(&game_folder);
    return result;
}

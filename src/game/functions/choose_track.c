/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8720.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "rules.h"
#include "track.h"

extern void *test_track_dialog_proc;
extern short test_track;
extern short grid_from_file;
extern unsigned short race_flags;
extern short race_index;
extern char file_name_buffer;
extern int main_window;
extern int app_instance;
extern int scratch_buffer;
extern unsigned char developer_mode;
extern short track_number;
extern unsigned short car_speeds_shown;
extern unsigned short default_car_data;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int __stdcall test_track_dialog();
int sprintf();

void choose_track(void)
{
    if ((race_flags & 8) != 0) {
        track_number = test_track + 1;
    }
    else {
        track_number = rules.season_tracks[race_index] + 1;
    }
    sprintf(&file_name_buffer, "tracks\\track%d.ttd", (int)track_number);
    if (load_file(&file_name_buffer, scratch_buffer, 0) == 0) {
        track_number = 0x11;
    }
    sprintf(&file_name_buffer, "%d", (int)track_number);
    default_car_data = 0;
    grid_from_file = 0;
    car_speeds_shown = 0;
    if (developer_mode != 0) {
        test_track_dialog_proc = (void *)test_track_dialog;
        DialogBoxParamA(app_instance, "RACE", main_window, test_track_dialog_proc, 0);
    }
    session_track = tracks[track_number - 1];
}

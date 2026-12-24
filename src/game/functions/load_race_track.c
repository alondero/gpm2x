/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00489800.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "course.h"
#include "track.h"

extern char grid_slots;
extern int split_point_1;
extern int split_point_2;
extern short track_points;
extern char flag_picture;
extern short track_path;
extern unsigned int scratch_buffer;
extern short track_number;
extern unsigned short unread_race_number_1;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int sprintf();

void load_race_track(void)
{
    char name [100];

    load_file_block("flagpics.edy", &flag_picture, 0x800,
        tracks[track_number - 1].country);
    sprintf(name, "tracks\\track%d.trk", (int)track_number);
    load_file(name, &track_path, 20000);
    load_file("tinycars.edy", scratch_buffer, 0x5a68);
    sprintf(name, "tracks\\track%d.ttd", (int)track_number);
    load_file(name, &grid_slots, 0x140);
    track_points = track_path * 2;
    unread_race_number_1 = 0x16b;
    sprintf(name, "tracks\\file%d.trd", (int)track_number);
    load_file(name, &course, 0xf63e);
    split_point_1 = (int)track_points / 3;
    split_point_2 = (track_points * 2) / 3;
    split_point_1 &= -2;
    split_point_2 &= -2;
}

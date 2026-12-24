/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0048a950.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern short track_path_points;
extern int *track_write_start;
extern int track_write_point;
extern char track_path;
extern char file_name_buffer;
extern short track_number;
unsigned int save_file(LPCSTR name, LPCCH buffer, UINT size);
int ask_amount(long amount, int lowest, int highest);
int ask_file_name(void);
int follow_track_line(unsigned int x, unsigned int y);
int sprintf();
int strcpy();

void record_track_path(void)
{
    unsigned int i;
    char text_3[32];
    unsigned int j;

    i = 0xd3;
    j = 0x36;
    sprintf(text_3, "tracks\\track%d.trk", (int)track_number);
    track_write_point = &track_path;
    track_write_start = track_write_point;
    track_write_point = track_write_point + 4;
    track_path_points = 0;
    i = ask_amount(i, 0x280, 0);
    j = ask_amount(j, 0x1cc, 0);
    follow_track_line(i, j);
    *(short *)track_write_start = track_path_points - 2;
    sprintf(text_3, "tracks\\track%d.ttd", (int)track_number);
    strcpy(&file_name_buffer, text_3);
    ask_file_name(0);
    save_file(&file_name_buffer, (LPCCH)track_write_start, (((int)track_write_point - (int)track_write_start) >> 1) << 1);
}

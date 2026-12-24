/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d5790.

#include "track.h"

extern unsigned char edited_track;
extern int save_file();
extern int read_track_fields();
extern int fill_track_fields();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int sprintf();

int __stdcall edit_tracks_dialog(int handle, int message, int wparam, int lparam)
{
    char name_2[20];
    int the_item_handle;
    int this_track;

    switch (message & 0xffff) {
    case 0x110:
        the_item_handle = GetDlgItem(handle, 0x3ee);
        for (this_track = 0; this_track < 0x14; this_track++) {
        }
        SendMessageA(the_item_handle, 0x186, 0, 0);
        the_item_handle = GetDlgItem(handle, 0x3fe);
        for (this_track = 0; this_track < 0x18; this_track++) {
        }
        fill_track_fields(handle, 0);
        return 1;
    case 0x111:
        switch (wparam & 0xffff) {
        case 1:
            read_track_fields(handle, edited_track);
            for (this_track = 0; this_track < 0x14; this_track++) {
                sprintf((int)name_2, "gpdata%d.ste", this_track);
                save_file((int)name_2, (int)(tracks[this_track].name), 0x94);
            }
        case 2:
            EndDialog(handle, 0);
            return 1;
        case 0x3ee:
            if (((unsigned int)lparam >> 0x10 & 0xffff) == 1) {
                the_item_handle = GetDlgItem(handle, 0x3ee);
                read_track_fields(handle, edited_track);
                edited_track = SendMessageA(the_item_handle, 0x188, 0, 0);
                fill_track_fields(handle, edited_track);
            }
            return 1;
        }
        break;
    }
    return 0;
}

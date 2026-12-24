/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d54c0.

#include "driver.h"

int driver_name(int);
int sprintf(char *, char *, ...);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void fill_driver_fields(int dialog, int index)
{
    char this_text[100];
    int the_control;

    the_control = GetDlgItem(dialog, 0x3e8);
    SendMessageA(the_control, 0xc, 0, driver_name(index));

    sprintf(this_text, "%d", drivers[index].age);
    the_control = GetDlgItem(dialog, 0x3e9);
    SendMessageA(the_control, 0xc, 0, (int)this_text);

    sprintf(this_text, "%d", drivers[index].races);
    the_control = GetDlgItem(dialog, 0x3ef);
    SendMessageA(the_control, 0xc, 0, (int)this_text);

    sprintf(this_text, "%d", drivers[index].poles);
    the_control = GetDlgItem(dialog, 0x3f3);
    SendMessageA(the_control, 0xc, 0, (int)this_text);

    sprintf(this_text, "%d", drivers[index].wins);
    the_control = GetDlgItem(dialog, 0x3f4);
    SendMessageA(the_control, 0xc, 0, (int)this_text);

    sprintf(this_text, "%d", drivers[index].points_finishes);
    the_control = GetDlgItem(dialog, 0x3f5);
    SendMessageA(the_control, 0xc, 0, (int)this_text);

    sprintf(this_text, "%d", drivers[index].fastest_laps);
    the_control = GetDlgItem(dialog, 0x3f6);
    SendMessageA(the_control, 0xc, 0, (int)this_text);

    sprintf(this_text, "%d", drivers[index].fame);
    the_control = GetDlgItem(dialog, 0x3ea);
    SendMessageA(the_control, 0xc, 0, (int)this_text);
}

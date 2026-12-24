/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d5190.

#include "driver.h"

extern unsigned char invented_names[];
extern unsigned char driver_names[];
int driver_name(int);
int atoi(char *);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void read_driver_fields(int dialog, int index)
{
    char this_text[100];
    int this_length;
    int the_control;
    the_control = GetDlgItem(dialog, 0x3e8);
    this_length = SendMessageA(the_control, 0xc4, 0, driver_name(index));
    if (drivers[index].id < 0) {
        invented_names[this_length + (((int)(-(unsigned int)drivers[index].id) - 1) * 20)] = 0;
    } else {
        driver_names[this_length + drivers[index].id * 21] = 0;
    }

    the_control = GetDlgItem(dialog, 0x3e9);
    this_length = SendMessageA(the_control, 0xc4, 0, (int)this_text);
    this_text[this_length] = 0;
    drivers[index].age = atoi(this_text);

    the_control = GetDlgItem(dialog, 0x3ef);
    this_length = SendMessageA(the_control, 0xc4, 0, (int)this_text);
    this_text[this_length] = 0;
    drivers[index].races = atoi(this_text);

    the_control = GetDlgItem(dialog, 0x3f3);
    this_length = SendMessageA(the_control, 0xc4, 0, (int)this_text);
    this_text[this_length] = 0;
    drivers[index].poles = atoi(this_text);

    the_control = GetDlgItem(dialog, 0x3f4);
    this_length = SendMessageA(the_control, 0xc4, 0, (int)this_text);
    this_text[this_length] = 0;
    drivers[index].wins = atoi(this_text);

    the_control = GetDlgItem(dialog, 0x3f5);
    this_length = SendMessageA(the_control, 0xc4, 0, (int)this_text);
    this_text[this_length] = 0;
    drivers[index].points_finishes = atoi(this_text);

    the_control = GetDlgItem(dialog, 0x3f6);
    this_length = SendMessageA(the_control, 0xc4, 0, (int)this_text);
    this_text[this_length] = 0;
    drivers[index].fastest_laps = atoi(this_text);

    the_control = GetDlgItem(dialog, 0x3ea);
    this_length = SendMessageA(the_control, 0xc4, 0, (int)this_text);
    this_text[this_length] = 0;
    drivers[index].fame = atoi(this_text);
}

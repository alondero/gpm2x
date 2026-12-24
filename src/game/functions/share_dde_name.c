/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00534e70.

#include <windows.h>

#include "text.h"

extern char app_title[];
extern int app_instance;
extern char text_buffer[];
extern char dde_share_password_1[];
extern char dde_share_password_2[];
extern char dde_share_item[];
int show_dde_error();
int start_net_dde();

int share_dde_name(int handle, char *share_name, int application, int topic)
{
    int error;
    char buf_2[0x70];

    error = 0;
    lstrcpyA(buf_2, share_name);
    *(int *)(buf_2 + 0x41) = application;
    *(int *)(buf_2 + 0x45) = topic;
    *(int *)(buf_2 + 0x49) = (int)dde_share_password_1;
    *(int *)(buf_2 + 0x4d) = 0;
    *(int *)(buf_2 + 0x51) = 0x17;
    *(int *)(buf_2 + 0x55) = (int)dde_share_password_2;
    *(int *)(buf_2 + 0x59) = 0;
    *(int *)(buf_2 + 0x5d) = 0x17;
    *(int *)(buf_2 + 0x61) = (int)dde_share_item;
    *(int *)(buf_2 + 0x65) = 0;
    *(int *)(buf_2 + 0x69) = 0;
    if (error != 0) {
        show_dde_error(handle, load_text(0x3e8b), error);
        return 0;
    }
    if (start_net_dde() == 0) {
        MessageBoxA(handle, load_text(0x3e8c), app_title, 0);
        return 0;
    }
    return 1;
}

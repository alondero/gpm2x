/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00533c90.

#include "text.h"

extern char app_title[];
extern char text_buffer[];
extern int main_window;
extern int app_instance;
int strcpy();
int strcat();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);

void set_window_title(int mode)
{
    char the_buffer[200];

    strcpy(the_buffer, app_title);
    switch (mode) {
    case 1:
        strcat(the_buffer, " - ");
        strcat(the_buffer, load_text(0x3b24));
        break;
    }
    SetWindowTextA(main_window, the_buffer);
}

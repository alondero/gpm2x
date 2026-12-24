/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00536b90.

#include "text.h"
#include "network.h"

extern unsigned char computer_name[];
extern unsigned char text_buffer[];
extern int app_instance;
int strcmp();
int sprintf();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int handle, int item, int message, int wparam, int lparam);
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void list_machines(int handle)
{
    char text[128];
    int result_2;
    int i;

    SendDlgItemMessageA(handle, 0x3f4, 0x184, 0, 0);
    for (i = 0; i < 4; i++) {
        if (strcmp((char *)computer_name, (char *)(link_machines[i].name)) == 0) {
            continue;
        }
        if (link_machines[i].name[0] != 0) {
            sprintf(text, "%s %s %s", link_machines[i].name, load_text(0x3e95), link_machines[i].team_name);
            result_2 = SendDlgItemMessageA(handle, 0x3f4, 0x180, 0, (int)text);
        }
    }
}

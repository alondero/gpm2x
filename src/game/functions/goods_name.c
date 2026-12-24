/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047e090.

#include "text.h"

extern char text_buffer[];
extern int app_instance;
int strcpy();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void goods_name(int goods, int text)
{

    strcpy(text, load_text(goods + 0x901));
}

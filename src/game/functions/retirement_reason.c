/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00521d40.

#include "text.h"

extern char text_buffer[];
extern int app_instance;
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void retirement_reason(int incident, int text)
{

    switch (incident) {
    case 1:
        strcpy(text, load_text(0x2324));
        return;
    case 2:
        strcpy(text, load_text(0x2325));
        return;
    case 0xa:
        strcpy(text, load_text(0x2357));
        return;
    case 0xb:
        strcpy(text, load_text(0x2326));
        return;
    case 0xc:
        strcpy(text, load_text(0x2327));
        return;
    case 3:
        strcpy(text, load_text(0x2328));
        return;
    case 4:
        strcpy(text, load_text(0x2329));
        return;
    case 5:
        strcpy(text, load_text(0x232a));
        return;
    case 6:
        strcpy(text, load_text(0x232b));
        return;
    case 7:
        strcpy(text, load_text(0x232c));
        return;
    case 8:
        strcpy(text, load_text(0x232d));
        return;
    case 9:
        strcpy(text, load_text(0x232e));
        return;
    case 0xd:
        strcpy(text, load_text(0x232f));
        return;
    case 0xe:
        strcpy(text, load_text(0x2330));
        return;
    case 0xf:
        strcpy(text, load_text(0x2331));
        return;
    case 0x46:
        strcpy(text, load_text(0x2408));
        return;
    case 0x11:
        strcpy(text, load_text(0x276e));
        return;
    default:
        strcpy(text, load_text(0x2332));
        return;
    }
}

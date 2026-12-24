/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d88d0.

#include "text.h"
#include "mail.h"

extern int page_choice_3;
extern char text_buffer[];
extern int app_instance;
extern int draw_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_number_letter(int team)
{
    char text[100];
    int y;

    y = 0x91;
    draw_text(load_text(0xa0a), 0x78, 0x64, 0);
    y += 0x14;
    draw_text(load_text(0xa0b), 0x78, y, 0);
    y += 0x14;
    draw_text(load_text(0xa0c), 0x78, y, 0);
    sprintf((int)text, load_text(0xa0d), mail[team][page_choice_3].values[0], mail[team][page_choice_3].values[1], mail[team][page_choice_3].values[2], mail[team][page_choice_3].values[3], mail[team][page_choice_3].values[4]);
    y += 0x14;
    draw_text((int)text, 0x78, y, 0);
}

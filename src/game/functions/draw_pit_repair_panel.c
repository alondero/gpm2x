/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00516dd0.

#include "text.h"
#include "staff.h"

extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char damaged_components[];
extern unsigned short repair_times[];
extern int chosen_repair;
extern int component_names[];
extern int draw_panel_text();
extern int find_mechanic();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void draw_pit_repair_panel(void)
{
    int ability_2;
    char this_text[100];
    int repair_time;

    ability_2 = mechanics[find_mechanic(page_choice_1)].ability >> 1;
    text_colour = 0xb;
    sprintf((int)this_text, load_text(0x1cb9), component_names[*(unsigned char *)(damaged_components + chosen_repair)]);
    draw_panel_text((int)this_text, 0x23, 0x1e, 0, 0xb);
    switch (ability_2) {
    case 0:
        strcpy((int)this_text, load_text(0x899));
        break;
    case 1:
        repair_time = repair_times[chosen_repair] * rand() / 0x7fff;
        break;
    case 2:
        repair_time = repair_times[chosen_repair] - 0x64 + rand() * 0xc8 / 0x7fff;
        break;
    case 3:
        repair_time = repair_times[chosen_repair] - 0x32 + rand() * 0x64 / 0x7fff;
        break;
    default:
        repair_time = repair_times[chosen_repair];
        break;
    }
    if (repair_time <= 0) {
        repair_time = -repair_time;
    }
    if (repair_time < 0x64) {
        repair_time = 0x64;
    }
    if (ability_2 != 0) {
        sprintf((int)this_text, load_text(0x89a), repair_time / 0xa);
    }
    draw_panel_text((int)this_text, 0x23, 0x2e, 0, 0xb);
    draw_panel_text(load_text(0x1cba), 0x23, 0x3c, 0, 0x64);
}

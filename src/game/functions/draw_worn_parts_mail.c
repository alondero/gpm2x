/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004db4b0.


extern int page_choice_3;
extern char designer_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int component_names[];
extern int draw_text();
extern int driver_name();
extern int draw_coloured_panel_text();
extern int find_designer();
extern int find_driver();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

// Below the declarations, because above them it would change the operand order.
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
#include "text.h"
#include "mail.h"
#include "staff.h"

void draw_worn_parts_mail(int team)
{
    int this_y;
    int count_8;
    char text_9[200];
    int a;
    int y_2;
    int c;
    int flag_4;
    int seat_4;
    int b;

    y_2 = 0x69;
    c = 0;
    flag_4 = 0;
    draw_text(load_text(0xfd2), 0x78, 0x64, 0);
    draw_text(load_text(0xfd3), 0x78, 0x57, 0);
    y_2 += 0x14;
    draw_text(load_text(0xfd4), 0x78, y_2, 0);
    sprintf((int)text_9, load_text(0xfd5));
    y_2 += 0x10;
    draw_text((int)text_9, 0x78, y_2, 0);
    sprintf((int)text_9, load_text(0xfd6));
    y_2 += 0x10;
    draw_text((int)text_9, 0x78, y_2, 0);
    this_y = y_2;
    for (seat_4 = 0; seat_4 < 3; seat_4++) {
        a = seat_4 * 0x82 + 0x78;
        y_2 = this_y;
        count_8 = 0;
        if (seat_4 != 2 || find_driver(team, seat_4) != 0) {
            sprintf((int)text_9, "%s", driver_name(find_driver(team, seat_4) - 1));
            y_2 += 0x10;
            draw_text((int)text_9, a, y_2, 0);
            y_2 += 3;
            for (b = 0; b < 0x11 && count_8 < 3; b++) {
                if ((mail[team][page_choice_3].values[seat_4] & 1 << b) != 0) {
                    y_2 += 0x10;
                    draw_text(component_names[b], a, y_2, 0);
                    count_8++;
                }
            }
            if (count_8 >= 3) {
                flag_4 = 1;
            }
            if (mail[team][page_choice_3].values[seat_4] == 0) {
                y_2 += 0x10;
                draw_text(load_text(0xfd8), a, y_2, 0);
            }
        }
        if (c < y_2) {
            c = y_2;
        }
    }
    y_2 = c;
    if (flag_4 != 0) {
        y_2 += 0x10;
        draw_text(load_text(0x2295), 0x78, y_2, 0);
    }
    y_2 += 0x10;
    draw_text(load_text(0xfd9), 0x78, y_2, 0);
    draw_coloured_panel_text((int)(designer_names + designers[find_designer(team)].id * 0x14), 0x122, y_2 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((int)(designer_names + designers[find_designer(team)].id * 0x14), 0x122, y_2 + 0x32, 0);
}

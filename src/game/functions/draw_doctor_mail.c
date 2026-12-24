/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004daca0.

#include "text.h"
#include "driver.h"
#include "mail.h"

extern char text_colour;
extern int app_instance;
extern char text_buffer[];
extern int page_choice_3;
extern int draw_text();
extern int driver_name();
extern int draw_coloured_panel_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_doctor_mail(int team)
{
    int p;
    int absence_races_k;
    char text_9[200];
    int a;

    a = 0x68;
    sprintf((int)text_9, load_text(0xfaa));
    draw_text((int)text_9, 0x78, 0x57, 0);
    a += 0x10;
    p = draw_text(load_text(0xfab), 0x78, a, 0);
    a += 0x10;
    switch (mail[team][page_choice_3].values[1]) {
    case 0:
        sprintf((int)text_9, load_text(0xfc1), driver_name(mail[team][page_choice_3].values[0]));
        a += 0x10;
        p = draw_text((int)text_9, 0x78, a, 0);
        absence_races_k = drivers[mail[team][page_choice_3].values[0]].absence_races;
        sprintf((int)text_9, load_text(0xfc2), absence_races_k);
        a += 0x10;
        p = draw_text((int)text_9, 0x78, a, 0);
        break;
    default:
        if ((unsigned int)mail[team][page_choice_3].values[1] >= 0x64) {
            a += 0x10;
            p = draw_text(load_text(0xc80), 0x78, a, 0);
            sprintf((int)text_9, load_text(0xc81), driver_name(mail[team][page_choice_3].values[0]));
            a += 0x10;
            p = draw_text((int)text_9, 0x78, a, 0);
            a += 0x10;
            p = draw_text(load_text(0xc82), 0x78, a, 0);
        }
        else {
            a += 0x10;
            p = draw_text(load_text(0xfac), 0x78, a, 0);
            sprintf((int)text_9, load_text(0xfad), driver_name(mail[team][page_choice_3].values[0]));
            a += 0x10;
            p = draw_text((int)text_9, 0x78, a, 0);
            switch (mail[team][page_choice_3].values[1]) {
            case 1:
                sprintf((int)text_9, load_text(0xfae));
                break;
            case 2:
                sprintf((int)text_9, load_text(0xfaf));
                break;
            case 3:
                sprintf((int)text_9, load_text(0xfb0));
                break;
            case 4:
                sprintf((int)text_9, load_text(0xfb1));
                break;
            case 5:
                sprintf((int)text_9, load_text(0xfbe));
                break;
            default:
                sprintf((int)text_9, load_text(0xfbf));
                break;
            }
            p = draw_text((int)text_9, p, a, 0);
        }
        break;
    }
    if (mail[team][page_choice_3].values[1] == 0x64) {
        strcpy((int)text_9, load_text(0xc83));
    }
    else {
        strcpy((int)text_9, load_text(0xfc0));
    }
    a += 0x20;
    p = draw_text((int)text_9, 0x78, a, 0);
    draw_coloured_panel_text(load_text(0xfca), 0x122, a + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(load_text(0xfca), 0x122, a + 0x32, 0);
}

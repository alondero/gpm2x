/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d91a0.

#include "text.h"
#include "mail.h"
#include "team.h"

extern int page_choice_3;
extern char engineer_names[];
extern char designer_names[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern int component_names[];
extern int research_line_names[];
extern int draw_text();
extern int draw_coloured_panel_text();
extern int find_designer();
extern int find_engineer();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_designer_mail(int team)
{
    char text_k[252];
    int text_j;
    int a;
    int string_id_l;
    int p;
    char text_9[252];
    int percent;

    a = 0x8c;
    if (mail[team][page_choice_3].values[0] == 5) {
        draw_text(load_text(0x3b7f), 0x78, 0x64, 0);
    }
    else {
        draw_text(load_text(0xbb8), 0x78, 0x64, 0);
    }
    text_j = (int)(designer_names + find_designer(team) * 0x14);
    sprintf((int)text_k, load_text(0xbdc), text_j);
    switch (mail[team][page_choice_3].values[0]) {
    case 5:
        string_id_l = mail[team][page_choice_3].values[2];
        if (string_id_l != 0) {
            sprintf((int)text_9, load_text(0x3b80), load_title(mail[team][page_choice_3].values[1] + 0x1cca), string_id_l);
        }
        else {
            sprintf((int)text_9, load_text(0x3b7e), load_title(mail[team][page_choice_3].values[1] + 0x1cca));
        }
        draw_text((int)text_9, 0x78, a, 0);
        break;
    case 0:
        sprintf((int)text_9, load_text(0xbb9), research_line_names[mail[team][page_choice_3].values[1]]);
        draw_text((int)text_9, 0x78, a, 0);
        a += 0x10;
        string_id_l = mail[team][page_choice_3].values[2];
        if ((string_id_l & 0x20) != 0) {
            draw_text(load_text(0xbbc), 0x78, a, 0);
            a += 0x14;
        }
        else {
            percent = (unsigned int)(mail[team][page_choice_3].values[4] * 0x64) / mail[team][page_choice_3].values[7];
            if ((unsigned int)percent >= 0x64) {
                percent = 0x63;
            }
            if ((string_id_l & 2) != 0) {
                sprintf((int)text_9, load_text(0xbbd), percent);
                a += 0x10;
                draw_text((int)text_9, 0x78, a, 0);
            }
            else {
                a += 0x10;
                draw_text(load_text(0xbbe), 0x78, a, 0);
            }
            if ((unsigned int)percent > 0x32) {
                percent = (unsigned int)(mail[team][page_choice_3].values[5] * 0x64) / mail[team][page_choice_3].values[7];
                if ((unsigned int)percent >= 0x64) {
                    percent = 0x63;
                }
                if ((string_id_l & 4) != 0) {
                    a += 0x10;
                    draw_text(load_text(0xbbf), 0x78, a, 0);
                }
                else {
                    if ((string_id_l & 8) != 0) {
                        sprintf((int)text_9, load_text(0xbc0), percent);
                        a += 0x10;
                        draw_text((int)text_9, 0x78, a, 0);
                    }
                }
                percent = (unsigned int)(mail[team][page_choice_3].values[5] * 0x64) / mail[team][page_choice_3].values[7];
                if ((string_id_l & 0x10) == 0 && (string_id_l & 0x40) != 0 && (unsigned int)percent > 0x32) {
                    percent = (unsigned int)(mail[team][page_choice_3].values[6] * 0x190) / mail[team][page_choice_3].values[7];
                    if ((unsigned int)percent >= 0x64) {
                        percent = 0x63;
                    }
                    sprintf((int)text_9, load_text(0xbc2), percent);
                    a += 0x10;
                    draw_text((int)text_9, 0x78, a, 0);
                    text_j = (int)(engineer_names + find_engineer(team) * 0x14);
                    sprintf((int)text_k, load_text(0xbdc), text_j);
                }
            }
        }
        a += 0x10;
        if ((string_id_l & 0x380) != 0) {
            draw_text(load_text(0xbc3), 0x78, a, 0);
            p = 0x78;
            a += 0x10;
            switch ((unsigned int)(string_id_l & 0x380) >> 7) {
            case 1:
                p = draw_text(load_text(0xbc4), p, a, 0);
                break;
            case 2:
                p = draw_text(load_text(0xbc5), p, a, 0);
                break;
            case 3:
                p = draw_text(load_text(0xbc6), p, a, 0);
                break;
            case 4:
                p = draw_text(load_text(0xbc7), p, a, 0);
                break;
            case 5:
                p = draw_text(load_text(0xbc8), p, a, 0);
                break;
            case 6:
                p = draw_text(load_text(0xbc9), p, a, 0);
                break;
            case 7:
                p = draw_text(load_text(0xbca), p, a, 0);
                break;
            }
            draw_text(load_text(0xbcb), p, a, 0);
            a += 0x10;
        }
        if (teams[player_team].line_progress[mail[team][page_choice_3].values[1]] >= 0xa) {
            sprintf((int)text_9, load_text(0xbdb), teams[player_team].line_progress[mail[team][page_choice_3].values[1]] / 0xa);
            a += 0x10;
            draw_text((int)text_9, 0x78, a, 0);
        }
        break;
    case 3:
        string_id_l = 0x20d0;
        if (mail[team][page_choice_3].values[1] == 0) {
            string_id_l++;
        }
        draw_text(load_text(string_id_l), 0x78, a, 0);
        a += 0x10;
        break;
    case 1:
        draw_text(load_text(0x20d2), 0x78, a, 0);
        a += 0x10;
        break;
    case 2:
        sprintf((int)text_9, load_text(0x20d3), mail[team][page_choice_3].values[1]);
        p = draw_text((int)text_9, 0x78, a, 0);
        a += 0x1e;
        draw_text(load_text(0x20d4), 0x78, a, 0);
        break;
    case 4:
        sprintf((int)text_9, load_text(0x2359), component_names[mail[team][page_choice_3].values[1]]);
        draw_text((int)text_9, 0x78, a, 0);
        break;
    }
    draw_text((int)text_k, 0x78, 0x57, 0);
    draw_coloured_panel_text(text_j, 0x122, a + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(text_j, 0x122, a + 0x32, 0);
}

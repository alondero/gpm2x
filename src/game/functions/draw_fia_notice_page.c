/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c47e0.

#include "text.h"
#include "rules.h"
#include "event.h"
#include "track.h"

extern unsigned char event_index;
extern char DAT_0069ced4[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char component_names[];
extern int research_line_names[];
extern int draw_text();
extern int draw_page_background();
extern int part_name();
extern int trim_name();
extern int prefixed_money_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_fia_notice_page(void)
{
    int rule_changes;
    int k;
    char part[4];
    unsigned char notice_kind;
    int unread_5;
    int x;
    int m;
    int banned_races;
    int x_3;
    int penalty_2;
    int the_amount;
    char trimmed[192];
    unsigned char n;

    m = 0x4b;
    x_3 = 0x3c;
    x = 0x55;
    notice_kind = events[event_index].values[0];
    rule_changes = events[event_index].values[1];
    unread_5 = events[event_index].values[2];
    the_amount = events[event_index].values[3];
    penalty_2 = events[event_index].values[4];
    banned_races = events[event_index].values[5];
    switch (notice_kind) {
    case 4:
        draw_page_background(0x2f);
        text_colour = 0xb;
        draw_text(load_text(0x3b2f), x_3, 0x28, 4);
        text_colour = 0xdc;
        m += 0x10;
        draw_text(load_text(0x1b26), x_3, m, 0);
        rule_changes = events[event_index].values[1];
        rule_changes = events[event_index].values[2];
        rule_changes = events[event_index].values[3];
        rule_changes = events[event_index].values[4];
        trim_name((int)(tracks[events[event_index].values[2]].name), (int)trimmed);
        text_colour = 0xb;
        m += 6;
        m += 0x10;
        k = draw_text((int)trimmed, x, m, 0);
        if (events[event_index].values[4] != -2) {
            text_colour = 0xdc;
            k = draw_text(load_text(0x22e0), k, m, 0);
            text_colour = 0xb;
            draw_text((int)(tracks[events[event_index].values[4]].name), k, m, 0);
        }
        m += 0x10;
        text_colour = 0xdc;
        m += 0x10;
        draw_text(load_text(0x1b27), x_3, m, 0);
        trim_name((int)(tracks[events[event_index].values[1]].name), (int)trimmed);
        text_colour = 0xb;
        m += 0x10;
        k = draw_text((int)trimmed, x, m, 0);
        if (events[event_index].values[3] != -2) {
            text_colour = 0xdc;
            k = draw_text(load_text(0x22e0), k, m, 0);
            text_colour = 0xb;
            draw_text((int)(tracks[events[event_index].values[3]].name), k, m, 0);
        }
        return;
    case 2:
        draw_page_background(0x2e);
        text_colour = 0xb;
        draw_text(load_text(0x3b30), x_3, 0x28, 4);
        text_colour = 0xdc;
        m += 0x10;
        draw_text(load_text(0x1b28), x_3, m, 0);
        m += 0x10;
        draw_text(load_text(0x1b2a), x_3, m, 0);
        if (penalty_2 != 0 && banned_races != 0 && the_amount != 0) {
            sprintf((int)trimmed, load_text(0x1b2e), prefixed_money_text("", the_amount));
        }
        else {
            if (banned_races != 0 && the_amount != 0) {
                sprintf((int)trimmed, load_text(0x1b2d), prefixed_money_text("", the_amount));
            }
            else {
                if (penalty_2 != 0) {
                    strcpy((int)trimmed, load_text(0x1b2c));
                }
                else {
                    strcpy((int)trimmed, load_text(0x1b2b));
                }
            }
        }
        m += 0x10;
        draw_text((int)trimmed, x_3, m, 0);
        return;
    case 1:
    case 3:
        draw_page_background(0x2f);
        text_colour = 0xb;
        draw_text(load_text(0x3b2f), x_3, 0x28, 4);
        text_colour = 0xdc;
        if (notice_kind == 3) {
            m += 0x10;
            draw_text(load_text(0x1b2f), x_3, m, 0);
            m += 0x10;
            draw_text(load_text(0x1b30), x_3, m, 0);
        }
        else {
            if (notice_kind == 1) {
                m += 0x10;
                draw_text(load_text(0x1b2f), x_3, m, 0);
                m += 0x10;
                draw_text(load_text(0x1b31), x_3, m, 0);
            }
        }
        m += 6;
        text_colour = 0xb;
        if ((rule_changes & 0x20000000) != 0) {
            if (rules.last_engine_capacity > rules.engine_capacity) {
                m += 0x10;
                draw_text(load_text(0x1b32), x, m, 0);
            }
            else {
                m += 0x10;
                draw_text(load_text(0x1b33), x, m, 0);
            }
        }
        if ((rule_changes & 0x10000000) != 0) {
            sprintf((int)trimmed, load_text(0x1b34), rules.minimum_weight);
            m += 0x10;
            draw_text((int)trimmed, x, m, 0);
        }
        for (n = 0; n < 0x1c; n++) {
            if ((rule_changes & 1 << (char)n) != 0) {
                if (n < 9) {
                    if ((rules.banned_driver_aids & 1 << (char)n) != 0) {
                        sprintf((int)trimmed, load_text(0x1b35), research_line_names[n]);
                    }
                    else {
                        sprintf((int)trimmed, load_text(0x1b36), research_line_names[n]);
                    }
                    m += 0x10;
                    draw_text((int)trimmed, x, m, 0);
                }
                else {
                    if (n != 0x14 && n != 0x19) {
                        if (*(char *)((DAT_0069ced4 + 10) + n) == 0) {
                            sprintf((int)trimmed, load_text(0x1b37), ((int *)component_names)[n - 9]);
                        }
                        else {
                            if (*(char *)((DAT_0069ced4 + 10) + n) == 0xf) {
                                sprintf((int)trimmed, load_text(0x1b38), ((int *)component_names)[n - 9]);
                            }
                            else {
                                sprintf((int)trimmed, load_text(0x1b39), ((int *)component_names)[n - 9], part_name(0, 0, n - 9, *(char *)((DAT_0069ced4 + 10) + n), (int)part));
                            }
                        }
                        m += 0x10;
                        draw_text((int)trimmed, x, m, 0);
                    }
                }
            }
        }
        return;
    }
}

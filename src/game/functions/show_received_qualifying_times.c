/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005309c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "result.h"
#include "team.h"

extern unsigned char roll_length;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int icon_bar_pictures;
int draw_text();
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_qualifying_times_page(void);
int close_notice(void);
int set_cursor(int cursor_id);
int sprintf();
int strcpy();

void show_received_qualifying_times(unsigned char *name)
{
    unsigned char *the_base;
    unsigned char *this_cursor;
    int this_row;
    int f;
    int this_count;
    int g;
    char text_9[200];

    this_cursor = name;
    the_base = this_cursor;
    close_notice();
    draw_qualifying_times_page();
    if (this_cursor[2] != 0) {
        sprintf(text_9, load_text(0x2670), (unsigned int)this_cursor[4], (unsigned int)this_cursor[5], (int)*(short *)(this_cursor + 6));
        text_colour = 0xdc;
        draw_text(text_9, 8, 0x178, 0);
    }
    text_colour = 0xdc;
    draw_picture(this_cursor[1] + 0x4e, 0x140, 0x176, 0x14, 0x14, icon_bar_pictures);
    draw_text(load_text(this_cursor[1] + 0x267b), 0x159, 0x178, 0);
    this_count = (unsigned int)*this_cursor;
    qualifying_times.count = (unsigned short)this_count;
    for (this_row = 0; this_row < ((int)(unsigned int)this_count); this_row = this_row + 1) {
        this_cursor = this_cursor + 8;
        if (this_row >= 0xd) {
            f = 0x144;
        }
        else {
            f = 7;
        }
        g = (this_row >= 0xd ? (this_row - 0xd) * 0x10 : this_row << 4) + 0x98;
        if (*(short *)(this_cursor + 6) == 9999) {
            strcpy(text_9, "--");
        }
        else {
            sprintf(text_9, "%.2d.", this_row + 1);
        }
        qualifying_times.rows[this_row].qualified = (unsigned short)this_cursor[3];
        if (this_cursor[3] == 1) {
            if (teams[(unsigned int)this_cursor[1]].control == 1) {
                text_colour = 0xdc;
            }
            else {
                text_colour = 0xb;
            }
        }
        else {
            text_colour = 100;
        }
        draw_text(text_9, f, g, 0);
        draw_text(driver_name((unsigned int)this_cursor[0]), f + 0x16, g, 0);
        draw_text(&team_names + (unsigned int)teams[(unsigned int)this_cursor[1]].name * 0x14,
            f + 0x8a, g, 0);
        if (*(short *)(this_cursor + 6) == 9999) {
            strcpy(text_9, "--------");
        }
        else {
            sprintf(text_9, "%.2d:%.2d.%.3d", (unsigned int)this_cursor[4], (unsigned int)this_cursor[5],
                (int)*(short *)(this_cursor + 6));
        }
        qualifying_times.rows[this_row].driver = (unsigned short)this_cursor[0];
        qualifying_times.rows[this_row].team = (unsigned short)this_cursor[1];
        qualifying_times.rows[this_row].minutes = (unsigned short)this_cursor[4];
        qualifying_times.rows[this_row].seconds = (unsigned short)this_cursor[5];
        qualifying_times.rows[this_row].fraction = *(unsigned short *)(this_cursor + 6);
        qualifying_times.rows[this_row].car = (unsigned short)this_cursor[2];
        draw_text(text_9, f + 0xe0, g, 0);
    }
    show_area(0, 0, 0x280, 0x1cc);
    this_cursor = the_base;
    if (this_cursor[2] != 0) {
        if (this_cursor[3] != 0) {
            this_cursor = this_cursor + 8;
            sprintf(text_9, load_text(0x3b10), driver_name((unsigned int)this_cursor[0]), (unsigned int)this_cursor[4], (unsigned int)this_cursor[5],
                (int)*(short *)(this_cursor + 6));
        }
        *(unsigned char *)&qualifying_times.count = (unsigned char)this_count;
        roll_length = (unsigned char)qualifying_times.count;
        set_cursor(0x7f00);
    }
}

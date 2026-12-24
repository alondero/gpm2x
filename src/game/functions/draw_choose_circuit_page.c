/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00442300.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "track.h"

extern short page_context;
extern char tick_cross_pictures;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern unsigned char * country_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int redraw_circuit(unsigned int redraw);
unsigned int can_test_at_circuit(int team, unsigned int home_circuit);
int draw_box(int x, int y, int width, int height, int style);
char * trim_name(char *name, char *trimmed);

void draw_choose_circuit_page(void)
{
    int i;
    int the_column_x;
    int the_counter;
    int x;
    char text[20];
    int j;

    the_column_x = 0x1d4;
    draw_page_background(0x13);
    draw_box(0x1cc, 0x32, 0x98, 0x14a, 0);
    for (the_counter = 0; the_counter < 0x14; the_counter = the_counter + 1) {
        text_colour = 0xb;
        i = (the_counter % 5) * 0x51 + 0x21;
        j = (the_counter / 5 & 3U) * 100 + 0x32;
        trim_name(country_names[tracks[the_counter].country], text);
        draw_centred_text(text, i + 0x22, j + 0x46, 0);
        if (page_context == 7) {
            if (can_test_at_circuit((int)player_team, the_counter) == 0) {
                draw_picture(0, i + 0xc, j + 0xe, 0x28, 0x24, &tick_cross_pictures);
            }
        }
    }
    if (page_context == 0) {
        j = 0x28;
        text_colour = 0xb;
        x = draw_text(load_text(0x1220), 0x21, 0x1b, 4);
        draw_text(load_text(0x1221), x + 4, 0x1b, 4);
        j = 0x46;
        draw_text(load_text(0x3b0c), the_column_x, j, 4);
        j = j + 0x10;
        text_colour = 0xdc;
        j = j + 0x20;
        draw_text(load_text(0x1222), the_column_x, j, 0);
        j = j + 0x20;
        draw_text(load_text(0x1223), the_column_x, j, 0);
        j = j + 0x20;
        draw_text(load_text(0x1224), the_column_x, j, 0);
        j = j + 0x20;
        draw_text(load_text(0x3b00), the_column_x, j, 0);
        j = j + 0x10;
        j = j + 0x20;
        draw_text(load_text(0x1227), the_column_x, j, 0);
        j = j + 0x10;
        j = j + 0x20;
        draw_text(load_text(0x1225), the_column_x, j, 0);
        j = j + 0x10;
        draw_text(load_text(0x1226), the_column_x + 0x14, j, 0);
    }
    else {
        j = 0x26;
        text_colour = 0xb;
        draw_text(load_text(0x1d88), 0x21, 0x1b, 4);
        j = 0x46;
        text_colour = 0xb;
        draw_text(load_text(0x3b0c), the_column_x, j, 4);
        j = j + 0x10;
        text_colour = 0xdc;
        j = j + 0x20;
        draw_text(load_text(0x1d89), the_column_x, j, 0);
        j = j + 0x20;
        draw_text(load_text(0x1223), the_column_x, j, 0);
        j = j + 0x20;
        draw_text(load_text(0x1224), the_column_x, j, 0);
        j = j + 0x20;
        draw_text(load_text(0x3b00), the_column_x, j, 0);
        j = j + 0x10;
        j = j + 0x20;
        draw_text(load_text(0x1227), the_column_x, j, 0);
        j = j + 0x10;
        j = j + 0x20;
        draw_text(load_text(0x1d8a), the_column_x, j, 0);
    }
    redraw_circuit(0);
}

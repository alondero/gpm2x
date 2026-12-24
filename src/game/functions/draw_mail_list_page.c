/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d7390.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int count_mail_of_kind(int team, int kind);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);
int sprintf();
int strcpy();

void draw_mail_list_page(void)
{
    int i;
    int cccc;
    char text [300];

    i = 1;
    draw_page_background(0x1d);
    text_colour = 0xb;
    draw_text_pair(load_text(0x3b3a), load_title(0x92c), 0x5f, 0x38);
    text_colour = 100;
    draw_text(load_text(0x92a), 0x5f, 0x4b, 0);
    text_colour = 0xb;
    for (; i < 0xf; i = i + 1) {
        cccc = count_mail_of_kind((int)player_team, i);
        if (cccc == 0) {
            strcpy(text, load_text(0x9f6));
        }
        else {
            sprintf(text, load_text(0x9f7), cccc);
        }
        draw_text(load_text(i + 0x77), 0x5f, i * 0x10 + 0x50, 0);
        draw_text(text, 0x14a, i * 0x10 + 0x50, 0);
    }
}

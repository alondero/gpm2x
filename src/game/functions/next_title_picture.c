/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eeec0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int credits_page;
extern char credits_line;
extern int credits_pages;
extern int title_credits_wait;
extern int credits_page_lines[];
extern int credits_page_first[];
extern short roll_y;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern int title_picture_number;
extern int credits_countdown;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int load_backdrop(char *name, unsigned int flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_title_page(void);
int sprintf();

void next_title_picture(void)
{
    char the_filename[52];
    int color_8;
    int i;
    int f;
    char *the_cursor;
    int j;
    int this_deadcopy;

    f = (int)(unsigned int)(unsigned short)roll_y;
    this_deadcopy = (int)(unsigned int)(unsigned char)credits_line;
    i = 5000;
    title_credits_wait = title_credits_wait + 1;
    if (title_credits_wait >= 3) {
        title_credits_wait = 0;
        sprintf(the_filename, "main%d.pcx", title_picture_number);
        if (title_picture_number == 1) {
            load_backdrop(the_filename, 4);
        }
        else {
            load_backdrop(the_filename, 0x14);
        }
        title_picture_number = title_picture_number + 1;
        if (0x14 < title_picture_number) {
            title_picture_number = 1;
        }
        i = i + credits_page_first[credits_page];
        f = 0x14;
        f = f + ((0xe - credits_page_lines[credits_page]) / 2) * 0x17;
        for (j = 0; j < credits_page_lines[credits_page]; j = j + 1, i = i + 1) {
            LoadStringA(app_instance, i, &text_buffer, 0xff);
            the_cursor = &text_buffer;
            if (*the_cursor == '*') {
                color_8 = 0xe0;
                the_cursor = the_cursor + 1;
            }
            else {
                color_8 = 0xdc;
            }
            text_colour = 10;
            draw_centred_text(the_cursor, 0x142, f + 2, 9);
            text_colour = color_8;
            draw_centred_text(the_cursor, 0x140, f, 9);
            f = f + 0x20;
        }
        if (credits_pages <= credits_page++) {
            credits_page = 0;
            show_title_page();
        }
        else {
            show_area(0, 0, 0x280, 0x1cc);
        }
    }
    else {
        credits_countdown = credits_countdown - 1;
    }
}

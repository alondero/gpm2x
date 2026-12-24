/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e7af0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "news.h"
#include "event.h"

extern unsigned char event_index;
extern short page_context;
extern int page_choice_1;
extern short race_index;
extern char text_colour;
extern short current_year;
extern char race_days[];
extern char race_months[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int draw_number(int number, int x, int y, int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
unsigned int helmet_number(int driver);
char * date_text(char *text, unsigned int day, int month, int year);
int draw_wrapped_text(char *text, unsigned int x, int y, unsigned char colour, int font, int right);
int sprintf();

void draw_news_page(void)
{
    unsigned int month;
    unsigned char buffer_4 [4];
    char this_name [92];
    struct news_story *this_text;
    int day;

    this_text = &shown_news->stories[page_choice_1];
    text_colour = 10;
    if ((this_text->flags & 1) == 1) {
        draw_page_background(0x37);
        draw_wrapped_text(this_text, 0xba, 0x40, 10, 10, 0x140);
        if ((this_text->flags & 2) == 2) {
            if (0x4e < this_text->subject) {
                this_text->subject = 0;
            }
            sprintf(this_name, "news\\df%d.pcx", helmet_number((int)this_text->subject));
            if (load_file(this_name, buffer_4, 1) == 0) {
                sprintf(this_name, "news\\%s", this_text->picture);
            }
        }
        else {
            sprintf(this_name, "news\\%s", this_text->picture);
        }
        load_page_picture(this_name, 0x168, 0x41, 0x100, 0x15e, 0x37);
    }
    else {
        draw_page_background(0x36);
        draw_wrapped_text(this_text, 0x141, 0x10e, 10, 10, 0x24e);
        sprintf(this_name, "news\\%s", this_text->picture);
        load_page_picture(this_name, 0x1a, 0x40, 0x24e, 200, 0x27);
    }
    day = (unsigned char)race_days[race_index] - 3;
    month = (unsigned int)(unsigned char)race_months[race_index];
    if (day < 0) {
        day = day + 0x1f;
        month = month - 1;
    }
    if ((page_context == 10) && (events[(unsigned int)event_index].values[0] != 0)) {
        date_text(this_name, day, 0xb, (int)current_year);
    }
    else {
        date_text(this_name, day, month, (int)current_year);
    }
    draw_number(page_choice_1 + 7, 0x262, 5, 7);
    draw_text(this_name, 0x19, 0x1b6, 7);
}

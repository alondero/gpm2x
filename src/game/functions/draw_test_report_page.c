/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fb680.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "team.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern unsigned char * component_names[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int text_width();
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int load_helmet(unsigned int driver);
int draw_page_title(void);
int sprintf();
int strcpy();

void draw_test_report_page(void)
{
    unsigned int x_3;
    int g;
    unsigned int the_x;
    unsigned int the_lines_shown;
    int col3_3;
    int col2_3;
    int col1_3;
    char the_text[200];
    int i;
    struct test_remark *shown_remark;
    int k;
    struct test_run *tests_4;
    int m;

    i = 0x6e;
    x_3 = 0x32;
    the_x = 0x4b;
    col1_3 = 0xb9;
    col2_3 = 0xff;
    col3_3 = 0x145;
    draw_page_background(0x5b);
    draw_page_title();
    text_colour = 0xb;
    k = draw_text(load_text(0x2321), x_3, 0x32, 4) + 10;
    draw_text(load_text(0x272c), k, 0x32, 6);
    text_colour = 0xdc;
    i = i + 0x14;
    draw_text(load_text(0x272d), x_3, i, 0);
    draw_text(load_text(0x272e), the_x, i, 0);
    draw_text(load_text(0x272f), col1_3, i, 0);
    draw_text(load_text(0x2730), col2_3, i, 0);
    draw_text(load_text(0x2731), col3_3, i, 0);
    i = i + 0x14;
    text_colour = 0xb;
    for (m = 0; m < teams[player_team].test_count;
        m = m + 1) {
        tests_4 = &teams[player_team].tests[m];
        draw_number(m + 1, x_3, i, 0);
        draw_text(driver_name(tests_4->driver), the_x, i, 0);
        draw_text(tests_4->setup_name, col1_3, i, 0);
        if ((*(unsigned short *)&tests_4->was_completed == 0) || (tests_4->time.minutes == 9999)) {
            strcpy(the_text, load_text(0x272b));
            draw_text(the_text, col3_3, i, 0);
            i = i + 0x10;
        }
        else {
            sprintf(the_text, "%d:%.2d:%.3d", tests_4->time.minutes,
                tests_4->time.seconds, tests_4->time.fraction);
            draw_text(the_text, col2_3, i, 0);
            shown_remark = tests_4->remarks;
            if (teams[player_team].test_count - 1 == m) {
                the_lines_shown = tests_4->remark_count;
                load_helmet(tests_4->driver);
                draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
                text_colour = 0xb;
                draw_text(driver_name(tests_4->driver), 0x212 - text_width(driver_name(tests_4->driver), 0), 0x2d, 0);
            }
            else {
                the_lines_shown = 1;
            }
            for (g = 0; g < ((int)the_lines_shown); g = g + 1) {
                sprintf(the_text, load_text(shown_remark->text), component_names[shown_remark->component]);
                draw_text(the_text, col3_3, i, 0);
                shown_remark = shown_remark + 1;
                i = i + 0x10;
            }
        }
        i = i + 2;
    }
}

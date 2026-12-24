/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00459110.

#include "text.h"
#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int large_buttons;
extern unsigned char developer_mode;
extern int research_line_names[];
extern int draw_text();
extern int text_width();
extern int draw_picture();
extern int draw_page_background();
extern int draw_car_name_button();
extern int draw_driver_aid();
extern int draw_chassis_weight();
extern int draw_page_title();
extern int draw_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_driver_aids_page(void)
{
    int m = 0;
    int width_9;
    int old_colour_9;
    int x_p;
    int font_9 = 0;
    char text[12];
    int aid_x[9] = {0x87, 0x12c, 0x1d1, 0x87, 0x12c, 0x1d1, 0x87, 0x12c, 0x1d1};
    int line_progress_d;
    int line_progress_4;
    char sign_6[2];
    int the_line_progress;
    int this_control;
    int i;
    int line_progress_k;
    int line_progress;
    char picture_2;
    int row_y[10] = {0x78, 0x78, 0x78, 0xd7, 0xd7, 0xd7, 0x136, 0x136, 0x136, 0};

    sign_6[0] = 0;
    sign_6[1] = 0;
    draw_page_background(0xa);
    draw_page_title();
    text_colour = 0xe0;
    draw_chassis_weight(page_choice_1, page_choice_2, 0xf, 0x31, 0);
    this_control = 5;
    for (; m < 9; m++) {
        text_colour = 0xb;
        x_p = aid_x[m] + 0x1e;
        draw_text(research_line_names[m], x_p - (text_width(research_line_names[m], 0) >> 1), row_y[m] - 0x12, 0);
        if (player_team == page_choice_1 || developer_mode != 0 || page_context == 6) {
            the_line_progress = teams[page_choice_1].line_progress[m];
            sprintf((int)text, load_text(0x23a4), the_line_progress / 0xa);
        }
        else {
            strcpy((int)text, "???");
            the_line_progress = 0x64;
            i = row_y[m] + 0x2f;
            line_progress_d = teams[page_choice_1].line_progress[m];
            line_progress_4 = teams[player_team].line_progress[m];
            if (line_progress_4 == line_progress_d) {
                sign_6[0] = 0x3d;
            }
            else {
                if (line_progress_4 < line_progress_d) {
                    sign_6[0] = 0x2b;
                }
                else {
                    if (line_progress_4 > line_progress_d) {
                        sign_6[0] = 0x2d;
                    }
                }
            }
            width_9 = text_width((int)sign_6, font_9);
            old_colour_9 = text_colour;
            text_colour = 0xa;
            draw_text((int)sign_6, (x_p - 0x28 - (width_9 + 2)) + 1, i, font_9);
            draw_text((int)sign_6, x_p + 0x2b, i, font_9);
            text_colour = 0xe0;
            draw_text((int)sign_6, x_p - 0x28 - (width_9 + 2), i - 1, font_9);
            draw_text((int)sign_6, x_p + 0x2a, i - 1, font_9);
            text_colour = (char)old_colour_9;
        }
        draw_bar(x_p - 0x24, row_y[m] + 0x2f, 0x46, 0xc, the_line_progress, 0x64, 4);
        draw_text((int)text, x_p - (text_width((int)text, 0) >> 1), row_y[m] + 0x2e, 0);
        draw_driver_aid(m, 0);
        if (page_context == 6) {
            line_progress_k = teams[page_choice_1].line_progress[m];
            line_progress = teams[player_team].line_progress[m];
            if (line_progress < line_progress_k) {
                picture_2 = 0;
            }
            else {
                if (line_progress > line_progress_k) {
                    picture_2 = 1;
                }
                else {
                    picture_2 = 2;
                }
            }
            draw_picture(picture_2, page_controls[this_control].left + 0x46, page_controls[this_control].top + 0x2d, 0x10, 0x10, large_buttons + 0x9060);
            this_control++;
        }
    }
    if (page_context != 6) {
        text_colour = 0xdc;
        draw_text(load_text(0x1a21), 0xf5, 0x184, 0);
    }
    if (page_context != 6) {
        draw_car_name_button(0);
    }
}

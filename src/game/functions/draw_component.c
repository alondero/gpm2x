/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00454f30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#undef strlen
#undef strrchr
#include "chassis.h"
#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern unsigned char * component_names[];
extern unsigned char part_count[];
extern int page_choice_2;
extern short player_team;
extern int page_button_pictures;
extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);
void draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
int part_rating(int team, int component, int part);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int newest_part(int team, int component);
int sprintf();
int strcpy();
size_t strlen();
int strrchr();

void draw_component(int component)
{
    int offer_3;
    char *space_5;
    int the_yrow;
    int the_rating_value;
    int this_control;
    int this_part;
    int halfwidth;
    char this_text[40];
    int the_second;
    int unused15;
    int part_5;
    int scan_part;
    int signwidth_a;
    int the_saved_colour;
    char the_sign_text[2];
    int other_part_index;
    int the_zero;

    the_sign_text[0] = 0;
    the_sign_text[1] = 0;
    unused15 = 0xf;
    if (component < 0xb) {
        this_control = component + 5;
        text_colour = 0xb;
    }
    else {
        this_control = component - 6;
        text_colour = 0xb;
    }
    if (((component == 9) || (component == 8)) || (component == 0x10)) {
    }
    else {
        if (component == 10) {
            text_colour = 0xb;
            this_control = this_control - 2;
        }
        strcpy(this_text, component_names[component]);
        draw_text(this_text,
            (page_controls[this_control].left + 0x1e) - (text_width((int)this_text, 0) >> 1),
            page_controls[this_control].top - 0xe, 0);
        if (page_context != 6) {
            other_part_index = fitted_part(page_choice_1, page_choice_2, component, 0, 2);
            sprintf(this_text, "%s", part_name(page_choice_1, page_choice_2, component, other_part_index, (unsigned int *)&part_5));
        }
        else {
            offer_3 = newest_part(page_choice_1, component);
            sprintf(this_text, "%s", part_name(0, 0, component, offer_3, (unsigned int *)&part_5));
        }
        if ((0xc < strlen(this_text)) && (strrchr(this_text, 0x20) != (char *)0x0)) {
            space_5 = strrchr(this_text, 0x20);
            *space_5 = 0;
        }
        halfwidth = text_width((int)this_text, 0) >> 1;
        if (((page_context == 0) || (page_context == 6)) &&
            ((player_team != page_choice_1 && (component != 10)))) {
            the_saved_colour = (int)text_colour;
            the_zero = 0;
            the_yrow = page_controls[this_control].bottom;
            if (page_context == 6) {
                part_5 = newest_part((int)player_team, component);
                other_part_index = newest_part(page_choice_1, component);
            }
            else {
                part_name((int)player_team, page_choice_2, component, 0, (unsigned int *)&part_5);
                for (scan_part = 0; (int)scan_part < (int)(unsigned int)(unsigned char)part_count[component]; scan_part = scan_part + 1) {
                    if (teams[(int)player_team].part_owned[component][(unsigned int)scan_part] == part_5) break;
                }
                part_5 = scan_part;
                part_name(page_choice_1, page_choice_2, component, 0, (unsigned int *)&other_part_index);
                for (scan_part = 0; (int)scan_part < (int)(unsigned int)(unsigned char)part_count[component]; scan_part = scan_part + 1) {
                    if (teams[page_choice_1].part_owned[component][(unsigned int)scan_part] == other_part_index) break;
                }
                other_part_index = scan_part;
            }
            the_rating_value = part_rating((int)player_team, component, part_5);
            the_second = part_rating(page_choice_1, component, other_part_index);
            if (the_rating_value == the_second) {
                the_sign_text[0] = 0x3d;
            }
            else if (the_rating_value < the_second) {
                the_sign_text[0] = 0x2b;
            }
            else if (the_second < the_rating_value) {
                the_sign_text[0] = 0x2d;
            }
            signwidth_a = text_width((int)the_sign_text, the_zero);
            text_colour = 10;
            draw_text(the_sign_text,
                ((page_controls[this_control].left + 0x1e) - (signwidth_a + halfwidth + 2)) + 1,
                the_yrow, the_zero);
            draw_text(the_sign_text, page_controls[this_control].left + halfwidth + 0x21, the_yrow, the_zero);
            text_colour = 0xdc;
            draw_text(the_sign_text,
                (page_controls[this_control].left + 0x1e) - (signwidth_a + halfwidth + 2),
                the_yrow - 1, the_zero);
            draw_text(the_sign_text, page_controls[this_control].left + halfwidth + 0x20, the_yrow - 1, the_zero);
            text_colour = (char)the_saved_colour;
        }
        draw_text(this_text, (page_controls[this_control].left + 0x1e) - halfwidth,
            page_controls[this_control].bottom - 1, 0);
        if ((component != 10) && (page_context != 6)) {
            draw_bar(page_controls[this_control].left - 6,
                page_controls[this_control].bottom + 0xe, 0x44, 8,
                chassis[page_choice_1][page_choice_2].condition[component], 100, 4);
            part_name(page_choice_1, page_choice_2, component, 0, (unsigned int *)&part_5);
            for (this_part = 0; (int)this_part < 0x10; this_part = this_part + 1) {
                if (teams[page_choice_1].part_owned[component][this_part] == part_5) break;
            }
            part_5 = this_part;
            part_5 = part_rating(page_choice_1, component, part_5) / 10;
            part_5 = (part_5 < 9 ? part_5 : 9) > 0 ? (part_5 < 9 ? part_5 : 9) : 0;
            draw_shadowed_picture(part_5, page_controls[this_control].left - 7,
                page_controls[this_control].top, 5, 0x2c, page_button_pictures + 0xe2e0);
        }
    }
}

/* Replaces src/game/functions/draw_staff_letter.c.
 *
 * Changed: talk_note keeps the texts for the modern interface, which has no picture to read them from.
 */
#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "text.h"
#include "../talk.h"
#include "staff.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char mechanic_names;
extern char team_names;
extern char engineer_names;
extern char designer_names;
extern char commercial_manager_names;
extern int letter_y;
extern int offer_control_count;
extern unsigned char text_buffer[];
extern short player_team;
extern char text_colour;
extern char staff_kind;
extern int app_instance;
extern int control_count;
int draw_text(unsigned char *text, int x, int y, int font);
int refresh_area(int x, int y, int width, int height);
int shade_control(int control, int redraw);
int restore_control_area(int control, int redraw);
char *prefixed_money_text(int prefix, int amount);
int last_name(int name);
int rand();
int sprintf();

void draw_staff_letter(int letter_number, unsigned int amount, unsigned int races)
{
    unsigned char *name_2;
    char roll_3;
    int i;
    char the_text[200];

    roll_3 = (char)((rand() << 2) / 0x7fff);
    if (letter_number == -1 || letter_number == 0x47) {
        return;
    }
    if (letter_number == 0x48) {
        return;
    }
    text_colour = 100;
    i = draw_text(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x1e
        , letter_y + 0xf, 0);
    sprintf(the_text, load_text(0x197b), prefixed_money_text("", amount), races);
    talk_note(0, the_text);
    letter_y = letter_y + 0xf;
    draw_text(the_text, i + 10, letter_y, 0);
    text_colour = 0xb;
    switch(staff_kind) {
    case 4:
        name_2 = &designer_names + designers[page_choice_1].id * 0x14;
        break;
    case 5:
        name_2 = &engineer_names + engineers[page_choice_1].id * 0x14;
        break;
    case 6:
        name_2 = &mechanic_names + mechanics[page_choice_1].id * 0x14;
        break;
    case 7:
        name_2 = &commercial_manager_names + commercial_managers[page_choice_1].id * 0x14;
        break;
    }
    name_2 = (unsigned char *)last_name((int)name_2);
    i = draw_text(name_2, 0x1e, letter_y + 0xf, 0);
    switch(letter_number) {
    case 0xe:
        talk_note(1, (char *)load_text(0x2cc));
        letter_y = letter_y + 0xf;
        draw_text(load_text(0x2cc), i + 10, letter_y, 0);
        break;
    default:
        talk_note(1, (char *)load_text((int)roll_3 + (letter_number - 1) * 4 + 0x2ef));
        letter_y = letter_y + 0xf;
        draw_text(load_text((int)roll_3 + (letter_number - 1) * 4 + 0x2ef), i + 10, letter_y, 0);
        break;
    }
    switch(letter_number) {
    case 4:
        talk_note(1, (char *)load_text(0x197c));
        letter_y = letter_y + 0xf;
        draw_text(load_text(0x197c), i + 10, letter_y, 0);
        break;
    case 6:
        switch(roll_3) {
        case 0:
        case 1:
            talk_note(1, (char *)load_text(0x197d));
            letter_y = letter_y + 0xf;
            draw_text(load_text(0x197d), i + 10, letter_y, 0);
            break;
        case 2:
            talk_note(1, (char *)load_text(0x197e));
            letter_y = letter_y + 0xf;
            draw_text(load_text(0x197e), i + 10, letter_y, 0);
            break;
        default:
            talk_note(1, (char *)load_text(0x197f));
            letter_y = letter_y + 0xf;
            draw_text(load_text(0x197f), i + 10, letter_y, 0);
            break;
        }
        break;
    default:
        talk_note(1, (char *)load_text(0x1980));
        letter_y = letter_y + 0xf;
        draw_text(load_text(0x1980), i + 10, letter_y, 0);
        break;
    }
    if (page_choice_2 == 1) {
        talk_note(1, (char *)load_text(0x1981));
        letter_y = letter_y + 0xf;
        draw_text(load_text(0x1981), i + 10, letter_y, 0);
        talk_note(1, (char *)load_text(0x1982));
        letter_y = letter_y + 0xf;
        draw_text(load_text(0x1982), i + 10, letter_y, 0);
        shade_control(control_count - 1, 0);
        restore_control_area(control_count - 1, 1);
        control_count = offer_control_count - 5;
        refresh_area(0, 0x122, 0x280, 0x1cc);
    }
    refresh_area(0x1e, 0xfa, 0x1c2, 0x1ea);
}

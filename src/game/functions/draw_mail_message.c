/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d85a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "mail.h"
#include "team.h"

extern int unused_0;
extern unsigned int page_choice_2;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char * manager_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int restore_area(int x, int y, int width, int height);
int draw_number_letter(int team);
int draw_personnel_mail(int team);
int draw_designer_mail(int team);
int draw_sponsor_mail(int team);
int draw_mannings_mail(int team);
int draw_doctor_mail(int team);
int draw_worn_parts_mail(int team);
int draw_prize_money_mail(int team);
int draw_sponsor_letter(int team);
int draw_merchandise_mail(int team);
int draw_bank_mail(int team);
int draw_security_mail(int team);
int draw_supplier_mail(int team);
int sprintf();

void draw_mail_message(int team, int message)
{
    char this_text[200];
    int the_action;
    int unused_1;

    the_action = (int)mail[team][message].kind;
    unused_1 = 0x91;
    restore_area(0x58, 0x32, 0x1d4, 0x152);
    text_colour = 0xb;
    if (the_action < 0) {
        the_action = -the_action;
        draw_text(load_text(0x9fa), 0x186, 0x147, 0);
    }
    sprintf(this_text, load_text(0x9fb), ((int)page_choice_2 >> 8) + 1, page_choice_2 & 0xff);
    draw_text(this_text, 0x1a4, 0x37, 0);
    draw_text(&team_names + (unsigned int)teams[team].name * 0x14, 0x78, 0x37, 0);
    sprintf(this_text, load_text(0x9fc),
        manager_names[teams[team].manager]);
    draw_text(this_text, 0x78, 0x4b, 0);
    switch(the_action) {
    case 0:
        draw_number_letter(team);
        break;
    case 1:
        draw_designer_mail(team);
        break;
    case 3:
        draw_sponsor_mail(team);
        break;
    case 4:
        draw_sponsor_letter(team);
        break;
    case 5:
        draw_bank_mail(team);
        break;
    case 6:
        draw_merchandise_mail(team);
        break;
    case 9:
        draw_doctor_mail(team);
        break;
    case 10:
        draw_mannings_mail(team);
        break;
    case 7:
        draw_personnel_mail(team);
        break;
    case 0xb:
        draw_prize_money_mail(team);
        break;
    case 0xc:
        draw_worn_parts_mail(team);
        break;
    case 8:
        draw_security_mail(team);
        break;
    case 0xe:
        draw_supplier_mail(team);
        break;
    case 2:
    case 0xd:
        break;
    }
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041b680.

#include "text.h"
#include "staff.h"

extern char mechanic_names[];
extern char engineer_names[];
extern char designer_names[];
extern char commercial_manager_names[];
extern char text_buffer[];
extern char text_colour;
extern int page_subject;
extern char staff_kind;
extern int app_instance;
extern int rating_bars[];
extern int morale_names[];
extern int draw_number();
extern int draw_grouped_number();
extern int draw_text();
extern int draw_panel_text();
extern int draw_page_background();
extern int draw_assistant_counts();
extern int draw_department_wages();
extern int draw_sponsorship_share_label();
extern int draw_offer_bar();
extern int draw_negotiation_strip();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_staff_page(void)
{
    int unread;
    int the_unread;
    int i;
    char the_text[20];
    int x;
    int the_x;
    int x_6;
    int x_5;
    int x_4;
    int x_3;
    int x_2;

    unread = 0;
    x = 0x26;
    the_unread = 0;
    text_colour = 0xb;
    switch (staff_kind) {
    case 4:
        draw_page_background(2);
        break;
    case 5:
        draw_page_background(3);
        break;
    case 6:
        draw_page_background(4);
        break;
    case 7:
        draw_page_background(5);
        break;
    }
    x_6 = draw_panel_text(load_text(0x268a), x, 0x4b, 4, 0xb) + 0xa;
    x_3 = draw_panel_text(load_text(0x268c), x, 0x69, 0, 0xc1);
    x_2 = draw_panel_text(load_text(0x268b), x, 0x76, 0, 0xc1);
    x_4 = draw_panel_text(load_text(0x268d), x, 0x83, 0, 0xc1);
    x_5 = draw_panel_text(load_text(0x268e), 0x64, 0x83, 0, 0xc1);
    draw_panel_text(load_text(0x268f), x, 0x9b, 0, 0xc1);
    draw_panel_text(load_text(0x2690), 0x97, 0x9b, 0, 0xc1);
    the_x = draw_panel_text(load_text(0x2691), x, 0xb4, 0, 0xc1);
    if (staff_kind == 7) {
        draw_sponsorship_share_label();
    }
    else {
        draw_panel_text(load_text(0x2692), the_x + 5, 0xb4, 0, 0x64);
        draw_panel_text(load_text(0x2693), the_x + 5, 0xc8, 0, 0x64);
    }
    draw_panel_text(load_text(0x2694), x, 0xec, 0, 0xc1);
    draw_panel_text(load_text(0x2695), 0x8c, 0xec, 0, 0xc1);
    draw_panel_text(load_text(0x2696), x, 0xfd, 0, 0x64);
    draw_panel_text(load_text(0x2697), 0x75, 0xfd, 0, 0x64);
    draw_panel_text(load_text(0x268f), 0xe9, 0xfd, 0, 0x64);
    draw_panel_text(load_text(0x2698), x, 0x111, 0, 0xc1);
    draw_panel_text(load_text(0x2699), x, 0x126, 0, 0xc1);
    draw_panel_text(load_text(0x269a), x, 0x13b, 0, 0xc1);
    draw_panel_text(load_text(0x269b), x, 0x150, 0, 0xc1);
    draw_panel_text(load_text(0x269c), x, 0x164, 0, 0xc1);
    text_colour = 0xb;
    switch (staff_kind) {
    case 4:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, designers[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, designers[page_subject].race_bonus, 0x21, 0);
        draw_offer_bar(0xd7, 0xc8, 0x46, 0xe, designers[page_subject].championship_bonus, 0x27, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, designers[page_subject].salary, 0x1e, 0);
        sprintf((int)the_text, "%d / %d", designers[page_subject].contract_left, designers[page_subject].contract_length);
        draw_text((int)the_text, 0x109, 0x9b, 0);
        draw_grouped_number(designers[page_subject].race_bonus, 0xdc, 0xb5, 0);
        draw_grouped_number(designers[page_subject].championship_bonus, 0xdc, 0xc9, 0);
        draw_grouped_number(designers[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(designers[page_subject].age, x_4 + 5, 0x83, 0);
        draw_text(rating_bars[designers[page_subject].ability], x_5 + 5, 0x83, 0);
        draw_text((int)(designer_names + designers[page_subject].id * 0x14), x_3 + 5, 0x69, 0);
        draw_text(load_text(0x1928), x_2 + 5, 0x76, 0);
        draw_text(load_text(0x3af7), x_6, 0x4b, 6);
        text_colour = 0xb;
        i = draw_text(load_text(0x192a), x, 0x178, 0);
        draw_text(morale_names[designers[page_subject].morale], i + 5, 0x177, 0);
        break;
    case 5:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, engineers[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, engineers[page_subject].race_bonus, 0x21, 0);
        draw_offer_bar(0xd7, 0xc8, 0x46, 0xe, engineers[page_subject].championship_bonus, 0x27, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, engineers[page_subject].salary, 0x1e, 0);
        sprintf((int)the_text, "%d / %d", engineers[page_subject].contract_left, engineers[page_subject].contract_length);
        draw_text((int)the_text, 0x109, 0x9b, 0);
        draw_grouped_number(engineers[page_subject].race_bonus, 0xdc, 0xb5, 0);
        draw_grouped_number(engineers[page_subject].championship_bonus, 0xdc, 0xc9, 0);
        draw_grouped_number(engineers[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(engineers[page_subject].age, x_4 + 5, 0x83, 0);
        draw_text(rating_bars[engineers[page_subject].ability], x_5 + 5, 0x83, 0);
        draw_text((int)(engineer_names + engineers[page_subject].id * 0x14), x_3 + 5, 0x69, 0);
        draw_text(load_text(0x192b), x_2 + 5, 0x76, 0);
        draw_text(load_text(0x3af9), x_6, 0x4b, 6);
        text_colour = 0xb;
        i = draw_text(load_text(0x192a), x, 0x178, 0);
        draw_text(morale_names[engineers[page_subject].morale], i + 5, 0x177, 0);
        break;
    case 7:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, commercial_managers[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, commercial_managers[page_subject].commission, 0x21, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, commercial_managers[page_subject].salary, 0x1e, 0);
        sprintf((int)the_text, "%d / %d", commercial_managers[page_subject].contract_left, commercial_managers[page_subject].contract_length);
        draw_text((int)the_text, 0x109, 0x9b, 0);
        draw_grouped_number(commercial_managers[page_subject].commission, 0xdc, 0xb5, 0);
        draw_grouped_number(commercial_managers[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(commercial_managers[page_subject].age, x_4 + 5, 0x83, 0);
        draw_text(rating_bars[commercial_managers[page_subject].ability], x_5 + 5, 0x83, 0);
        draw_text((int)(commercial_manager_names + commercial_managers[page_subject].id * 0x14), x_3 + 5, 0x69, 0);
        draw_text(load_text(0x192e), x_2 + 5, 0x76, 0);
        draw_text(load_text(0x3afa), x_6, 0x4b, 6);
        text_colour = 0xb;
        i = draw_text(load_text(0x192a), x, 0x178, 0);
        draw_text(morale_names[commercial_managers[page_subject].morale], i + 5, 0x177, 0);
        break;
    case 6:
        draw_offer_bar(0x105, 0x9b, 0x18, 0xe, mechanics[page_subject].contract_length, 0x24, 0);
        draw_offer_bar(0xd7, 0xb5, 0x46, 0xe, mechanics[page_subject].race_bonus, 0x21, 0);
        draw_offer_bar(0xd7, 0xc8, 0x46, 0xe, mechanics[page_subject].championship_bonus, 0x27, 0);
        draw_offer_bar(0x50, 0x9b, 0x3c, 0xe, mechanics[page_subject].salary, 0x1e, 0);
        sprintf((int)the_text, "%d / %d", mechanics[page_subject].contract_left, mechanics[page_subject].contract_length);
        draw_text((int)the_text, 0x109, 0x9b, 0);
        draw_grouped_number(mechanics[page_subject].race_bonus, 0xdc, 0xb5, 0);
        draw_grouped_number(mechanics[page_subject].championship_bonus, 0xdc, 0xc9, 0);
        draw_grouped_number(mechanics[page_subject].salary, 0x54, 0x9b, 0);
        draw_number(mechanics[page_subject].age, x_4 + 5, 0x83, 0);
        draw_text(rating_bars[mechanics[page_subject].ability], x_5 + 5, 0x83, 0);
        draw_text((int)(mechanic_names + mechanics[page_subject].id * 0x14), x_3 + 5, 0x69, 0);
        draw_text(load_text(0x1931), x_2 + 5, 0x76, 0);
        draw_text(load_text(0x3af8), x_6, 0x4b, 6);
        text_colour = 0xb;
        i = draw_text(load_text(0x192a), x, 0x178, 0);
        draw_text(morale_names[mechanics[page_subject].morale], i + 5, 0x177, 0);
        break;
    }
    draw_negotiation_strip();
    draw_assistant_counts(0);
    draw_department_wages(0);
}

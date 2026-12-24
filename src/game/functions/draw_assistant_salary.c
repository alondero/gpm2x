/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041d970.

#include "staff.h"
#include "control.h"

extern char page_text;
extern char text_colour;
extern int page_subject;
extern char staff_kind;
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_money_right(unsigned int prefix, unsigned int amount, int right, unsigned int y, unsigned int font);
int atol();

void draw_assistant_salary(int control, int flags)
{
    int width_9;
    long value_2;
    int the_baseline;
    int this_left;

    this_left = control * 4 + 0x14;
    the_baseline = page_controls[control].left;
    value_2 = atol(&page_text + control * 0x32);
    width_9 = (5 - control) * 6;
    switch(staff_kind) {
    case 4:
        value_2 = designers[page_subject].assistant_salary[5 - control];
        break;
    case 5:
        value_2 = engineers[page_subject].assistant_salary[5 - control];
        break;
    case 6:
        value_2 = mechanics[page_subject].assistant_salary[5 - control];
        break;
    case 7:
        value_2 = commercial_managers[page_subject].assistant_salary[5 - control];
        break;
    }
    text_colour = 0xb;
    draw_money_right("", value_2, page_controls[control].right,
        page_controls[control].top + 2, 0);
    if ((flags & 2) != 0) {
        refresh_area(page_controls[control].left,
            page_controls[control].bottom - 0xf,
            page_controls[control].right,
            page_controls[control].bottom + 1);
    }
}

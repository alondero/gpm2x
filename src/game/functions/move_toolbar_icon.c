/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040f060.

extern unsigned int page_choice_1;
extern unsigned char toolbar_choices[];
extern unsigned char toolbar_choice_is_on[];
extern unsigned char moved_icon;
extern unsigned char moved_icon_is_on;

void move_toolbar_icon(char step)
{
    moved_icon = toolbar_choices[page_choice_1 * 2];
    moved_icon_is_on = toolbar_choice_is_on[page_choice_1 * 2];
    toolbar_choices[page_choice_1 * 2] = toolbar_choices[(step + page_choice_1) * 2];
    toolbar_choice_is_on[page_choice_1 * 2] = toolbar_choice_is_on[(step + page_choice_1) * 2];
    toolbar_choices[(step + page_choice_1) * 2] = moved_icon;
    toolbar_choice_is_on[(step + page_choice_1) * 2] = moved_icon_is_on;
    page_choice_1 = page_choice_1 + step;
}

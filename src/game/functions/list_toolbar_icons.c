/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040ed20.

extern unsigned short kept_button_x[];
extern unsigned char left_out_icon_count;
extern unsigned char toolbar_choices[];
extern unsigned char toolbar_choice_is_on[];
extern unsigned char icons_on_toolbar;

void list_toolbar_icons(void)
{
    int this_count;
    unsigned char unused_icons[48];
    unsigned int i;
    unsigned int j;

    this_count = 0;
    left_out_icon_count = 0;
    icons_on_toolbar = 0;
    for (j = 0; (int)j < 10; j = j + 1) {
        if (kept_button_x[j * 2] != 0xfa) {
            toolbar_choices[this_count * 2] = (unsigned char)kept_button_x[j * 2];
            toolbar_choice_is_on[this_count * 2] = 1;
            this_count = this_count + 1;
            icons_on_toolbar++;
        }
    }
    for (j = 0; (int)j < 0x30; j = j + 1) {
        i = 0;
        for (; (int)(unsigned int)icons_on_toolbar > (int)i; i = i + 1) {
            if ((unsigned int)(unsigned char)toolbar_choices[i * 2] == j) {
                break;
            }
        }
        if (icons_on_toolbar == i) {
            unused_icons[left_out_icon_count] = (unsigned char)j;
            left_out_icon_count++;
        }
    }
    for (j = 0; (int)j < (int)(unsigned int)left_out_icon_count; j = j + 1) {
        toolbar_choices[this_count * 2] = unused_icons[j];
        toolbar_choice_is_on[this_count * 2] = 0;
        this_count = this_count + 1;
    }
}

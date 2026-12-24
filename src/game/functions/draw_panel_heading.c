/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044c800.

extern int panel_y;
extern char text_colour;
extern int panel_x;
int draw_text(unsigned char *text, int x, int y, int font);
int upper_case(unsigned char *text);
int strchr();
int strcpy();

int draw_panel_heading(char *text)
{
    char *the_text;
    int this_x;
    char text_2 [100];
    int the_old_colour;

    the_old_colour = (int)text_colour;
    strcpy(text_2, text);
    upper_case(text_2);
    the_text = strchr(text_2, 0x3a);
    if (the_text != (char *)0x0) {
        the_text = the_text + 1;
        *the_text = 0;
        the_text = the_text + 1;
    }
    text_colour = 0xb;
    this_x = draw_text(text_2, panel_x + 0xe, panel_y + 2, 4) + 2;
    if (*the_text == '~') {
        this_x = panel_x + 0xe;
    }
    if (the_text != (char *)0x0) {
        this_x = draw_text(the_text, this_x, panel_y + 2, 6);
    }
    text_colour = (unsigned char)the_old_colour;
    return this_x;
}

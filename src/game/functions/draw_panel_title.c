/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411340.

extern unsigned int panel_y;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int panel_width;
extern unsigned char panel_title;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_split(int x, int width);
int draw_panel_heading(char *text);
int memmove();
int strchr();
int strcpy();
int strlen();

int draw_panel_title(int as_heading)
{
    char *colon_2;
    char this_text[100];
    int the_result;

    draw_split(panel_x + 7, panel_width - 0xe, 0);
    if (as_heading != 0) {
        the_result = draw_panel_heading(&panel_title);
    }
    else {
        text_colour = 0xb;
        strcpy(this_text, &panel_title);
        colon_2 = strchr(this_text, 0x3a);
        if (colon_2 != (char *)0x0) {
            memmove(colon_2, colon_2 + 1, strlen(colon_2));
        }
        text_colour = 0xb;
        the_result = draw_text(this_text, panel_x + 0xe, panel_y + 2, 4) + 2;
    }
    return the_result;
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00448800.

extern unsigned char minutes_used;
extern char text_colour;
extern char team_bar_shown;
extern char time_limit_minutes;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_time_limit_background(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_time_limit(int background_is_drawn, int redraw)
{
    char this_text[20];
    int saved_colour;
    int the_xpos;
    int the_value;

    the_value = (int)time_limit_minutes;
    saved_colour = (int)text_colour;
    the_xpos = 0xfa;
    if (((unsigned char)team_bar_shown == 1) && (the_value != 0)) {
        if (background_is_drawn != 0) {
            restore_area(the_xpos, 4, 0x28, 0x14);
        }
        else {
            draw_time_limit_background();
        }
        sprintf(this_text, "%d / %d", (unsigned int)minutes_used, the_value);
        text_colour = 10;
        draw_text(this_text, the_xpos, 4, 7);
        if (redraw != 0) {
            show_area(the_xpos, 4, 0x28, 0x14);
        }
        text_colour = (char)saved_colour;
    }
}

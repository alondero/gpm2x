/* Replaces src/game/functions/redraw_text.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int panel_y;
extern int panel_x;
extern char ui_mode;
int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);
int fill_area(int x, int y, int width, int height, int colour);
int restore_area(int x, int y, int width, int height);

int redraw_text(unsigned int text, int x, int y, int width, unsigned int font)
{
    int the_result;
    int the_height;

    the_result = text_width(text, font);
    the_height = 0x10;
    if (ui_mode == '\n') {
        x = x + panel_x;
        y = y + panel_y;
        fill_area(x, y, width, the_height, 0xe);
    }
    else {
        restore_area(x, y, width, the_height);
    }
    width = width < the_result ? the_result : width;
    return draw_text(text, x, y, font);
}

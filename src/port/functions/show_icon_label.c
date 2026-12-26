/* Replaces src/game/functions/show_icon_label.c.
 *
 * Changed: when OPTION_VECTOR_UI or OPTION_MODERN_HUD is enabled, renders icon bar
 * tooltips as crisp HD cards with drop shadow and modern typography via hud.c.
 */
#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"
#include "../hud_bridge.h"

extern int unused_0;
extern int unused_1;
extern unsigned int icon_label;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned int main_window;
extern unsigned int icon_label_is_shown;
extern unsigned char text_buffer[];
extern unsigned int icon_label_y;
extern unsigned int icon_label_x;
int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int strcpy();

void show_icon_label(void)
{
    int the_width;
    char the_buffer[100];
    int this_oldcolor;

    this_oldcolor = text_colour;
    strcpy(the_buffer, load_text(icon_label + 0x2580));
    the_width = text_width(the_buffer, 0) + 10;
    save_or_restore_area(icon_label_x, icon_label_y + 0x14, the_width + 2, 0x1e, 1);
    if (option(OPTION_VECTOR_UI) || option(OPTION_MODERN_HUD)) {
        hud_add_tooltip(hud_current_window_handle(), (int)icon_label_x, (int)icon_label_y + 0x14,
            the_width + 6, 0x12, the_buffer);
        show_area(icon_label_x, icon_label_y + 0x14, the_width, 0x14);
        icon_label_is_shown = 1;
        KillTimer(main_window, 0xc);
        return;
    }
    shade_area(icon_label_x, icon_label_y + 0x14, the_width, 0x12, 0);
    draw_bevel(icon_label_x, icon_label_y + 0x14, the_width + icon_label_x - 1, icon_label_y + 0x25, 10, 10,
        0);
    text_colour = 10;
    draw_text(the_buffer, icon_label_x + 5, icon_label_y + 0x16, 0);
    show_area(icon_label_x, icon_label_y + 0x14, the_width, 0x14);
    icon_label_is_shown = 1;
    KillTimer(main_window, 0xc);
}

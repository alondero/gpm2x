/* Replaces src/game/functions/draw_menu_titles.c.
 *
 * Changed: feeds the localized File/Options/Help titles to the reactive HD top bar
 * when OPTION_MODERN_HUD is enabled.
 */
#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "../hud_bridge.h"

extern char text_buffer[];
extern char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_menu_strip(void);
int sprintf();
int strcpy();

void draw_menu_titles(void)
{
    char text[200];
    char file_label[64], options_label[64], help_label[64];
    int the_old_colour;

    the_old_colour = (int)text_colour;
    draw_menu_strip();
    if (option(OPTION_MODERN_HUD)) {
        sprintf(file_label, "\\&%s", load_text(0x2522));
        sprintf(options_label, "\\&%s", load_text(0x2523));
        sprintf(help_label, "\\&%s", load_text(0x2524));
        hud_topbar_set_menu_titles(hud_main_window_handle(), file_label, options_label, help_label);
        text_colour = (unsigned char)the_old_colour;
        return;
    }
    text_colour = 10;
    sprintf(text, "\\&%s", load_text(0x2522));
    draw_text(text, 10, 4, 7);
    sprintf(text, "\\&%s", load_text(0x2523));
    draw_text(text, 0x32, 4, 7);
    sprintf(text, "\\&%s", load_text(0x2524));
    draw_text(text, 0x73, 4, 7);
    text_colour = (unsigned char)the_old_colour;
}

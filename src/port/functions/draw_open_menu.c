/* Replaces src/game/functions/draw_open_menu.c.
 *
 * Changed: draw_menu reads the text of the first line and goes on into those behind it. The compiler of 1994 put the
 * texts of a table next to each other; one of today may not. Here they are joined first, and also passed to the
 * reactive HD dropdown menu when OPTION_MODERN_HUD is enabled.
 */
#include <string.h>
#include "../hud_bridge.h"

extern char open_menu_number;
extern unsigned char *help_menu_lines[];
extern unsigned char *file_menu_lines[];
extern unsigned char *options_menu_lines[];
int draw_menu(int x, int y, int tiles, unsigned int lines, char *text);

/* The lines one behind the other, each ending in 0, as draw_menu reads them. */
static char *join_lines(unsigned char **lines)
{
    static char joined[400];
    char *end = joined;

    for (;; lines++) {
        size_t size = strlen((char *)*lines) + 1;

        if (size + 2 > (size_t)(joined + sizeof(joined) - end)) { /* room for the "@" that ends every menu */
            strcpy(end, "@");
            return joined;
        }
        memcpy(end, *lines, size);
        end += size;
        if (**lines == '@') {
            return joined;
        }
    }
}

void draw_open_menu(void)
{
    char *joined;

    switch ((int)open_menu_number) {
    case 1:
        joined = join_lines(file_menu_lines);
        if (option(OPTION_MODERN_HUD)) {
            hud_dropdown_open(hud_main_window_handle(), 1, joined);
        }
        draw_menu(7, 0x14, 7, 0xc, joined);
        break;
    case 2:
        joined = join_lines(options_menu_lines);
        if (option(OPTION_MODERN_HUD)) {
            hud_dropdown_open(hud_main_window_handle(), 2, joined);
        }
        draw_menu(0x28, 0x14, 10, 0xd, joined);
        break;
    case 3:
        joined = join_lines(help_menu_lines);
        if (option(OPTION_MODERN_HUD)) {
            hud_dropdown_open(hud_main_window_handle(), 3, joined);
        }
        draw_menu(0x6e, 0x14, 5, 7, joined);
        break;
    }
}

/* Replaces src/game/functions/draw_next_race_bar.c.
 *
 * Changed: feeds the "Next Race: <Track>" label to the reactive HD top bar when
 * OPTION_MODERN_HUD is enabled.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "track.h"
#include "../hud_bridge.h"

extern unsigned char text_buffer[];
extern char text_colour;
extern unsigned int app_instance;
extern unsigned char team_bar_shown;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_cash(int team);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_next_race_bar(unsigned int team, int flags)
{
    int saved_colour;
    int x;
    int this_header_x;
    int box_x_2;

    saved_colour = (int)text_colour;
    this_header_x = 0x140;
    box_x_2 = 0x1f4;
    if ((unsigned char)team_bar_shown != 0) {
        if (option(OPTION_MODERN_HUD)) {
            hud_topbar_set_next_race(hud_main_window_handle(), (const char *)load_text(0x12f6), current_track.name);
            draw_cash(team);
            text_colour = (char)saved_colour;
            if ((flags & 4) == 0) {
                show_area(box_x_2, 4, 0x8c, 0x14);
            }
            return;
        }
        text_colour = 10;
        x = draw_text(load_text(0x12f6), this_header_x, 4, 7);
        draw_text(current_track.name, x + 4, 4, 7);
        draw_cash(team);
        text_colour = (char)saved_colour;
        if ((flags & 4) == 0) {
            show_area(box_x_2, 4, 0x8c, 0x14);
        }
    }
}

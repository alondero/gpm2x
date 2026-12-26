/* Replaces src/game/functions/draw_cash.c.
 *
 * Changed: feeds the formatted cash string to the reactive HD top bar when
 * OPTION_MODERN_HUD is enabled.
 */
#include "team.h"
#include "../hud_bridge.h"

extern char currency_glyph;
void draw_money();
int format_money(char currency, char *text, char *prefix, unsigned int amount);

void draw_cash(int team)
{
    int x;
    char text[120];

    if (option(OPTION_MODERN_HUD)) {
        format_money(currency_glyph, text, "", teams[team].cash);
        hud_topbar_set_cash(hud_main_window_handle(), text);
        return;
    }
    x = 0x1f4;
    draw_money("", teams[team].cash, x, 4, 7);
}

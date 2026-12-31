/* Replaces src/game/functions/show_pit_board_panel.c.
 *
 * Changed: in the new interface the race goes on. The race screen shows the board in a corner for a few seconds
 * (src/ui/screens/race.c), unless the player turned the option pit_board_pause on. The caller goes on by itself when
 * this returns 0, as it always did for a car without a board. A network game keeps the original's pause.
 */
#include "network_state.h"
#include "window.h"
#include "../../platform/options.h"

extern int page_choice_1, main_window;
extern unsigned int panel_flags;
extern char graphics_buffer[];
int pit_board_is_wanted(int car);
int load_file(), hold_race_buttons(), close_notice(), push_window(), disable_race_menus(), hide_race_windows(), open_panel(),
    draw_pit_board_panel(), pit_board_panel_action(), add_panel_hotspot_key(), store_window(), show_panel(), pop_window(),
    send_wait();

int pit_board_car = -1; /* the last one that passed its board; the screen takes it back to -1 */

int show_pit_board_panel(int car)
{
    if (pit_board_is_wanted(car) == 0) {
        return 0;
    }
    if (option(OPTION_MODERN_UI) && !option(OPTION_PIT_BOARD_PAUSE) && network.mode == 0) {
        pit_board_car = car;
        return 0;
    }
    page_choice_1 = car;
    load_file("pgmfont.edy", graphics_buffer, 0x2e40);
    hold_race_buttons();
    close_notice();
    push_window(0);
    disable_race_menus();
    hide_race_windows();
    open_panel("", 0, 0, 1, draw_pit_board_panel, pit_board_panel_action);
    panel_flags |= 0x20;
    add_panel_hotspot_key(0, 0, 0, 0x280, 0x1cc, 0x400d);
    store_window(0, main_window);
    show_panel(0);
    pop_window();
    send_wait();
    return 1;
}

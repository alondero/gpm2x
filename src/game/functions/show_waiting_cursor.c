/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050ad10.

extern int panel_draw;
extern char ui_mode;
extern int waiting_cursor_shown;
int set_cursor();
int hold_input();
int stop_waiting_cursor();
int draw_driver_orders_panel();
int set_window_title();

void __stdcall show_waiting_cursor(int window, int message, int timer, int time)
{
    stop_waiting_cursor();
    waiting_cursor_shown = 1;
    if (ui_mode == 10 && panel_draw == (int)draw_driver_orders_panel) {
    } else {
        set_window_title(1);
        set_cursor(0x7f02);
        hold_input();
    }
}

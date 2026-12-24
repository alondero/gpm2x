/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00518af0.

int close_panel();
int push_window();
int pop_window();
int release_race_buttons();
int enable_race_menus();
int show_race_windows();
int car_out_panel_action();
int send_go_on();

void pit_board_panel_action()
{
    push_window(0);
    close_panel(0);
    pop_window();
    show_race_windows();
    enable_race_menus();
    send_go_on();
    release_race_buttons();
    car_out_panel_action();
}

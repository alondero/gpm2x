/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005184a0.

extern int page_choice_1;
extern int main_window;
extern int graphics_buffer;
extern int panel_flags;
void load_file();
void open_panel();
void add_panel_hotspot_key(int, int, int, int, int, int);
void show_panel();
void store_window();
void push_window();
void pop_window();
void close_notice();
int pit_board_is_wanted();
void hold_race_buttons();
void draw_pit_board_panel();
void pit_board_panel_action();
void disable_race_menus();
void hide_race_windows();
void send_wait();

int show_pit_board_panel(int mode)
{
    if (pit_board_is_wanted(mode) == 0) {
        return 0;
    }
    page_choice_1 = mode;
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

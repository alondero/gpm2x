/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ec330.

extern char roll_row;
extern int roll_y;
extern int graphics_buffer;
int load_file();
int no_key_action();
int start_page_timer();
int open_page();
int add_control();
int show_page();
int play_music();
int draw_drivers_roll_page();
int drivers_roll_page_action();
int sort_drivers_by_points();
int scroll_drivers_roll();

void show_drivers_roll_page()
{
    play_music(0x22, 0);
    sort_drivers_by_points();
    roll_row = 0;
    roll_y = 350;
    open_page(draw_drivers_roll_page, drivers_roll_page_action, no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
    load_file("resulcar.edy", graphics_buffer, 0xf230);
    start_page_timer(scroll_drivers_roll, 0xf);
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ebd80.

extern int graphics_buffer;
int load_file();
int no_key_action();
int open_page();
int add_control();
int show_page();
int draw_teams_podium_page();
int teams_podium_page_action();

void show_teams_podium_page()
{
    load_file("resulcar.edy", graphics_buffer, 0xf230);
    open_page(draw_teams_podium_page, teams_podium_page_action, no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}

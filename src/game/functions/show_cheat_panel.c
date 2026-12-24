/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040fc10.

int open_panel();
int add_panel_buttons();
int add_panel_control();
int show_panel();
int set_cheat_mode_label();
int cheat_panel_action();
int draw_cheat_panel();

void show_cheat_panel()
{
    open_panel("Game Testers' Cheat Box!", 0x1c0, 0xfc, 0, draw_cheat_panel, cheat_panel_action);
    add_panel_buttons(1);
    add_panel_control(0, "Develop Next Part", 0, 0x1e, 6, 0x72, 0xe, 0, 0x400);
    add_panel_control(0, "Develop All Parts", 0, 0x1e, 6, 0x66, 0xb, 0, 0x800);
    add_panel_control(0, "Build All Facilities", 0, 0x3c, 6, 0x61, 0x10, 0, 0x400);
    add_panel_control(0, "Unban all parts", 0, 0x3c, 6, 0x69, 0x11, 0, 0x800);
    add_panel_control(0, "", 0x14, 0x78, 2, 0x2b, 0xe, 0, 0x10);
    add_panel_control(0, "", 0x28, 0x78, 2, 0x2d, 0xe, 0, 8);
    add_panel_control(0, "Make Sponsors Like Me", 0, 0x5a, 6, 0x62, 1, 0, 0x400);
    add_panel_control(0, "Play All Waves", 0, 0x5a, 6, 0x65, 2, 0, 0x800);
    add_panel_control(0, "Improve Driver Aids", 0, 0x96, 6, 0x62, 1, 0, 0x400);
    add_panel_control(0, "Cheat Mode", 0, 0x96, 6, 0x65, 2, 0, 0x800);
    set_cheat_mode_label();
    show_panel(0);
}

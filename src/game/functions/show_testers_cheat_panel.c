/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00410200.

extern char unread_cheat_flag;
int open_panel();
int add_panel_buttons();
int add_panel_control();
int show_panel();
int cheat_panel_action();
int draw_cheat_panel();

void show_testers_cheat_panel()
{
    unread_cheat_flag = 0;
    open_panel("Game Testers' Cheat Box!", 0x1c0, 0x11c, 0, draw_cheat_panel, cheat_panel_action);
    add_panel_buttons(1);
    add_panel_control(0, "Game Without Rules", 0, 0x1e, 6, 0x72, 0, 0, 0x400);
    add_panel_control(0, "Build All Facilities", 0, 0x1e, 6, 0x66, 0, 0, 0x800);
    add_panel_control(0, "Inc All Driver Aids (you)", 0, 0x3c, 6, 0x61, 0, 0, 0x400);
    add_panel_control(0, "Inc All Driver Aids (all)", 0, 0x3c, 6, 0x69, 0, 0, 0x800);
    add_panel_control(0, "", 0x14, 0x5a, 2, 0x2b, 0xe, 0, 0x10);
    add_panel_control(0, "", 0x28, 0x5a, 2, 0x2d, 0xe, 0, 8);
    add_panel_control(0, "Bespoke Internals", 0, 0x78, 6, 0x62, 0, 0, 0x400);
    add_panel_control(0, "Bespoke Externals", 0, 0x78, 6, 0x65, 0, 0, 0x800);
    show_panel(0);
}

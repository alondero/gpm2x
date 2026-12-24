/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00449fb0.

extern int common_button_pictures;
extern int panel_y;
extern int control_pictures;
extern int panel_x;
extern int panel_large_pictures;
extern int add_panel_control();

void add_customise_buttons(int buttons)
{
    int the_panel_x;
    int the_panel_y;

    the_panel_x = panel_x;
    the_panel_y = panel_y;
    panel_x = 0;
    panel_y = 0;
    control_pictures = common_button_pictures;
    panel_large_pictures = control_pictures;
    if ((buttons & 1) != 0 || (buttons & 4) != 0) {
        add_panel_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    }
    if ((buttons & 2) != 0) {
        add_panel_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
        add_panel_control(0, "", 0x1f4, 0x199, 2, 0x401b, 1, 9, 0);
    }
    else {
        if ((buttons & 4) != 0) {
            add_panel_control(0, "", 0, 0, 2, 0x4025, 1, 0xd, 0);
            add_panel_control(0, "", 0, 0, 2, 0x4027, 1, 0xf, 0);
        }
        else {
            if ((buttons & 8) != 0) {
                add_panel_control(0, "", 0, 0, 2, 0x400d, 1, 5, 0);
            }
            else {
                if ((buttons & 0x10) != 0) {
                    add_panel_control(0, "", 0, 0, 2, 0x400d, 1, 5, 0);
                    add_panel_control(0, "", 0, 0, 2, 0x401b, 1, 9, 0);
                }
            }
        }
    }
    panel_x = the_panel_x;
    panel_y = the_panel_y;
}

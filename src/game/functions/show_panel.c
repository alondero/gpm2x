/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00406770.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int (*panel_draw)();
extern unsigned int panel_height;
extern unsigned char panel_title;
extern unsigned int panel_y;
extern unsigned int panel_width;
extern unsigned int panel_x;
extern unsigned char panel_flags;
extern unsigned char ui_mode;
extern int panel_control_count;
int draw_panel_box(int x, int y, int tiles_across, int tiles_down, unsigned int text);
int draw_panel_control(int control, unsigned char flags);
int run_page_timer(unsigned int flags);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void show_panel(int flags)
{
    int control;

    control = 0;
    ui_mode = 0xb;
    if (((panel_flags & 0x20) == 0x20) == 0) {
        draw_panel_box(panel_x, panel_y, panel_width >> 5, panel_height >> 5, &panel_title);
    }
    ui_mode = 10;
    (*panel_draw)();
    for (; control < panel_control_count; control = control + 1) {
        draw_panel_control(control, 4);
    }
    run_page_timer(5);
    if ((flags & 4) == 0) {
        refresh_area(0, 0, 0x280, 0x1cb);
    }
}

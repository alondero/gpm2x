/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00485690.

extern unsigned int panel_y;
extern unsigned int panel_x;
extern unsigned int main_window;
extern unsigned int panel_flags;
extern unsigned int shown_car;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int key);
int show_panel(unsigned char flags);
int draw_car_details_panel(void);
int car_details_panel_action(void);
int redraw_window(int window);
int find_window(int kind);
int store_window(int window, unsigned int handle);

void show_car_details_panel(unsigned int car)
{
    shown_car = car;
    open_panel("", 100, 0x32, 1, draw_car_details_panel, car_details_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_y = 0;
    panel_x = panel_y;
    add_panel_hotspot_key(0, 0, 0, 0x280, 0x1cc, 0x401b);
    add_panel_hotspot_key(0, 0, 0, 10, 10, 0x4026);
    add_panel_hotspot_key(0, 0, 0, 10, 10, 0x4028);
    add_panel_hotspot_key(0, 0, 0, 10, 10, 0x4027);
    add_panel_hotspot_key(0, 0, 0, 10, 10, 0x4025);
    show_panel(0);
    store_window(0, main_window);
    redraw_window(find_window(1));
}

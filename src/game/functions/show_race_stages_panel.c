/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040dad0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "settings.h"

extern unsigned char tick_cross_pictures;
extern int common_button_pictures;
extern unsigned char text_buffer[];
extern int control_pictures;
extern int app_instance;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int draw_race_stages_panel(void);
int race_stages_panel_action(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_race_stages_panel(void)
{

    int h;

    h = 0;
    disable_race_menus();
    hide_race_windows();
    control_pictures = common_button_pictures;
    load_file("tickcros.edy", &tick_cross_pictures, 0xdc0);
    open_panel(load_text(0x12a2), 0x1c0, 0x140, 0, draw_race_stages_panel, race_stages_panel_action);
    add_panel_buttons(1);
    for (; h < 5; h = h + 1) {
        add_panel_control(0, "", 0xb4, h * 0x30 + 0x1e, 0x3c, 0x6d, 0,
            (((int)(unsigned int)settings.stages_to_play >> (unsigned char)h & 1U) != 0 ? 3 : 1), 0);
    }
    show_panel(0);
}

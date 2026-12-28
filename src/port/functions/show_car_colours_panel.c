/* Replaces src/game/functions/show_car_colours_panel.c.
 *
 * Changed: with the option livery_editor, opens the livery editor (src/port/livery_editor.c) in place of the panel that
 * swaps liveries between teams. With the option off, or when the pictures of the game cannot be read, the panel of
 * 1996 is shown as it was.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"
#include "../../platform/options.h"
#include "../livery_editor.h"

extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int panel_x;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned int panel_control_count;
extern unsigned int panel_flags;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int load_backdrop(char *name, unsigned int flags);
int draw_car_colours_panel(void);
int car_colours_panel_action(void);
int disable_control(int control);

void show_car_colours_panel(void)
{
    int the_saved_x;
    int *out_2;
    int the_team;
    int this_limit;
    int the_saved_y;

    if (option(OPTION_LIVERY_EDITOR) && livery_editor_open()) {
        return;
    }
    the_team = 0;
    out_2 = (int *)scratch_buffer;
    this_limit = 3;
    for (; the_team < 0xd; the_team = the_team + 1) {
        *out_2 = (unsigned int)teams[the_team].livery;
        out_2 = out_2 + 1;
    }
    page_choice_2 = 0xffffffff;
    page_choice_3 = 0;
    load_backdrop("custom.pcx", 0x14);
    control_pictures = page_button_pictures;
    load_file("abort.edy", control_pictures, 0x3de0);
    load_file("resulcar.edy", graphics_buffer, 0xd200);
    open_panel(load_text(0x1270), 0x184, 0x100, 0, draw_car_colours_panel, car_colours_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags = panel_flags | 0x20;
    the_saved_x = panel_x;
    the_saved_y = panel_y;
    panel_y = 0;
    panel_x = panel_y;
    add_panel_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_panel_control(0, "", 500, 0x199, 2, 0x401b, 1, 3, 0);
    add_panel_control(0, "", 0x1ae, 0x199, 2, 0x61, 1, 5, 0);
    disable_control(panel_control_count - 1);
    panel_x = the_saved_x;
    panel_y = the_saved_y;
    the_team = 0;
    for (; the_team < 0xd; the_team = the_team + 1) {
        add_panel_area(the_team, 0x14, the_team * 0x1e + 0x41, 0x140, the_team * 0x1e + 0x5f);
    }
    show_panel(0);
}
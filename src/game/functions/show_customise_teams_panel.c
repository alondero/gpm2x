/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00443f50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned char new_game_is_open;
extern unsigned char team_names;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int page_button_pictures;
extern unsigned int panel_x;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned char * manager_names[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int load_backdrop(char *name, unsigned int flags);
int draw_customise_teams_panel(void);
int customise_teams_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
char * trim_name(char *name, char *trimmed);

void show_customise_teams_panel(void)
{
    int index_2;
    char the_text[32];
    int y;
    int right;
    int the_base;

    the_base = 0xea;
    load_file("minibutt.edy", page_button_pictures, 0x18a0);
    load_file("compicon.edy", graphics_buffer, 0xa000);
    load_file("logo_eng.edy", graphics_buffer + 0xa000, 0x1000);
    load_backdrop("custom.pcx", 0x14);
    open_panel(load_text(0x1234), 0x260, 0x165, 0, draw_customise_teams_panel, customise_teams_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(1);
    add_panel_area(6, 0x205, 0x5b, 0x224, the_base + 0x57);
    add_panel_area(7, 0x237, 0x5b, 0x256, the_base + 0x57);
    add_panel_area(8, 0x1d6, 0x5b, 0x1fe, the_base + 0x57);
    add_panel_area(9, 0x184, 0x5b, 0x1cc, the_base + 0x57);
    for (index_2 = 0; index_2 < 0xd; index_2 = index_2 + 1) {
        y = index_2 * 0x12 + 0x37;
        trim_name(&team_names + (unsigned int)teams[index_2].name * 0x14, the_text);
        add_panel_text_field(0x14, y, 0xd2, y + 0x10, 0, 9, the_text, 8);
        trim_name(manager_names[teams[index_2].manager], the_text
            );
        add_panel_text_field(0xe0, y, 0x168, y + 0x10, 0, 0x11, the_text, 8);
    }
    right = 0x1ce;
    if (new_game_is_open != 0) {
        add_panel_control(0, load_text(0x114f), right - 0x85, 0, 4, 0x73, 1, 0, 0x4000);
        add_panel_control(0, load_text(0x1150), right - 0x10a, 0, 4, 0x6c, 1, 0, 0x4000);
        add_panel_control(0, load_text(0x1235), right - 399, 0, 4, 0x73, 2, 0, 0x4000);
    }
    else {
        add_panel_control(1, load_text(0x1235), right - 0x10, 0, 4, 0x73, 1, 0, 0x4000);
    }
    show_panel(0);
}

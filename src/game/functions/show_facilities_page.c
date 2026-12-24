/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004601a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int graphics_buffer;
extern int control_count;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int draw_facilities_page(void);
int facilities_page_action(void);
int show_advice_panel(int advice);

void show_facilities_page(void)
{
    int facility_state;
    int the_facility;

    the_facility = 0;
    control_pictures = page_button_pictures;
    load_file("facility.edy", control_pictures, 0x5280);
    load_file("siteover.edy", graphics_buffer, 0xc60c);
    load_file("beingblt.edy", graphics_buffer + 0xc60c, 400);
    open_page(draw_facilities_page, facilities_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 5, 0x400d, 0, 1, 0);
    add_control(0, "", 0x168, 0x199, 5, 99, 0, 5, 0);
    add_control(0, "", 0x122, 0x199, 5, 0x73, 0, 7, 0);
    for (the_facility = 0; the_facility < 6; the_facility = the_facility + 1) {
        facility_state = teams[player_team].facility_state[the_facility];
        add_control(the_facility, "", 0xd2, the_facility * 0x14 + 0x5c, 1, 0, 0,
            (facility_state == 2 ? 2 : 0) + 0x59, 0x8000);
        if (facility_state == 1) {
            disable_control(control_count - 1);
        }
    }
    add_icon_bar();
    show_page(0);
    show_advice_panel(0x1d);
}

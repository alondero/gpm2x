/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00477b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern char seller_has_refused;
extern unsigned char unsaved_changes;
extern int common_button_pictures;
extern char text_buffer[];
extern int control_pictures;
extern short player_team;
extern int app_instance;
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int draw_research_menu_page(void);
int research_menu_page_action(void);

void show_research_menu_page(void)
{

    unsaved_changes = 1;
    teams[player_team].technology_enquiries++;
    seller_has_refused = 0;
    control_pictures = common_button_pictures;
    open_page(draw_research_menu_page, research_menu_page_action, no_key_action);
    add_control(0, load_text(0x19d2), 0x1e, 0x50, 5, 0x69, 5, 0, 0);
    add_control(1, load_text(0x19d3), 0x1e, 0x78, 5, 0x65, 5, 0, 0);
    add_control(2, load_text(0x19d7), 0x1e, 0xa0, 5, 0x61, 8, 0, 0);
    add_control(2, load_text(0x26bc), 0x1e, 200, 5, 0x61, 1, 0, 0);
    add_control(0, "", 0x23a, 0x199, 5, 0x400d, 1, 5, 0);
    show_page(0);
}

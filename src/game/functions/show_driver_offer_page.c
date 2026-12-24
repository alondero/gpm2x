/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00416f20.

#include "driver.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char unsaved_changes;
extern int letter_y;
extern int offer_control_count;
extern short player_team;
extern int page_subject;
extern int control_count;
int no_key_action(void);
int ignore_key(void);
int driver_will_not_talk(int team, int driver);
int draw_driver_offer_page(void);
int driver_offer_page_action(void);
int find_driver(unsigned int team, unsigned int seat);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int sprintf();

void show_driver_offer_page(void)
{
    int driver;
    char text [152];

    driver = find_driver((int)player_team, page_choice_2) - 1;
    letter_y = 0xf4;
    unsaved_changes = 1;
    if (page_context == 10) {
        open_page(draw_driver_offer_page, driver_offer_page_action, no_key_action);
    }
    else {
        open_page(draw_driver_offer_page, driver_offer_page_action, ignore_key);
    }
    if (driver < 0) {
        add_text_field(0x226, 0x104, 0x264, 0x114, 0, 8, "25000", 0x100);
        add_text_field(0x238, 0x11e, 0x264, 0x12e, 0, 2, "16", 0x100);
        add_text_field(0x21b, 0x138, 0x264, 0x148, 0, 8, "500", 0x100);
        add_text_field(0x21b, 0x14c, 0x264, 0x15c, 0, 8, "5000", 0x100);
    }
    else {
        sprintf(text, "%ld", drivers[driver].salary);
        add_text_field(0x226, 0x104, 0x264, 0x114, 0, 8, text, 0x100);
        sprintf(text, "%d", (unsigned int)drivers[driver].contract_races);
        add_text_field(0x238, 0x11e, 0x264, 0x12e, 0, 2, text, 0x100);
        sprintf(text, "%ld", drivers[driver].race_bonus);
        add_text_field(0x21b, 0x138, 0x264, 0x148, 0, 8, text, 0x100);
        sprintf(text, "%ld", drivers[driver].championship_bonus);
        add_text_field(0x21b, 0x14c, 0x264, 0x15c, 0, 8, text, 0x100);
    }
    if (drivers[page_choice_1].pays_to_drive != 0) {
        disable_control(control_count - 1);
        disable_control(control_count - 2);
    }
    add_control(0, "", 0x4e, 0x61, 1, 0, 0, 0, 0x20);
    disable_control(control_count - 1);
    add_control(2, "", 0x229, 0x195, 2, 0x401b, 0, 5, 0);
    if ((player_team == page_subject) && (page_choice_2 == 2)) {
        add_control(4, "", 0x1e3, 0x164, 2, 100, 0, 3, 0);
    }
    if (driver_will_not_talk((int)player_team, page_choice_1) != 0) {
        add_control(1, "", 0x1e3, 0x195, 2, 0x6f, 0, 7, 0);
    }
    page_choice_3 = page_choice_2;
    offer_control_count = control_count;
    show_page(0);
}

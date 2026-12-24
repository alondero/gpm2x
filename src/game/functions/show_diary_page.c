/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004de950.

#include "rules.h"

extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_diary_page(void);
int diary_page_action(void);

void show_diary_page(void)
{
    int i;
    unsigned int keys [17];

    i = 0;
    keys[0] = 0x31;
    keys[1] = 0x32;
    keys[2] = 0x33;
    keys[3] = 0x34;
    keys[4] = 0x35;
    keys[5] = 0x36;
    keys[6] = 0x37;
    keys[7] = 0x38;
    keys[8] = 0x39;
    keys[9] = 0x30;
    keys[10] = 0x71;
    keys[0xb] = 0x77;
    keys[0xc] = 0x65;
    keys[0xd] = 0x72;
    keys[0xe] = 0x74;
    keys[0xf] = 0x79;
    keys[0x10] = 0x75;
    control_pictures = page_button_pictures;
    open_page(draw_diary_page, diary_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (i = 0; i < (int)(unsigned int)rules.races_in_season; i = i + 1) {
        add_control((int)rules.season_tracks[i], "", 0x2a, i * 0x14 + 0x6c, 1,
            keys[i], 0, 0x55, 0x8000);
    }
    add_icon_bar();
    show_page(0);
}

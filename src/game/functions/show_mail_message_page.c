/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d7960.

#include "mail.h"

extern int page_choice_2;
extern int page_choice_3;
extern short player_team;
extern int control_count;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int add_icon_bar(void);
int draw_mail_message_page(void);
int mail_message_page_action(void);
int abs();

void show_mail_message_page(void)
{
    int x;

    x = 0x1ae;
    open_page(draw_mail_message_page, mail_message_page_action, ignore_key);
    add_control(1, "", 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
    add_control(2, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (page_choice_2 != 1) {
        add_control(3, "", 500, 0x199, 0, 0x4027, 0, 5, 0);
        add_control(4, "", 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        dim_control(control_count - 1, 0);
        x = x - 0x8c;
    }
    if ((abs((int)mail[player_team][page_choice_3].kind) == 4) && (mail[player_team][page_choice_3].values[0] == 0)) {
        add_control(5, "", 0x23a, 0x135, 0, 0x20, 0, 0xf, 0);
    }
    add_icon_bar();
    show_page(0);
}

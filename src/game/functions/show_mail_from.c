/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004de790.

extern unsigned char viewed_mail_message;
extern unsigned char viewed_mail_team;
extern unsigned int page_choice_3;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int draw_mail_from(void);
int mail_from_action(void);

void show_mail_from(unsigned char team, unsigned int message)
{
    viewed_mail_team = team;
    viewed_mail_message = (unsigned char)message;
    page_choice_3 = message;
    open_page(draw_mail_from, mail_from_action, ignore_key);
    add_control(1, "", 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
    add_control(2, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
}

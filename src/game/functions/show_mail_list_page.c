/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d7290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short mail_count[];
extern short player_team;
extern char letter_font;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int draw_mail_list_page(void);
int mail_list_page_action(void);
int move_or_drop_sponsor_offers(void);

void show_mail_list_page(void)
{
    int i;

    i = 1;
    load_file("handfont.edy", &letter_font, 0xe000);
    move_or_drop_sponsor_offers();
    open_page(draw_mail_list_page, mail_list_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (; i < 0xf; i = i + 1) {
        add_hotspot(0, 0x48, i * 0x10 + 0x50, 0x181, 0x10);
    }
    if (mail_count[player_team] == 0) {
        disable_control(1);
    }
    add_icon_bar();
    show_page(0);
}

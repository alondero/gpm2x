/* Replaces src/game/functions/show_link_play_panel.c.
 *
 * Changed: chooses a kind of connection that exists. Without a choice from an earlier game the original chooses the second
 * one, and gpm2x has only one. Then nothing set the size of the blocks of a file, and the host sent empty ones for ever.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "link_settings.h"

extern unsigned int link_service_count;
extern unsigned int page_choice_1;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_flags;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int key);
int show_panel(unsigned char flags);
char add_link_service();
int draw_link_play_panel(void);
int link_play_panel_action(void);
unsigned int tell_players_leaving(void);
int __stdcall DirectPlayEnumerateA_0053a048(int param_1, int param_2);

/* The kind of the last game, or the first one if there is none of that number. */
int existing_link_service(int wanted, int count)
{
    return wanted >= 0 && wanted < count ? wanted : 0;
}

void show_link_play_panel(void)
{
    int the_saved_e8eec;
    int the_center;
    int the_zero;
    int this_saved_be744;

    the_zero = 0;
    tell_players_leaving();
    page_choice_1 = link_settings.kind;
    control_pictures = page_button_pictures;
    load_file("callcanc.edy", control_pictures, 0x5280);
    open_panel(load_text(15000), 0x120, 0xe0, 0, draw_link_play_panel, link_play_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    the_center = (panel_width - 0xa0) >> 1;
    the_saved_e8eec = panel_x;
    this_saved_be744 = panel_y;
    panel_y = 0;
    panel_x = panel_y;
    add_panel_control(0, "", 0x23a, 0x199, 2, 0x401b, 1, 7, 0);
    add_panel_control(0, "", 500, 0x199, 2, 0x32, 0, 3, 0);
    add_panel_control(0, "", 0x1ae, 0x199, 2, 0x31, 0, 5, 0);
    panel_x = the_saved_e8eec;
    panel_y = this_saved_be744;
    add_panel_hotspot_key(10, 0, 0, 1, 1, 0x4009);
    add_panel_hotspot_key(10, 0, 0, 1, 1, 0x4009);
    link_service_count = 0;
    DirectPlayEnumerateA_0053a048((int)add_link_service, 0);
    page_choice_1 = existing_link_service(page_choice_1, link_service_count);
    show_panel(0);
}

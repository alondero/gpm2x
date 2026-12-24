/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042b4e0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "settings.h"

extern unsigned int advice_seen;
extern unsigned int advice_seen_2;
extern unsigned int advice_seen_3;
extern unsigned int advice_seen_4;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int load_menu_strip(void);
int load_icon_bar(void);
int place_main_buttons(int picture);
unsigned int load_mixer(void);
int load_car_pictures(void);
int strcpy();

void set_default_options(void)
{
    int i;
    unsigned int default_icons [10];

    i = 0;
    default_icons[0] = 0;
    default_icons[1] = 1;
    default_icons[2] = 2;
    default_icons[3] = 0xd;
    default_icons[4] = 0xe;
    default_icons[5] = 0xf;
    default_icons[6] = 0x1a;
    default_icons[7] = 0x1d;
    default_icons[8] = 0x23;
    default_icons[9] = 0x29;
    load_menu_strip();
    load_car_pictures();
    load_mixer();
    strcpy(settings.main_picture_file, "main3.pcx");
    settings.main_picture_number = 0;
    settings.game_options = 0;
    settings.stages_to_play = 0x3f;
    settings.game_options = settings.game_options & 0xfff7;
    settings.game_options = settings.game_options | 1;
    settings.game_options = settings.game_options & 0xfffd;
    settings.game_options = settings.game_options | 0x100;
    advice_seen = 0xffffffff;
    advice_seen_2 = 0xffffffff;
    advice_seen_3 = 0xffffffff;
    advice_seen_4 = 0xffffffff;
    place_main_buttons(0);
    load_icon_bar();
    for (i = 0; i < 0xc; i = i + 1) {
        settings.icon_bar_icons[i] = 0xfa;
    }
    for (i = 0; i < 10; i = i + 1) {
        settings.icon_bar_icons[i] = *(unsigned char *)(default_icons + i);
    }
    settings.toolbar_is_old_style = 1;
    load_file("scr_cfg.scg", &settings, 0x76);
}

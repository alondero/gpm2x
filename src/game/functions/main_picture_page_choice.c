/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00444df0.

#define WIN32_LEAN_AND_MEAN
#define _itoa _itoa_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _itoa
#undef strcat
#undef strcpy
#include "settings.h"

#define b (((unsigned int)(a) << 8) | (unsigned char)(b))

extern unsigned short kept_button_x[];
extern unsigned short kept_button_y[];
extern char main_picture_file_before;
extern char page_background;
extern int active_control;
extern int window_handle;
int show_main_page(void);
int place_main_buttons(int picture);
int show_page(unsigned int flags);
int activate_window(int window);
int close_window(int window);
int _itoa();
int strcat();
int strcpy();

void main_picture_page_choice(void)
{
    char text_9[52];
    char this_text[52];
    int this_loop;
    int the_coord;

    this_loop = 0;
    switch(active_control) {
    case 0:
        break;
    case 1:
        if (settings.main_picture_number >= 0x13) {
            settings.main_picture_number = 0;
        }
        else {
            settings.main_picture_number = 1 + settings.main_picture_number;
        }
        page_background = 0xff;
        if ((settings.main_picture_number < 0) || (0x13 < settings.main_picture_number)) {
            settings.main_picture_number = 0;
        }
        strcpy(this_text, "main");
        _itoa(settings.main_picture_number + 1, text_9, 10);
        strcat(this_text, text_9);
        strcat(this_text, ".pcx");
        strcpy(settings.main_picture_file, this_text);
        the_coord = window_handle;
        activate_window(0);
        show_page(0);
        break;
    case 8:
        for (this_loop = 0; this_loop < 0xb; this_loop = this_loop + 1) {
            settings.main_button_x[this_loop] = kept_button_x[this_loop * 2];
            settings.main_button_y[this_loop] = kept_button_y[this_loop * 2];
        }
        strcpy(settings.main_picture_file, &main_picture_file_before);
    case 7:
        close_window(1);
        show_main_page();
        break;
    default:
        place_main_buttons(active_control - 2);
        activate_window(0);
        show_page(0);
        break;
    }
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00451550.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"

extern unsigned int icon_label_x;
extern unsigned int icon_label_y;
extern unsigned int icon_label;
extern unsigned char text_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned int active_control;
extern unsigned int icon_label_is_shown;
int text_width(int text, unsigned int font);
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int strcpy();

void hide_control_label(void)
{
    int width;
    char text [100];

    if (icon_label_is_shown == 1) {
        strcpy(text, load_text(icon_label + 0x2580));
        width = text_width(text, 0) + 10;
        save_or_restore_area(icon_label_x, icon_label_y + 0x14, width + 2, 0x1e, 2);
        icon_label_is_shown = 0;
        show_area(icon_label_x, icon_label_y + 0x14, width + 2, 0x14);
        active_control = 9999;
    }
    KillTimer(main_window, 0xc);
}

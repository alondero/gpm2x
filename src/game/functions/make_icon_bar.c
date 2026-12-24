/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004508f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "settings.h"

extern unsigned char page_has_icon_bar;
extern int icon_label_x;
extern int icon_label_y;
extern int icon_at_mouse;
extern int icon_label;
extern int main_window;
extern int control_count;
extern int icon_label_is_shown;
extern int last_icon;
int add_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int control_under_mouse(void);
int clear_icon_bar(void);

void make_icon_bar(int y, int dimmed)
{
    int control;

    control = 0;
    page_has_icon_bar = 1;
    clear_icon_bar();
    if (settings.toolbar_is_old_style == 1) {
        while ((control < 10 && ((unsigned int)(unsigned char)settings.icon_bar_icons[control] != 0xfa))) {
            add_drag_hotspot((unsigned char)settings.icon_bar_icons[control] + 0xc9, control * 0x14, y, 0x14, 0x14);
            page_controls[control_count - 1].pressed_picture =
                (unsigned int)(unsigned char)settings.icon_bar_icons[control] * 2 + 1;
            page_controls[control_count - 1].picture =
                page_controls[control_count - 1].pressed_picture - 1;
            if (dimmed != 0) {
                page_controls[control_count - 1].flags =
                    page_controls[control_count - 1].flags | 2;
            }
            control = control + 1;
        }
        control = control_under_mouse();
        if ((control != 9999) && (200 < page_controls[control].value)) {
            icon_at_mouse = page_controls[control].value - 0xc9;
            icon_label = icon_at_mouse;
            last_icon = control;
            SetTimer(main_window, 0xc, 500, (TIMERPROC)0x0);
            icon_label_x = page_controls[control].left;
            icon_label_y = page_controls[control].top;
            icon_label_is_shown = 1;
        }
    }
}

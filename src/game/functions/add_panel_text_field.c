/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f4f0.

#include "text_field.h"
#include "control.h"

extern unsigned int panel_y;
extern unsigned char panel_text;
extern unsigned int panel_control_count;
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int draw_panel_text_field(int control, unsigned int length, unsigned int text, unsigned int flags);
int strcpy();

void add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x,
    char *text, unsigned int length)
{
    add_panel_hotspot(0, left, top, right - left, bottom - top);
    strcpy(&panel_text + (panel_control_count - 1) * 50, text);
    panel_controls[panel_control_count - 1].type = 3;
    panel_controls[panel_control_count - 1].text_x = text_x;
    panel_controls[panel_control_count - 1].pressed_picture = length;
    if (text_y == 0) {
        panel_controls[panel_control_count - 1].picture = top + 1;
    }
    else {
        panel_controls[panel_control_count - 1].picture = text_y;
    }
    panel_controls[panel_control_count - 1].picture =
        panel_controls[panel_control_count - 1].picture + panel_y;
    draw_panel_text_field(panel_control_count - 1, text_x, text, length);
    text_field.cursor = 0;
}

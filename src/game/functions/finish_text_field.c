/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00470270.

#include "text_field.h"

extern char text_field_text[52];
extern int (*page_handler)();
extern int (*panel_handler)();
extern char menu_mode;
extern char ui_mode;
extern int pressed_key;
extern int panel_control;
extern int active_control;
int draw_text_field(char *text, unsigned int flags);
int memmove();
int strcpy();
int strlen();

void finish_text_field(int result)
{
    int count;

    ui_mode = menu_mode;
    if ((result == 1) && (text_field_text[0] != 0)) {
        if ((text_field.flags & 8) != 0) {
            strcpy(text_field.target, text_field_text);
        }
        else {
            count = 0;
            while (((int)strlen(text_field_text) > count) && (text_field_text[count] != 0)) {
                if (text_field_text[count] == ',') {
                    memmove(text_field_text + count, &text_field_text[count + 1], strlen(&text_field_text[count + 1]) + 1);
                }
                else {
                    count = count + 1;
                }
            }
            strcpy(text_field.target, text_field_text);
        }
    }
    draw_text_field(text_field.target, text_field.flags | 2);
    pressed_key = 0;
    if (ui_mode == '\n') {
        if (panel_control == -1) {
            panel_control = text_field.control;
            (*panel_handler)();
            panel_control = 0xffffffff;
            (*panel_handler)();
        }
        else {
            panel_control = text_field.control;
            (*panel_handler)();
        }
    }
    else if (active_control == -1) {
        active_control = text_field.control;
        (*page_handler)();
        active_control = 0xffffffff;
        (*page_handler)();
    }
    else {
        active_control = text_field.control;
        (*page_handler)();
    }
    panel_control = 9999;
    active_control = 9999;
}

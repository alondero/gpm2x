/* Replaces src/game/functions/place_text_cursor.c.
 *
 * Changed: when hud.c draws the text of the field (OPTION_VECTOR_UI or OPTION_MODERN_FONTS), it also says which letter
 * was clicked, because its letters are not as wide as those of the original font.
 */
#include "text_field.h"
#include "../hud_bridge.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern char ui_mode;
extern int panel_control;
extern int mouse_y;
extern int active_control;
extern int page_handler;
extern int mouse_x;
extern int pressed_key;
extern int panel_handler;
extern char text_field_text[52];
extern int label_letter_width(char);
extern int panel_mouse_down();
extern int page_mouse_down();
extern int finish_text_field();
extern int draw_text_field();
extern int strlen();

void place_text_cursor(void)
{
    int text_field_text_x_k;
    int the_length;
    int letter;

    if (text_field.left <= mouse_x && text_field.right >= mouse_x && text_field.top <= mouse_y && text_field.bottom >= mouse_y) {
        the_length = strlen((int)text_field_text);
        text_field_text_x_k = text_field.text_x;
        letter = 0;
        text_field.cursor = 0;
        if (option(OPTION_VECTOR_UI) || option(OPTION_MODERN_FONTS)) {
            text_field.cursor = hud_field_letter_at(hud_current_window_handle(), text_field.left, text_field.right,
                text_field_text, text_field.text_x, mouse_x);
        }
        else {
            while (the_length-- >= 0 && text_field_text_x_k <= mouse_x) {
                text_field.cursor = letter;
                text_field_text_x_k += label_letter_width(text_field_text[letter++]);
            }
        }
        draw_text_field((int)text_field_text, text_field.flags | 7);
        text_field.is_fresh = 0;
    }
    else {
        if ((text_field.flags & 0x10) != 0) {
            pressed_key = 0;
            finish_text_field(1);
            if (ui_mode == 0xa) {
                if (panel_control != 0x270f) {
                    (*(int (*)())panel_handler)();
                    panel_control = 0x270f;
                }
                panel_mouse_down();
            }
            else {
                if (active_control != 0x270f) {
                    (*(int (*)())page_handler)();
                    active_control = 0x270f;
                }
                page_mouse_down();
            }
        }
    }
}

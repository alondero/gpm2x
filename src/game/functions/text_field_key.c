/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f960.


extern char text_field_text[52];
extern int pressed_key;
extern int panel_control;
extern int active_control;
extern int last_text_field;
extern int label_letter_width(char);
extern int text_width();
extern int finish_text_field();
extern int draw_text_field();
extern int play_system_sound();
__declspec(dllimport) int __stdcall GetKeyState(int);
extern int memset();
extern int strcat();
extern int strcpy();
extern int strlen();
extern int strncpy();
extern int tolower();

// Below the declarations, because above them it would change the operand order.
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
#include "text_field.h"

void text_field_key(void)
{
    int width;
    int this_width;
    int the_width;
    char the_text[52];
    char text[52];
    char new_text_2[50];
    char text_9[52];
    int flag_a;
    int result_a;
    char letter_2;

    flag_a = 0;
    letter_2 = *(char *)&pressed_key;
    result_a = 0;
    if (((short)GetKeyState(0x14) & 1) != 0) {
        flag_a = 1;
    }
    if (((short)GetKeyState(0x10) & 0x8000) != 0) {
        if (flag_a == 1) {
            flag_a = 0;
        }
        else {
            flag_a = 1;
        }
    }
    switch (pressed_key) {
    case 0x2d:
        text_field.overtype = 1 - text_field.overtype;
        break;
    case 0x25:
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            text_field.cursor = 0;
        }
        else {
            if ((unsigned int)text_field.cursor > 0) {
                text_field.cursor--;
            }
        }
        text_field.is_fresh = 0;
        break;
    case 0x27:
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            text_field.cursor = strlen((int)text_field_text);
        }
        else {
            if ((unsigned int)strlen((int)text_field_text) > text_field.cursor) {
                text_field.cursor++;
            }
        }
        text_field.is_fresh = 0;
        break;
    case 9:
        result_a = 1;
        last_text_field++;
        panel_control = -1;
        active_control = -1;
        break;
    case 0xd:
        result_a = 1;
        last_text_field = 0;
        break;
    case 0x1b:
        result_a = 2;
        last_text_field = 0;
        break;
    case 0x24:
        text_field.cursor = 0;
        text_field.is_fresh = 0;
        break;
    case 0x23:
        text_field.cursor = strlen((int)text_field_text);
        text_field.is_fresh = 0;
        break;
    case 8:
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            strcpy((int)text_9, (int)(text_field_text + text_field.cursor));
            strcpy((int)text_field_text, (int)text_9);
            text_field.cursor = 0;
        }
        else {
            if (text_field.cursor != 0) {
                memset((int)new_text_2, 0, 0x32);
                if ((unsigned int)text_field.cursor > 1) {
                    strncpy((int)new_text_2, (int)text_field_text, text_field.cursor - 1);
                }
                else {
                    new_text_2[0] = 0;
                }
                *(char *)((char *)((text + 0x33)) + text_field.cursor) = 0;
                strcat((int)new_text_2, (int)(text_field_text + text_field.cursor));
                strcpy((int)text_field_text, (int)new_text_2);
                text_field.cursor--;
            }
        }
        text_field.is_fresh = 0;
        break;
    case 0x2e:
        memset((int)text, 0, 0x32);
        if (((short)GetKeyState(0x11) & 0x8000) != 0) {
            text_field_text[text_field.cursor] = 0;
            break;
        }
        else {
            if (text_field.cursor != 0) {
                strncpy((int)text, (int)text_field_text, text_field.cursor);
                *(char *)(text + text_field.cursor) = 0;
            }
            else {
                *(char *)text = 0;
                *(char *)((text + 1)) = 0;
            }
        }
        if ((unsigned int)strlen((int)text_field_text) > text_field.cursor) {
            strcat((int)text, (int)(text_field_text + text_field.cursor + 1));
        }
        strcpy((int)text_field_text, (int)text);
        text_field.is_fresh = 0;
        break;
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
        pressed_key -= 0x30;
        break;
    }
    letter_2 = 0;
    if ((unsigned int)pressed_key >= 0x41 && (unsigned int)pressed_key <= 0x5a && (text_field.flags & 8) != 0) {
        if (flag_a == 0) {
            letter_2 = tolower(pressed_key);
        }
        else {
            letter_2 = *(char *)&pressed_key;
        }
    }
    else {
        if (((unsigned int)pressed_key >= 0x30 && (unsigned int)pressed_key <= 0x39) || pressed_key == 0xbc) {
            if (pressed_key == 0xbc) {
                letter_2 = 0x2c;
            }
            else {
                letter_2 = *(char *)&pressed_key;
            }
        }
        else {
            if (pressed_key == 0x20 && (text_field.flags & 8) != 0) {
                letter_2 = 0x20;
            }
        }
    }
    if (text_field.is_fresh == 0 && (unsigned int)strlen((int)text_field_text) >= text_field.length) {
        letter_2 = 0;
    }
    if (letter_2 != 0) {
        if (text_field.is_fresh == 1) {
            text_field_text[0] = 0;
            text_field.cursor = 0;
        }
        text_field.is_fresh = 0;
        if (text_field.overtype == 0) {
            if (label_letter_width(letter_2) + text_width((int)text_field_text, 0) + 0xa < text_field.right - text_field.left) {
                if (text_field.cursor != 0) {
                    strncpy((int)the_text, (int)text_field_text, text_field.cursor);
                }
                *(char *)(the_text + text_field.cursor) = letter_2;
                *(char *)((char *)((the_text + 1)) + text_field.cursor) = 0;
                strcat((int)the_text, (int)(text_field_text + text_field.cursor));
                strcpy((int)text_field_text, (int)the_text);
                text_field.cursor++;
            }
            else {
                play_system_sound("SystemExclamation");
            }
        }
        else {
            width = text_width((int)text_field_text, 0);
            this_width = label_letter_width(text_field_text[text_field.cursor]);
            the_width = label_letter_width(letter_2);
            if (text_field_text[text_field.cursor] == 0) {
                this_width = 0;
            }
            if (text_field.right - text_field.left > the_width + width + 0xa - this_width) {
                if ((unsigned int)(strlen((int)text_field_text) - 1) > text_field.cursor && strlen((int)text_field_text) != 0) {
                    if (text_field_text[text_field.cursor] == 0) {
                        text_field_text[text_field.cursor + 1] = 0;
                    }
                    text_field_text[text_field.cursor] = letter_2;
                    text_field.cursor++;
                }
                else {
                    if (text_field_text[text_field.cursor] == 0) {
                        text_field_text[text_field.cursor + 1] = 0;
                    }
                    text_field_text[text_field.cursor] = letter_2;
                    text_field.cursor++;
                }
            }
            else {
                play_system_sound("SystemExclamation");
            }
        }
    }
    if (result_a != 0) {
        finish_text_field(result_a);
    }
    else {
        draw_text_field((int)text_field_text, text_field.flags | 7);
    }
}

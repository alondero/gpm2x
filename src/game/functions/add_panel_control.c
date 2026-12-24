/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00405f00.

#include "control.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int panel_height;
extern int strcpy();
extern int panel_width;
extern int tolower();
extern char panel_text[];
extern int panel_control_count;
extern int label_letter_width(char);
extern int panel_x;
extern int panel_y;

void add_panel_control(int value, char *label, int x, int y, int tiles, int key, int key_position, int picture, int flags)
{
    int height;
    int middle_width;
    int this_underline_x;
    char *label_a;

    height = 0x1a;
    this_underline_x = 0;
    label_a = label;
    panel_controls[panel_control_count].tiles = tiles - 2;
    panel_controls[panel_control_count].value = value;
    panel_controls[panel_control_count].flags = 0;
    middle_width = tiles - 2 << 5;
    tiles <<= 5;
    panel_controls[panel_control_count].refresh_right = panel_controls[panel_control_count].left + tiles;
    if ((flags & 0x80) != 0) {
        x = 0x10;
    }
    else {
        if ((*(int *)((char *)&flags + 1) & 1) != 0) {
            x = panel_width - 0x50 - middle_width;
        }
        else {
            if ((*(int *)((char *)&flags + 1) & 2) != 0) {
                x = (unsigned int)(panel_width - 0x40 - middle_width) >> 1;
            }
            else {
                if ((*(int *)((char *)&flags + 1) & 0x10) != 0) {
                    x = (panel_width - 0x50 - middle_width) - 0x4a;
                }
                else {
                    if ((*(int *)((char *)&flags + 1) & 0x20) != 0) {
                        x = (panel_width - 0x50 - middle_width) - 0x94;
                    }
                    else {
                        if ((*(int *)((char *)&flags + 1) & 4) != 0) {
                            x = (unsigned int)(panel_width - tiles * 2) / 3;
                        }
                        else {
                            if ((*(int *)((char *)&flags + 1) & 8) != 0) {
                                x = (unsigned int)(panel_width - tiles * 2) / 3 * 2 + tiles;
                            }
                        }
                    }
                }
            }
        }
    }
    if ((*(int *)((char *)&flags + 1) & 0x40) != 0) {
        y = panel_height - 0x2d;
    }
    if ((flags & 4) != 0) {
        panel_controls[panel_control_count].type = 4;
    }
    else {
        if ((flags & 2) != 0) {
            panel_controls[panel_control_count].type = 2;
            tiles = 0x20;
        }
        else {
            if ((flags & 8) != 0) {
                panel_controls[panel_control_count].type = 8;
                tiles = 0x14;
                height = 0x14;
            }
            else {
                if ((flags & 0x10) != 0) {
                    panel_controls[panel_control_count].type = 0x10;
                    tiles = 0x14;
                    height = 0x14;
                }
                else {
                    if ((flags & 0x20) != 0) {
                        panel_controls[panel_control_count].type = 0x20;
                        tiles = 0x14;
                        height = 0x14;
                    }
                    else {
                        if ((flags & -0x8000) != 0) {
                            panel_controls[panel_control_count].type = -0x8000;
                            tiles = 0x14;
                            height = 0x14;
                        }
                        else {
                            panel_controls[panel_control_count].type = 1;
                        }
                    }
                }
            }
        }
    }
    panel_controls[panel_control_count].is_picture_button = picture;
    if (panel_controls[panel_control_count].is_picture_button != 0 && panel_controls[panel_control_count].type != -0x8000) {
        tiles = 0x3c;
        height = 0x2c;
    }
    if ((flags & 2) == 0) {
        panel_controls[panel_control_count].refresh_right = panel_controls[panel_control_count].left + tiles;
    }
    panel_controls[panel_control_count].left = x + panel_x;
    panel_controls[panel_control_count].top = y + panel_y;
    panel_controls[panel_control_count].right = panel_controls[panel_control_count].left + tiles;
    panel_controls[panel_control_count].bottom = panel_controls[panel_control_count].top + height;
    if (key != 0 && key_position != 0 && (*(int *)((char *)&key + 1) & 0x40) == 0) {
        key = tolower(label[key_position - 1]);
    }
    panel_controls[panel_control_count].key = key;
    panel_controls[panel_control_count].underline_width = 0;
    panel_controls[panel_control_count].underline_x = 0;
    this_underline_x = 0;
    if (label_a != 0) {
        while (*label_a != 0) {
            if (--key_position == 0) {
                panel_controls[panel_control_count].underline_width = label_letter_width(*label_a) - 1;
                panel_controls[panel_control_count].underline_x = this_underline_x;
            }
            this_underline_x += label_letter_width(*(char *)(label_a++));
        }
    }
    panel_controls[panel_control_count].text_x = panel_controls[panel_control_count].left + (tiles - this_underline_x >> 1);
    switch (panel_controls[panel_control_count].type) {
    case 1:
        panel_controls[panel_control_count].pressed_picture = 0xc;
        panel_controls[panel_control_count].picture = 9;
        break;
    case 2:
        panel_controls[panel_control_count].pressed_picture = 0x12;
        panel_controls[panel_control_count].picture = 0xf;
        break;
    case 8:
        panel_controls[panel_control_count].pressed_picture = 3;
        panel_controls[panel_control_count].picture = 2;
        break;
    case 0x10:
        panel_controls[panel_control_count].pressed_picture = 5;
        panel_controls[panel_control_count].picture = 4;
        break;
    case 0x20:
        panel_controls[panel_control_count].pressed_picture = 1;
        panel_controls[panel_control_count].picture = 0;
        break;
    }
    panel_controls[panel_control_count].is_picture_button = picture;
    if (panel_controls[panel_control_count].is_picture_button != 0) {
        if (panel_controls[panel_control_count].type == -0x8000) {
            panel_controls[panel_control_count].right = panel_controls[panel_control_count].left + 0x14;
            panel_controls[panel_control_count].bottom = panel_controls[panel_control_count].top + 0x14;
            panel_controls[panel_control_count].refresh_right = panel_controls[panel_control_count].left + 0x14;
        }
        else {
            panel_controls[panel_control_count].right = panel_controls[panel_control_count].left + 0x3c;
            panel_controls[panel_control_count].bottom = panel_controls[panel_control_count].top + 0x2c;
            panel_controls[panel_control_count].refresh_right = panel_controls[panel_control_count].left + 0x3c;
        }
        panel_controls[panel_control_count].pressed_picture = picture - 1;
        panel_controls[panel_control_count].picture = picture;
        panel_controls[panel_control_count].is_picture_button = 1;
    }
    strcpy((int)(panel_text + panel_control_count * 0x32), label);
    panel_control_count++;
}

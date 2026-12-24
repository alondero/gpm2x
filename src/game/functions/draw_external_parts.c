/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00454a30.

#include "chassis.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int scratch_buffer;
extern int load_file_block();
extern int draw_picture();
extern int show_area();
extern int fitted_part();
extern int copy_to_saved_screen();
extern int newest_part();
extern int sprintf();
extern int strcpy();

void draw_external_parts(int first, int last, int redraw)
{
    int unread_i;
    int i;
    int unread_n;
    int unread_8;
    int height_8;
    int right_3;
    int the_x;
    int unread_l;
    int unread_k;
    int unread_9;
    char name_a[20];
    int unread_width_2;
    int k;
    int j;
    int unread_m;
    int this_never_read;
    int part_k;
    int bottom_4;
    int unread_j;
    int the_y;
    int this_unread_n[4];
    int the_width;
    int this_unread_size;
    int unread_o;

    the_x = 0x280;
    right_3 = 0;
    the_y = 0x1e0;
    bottom_4 = 0;
    k = first;
    unread_l = 0x94;
    unread_k = 0x12c;
    unread_width_2 = 0x148;
    this_unread_size = 0x1cd;
    unread_o = 0xec;
    unread_n = 0x12c;
    unread_m = 0x6d;
    this_never_read = 0x96;
    this_unread_n[0] = 0x4d;
    this_unread_n[1] = 0x4e;
    this_unread_n[2] = 0x41;
    this_unread_n[3] = 0x41;
    unread_j = 0x49;
    unread_i = 0x2f;
    unread_9 = 0x40;
    unread_8 = 0x4b;
    for (; last >= k; k++) {
        if (page_context == 6) {
            part_k = newest_part(page_choice_1, k + 0xb);
        }
        else {
            part_k = fitted_part(page_choice_1, page_choice_2, k + 0xb, 0, 2);
        }
        sprintf((int)name_a, "extover%d.edy", k);
        switch (k) {
        case 1:
            i = 0x145;
            j = 0x92;
            the_width = 0x5d;
            height_8 = 0x4d;
            i = 0x1ba;
            j = 0x8c;
            break;
        case 7:
            part_k = fitted_part(page_choice_1, page_choice_2, 0xd, 0, 2);
            strcpy((int)name_a, "extover2.edy");
        case 2:
            if (chassis[page_choice_1][page_choice_2].part[18] == 1) {
                strcpy((int)name_a, "extovera.edy");
            }
            i = 0xf2;
            j = 0x11b;
            the_width = 0xb8;
            height_8 = 0x83;
            break;
        case 3:
            i = 0x1fb;
            j = 0x42;
            the_width = 0x6a;
            height_8 = 0x50;
            break;
        case 6:
            i = 0xf0;
            j = 0xd7;
            the_width = 0x99;
            height_8 = 0x61;
            i = 0x16f;
            j = 0xd1;
            break;
        default:
            i = 0;
            break;
        }
        if (i != 0) {
            load_file_block((int)name_a, scratch_buffer, (unsigned short)((height_8 & 0xffff) * (the_width & 0xffff)), part_k);
            draw_picture(0, i, j, the_width, height_8, scratch_buffer);
            the_x = the_x < i ? the_x : i;
            the_y = the_y < j ? the_y : j;
            right_3 = the_width + i > right_3 ? the_width + i : right_3;
            bottom_4 = height_8 + j > bottom_4 ? height_8 + j : bottom_4;
            copy_to_saved_screen(i, j, the_width, height_8);
        }
    }
    if (redraw != 0) {
        show_area(the_x, the_y, right_3 - the_x, bottom_4 - the_y);
    }
}

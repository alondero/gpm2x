/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045a680.

#include "rules.h"
#include "part.h"
#include "team.h"

extern short page_context;
extern int marked_part;
extern int page_choice_3;
extern char tick_cross_pictures[];
extern short player_team;
extern int graphics_buffer;
extern char team_bar_shown;
extern char part_shelf_y[];
extern int load_file();
extern int load_file_block();
extern int draw_bevel();
extern int draw_picture();
extern int draw_see_through_picture();
extern int load_backdrop();
extern int draw_part_shelf_message();
extern int sprintf();

void draw_part_shelf_panel(void)
{
    unsigned char *this_part_owned;
    unsigned char the_column_offsets[16];
    char other_name[52];
    unsigned char shelf_offsets[16];
    int top_k;
    int left_j;
    char unread[16];
    int the_shown_part;
    int part_n;
    int frame_colour;
    int shade_6;
    int flag_p;

    part_n = 0;
    flag_p = 0;
    this_part_owned = (unsigned char *)(teams[player_team].part_owned[page_choice_3]);
    unread[0] = 0;
    unread[1] = 0;
    unread[2] = 0;
    unread[3] = 0;
    unread[4] = 1;
    unread[5] = 1;
    unread[6] = 1;
    unread[7] = 1;
    unread[8] = 2;
    unread[9] = 2;
    unread[10] = 2;
    unread[11] = 2;
    unread[12] = 2;
    unread[13] = 2;
    unread[14] = 2;
    unread[15] = 2;
    the_column_offsets[0] = 3;
    the_column_offsets[1] = 3;
    the_column_offsets[2] = 3;
    the_column_offsets[3] = 3;
    the_column_offsets[4] = 4;
    the_column_offsets[5] = 4;
    the_column_offsets[6] = 4;
    the_column_offsets[7] = 4;
    the_column_offsets[8] = 4;
    the_column_offsets[9] = 4;
    the_column_offsets[10] = 4;
    the_column_offsets[11] = 4;
    the_column_offsets[12] = 4;
    the_column_offsets[13] = 4;
    the_column_offsets[14] = 4;
    the_column_offsets[15] = 4;
    shelf_offsets[0] = 4;
    shelf_offsets[1] = 4;
    shelf_offsets[2] = 4;
    shelf_offsets[3] = 4;
    shelf_offsets[4] = 5;
    shelf_offsets[5] = 5;
    shelf_offsets[6] = 5;
    shelf_offsets[7] = 5;
    shelf_offsets[8] = 6;
    shelf_offsets[9] = 6;
    shelf_offsets[10] = 6;
    shelf_offsets[11] = 6;
    shelf_offsets[12] = 6;
    shelf_offsets[13] = 6;
    shelf_offsets[14] = 6;
    shelf_offsets[15] = 6;
    load_backdrop("shelves.pcx", 0x34);
    if (page_context != 5 && page_context != 7) {
        team_bar_shown = 1;
    }
    sprintf((int)other_name, "part\\part%d.edy", page_choice_3);
    load_file((int)other_name, graphics_buffer, 0xa500);
    for (; part_n < 0x10; part_n++) {
        if (*this_part_owned >= 8) {
            the_shown_part = *this_part_owned - 8;
        }
        else {
            the_shown_part = *this_part_owned;
        }
        if (parts[(page_choice_3 << 4) + part_n].cost >= 0 && *this_part_owned != 0x10) {
            if (marked_part == part_n) {
                frame_colour = 0xb;
                shade_6 = 0;
            }
            else {
                frame_colour = 0xa;
                shade_6 = 0x700;
            }
            top_k = shelf_offsets[part_n] + ((int *)part_shelf_y)[part_n >> 2];
            left_j = the_column_offsets[part_n] + (part_n & 3) * 0x45 + 0xb6;
            draw_see_through_picture(the_shown_part * 2, left_j, top_k, 0x3c, 0x2c, graphics_buffer, shade_6);
            draw_bevel(left_j, top_k, left_j + 0x3c, top_k + 0x2c, frame_colour, frame_colour, 0);
        }
        this_part_owned++;
        if (*this_part_owned >= 8 && flag_p == 0) {
            load_file_block((int)other_name, graphics_buffer, 0xa500, 1);
            flag_p = 1;
        }
    }
    for (part_n = 0; part_n < 0x10; part_n++) {
        if (parts[(page_choice_3 << 4) + part_n].cost >= 0 && teams[player_team].part_owned[page_choice_3][part_n] != 0x10 && rules.newest_legal_part[page_choice_3] < part_n) {
            left_j = the_column_offsets[part_n] + (part_n & 3) * 0x45 + 0xb6;
            top_k = shelf_offsets[part_n] + ((int *)part_shelf_y)[part_n >> 2];
            draw_picture(2, left_j + 0xf, top_k + 9, 0x28, 0x24, (int)tick_cross_pictures);
        }
    }
    draw_part_shelf_message(0, 0);
}

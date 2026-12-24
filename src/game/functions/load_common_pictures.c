/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00403110.

extern int red_button_pictures;
extern int toolbar_menu_pictures;
extern int common_button_pictures;
extern int thin_font;
extern int big_font;
extern int font_15;
extern int panel_buttons_20;
extern int panel_buttons_16;
extern int panel_buttons_8;
extern int menu_box_tiles;
extern int panel_pictures;
extern int game_colours;
extern int regular_font;
extern int control_sheet_mono;
extern int control_sheet_colour;
extern int control_sheet_mono_2;
extern int control_sheet_colour_2;
extern int small_pictures;
extern int letter_font_2;
int load_file();

void load_common_pictures()
{
    load_file("gpm.pal", &game_colours, 0x300);
    load_file("menubox.edy", &menu_box_tiles, 0xc00);
    load_file("panel.edy", &panel_pictures, 0x5c00);
    load_file("panel8.edy", &panel_buttons_8, 0x480);
    load_file("panel16.edy", &panel_buttons_16, 0x600);
    load_file("panel20.edy", &panel_buttons_20, 0x960);
    load_file("thinfont.edy", thin_font, 0x6780);
    load_file("mini_std.edy", &small_pictures, 0x960);
    load_file("red_over.edy", &red_button_pictures, 0x14a0);
    load_file("genlarge.edy", common_button_pictures, 0xce40);
    load_file("fontgsm.edy", &regular_font, 0xe000);
    load_file("hexhots.edy", &toolbar_menu_pictures, 0x5400);
    load_file("mc_mono.edy", control_sheet_mono, 0xf04c);
    load_file("mc_color.edy", control_sheet_colour, 0xf04c);
    load_file("mc_mono2.edy", control_sheet_mono_2, 0xf04c);
    load_file("mc_colo2.edy", control_sheet_colour_2, 0xf04c);
    load_file("fontglg.edy", &big_font, 0xe000);
    load_file("font15.edy", &font_15, 0xe000);
    load_file("letter2.edy", &letter_font_2, 0xe000);
}

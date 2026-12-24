/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* What the player sets for all games: 0x76 bytes at virtual address 0x006b4700.
 *
 * set_default_options (0x0042b4e0) fills them and then loads scr_cfg.scg over them; shut_down (0x00401490) saves all
 * 0x76 bytes. The toolbar options page (0x0040f100) loads the file into a record of its own.
 */
#ifndef SETTINGS_H
#define SETTINGS_H

struct settings {
    char main_picture_file[14];         /* +0x00 backdrop of the main page */
    short main_picture_number;          /* +0x0e 0 to 0x13, main%d.pcx */
    short main_button_x[14];            /* +0x10 left edge of the main page buttons; the tenth is the icon bar */
    short main_button_y[14];            /* +0x2c top edge */
    unsigned char icon_bar_icons[12];   /* +0x48 icons the player has put on the icon bar, 0xfa for none */
    unsigned short game_options;        /* +0x54 one bit for each switch on the options panel; bit 0 is music */
    unsigned char stages_to_play;       /* +0x56 one bit for each stage on the CONFIGURE RACE panel */
    unsigned char toolbar_is_old_style; /* +0x57 */
    char unknown_58[30];                /* +0x58 saved with the rest */
};

extern struct settings settings;

#endif

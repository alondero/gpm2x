/* The livery editor: the panel that "Select Car Colours" opens with the option livery_editor (src/port/livery_editor.c). */
#ifndef GPM2X_LIVERY_EDITOR_H
#define GPM2X_LIVERY_EDITOR_H

/* What the controls of the panel stand for. */
#define LIVERY_EDITOR_OK 1
#define LIVERY_EDITOR_CANCEL 2
#define LIVERY_EDITOR_RESET 3
#define LIVERY_EDITOR_EXPORT 4
#define LIVERY_EDITOR_IMPORT 5
#define LIVERY_EDITOR_LAYOUT_PREV 6
#define LIVERY_EDITOR_LAYOUT_NEXT 7
#define LIVERY_EDITOR_PAGE_PREV 8
#define LIVERY_EDITOR_PAGE_NEXT 9
#define LIVERY_EDITOR_TEAM 0x100
#define LIVERY_EDITOR_GROUP 0x200
#define LIVERY_EDITOR_PRESET 0x300
#define LIVERY_EDITOR_PALETTE 0x400
#define LIVERY_EDITOR_SQUARE 0x401
#define LIVERY_EDITOR_HUE 0x402
#define LIVERY_EDITOR_PRESETS_PER_PAGE 5

/* Where the picker is, on the screen of 1996: the 16 by 16 colours of the game's pictures, the square of saturation
 * and value (64 by 64), and the strip of hues (16 by 64) beside it. The panel reads the mouse there. */
#define LIVERY_EDITOR_PALETTE_X 366
#define LIVERY_EDITOR_PALETTE_Y 278
#define LIVERY_EDITOR_PALETTE_CELL 5
#define LIVERY_EDITOR_SQUARE_X 452
#define LIVERY_EDITOR_SQUARE_Y 278
#define LIVERY_EDITOR_SQUARE_N 64
#define LIVERY_EDITOR_HUE_X 520
#define LIVERY_EDITOR_HUE_W 16

/* Opens the editor. 1 when it is on the screen; 0 when the pictures of the game cannot be read, and the panel of 1996
 * is to be shown instead. */
int livery_editor_open(void);
void draw_livery_editor(void);

/* What the editor is showing. */
int livery_editor_team(void);
int livery_editor_group(void);
int livery_editor_preset_page(void);
int livery_editor_hue(void);

#endif

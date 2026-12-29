/* High-resolution vector HUD, modern scalable fonts, reactive top bar, and vectorised UI compositor.
 *
 * The game still draws its 640x460 artwork (photographs, cars, tracks, golden emblems) into its WinG framebuffer.
 * When any of OPTION_MODERN_HUD, OPTION_MODERN_FONTS, or OPTION_VECTOR_UI is enabled, port hooks record vector
 * primitives (text, glass buttons, panels, bars, bevels, text fields, tooltips, top bar and dropdown menus) here.
 * view.c composites the scaled backdrop and renders all recorded vector primitives at the window's true physical
 * resolution into a 32-bit double buffer.
 */
#ifndef GPM2X_HUD_H
#define GPM2X_HUD_H

#include <windows.h>

/* Font identifiers match GPM2's draw_text() font codes plus special display styles. */
enum hud_font_style {
    HUD_FONT_REGULAR = 0,
    HUD_FONT_BOLD = 1,
    HUD_FONT_TITLE_ALT = 2,
    HUD_FONT_SHADOW = 3,
    HUD_FONT_HEADING_BOLD = 4,
    HUD_FONT_HEADING_SHADOW = 5,
    HUD_FONT_HEADING = 6,
    HUD_FONT_MENU = 7,
    HUD_FONT_LETTER_SMALL = 8,
    HUD_FONT_DISPLAY_MONO = 9,
    HUD_FONT_DISPLAY_COLOR = 10,
    HUD_FONT_OUTLINE = 11,
    HUD_FONT_LETTER = 20,
    HUD_FONT_CAPTION = 21 /* the word under an icon */
};

enum hud_topbar_mode {
    HUD_TOPBAR_NONE = 0,
    HUD_TOPBAR_MENU = 1,
    HUD_TOPBAR_TITLE = 2
};

enum hud_small_icon {
    HUD_ICON_RESET = 0,
    HUD_ICON_PLUS = 1,
    HUD_ICON_MINUS = 2
};

enum hud_bar_style {
    HUD_BAR_GRADIENT = 0,
    HUD_BAR_RANGE = 1,
    HUD_BAR_OFFER = 2
};

/* Reactive top bar layout in window client pixels. Exposed for hit-testing and unit tests. */
struct hud_topbar_layout {
    int visible;
    RECT bar;
    RECT menu_rect[3]; /* File, Options, Help */
    RECT center_rect;
    RECT cash_rect;
    int font_height;
    int show_menus;
    int show_center;
    int show_cash;
};

/* Hit-test result for the reactive top bar and its open dropdown menu. */
enum hud_hit_kind {
    HUD_HIT_NONE = 0,
    HUD_HIT_MENU_TITLE = 1, /* index = 1..3 (File, Options, Help) */
    HUD_HIT_MENU_ROW = 2,   /* index = 0..14 (row index in menu_lines) */
    HUD_HIT_BAR_EMPTY = 3,  /* on the top bar, not on a title */
    HUD_HIT_MENU_OUTSIDE = 4 /* dropdown is open and click is outside it */
};

struct hud_hit_result {
    enum hud_hit_kind kind;
    int index;
    int game_x;
    int game_y;
};

/* Palette tracking (called from wing.c). */
void hud_set_palette(UINT start, UINT entries, const RGBQUAD *colors);
COLORREF hud_palette_rgb(int index);

/* Window lifecycle & active surface tracking. */
void hud_close_window(HWND window);
void hud_clear(HWND window);
void hud_clear_rect(HWND window, int x, int y, int width, int height);
void hud_save_screen(HWND window);
void hud_restore_screen(HWND window);
void hud_restore_area(HWND window, int x, int y, int width, int height);
void hud_save_area(HWND window, int x, int y, int width, int height);
void hud_restore_saved_area(HWND window);
void hud_discard_saved_area(HWND window);

/* Top bar & dropdown menu state (main window). */
void hud_topbar_reset(HWND window);
void hud_topbar_set_strip(HWND window);
void hud_topbar_set_menu_titles(HWND window, const char *file_label, const char *options_label, const char *help_label);
void hud_topbar_set_title(HWND window, const char *title);
void hud_topbar_set_next_race(HWND window, const char *prefix, const char *track_name);
void hud_topbar_set_cash(HWND window, const char *cash_text);

void hud_dropdown_open(HWND window, int menu_number, const char *joined_lines);
void hud_dropdown_set_row_rect(HWND window, int row, int left, int top, int right, int bottom);
void hud_dropdown_set_highlight(HWND window, int row);
void hud_dropdown_close(HWND window);
int hud_dropdown_is_open(HWND window);

/* Vector primitive recorders (game coordinates 640x460, or child window coordinates). */
void hud_add_text(HWND window, const char *text, int x, int y, int orig_width, int font, int palette_colour,
                  int underline_index);
void hud_add_pitboard_text(HWND window, const char *text, int x, int y, int width, int height);
void hud_add_glass_button(HWND window, int x, int y, int width, int height, int pressed, int focused, int dimmed,
                          const char *label, int text_x, int text_y, int font, int underline_x, int underline_w,
                          int centered);
void hud_add_toggle_button(HWND window, int x, int y, int width, int height, int checked, int dimmed,
                           const char *label, int text_x, int text_y, int underline_x, int underline_w);
void hud_add_small_button(HWND window, int x, int y, int width, int height, int icon_kind, int pressed);
void hud_add_dropdown_button(HWND window, int x, int y, int width, int height, const char *label);
void hud_add_car_strip(HWND window, int x, int y, int width, int height);
void hud_add_picture_frame(HWND window, int x, int y, int width, int height, int pressed, int focused, int dimmed);
/* A star of a rating. The game's font has it as a letter: 0x80 a star, 0x81 half of one, 0x82 and 0x83 the same in gold. */
void hud_add_star(HWND window, int letter, int x, int y);

int hud_add_icon(HWND window, const unsigned char *pixels, int x, int y, int width, int height, int lit);
/* icon and plate: icons.h; state: 1 pressed, 2 lit */
/* A picture was drawn there into the page of 640 x 460 pixels: finds the symbols in it that gpm2x has icons for. */
void hud_add_page_icons(HWND window, const unsigned char *page, int x, int y, int width, int height);

int hud_add_known_icon(HWND window, int icon, int plate, const char *label, int x, int y, int width, int height, int state);
void hud_add_panel_box(HWND window, int x, int y, int width, int height, const char *title);
void hud_add_shaded_box(HWND window, int x, int y, int width, int height, int shade, int has_border,
                        int border_light_colour, int border_dark_colour);
/* The game drew into its page after the boxes, panels and icons recorded so far, so these pixels belong on top of them. `pixels`
 * holds `width` * `height` pixels of the page, each `step` bytes of a row `pitch` bytes long; a pixel whose bytes are all 0
 * was left alone. NULL stands for a solid rectangle. */
void hud_drawn_on_page(HWND window, int x, int y, int width, int height, const unsigned char *pixels, int pitch, int step);
/* The game drew a picture with holes (pixels that are 0) over the page, such as the shelves of the car parts. It hides
 * everything recorded so far, but not in its holes, and the top bar stays. A picture almost without holes is a new page. */
void hud_add_overlay(HWND window, int x, int y, int width, int height, const unsigned char *pixels, int pitch);
void hud_add_bevel(HWND window, int left, int top, int right, int bottom, int dark_colour, int light_colour, int inset);
void hud_add_text_field(HWND window, int left, int top, int right, int bottom, int inset, int has_border, int has_bg,
                        const char *text, int text_x, int text_y, int cursor); /* letters before the caret, -1: none */
/* The text and the caret alone, with modern_fonts, for a box that the game draws itself. */
void hud_add_field_text(HWND window, int left, int top, int right, int bottom, const char *text, int text_x, int text_y,
                        int cursor);
/* The letter of such a text at x, all in pixels of the page; the length of the text behind its end. */
int hud_field_letter_at(HWND window, int left, int right, const char *text, int text_x, int x);
void hud_add_stat_bar(HWND window, int x, int y, int width, int height, int fill_milli, int right_to_left, int style,
                      int colour1, int colour2, int has_frame, const char *label, int label_x, int label_y);
void hud_add_tooltip(HWND window, int x, int y, int width, int height, const char *text);
void hud_add_menu_row(HWND window, int x, int y, int width, int height, int selected);

/* Layout, hover, hit-testing, and rendering (called by view.c and tests). */
int hud_any_modern_option(void);
const char *hud_font_face(void); /* of buttons and texts */
void hud_topbar_compute_layout(const RECT *client, const RECT *shown, int mode, const char *titles[3],
                               const char *center_text, const char *cash_text, struct hud_topbar_layout *out);
int hud_set_hover_pos(HWND window, int client_x, int client_y, const RECT *client, const RECT *shown,
                      int game_width, int game_height);
int hud_clear_hover(HWND window);
int hud_hit_test(HWND window, int client_x, int client_y, const RECT *client, const RECT *shown,
                 struct hud_hit_result *out);
void hud_render(HWND window, HDC present_dc, DWORD *pixels, int client_w, int client_h,
                const RECT *shown, int game_w, int game_h, int is_main);
/* The same, but only inside part (client pixels), which must hold the bare picture of the game. The caller sets the
 * clipping of present_dc. */
void hud_render_part(HWND window, HDC present_dc, DWORD *pixels, int client_w, int client_h,
                     const RECT *shown, int game_w, int game_h, int is_main, const RECT *part);
/* Makes a part large enough for hud_render_part: the icon of a symbol in the page needs the bare page beside it as well, and
 * changes when that does. */
void hud_widen_part(HWND window, const RECT *shown, int game_w, int game_h, RECT *part);
/* Where the HUD differs from the last hud_mark_shown, as rectangles in client pixels. Returns how many, or -1 when the
 * whole window has to be drawn. */
int hud_changed_parts(HWND window, const RECT *shown, int game_w, int game_h, RECT *parts, int most);
void hud_mark_shown(HWND window);

#endif

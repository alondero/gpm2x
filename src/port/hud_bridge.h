/* Bridge between /Zp2-packed game replacement functions and the platform HUD module.
 * All arguments passed across the boundary are plain integers and C strings (no structs).
 */
#ifndef GPM2X_HUD_BRIDGE_H
#define GPM2X_HUD_BRIDGE_H

#include "../platform/options.h"

void *hud_current_window_handle(void);
void *hud_main_window_handle(void);

/* Plain-C declarations matching src/platform/hud.h without pulling windows.h into /Zp2 files. */
void hud_clear(void *window);
void hud_clear_rect(void *window, int x, int y, int width, int height);
void hud_save_screen(void *window);
void hud_restore_screen(void *window);
void hud_restore_area(void *window, int x, int y, int width, int height);
void hud_save_area(void *window, int x, int y, int width, int height);
void hud_restore_saved_area(void *window);
void hud_discard_saved_area(void *window);

void hud_topbar_reset(void *window);
void hud_topbar_set_strip(void *window);
void hud_topbar_set_menu_titles(void *window, const char *file_label, const char *options_label, const char *help_label);
void hud_topbar_set_title(void *window, const char *title);
void hud_topbar_set_next_race(void *window, const char *prefix, const char *track_name);
void hud_topbar_set_cash(void *window, const char *cash_text);

void hud_dropdown_open(void *window, int menu_number, const char *joined_lines);
void hud_dropdown_set_row_rect(void *window, int row, int left, int top, int right, int bottom);
void hud_dropdown_set_highlight(void *window, int row);
void hud_dropdown_close(void *window);

void hud_add_text(void *window, const char *text, int x, int y, int orig_width, int font, int palette_colour,
                  int underline_index);
void hud_add_pitboard_text(void *window, const char *text, int x, int y, int width, int height);
void hud_add_glass_button(void *window, int x, int y, int width, int height, int pressed, int focused, int dimmed,
                          const char *label, int text_x, int text_y, int font, int underline_x, int underline_w,
                          int centered);
void hud_add_toggle_button(void *window, int x, int y, int width, int height, int checked, int dimmed,
                           const char *label, int text_x, int text_y, int underline_x, int underline_w);
void hud_add_small_button(void *window, int x, int y, int width, int height, int icon_kind, int pressed);
void hud_add_dropdown_button(void *window, int x, int y, int width, int height, const char *label);
void hud_add_car_strip(void *window, int x, int y, int width, int height);
void hud_add_picture_frame(void *window, int x, int y, int width, int height, int pressed, int focused, int dimmed);
void hud_add_star(void *window, int letter, int x, int y);
int hud_add_icon(void *window, const unsigned char *pixels, int x, int y, int width, int height, int lit);
void hud_add_page_icons(void *window, const unsigned char *page, int x, int y, int width, int height);
void hud_add_panel_box(void *window, int x, int y, int width, int height, const char *title);
void hud_add_shaded_box(void *window, int x, int y, int width, int height, int shade, int has_border,
                        int border_light_colour, int border_dark_colour);
void hud_drawn_on_page(void *window, int x, int y, int width, int height, const unsigned char *pixels, int pitch,
                       int step);
int hud_any_modern_option(void);
void hud_add_overlay(void *window, int x, int y, int width, int height, const unsigned char *pixels, int pitch);
void hud_add_bevel(void *window, int left, int top, int right, int bottom, int dark_colour, int light_colour, int inset);
void hud_add_text_field(void *window, int left, int top, int right, int bottom, int inset, int has_border, int has_bg,
                        const char *text, int text_x, int text_y, int cursor);
void hud_add_field_text(void *window, int left, int top, int right, int bottom, const char *text, int text_x, int text_y,
                        int cursor);
int hud_field_letter_at(void *window, int left, int right, const char *text, int text_x, int x);
void hud_add_stat_bar(void *window, int x, int y, int width, int height, int fill_milli, int right_to_left, int style,
                      int colour1, int colour2, int has_frame, const char *label, int label_x, int label_y);
void hud_add_tooltip(void *window, int x, int y, int width, int height, const char *text);
void hud_add_menu_row(void *window, int x, int y, int width, int height, int selected);

void view_repaint(void *window);

#endif

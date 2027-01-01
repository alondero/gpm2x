/* The windows of the game on a screen of today. The game believes that its main window is 640 by 460 and that a race
 * window has the size it asked for; view.c shows the picture in whatever size the window really has.
 */
#ifndef GPM2X_VIEW_H
#define GPM2X_VIEW_H

#include <windows.h>

/* Window procedures of the two window classes. They call main_window_message and child_window_message of the game. */
LRESULT CALLBACK view_main_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
LRESULT CALLBACK view_child_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

/* Take over a window that was just made. kind is 0 for the main window, else windows[].kind. */
void view_open(HWND window, int kind, int width, int height);
/* After a change of an option of the display. */
void view_options_changed(void);
void view_toggle_full_screen(void);
void view_set_scale(int percent);
int view_scale(void); /* of the main window, in percent */
void view_repaint(HWND window);
HWND view_main_window(void);        /* NULL before it opens and after it closes */
void view_main_area(RECT *area);     /* the picture of the game in it, on the screen */

/* The modern interface (src/ui/stage.c), when it is there and switched on: it draws the inside of the main window and gets
 * the mouse and the keys before the game does. What the game draws itself is shown only where paint calls show_game: whole
 * is the place of all of it, in pixels of the window, and part is what may be seen. */
struct view_stage {
    int (*is_on)(void);
    void (*paint)(unsigned int *pixels, int width, int height, void (*show_game)(const RECT *whole, const RECT *part));
    int (*message)(UINT message, WPARAM wparam, LPARAM lparam); /* 1: dealt with */
    void (*touched)(void);                                      /* the game has drawn something */
};
void view_set_stage(const struct view_stage *stage);

/* What the game's own calls become (compat.h, wing.c). */
#ifndef GetClientRect /* with compat.h, windows.h has declared it under this name */
BOOL WINAPI view_GetClientRect(HWND window, RECT *area);
#endif
BOOL view_blit(HDC target, int x, int y, int width, int height, HDC source, int source_x, int source_y, int source_width,
               int source_height);

/* The bitmap of a page (create_memory_dc) is this wide, as the inside of the window was in 1996. The window here has two
 * columns more, which no page draws. view_clear_beside_page makes them black again after something wider, a film. */
#define VIEW_PAGE_WIDTH 638
void view_clear_beside_page(HDC target);

/* The arithmetic, for tests. */
void view_fit(int width, int height, const RECT *client, RECT *shown);
int view_to_game(int place, int start, int length, int game_length);
void view_keep_shape(RECT *window, int edge, int frame_width, int frame_height, int width, int height);
void view_snap(RECT *moving, const RECT *to, int distance);
DWORD view_test_present_pixel(HWND window, int x, int y);
const DWORD *view_test_present_bits(HWND window, int *width, int *height);
void view_test_show_part(HWND window, HDC target, int x, int y, int width, int height); /* without the modern HUD */
long long view_test_composed_pixels(void); /* by all windows since the start */

#endif

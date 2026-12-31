/* Buttons, lists and the other parts that screens of the modern interface are made of.
 *
 * A screen is a function that lays out and draws everything it has, each time from the start. It runs in two ways: to
 * draw, and, without drawing, to find out what the mouse or a key is for. A part returns 1 when the player used it, and
 * that happens only in the second way. What the screen then wants from the game it asks stage.h for, which does it after the
 * function has returned; so the game never changes under a screen that is half laid out.
 *
 * Parts need no names. What tells them apart is their place, so two of them must not have the same.
 */
#ifndef GPM2X_UI_KIT_H
#define GPM2X_UI_KIT_H

#include "canvas.h"

/* The design is made for this many units; a window of another shape has more in one direction, never less. */
#define UI_WIDTH 1360.0f
#define UI_HEIGHT 765.0f

struct theme {
    colour back, panel, raised, hover, line; /* from the darkest to the lightest surface */
    colour text, soft, faint;
    colour accent, on_accent;                /* the colour of the player's team, and a text on it */
    colour good, warn, bad, best, info;      /* best: the purple of a fastest lap */
};
extern struct theme theme;
void theme_set_accent(colour of);

enum button_kind { BUTTON_PLAIN, BUTTON_MAIN, BUTTON_QUIET, BUTTON_DANGER };

struct ui {
    float width, height;       /* of the window, in dp */
    float mouse_x, mouse_y;
    int is_input;              /* 1: the pass that finds out what was used */
    unsigned int now;          /* milliseconds */
    int wants_frame;           /* something moves: draw again soon */
};
extern struct ui ui;

/* The window (stage.c) and the tests call these; screens do not. */
typedef void ui_screen(void);
void ui_resize(int width, int height, float percent);
void ui_mouse_move(int x, int y, ui_screen *screen);
void ui_mouse_down(ui_screen *screen);
void ui_mouse_up(ui_screen *screen);
void ui_mouse_wheel(float lines, ui_screen *screen);
int ui_key_down(int key, int has_shift, ui_screen *screen); /* 1 when something used it */
void ui_letter(int letter, ui_screen *screen);
void ui_tick(ui_screen *screen); /* now and then while a button is held */
void ui_draw(unsigned int *pixels, int width, int height, ui_screen *screen);
void ui_forget(void);            /* another page: nothing is held, focused or scrolled any more */
int ui_is_held(void);
int ui_over_button(void);
unsigned int ui_state(void);     /* changes when another part is under the mouse, focused or held */

/* For parts of a screen's own */
int ui_press(struct area area);                     /* 1 when clicked; draws nothing */
int ui_repeat(struct area area);                    /* the same, again and again while it is held */
int ui_drag(struct area area, float *x, float *y);  /* 1 while it is held; the mouse, from 0 to 1 inside the area */
int ui_is_hot(void);                                /* the part before this call is under the mouse */
int ui_is_down(void);
int ui_has_focus(void);
int ui_key(int key);                                /* 1 when this key was pressed and no text field took it */
void ui_tip(const char *text);                      /* for the part before this call */
float ui_ease(unsigned int name, float target, float milliseconds); /* follows the target smoothly */
unsigned int ui_name(const void *of, int number);

/* Parts */
int ui_button(struct area area, enum button_kind kind, enum ui_icon icon, const char *label);
int ui_button_if(int is_enabled, struct area area, enum button_kind kind, enum ui_icon icon, const char *label);
int ui_icon_button(struct area area, enum ui_icon icon, const char *tip);
int ui_icon_button_if(int is_enabled, struct area area, enum ui_icon icon, const char *tip);
int ui_stepper(struct area area, const char *value, int can_lower, int can_raise); /* -1, 0 or 1 */
int ui_switch(struct area area, const char *label, int is_on);
int ui_tabs(struct area area, const char *const *labels, int count, int chosen); /* the one clicked, else -1 */
int ui_segments(struct area area, const char *const *labels, int count, int chosen); /* the same, for a choice in a card */
int ui_slider(struct area area, float *value);      /* 0 to 1; 1 while it is dragged */
int ui_set_slider(struct area area, float *value);  /* 1 once, when it is let go; until then value is only what to show */
int ui_text_field(struct area area, char *text, int size); /* 1 when the text has changed */
int ui_row(struct area area, int number, int is_chosen, int is_button); /* the surface of a line of a list */

struct area ui_card(struct area area, const char *title);              /* returns the room inside */
struct area ui_card_with(struct area area, const char *title, struct area *corner); /* corner: beside the title */
void ui_heading(struct area area, const char *text);
void ui_label(struct area area, const char *text);                     /* small, grey capitals */
void ui_stat(struct area area, const char *label, const char *value, const char *note, colour of);
void ui_pair(struct area area, const char *label, const char *value);  /* on one line, left and right */
void ui_bar(struct area area, float value, colour of);
void ui_bar_with_mark(struct area area, float value, float mark, colour of);
void ui_rating(struct area area, int value, int most);                 /* lit segments */
float ui_chip(float x, float y, const char *text, colour of);          /* returns its width */
void ui_columns(struct area area, const float *widths, int count, float gap, struct area *out); /* a width of 0 shares the rest */
void ui_empty(struct area area, enum ui_icon icon, const char *title, const char *text); /* in place of a list without entries */

/* A list that is longer than its room. Lays the content out in the area it returns, then ui_scroll_end. */
struct area ui_scroll(struct area area, float content_height);
void ui_scroll_top(struct area area);                  /* the list in this area begins again at its top */
void ui_scroll_end(void);
int ui_in_sight(struct area area);                  /* rows outside need not be drawn */

/* A card in front of the page. stage.c does not ask the page behind it for the mouse or keys. Returns the room inside a card in the middle. */
struct area ui_modal(float width, float height, const char *title);

#endif

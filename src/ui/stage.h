/* The inside of the main window in the modern interface: which screen is shown for the page of the game that is open, and
 * how a screen gets the game to do something.
 *
 * The game keeps opening its pages as in 1996. A screen is another view of such a page. What the player does goes to the
 * function that the page gave its buttons (page_handler), so nothing of the game's own rules is repeated here, and an
 * event, a question or a random number comes when it always came. A page without a screen is shown as it is.
 */
#ifndef GPM2X_UI_STAGE_H
#define GPM2X_UI_STAGE_H

#include <stddef.h>

#include "kit.h"

enum screen_kind {
    SCREEN_PAGE,  /* beside the navigation */
    SCREEN_EVENT, /* on its own, below a title: the game shows one after the other and the player goes on */
    SCREEN_WHOLE, /* draws the whole window */
    SCREEN_PANEL, /* a card in front of the page that opened it */
    SCREEN_EITHER /* SCREEN_PAGE when the page has the icon bar, else SCREEN_EVENT: the pits or the weeks after a race have it too */
};

struct screen {
    void (*game_page)();       /* what the game calls to draw its page or panel */
    enum screen_kind kind;
    void (*draw)(struct area area);
    const char *title;
    int icon;                  /* place in the navigation: the number icon_bar_choice has for it, or 0 */
};

/* Every file in screens/ has a list, ended by one without game_page; stage.c knows them. */
extern const struct screen start_screens[], home_screens[], people_screens[], driver_screens[], talk_screens[],
    money_screens[], car_screens[], factory_screens[], testing_screens[], race_screens[], result_screens[], history_screens[],
    weekend_screens[], office_screens[], sponsor_screens[], supplier_screens[], mail_screens[], livery_screens[];

/* What a screen can ask for. It happens after the screen has been laid out, and one thing at a time. */
void stage_press(int control);                /* the button with this place in page_controls or panel_controls */
void stage_press_value(int value);            /* the button that stands for this */
void stage_press_at(int control, float part); /* a place on it, from its left edge (0) to its right (1) */
void stage_press_point(int control, int x, int y); /* a place of the original's screen, for buttons that ask where the mouse is */
void stage_point_and_press(int control);      /* for buttons that take their number when the mouse arrives on them */
void stage_then(void);                        /* the next request is done after the last one, not in its place */
void stage_call(void (*function)(int), int value);
void stage_text(int control, const char *text); /* typed into a text field of the page */
/* For a function given to stage_call: at once, so that several can follow each other. */
void stage_press_now(int control, int x, int y);
void stage_do_wishes(void);                   /* for the tests: what the screens have asked for since the last time */
void stage_type_now(int control, const char *text);
/* Before what the functions above ask for, one after the other: several buttons for one click. A control is looked up when its turn comes, so it can
 * belong to a page or panel that the one before opens. What cannot be pressed then is left out. */
void stage_queue_press(int control);
void stage_queue_text(int control, const char *text);
int stage_control(int value);                 /* the place of the button that stands for this, or -1 */
int stage_can(int control);                   /* the page has it, and it is not dimmed */
int stage_can_value(int value);
const char *stage_field(int control);         /* the text that such a field has */

unsigned int stage_visit(void);               /* another number each time another page or panel opens */

/* A window of the interface itself, over all else; NULL closes it. */
void stage_show(ui_screen *screen);

/* The page as the game draws it, in this area. part: only this much of its 640 by 460 pixels. */
void stage_game_picture(struct area area, struct area part);

void stage_start(void);        /* before the window opens */
int stage_is_on(void);
const struct screen *stage_screen(void);  /* of the page that is open, or NULL */

/* shell.c */
struct area shell_frame(const struct screen *screen); /* navigation and title; returns the room for the page */
struct area shell_event_frame(const struct screen *screen);
void shell_continue(struct area *area, int control);  /* takes the foot of an event for the button that goes on */
void shell_game_menu(void);

#endif

/* What the pages about the car share: the car seen from above with its parts, the choice of a car and the work that the
 * mechanics have time for. */
#ifndef GPM2X_UI_GARAGE_H
#define GPM2X_UI_GARAGE_H

#include "game.h"
#include "stage.h"

#define KEY_ESCAPE 0x1B
#define KEY_ENTER 0x0D
#define NO_PART 16
#define PARTS_OF_BODY 11 /* components from here on are bodywork */
#define COMPONENTS 19

extern unsigned char part_count[];

int looked_at_team(void);      /* page_choice_1 and page_choice_2, or 0 when the page has another use for them */
int looked_at_seat(void);
int has_car(int team, int seat);
const char *component_text(int component);  /* 19 to 27: the driver aids */
const char *part_text(int component, int part);
int fitted_number(int team, int seat, int component);           /* the number of the part */
int shelf_place(int team, int component, int part);             /* where the team keeps it, or -1 */
int part_level(int team, int component, int place);             /* percent */
int fitted_level(int team, int seat, int component);
int better_place(int team, int seat, int component);            /* the best legal part in stock when it beats the fitted one, or -1 */
int is_component_banned(int team, int seat, int component);
int is_changeable(int team, int seat, int component);
int average_condition(int team, int seat);
int races_covered(int part);                                    /* laps of the next race that this fuel tank lasts */
colour condition_colour(int percent);
const char *condition_word(int percent);
const char *seat_text(int seat);                                /* Car 1, Car 2, Test car */

/* Draws the car in the area. Returns the component that was clicked, or -1. */
int car_plan(struct area area, int team, int seat, int is_body);
void plan_point_at(int component);                              /* a line of a list is under the mouse */
int plan_pointed_at(void);
void car_shape(struct area area, colour of);                    /* only the car, as an emblem */

/* The three cars as a choice; asks for the next car as often as it takes. */
void car_choice(struct area area, int next_control);
/* The time of the mechanics and a button to share it out. control: that opens the panel, or -1. */
void mechanics_meter(struct area area, int control);
struct area foot_of(struct area *area);                         /* room for buttons at the end of a page that is on its own */
int foot_button(struct area *foot, enum button_kind kind, enum ui_icon icon, const char *label); /* from the right */
void use_control(int control);                                  /* for a stage_call: what a click on it does */
int text_link(struct area area, const char *label);

#endif

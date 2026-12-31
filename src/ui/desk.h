/* Parts that the pages of the desk share, on top of kit.h and stage.h. */
#ifndef GPM2X_UI_DESK_H
#define GPM2X_UI_DESK_H

#include "kit.h"

int desk_link(struct area corner, const char *label);    /* a quiet way to another page, at the right of a card's title */
void desk_open(int icon);                                /* for stage_call: the page with this number in icon_bar_choice */
void desk_note(struct area area, enum ui_icon icon, colour of, const char *text); /* a remark in a box, in several lines */
float desk_note_height(float width, const char *text);

/* The heads of the columns that ui_columns gives; sides has a letter for each: l, c or r. */
void desk_head(const struct area *columns, const char *const *labels, int count, const char *sides);

/* As stage_can, but always of the page, also while a panel is in front of it. */
int desk_page_can(int control);

/* A number in a text field of the game's page or panel. Returns 1 when it is not empty. */
int desk_number_field(struct area area, int control, int size);
int desk_number(int control);
void desk_set_number(int control, int number);

/* The two buttons at the foot of a panel; Escape does the same as the quiet one. */
void desk_foot(struct area *area, int cancel, const char *cancel_label, int agree, enum ui_icon icon, const char *agree_label);

#endif

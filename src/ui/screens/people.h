/* What the screens about drivers, staff and results share. */
#ifndef GPM2X_UI_PEOPLE_H
#define GPM2X_UI_PEOPLE_H

#include "../canvas.h"

#define KEY_RETURN 0x0D
#define KEY_ESCAPE 0x1B
#define NO_CONTRACT 0x21  /* contracts[].person when nobody has signed */
#define ASSISTANT 0x20    /* the person the game makes up from the best assistant */
#define FREE_AGENT 14     /* drivers[].team */

struct person { /* the head of a department; the four jobs have two kinds of record */
    const char *name;
    int team, age, ability, morale, salary, length, left, race_bonus, title_bonus, commission;
    const short *assistants;     /* trainee first */
    const int *assistant_salary;
};

/* job: 0 designer, 1 engineer, 2 mechanic, 3 commercial manager; staff_kind less 4 */
struct person staff_person(int job, int index);
int job_now(void);
const char *job_name(int job);
const char *morale_word(int morale);
const char *ability_word(int ability);
int staff_talks_held(int job, int index);

const char *plain(const char *text);           /* a text of the game as one line */
const char *seat_name(int seat);
const char *absence_text(int driver);
const char *driver_team_text(int driver);
int next_driver(int team, int seat);           /* signed for the time after the contract of the one in the seat, or -1 */
int is_signed_elsewhere(int driver);

void draw_initials(struct area area, const char *name, colour of);
void draw_person_head(struct area area, const char *name, const char *text, colour of);
void draw_rating_line(struct area area, const char *label, int value, int most, const char *word);
int team_strip(struct area area, int team);    /* the teams side by side; the one clicked, or -1 */
int teams_between(int from, int to);           /* how many times "next team" goes from one to the other */
void event_continue(struct area *area, const char *label, int control); /* the button that ends a page of the evening after a race */
float scroll_bar(struct area area, float content); /* what ui_scroll will take from the width, for the heads above */
struct area dialog_buttons(struct area *inside); /* the strip at the bottom of a card in front of the page */

#endif

/* What the screens of the modern interface know of the game: its records, and small helpers that turn them into texts.
 *
 * Screens only read. What changes something goes through stage.h, which uses the page's own handler.
 * Windows headers stay out of the files that include this, because the game has functions with the same names.
 */
#ifndef GPM2X_UI_GAME_H
#define GPM2X_UI_GAME_H

#include "car.h"
#include "chassis.h"
#include "control.h"
#include "course.h"
#include "driver.h"
#include "engine.h"
#include "mail.h"
#include "news.h"
#include "part.h"
#include "rules.h"
#include "settings.h"
#include "sponsor.h"
#include "staff.h"
#include "supplier.h"
#include "team.h"
#include "track.h"
#include "window.h"

#include "canvas.h"

#define PLAYED_TEAMS 13
#define NOBODY 0xff

extern char ui_mode;                 /* 2 menu, 10 panel, 11 page, 12 text field */
extern int current_window;
extern int page_choice_1, page_choice_2, page_subject;
extern short page_context;
extern short player_team, race_index, current_year, track_number;
extern unsigned char season_number, session_type, race_speed;
extern unsigned short race_flags;
extern short focus_car, car_count, leader_lap;
extern short mail_count[];
extern short game_difficulty;
extern unsigned char staff_kind;
extern unsigned int control_count;
extern unsigned char page_has_icon_bar;
extern signed char target_weather;
extern char currency_glyph;
extern unsigned char *country_names[], *manager_names[], *rating_bars[], *ability_names[], *morale_names[];
extern char team_names[], manufacturer_names[], designer_names[], engineer_names[], mechanic_names[],
    commercial_manager_names[];

int find_designer(int team);         /* these return a place in the table plus one, or 0 */
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int find_driver(int team, int seat);
void icon_bar_choice(int icon);

/* Texts. Each result stays good for the next 63 calls. */
const char *txt(int number);         /* a text of the player's GPM2.EXE */
const char *form(const char *format, ...);
const char *money(int amount);
const char *short_money(int amount); /* 1.2m, 350k */
const char *grouped(int number);
const char *lap_text(int minutes, int seconds, int thousandths); /* 1:23.456, or a dash for 9999 */
const char *trimmed(const char *text); /* without spaces at the ends */
const char *team_text(int team);
const char *manager_text(int team);
const char *driver_text(int driver); /* index in drivers */
const char *country_text(int country);
const char *ordinal(int place);      /* 1 becomes 1st */
const char *weather_text(int weather);
enum ui_icon weather_icon(int weather);
int text_is(const char *a, const char *b);

int is_player(int team);
int is_in_championship(int team);
int teams_by_position(int *order);   /* of the constructors; returns how many */
int drivers_by_position(int *order);
int chief_of(int job, int team);      /* 0 designer, 1 engineer, 2 mechanic, 3 commercial manager; index in the table, or -1 */
const char *chief_text(int job, int team);  /* the name, or a dash */
int season_driver(int team, int seat);   /* index in drivers, or -1 */
colour livery_colour(int livery);
colour team_colour(int team);

#endif

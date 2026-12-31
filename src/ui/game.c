/* See game.h. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "game.h"

extern int app_instance;
int __stdcall original_LoadStringA(int instance, unsigned int number, char *text, int size);
char *driver_name(int driver);

#define TEXTS 64
#define TEXT_SIZE 320

static char *next_text(void)
{
    static char texts[TEXTS][TEXT_SIZE];
    static int next;

    next = (next + 1) % TEXTS;
    texts[next][0] = 0;
    return texts[next];
}

const char *txt(int number)
{
    char *text = next_text();

    original_LoadStringA(app_instance, number, text, 255);
    return text;
}

const char *form(const char *format, ...)
{
    char *text = next_text();
    va_list values;

    va_start(values, format);
    vsnprintf(text, TEXT_SIZE, format, values);
    va_end(values);
    return text;
}

const char *grouped(int number)
{
    char digits[16], *text = next_text();
    int length, i, at = 0;
    unsigned int size = number < 0 ? 0u - (unsigned int)number : (unsigned int)number;

    length = snprintf(digits, sizeof(digits), "%u", size);
    if (number < 0) {
        text[at++] = '-';
    }
    for (i = 0; i < length; i++) {
        if (i > 0 && (length - i) % 3 == 0) {
            text[at++] = ',';
        }
        text[at++] = digits[i];
    }
    text[at] = 0;
    return text;
}

/* The glyph of the game's own fonts is not that of Windows for every currency. */
static const char *currency(void)
{
    unsigned char glyph = (unsigned char)currency_glyph;

    return glyph == '$' ? "$" : glyph == 0xA3 || glyph == '#' || glyph == 0x9C ? "\xA3" : glyph == 0xA5 ? "\xA5" : "$";
}

const char *money(int amount)
{
    const char *digits = grouped(amount); /* with the sign, which belongs in front of the currency */

    return form("%s%s%s", amount < 0 ? "-" : "", currency(), amount < 0 ? digits + 1 : digits);
}

const char *short_money(int amount)
{
    const char *sign = amount < 0 ? "-" : "";
    double size = amount < 0 ? -(double)amount : amount;

    if (size >= 9995000) {
        return form("%s%s%.1fm", sign, currency(), size / 1e6);
    }
    if (size >= 1000000) {
        return form("%s%s%.2fm", sign, currency(), size / 1e6);
    }
    if (size >= 10000) {
        return form("%s%s%.0fk", sign, currency(), size / 1e3);
    }
    return money(amount);
}

const char *lap_text(int minutes, int seconds, int thousandths)
{
    return minutes >= 999 || minutes < 0 ? "\x97" : form("%d:%02d.%03d", minutes, seconds, thousandths);
}

const char *trimmed(const char *text)
{
    char *out = next_text();
    int length;

    while (*text == ' ') {
        text++;
    }
    snprintf(out, TEXT_SIZE, "%s", text);
    for (length = (int)strlen(out); length > 0 && out[length - 1] == ' '; length--) {
        out[length - 1] = 0;
    }
    return out;
}

const char *team_text(int team)
{
    return trimmed(team_names + teams[team].name * 0x14);
}

const char *manager_text(int team)
{
    return trimmed((const char *)manager_names[teams[team].manager]);
}

const char *driver_text(int driver)
{
    return driver < 0 || driver >= 78 ? "\x97" : trimmed(driver_name(driver));
}

const char *country_text(int country)
{
    return trimmed((const char *)country_names[country]);
}

const char *ordinal(int place)
{
    const char *end = place % 100 >= 11 && place % 100 <= 13 ? "th" : place % 10 == 1 ? "st" : place % 10 == 2 ? "nd"
                      : place % 10 == 3 ? "rd" : "th";

    return form("%d%s", place, end);
}

int text_is(const char *a, const char *b)
{
    return strcmp(a, b) == 0;
}

/* Who is who ------------------------------------------------------------------------------------------------------ */

int is_player(int team)
{
    return teams[team].control == 1;
}

int is_in_championship(int team)
{
    return team < PLAYED_TEAMS && teams[team].control != 2;
}

int teams_by_position(int *order)
{
    int count = 0, i, j, team;

    for (team = 0; team < PLAYED_TEAMS; team++) {
        if (is_in_championship(team)) {
            order[count++] = team;
        }
    }
    for (i = 1; i < count; i++) {
        team = order[i];
        for (j = i; j > 0 && teams[order[j - 1]].position > teams[team].position; j--) {
            order[j] = order[j - 1];
        }
        order[j] = team;
    }
    return count;
}

int season_driver(int team, int seat)
{
    return find_driver(team, seat) - 1;
}

/* Those who have a seat or a point. */
int drivers_by_position(int *order)
{
    int count = 0, i, j, driver;

    for (driver = 0; driver < 78; driver++) {
        if (!drivers[driver].retired && ((drivers[driver].team < PLAYED_TEAMS && drivers[driver].seat < 2
                                          && is_in_championship(drivers[driver].team)) || drivers[driver].season_points > 0)) {
            order[count++] = driver;
        }
    }
    for (i = 1; i < count; i++) {
        driver = order[i];
        for (j = i; j > 0 && drivers[order[j - 1]].position > drivers[driver].position; j--) {
            order[j] = order[j - 1];
        }
        order[j] = driver;
    }
    return count;
}

/* One colour that stands for each of the liveries of the game, all of them easy to tell apart on a dark map. */
colour livery_colour(int livery)
{
    static const colour colours[] = {0xFF3E9BF0, 0xFF2A55D6, 0xFFE5231B, 0xFFFF7A5C, 0xFF6E63FF, 0xFFF7B500, 0xFF1FA7B8,
                                     0xFFE9EDF3, 0xFFD2477F, 0xFF2FBF71, 0xFFF2E54B, 0xFF8FA6CC, 0xFFFF8A1F};

    return livery >= 0 && livery < (int)(sizeof(colours) / sizeof(colours[0])) ? colours[livery] : 0xFFB0B6C0;
}

colour team_colour(int team)
{
    return team >= 0 && team < 15 ? livery_colour(teams[team].livery) : 0xFFB0B6C0;
}

int chief_of(int job, int team)
{
    static const struct chief *const tables[] = {designers, engineers, mechanics};
    int i;

    for (i = 0; i < 32; i++) {
        if ((job == 3 ? commercial_managers[i].team : tables[job][i].team) == team) {
            return i;
        }
    }
    return -1;
}

const char *chief_text(int job, int team)
{
    static const char *const names[] = {designer_names, engineer_names, mechanic_names, commercial_manager_names};
    int chief = chief_of(job, team);

    if (chief < 0) {
        return "\x97";
    }
    return trimmed(names[job] + (job == 3 ? commercial_managers[chief].id : ((const struct chief *const[]){designers, engineers, mechanics})[job][chief].id) * 0x14);
}

const char *weather_text(int weather)
{
    static const char *const names[] = {"Sunny", "Cloudy", "Light rain", "Rain", "Storm"};

    return names[weather < 0 ? 0 : weather > 4 ? 4 : weather];
}

enum ui_icon weather_icon(int weather)
{
    static const enum ui_icon icons[] = {ICON_SUN, ICON_CLOUD, ICON_CLOUD_DRIZZLE, ICON_CLOUD_RAIN, ICON_CLOUD_LIGHTNING};

    return icons[weather < 0 ? 0 : weather > 4 ? 4 : weather];
}

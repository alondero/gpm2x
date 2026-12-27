/* The modern career beside the 1996 game. The game still plays from its own tables; this file reads them and keeps the
 * records of src/modern/model.h up to date: with numbers that stay, all seasons and every result. It never changes a table
 * and never rolls a random number. docs/MODERN.md says which side owns what.
 *
 * The tables have traps:
 * - The game moves drivers between places of its table, so a driver is known by the number of the name (id), not by the
 *   place. For a while, one driver can be in two places.
 * - Place 32 of the staff is used again for every invented person, so there the name counts as well.
 * - Teams change places too. own_number goes with them.
 * - finish_race already puts in the calendar and rules of the next season when the last race is over.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "../modern/random.h"
#include "../modern/save.h"
#include "../platform/options.h"
#include "career.h"
#include "chassis.h"
#include "driver.h"
#include "engine.h"
#include "rules.h"
#include "staff.h"
#include "team.h"
#include "track.h"

#define TEAMS 13
#define DRIVERS 78
#define STAFF 33
#define INVENTED_PERSON 32
#define MOST_ROUNDS 17
#define CAREER_SEASONS 10
#define NO_RESULT 0xff
#define DETAILED_SEASONS 20 /* the others keep calendar and standings */
#define ENGINE_START "GPM: v2.00"
#define ENGINE_END "GPM: Written by Steven Goodwin - (C) 1995 Edcom Ltd/Microprose" /* with its 0 */

#define FIND(table, type, member, value) ((struct type *)model_find(&career, table, offsetof(struct type, member), value))
#define FIND_TWO(table, type, member, value, member_2, value_2) \
    ((struct type *)model_find_two(&career, table, offsetof(struct type, member), value, offsetof(struct type, member_2), value_2))

extern char driver_names[], invented_names[], team_names[], engine_names[];
extern char designer_names[], engineer_names[], mechanic_names[], commercial_manager_names[];
extern char *manager_names[], *country_names[];
extern unsigned char season_number;
extern short race_index, points_for_place[];

static struct model career, opened;
static record_id team_ids[256]; /* by place in teams; places without a team are 0 */

struct model *career_model(void)
{
    return model_count(&career, TABLE_CAREER) ? &career : NULL;
}

void career_forget(void)
{
    model_free(&career);
}

/* The game's texts have one byte for each letter (Windows-1252, whose rare letters 0x80 to 0x9f become a question mark). */
static void take_text(char target[TEXT_SIZE], const char *text, int size)
{
    char whole[128];
    int i, length = 0;

    for (i = 0; i < size && text[i] != 0; i++) {
        unsigned char letter = (unsigned char)text[i];

        if (letter >= 0xa0) {
            whole[length++] = (char)(0xc0 | letter >> 6);
            whole[length++] = (char)(0x80 | (letter & 0x3f));
        } else {
            whole[length++] = letter < 0x20 || letter >= 0x7f ? '?' : (char)letter;
        }
    }
    while (length > 0 && whole[length - 1] == ' ') {
        length--;
    }
    whole[length] = 0;
    set_text(target, whole);
}

static void take_country(char target[TEXT_SIZE], int country)
{
    take_text(target, country >= 0 && country < 24 ? country_names[country] : "", 40);
}

static int time_of(int minutes, int seconds, int fraction)
{
    return minutes < 0 || minutes >= 9999 ? 0 : max(0, (minutes * 60 + seconds) * 1000 + fraction);
}

/* Between the last race and start_new_season. The first race has a result, but the next race is the first again. */
static int is_between_seasons(void)
{
    int i;

    for (i = 0; i < DRIVERS && race_index == 0; i++) {
        if (drivers[i].result[0] != NO_RESULT) {
            return 1;
        }
    }
    return 0;
}

/* Things that stay ----------------------------------------------------------------------------------------------- */

/* What is in use now, in the order in which files are looked for. Other packs than before are new records: a pack that is
 * gone takes its number with it. */
static void refresh_packs(void)
{
    static const struct pack_row empty = {0};
    static struct pack_row packs[251]; /* names has room for 250 folders */
    char names[500], *name;
    int count = 0, i, is_same;

    GetPrivateProfileStringA("mods", "folders", "", names, sizeof(names), settings_file());
    for (name = strtok(names, ","); name != NULL; name = strtok(NULL, ",")) {
        name += strspn(name, " ");
        if (name[0] != 0) {
            packs[count] = empty;
            take_text(packs[count++].name, name, TEXT_SIZE);
        }
    }
    packs[count] = empty;
    set_text(packs[count].name, "Grand Prix Manager 2");
    set_text(packs[count++].version, "1.02b");

    is_same = count == model_count(&career, TABLE_PACK);
    for (i = 0; i < count && is_same; i++) {
        const struct pack_row *old = model_at(&career, TABLE_PACK, i);

        is_same = strcmp(old->name, packs[i].name) == 0 && strcmp(old->version, packs[i].version) == 0;
    }
    if (is_same) {
        return;
    }
    while (model_count(&career, TABLE_PACK) > 0) {
        model_remove(&career, TABLE_PACK, ((struct pack_row *)model_at(&career, TABLE_PACK, 0))->id);
    }
    for (i = 0; i < count; i++) {
        struct pack_row *pack = model_add(&career, TABLE_PACK);

        packs[i].id = pack->id;
        *pack = packs[i];
    }
}

static void refresh_venues(void)
{
    int i, kind;

    for (i = 0; i < 20; i++) {
        const struct track *track = &tracks[i];
        struct venue_row *venue = FIND(TABLE_VENUE, venue_row, legacy_key, i + 1);

        if (venue == NULL) {
            venue = model_add(&career, TABLE_VENUE);
            venue->legacy_key = i + 1;
        }
        take_text(venue->name, track->name, sizeof(track->name));
        take_country(venue->country, track->country);
        venue->laps = track->laps;
        venue->lap_length = track->lap_length;
        for (kind = 0; kind < RECORD_KIND_COUNT; kind++) {
            int time = kind == RECORD_RACE_LAP
                ? time_of(track->lap_record_minutes, track->lap_record_seconds, track->lap_record_fraction)
                : time_of(track->qualifying_record_minutes, track->qualifying_record_seconds, track->qualifying_record_fraction);
            struct record_row *record = FIND_TWO(TABLE_RECORD, record_row, venue, venue->id, kind, kind);

            if (time == 0) {
                continue;
            }
            if (record == NULL) {
                record = model_add(&career, TABLE_RECORD);
                record->venue = venue->id;
                record->kind = kind;
            }
            record->time = time;
            take_text(record->holder, kind == RECORD_RACE_LAP ? track->lap_record_driver : track->qualifying_record_driver, 20);
        }
    }
}

static void refresh_teams(void)
{
    int i;

    memset(team_ids, 0, sizeof(team_ids));
    for (i = 0; i < TEAMS; i++) {
        int key = teams[i].own_number + 1;
        struct team_row *team = FIND(TABLE_TEAM, team_row, legacy_key, key);

        if (team == NULL) {
            team = model_add(&career, TABLE_TEAM);
            team->legacy_key = key;
        }
        take_text(team->name, team_names + teams[i].name * 20, 20);
        take_text(team->manager, teams[i].manager < 16 ? manager_names[teams[i].manager] : "", 20);
        team_ids[i] = team->id;
    }
}

/* A key is 1000 for each role, then the number of the name plus 1. */
static struct person_row *person_for(int role, int id, const char *name, int name_size)
{
    int key = role * 1000 + id + 1;
    struct person_row *person = FIND(TABLE_PERSON, person_row, legacy_key, key);
    char text[TEXT_SIZE];

    take_text(text, name, name_size);
    if (person != NULL && role != ROLE_DRIVER && id == INVENTED_PERSON && strcmp(person->name, text) != 0) {
        person->legacy_key = 0; /* somebody else has the place now */
        person->state = PERSON_RETIRED;
        person = NULL;
    }
    if (person == NULL) {
        person = model_add(&career, TABLE_PERSON);
        person->legacy_key = key;
        person->role = role;
    }
    set_text(person->name, text);
    return person;
}

static struct contract_row *contract_for(record_id person, record_id team)
{
    struct contract_row *contract = FIND_TWO(TABLE_CONTRACT, contract_row, person, person, team, team);

    if (contract == NULL) {
        contract = model_add(&career, TABLE_CONTRACT);
        contract->person = person;
        contract->team = team;
    }
    contract->is_running = 1;
    return contract;
}

static struct person_row *driver_person(int id) /* the number of the name, as history keeps it */
{
    const char *name;

    id = (unsigned char)id; /* driver_name takes numbers above 78 for invented names, from 255 down */
    name = id > 78 ? invented_names + min(255 - id, 49) * 20 : driver_names + id * 21;
    return person_for(ROLE_DRIVER, id, name, id > 78 ? 20 : 21);
}

/* The place that counts for the driver in this one: when the game has the same driver twice, the one with a team. */
static int is_main_place(int place)
{
    int i;

    for (i = 0; i < DRIVERS; i++) {
        if (i != place && drivers[i].id == drivers[place].id) {
            int has_team = team_ids[drivers[place].team] != 0, other_has_team = team_ids[drivers[i].team] != 0;

            if (other_has_team > has_team || (other_has_team == has_team && i < place)) {
                return 0;
            }
        }
    }
    return 1;
}

static void refresh_drivers(void)
{
    int i, k;

    for (i = 0; i < DRIVERS; i++) {
        const struct driver *source = &drivers[i];
        record_id team = team_ids[source->team];
        struct person_row *person;
        struct driver_row *driver;

        if (!is_main_place(i)) {
            continue;
        }
        person = driver_person(source->id);
        take_country(person->country, source->country);
        person->age = source->age;
        person->state = team != 0 ? PERSON_EMPLOYED : source->retired ? PERSON_RETIRED : PERSON_FREE;
        driver = FIND(TABLE_DRIVER, driver_row, person, person->id);
        if (driver == NULL) {
            driver = model_add(&career, TABLE_DRIVER);
            driver->person = person->id;
        }
        for (k = 0; k < SKILL_COUNT; k++) {
            driver->skills[k] = min(max((&source->character)[k], 0), 100);
        }
        driver->races = source->races;
        driver->wins = source->wins;
        driver->poles = source->poles;
        driver->fastest_laps = source->fastest_laps;
        driver->points = source->points;
        driver->championships = source->championships;
        if (team != 0) {
            struct contract_row *contract = contract_for(person->id, team);

            contract->seat = source->seat + 1;
            contract->races_left = source->contract_races_left;
            contract->salary = source->salary;
            contract->race_bonus = source->race_bonus;
            contract->championship_bonus = source->championship_bonus;
        }
    }
}

static void refresh_staff_member(int role, const char *names, int id, int place, int age, int ability, int contract_left,
                                 int salary, int race_bonus, int championship_bonus)
{
    record_id team = team_ids[(unsigned char)place];
    struct person_row *person;

    id = (unsigned char)id;
    if (id >= STAFF || (id == INVENTED_PERSON && names[id * 20] == 0)) {
        return;
    }
    person = person_for(role, id, names + id * 20, 20);
    if (team == 0 && FIND_TWO(TABLE_CONTRACT, contract_row, person, person->id, is_running, 1) != NULL) {
        return; /* the game has them in another place as well, where they have a team */
    }
    person->age = max(age, 0);
    person->ability = ability;
    person->state = team != 0 ? PERSON_EMPLOYED : PERSON_FREE;
    if (team != 0) {
        struct contract_row *contract = contract_for(person->id, team);

        contract->seasons_left = contract_left;
        contract->salary = salary;
        contract->race_bonus = race_bonus;
        contract->championship_bonus = championship_bonus;
    }
}

static void refresh_staff(void)
{
    int i;

#define TAKE(role, table, names) \
    refresh_staff_member(role, names, table[i].id, table[i].team, table[i].age, table[i].ability, table[i].contract_left, \
                         table[i].salary, table[i].race_bonus, table[i].championship_bonus)
    for (i = 0; i < STAFF; i++) {
        TAKE(ROLE_DESIGNER, designers, designer_names);
        TAKE(ROLE_ENGINEER, engineers, engineer_names);
        TAKE(ROLE_MECHANIC, mechanics, mechanic_names);
        TAKE(ROLE_COMMERCIAL_MANAGER, commercial_managers, commercial_manager_names);
    }
#undef TAKE
}

/* Seasons -------------------------------------------------------------------------------------------------------- */

static struct season_row *season_for(int number)
{
    struct season_row *season = FIND(TABLE_SEASON, season_row, number, number);

    if (season == NULL) {
        season = model_add(&career, TABLE_SEASON);
        season->number = number;
        season->year = 1995 + number;
    }
    return season;
}

static struct entry_row *entry_for(record_id season, record_id team)
{
    struct entry_row *entry = FIND_TWO(TABLE_ENTRY, entry_row, season, season, team, team);

    if (entry == NULL) {
        entry = model_add(&career, TABLE_ENTRY);
        entry->season = season;
        entry->team = team;
    }
    return entry;
}

static struct standing_row *standing_for(record_id season, record_id person)
{
    struct standing_row *standing = FIND_TWO(TABLE_STANDING, standing_row, season, season, person, person);

    if (standing == NULL) {
        standing = model_add(&career, TABLE_STANDING);
        standing->season = season;
        standing->person = person;
    }
    return standing;
}

/* Seasons from before the career had these records: the game keeps the teams and the drivers at their end. */
static void take_over_history(void)
{
    int number, i, seat;

    for (number = 1; number <= season_number && number <= CAREER_SEASONS; number++) {
        struct season_row *season = FIND(TABLE_SEASON, season_row, number, number);

        if (season != NULL) {
            season->progress = PROGRESS_FINISHED;
            continue;
        }
        season = season_for(number);
        season->progress = PROGRESS_FINISHED;
        season->is_summary = 1;
        for (i = 0; i < TEAMS; i++) {
            const struct season_result *result = &teams[i].history[number - 1];

            if (result->position < TEAMS) { /* 15 for a team that was not there */
                struct entry_row *entry = entry_for(season->id, team_ids[i]);

                entry->position = result->position + 1;
                entry->points = result->points;
                for (seat = 0; seat < 3; seat++) {
                    if (result->seats[seat].driver != 0xff) {
                        struct person_row *person = driver_person(result->seats[seat].driver);
                        struct standing_row *standing = standing_for(season->id, person->id);

                        standing->team = team_ids[i];
                        standing->position = result->seats[seat].position + 1;
                        standing->points = result->seats[seat].points;
                        standing->wins = max(result->seats[seat].wins, 0);
                    }
                }
            }
        }
    }
}

static struct event_row *event_for(record_id season, int round)
{
    struct event_row *event = FIND_TWO(TABLE_EVENT, event_row, season, season, round, round);

    if (event == NULL) {
        event = model_add(&career, TABLE_EVENT);
        event->season = season;
        event->round = round;
    }
    return event;
}

static record_id race_of(record_id event)
{
    struct session_row *session = FIND_TWO(TABLE_SESSION, session_row, event, event, kind, SESSION_RACE);

    if (session == NULL) {
        session = model_add(&career, TABLE_SESSION);
        session->event = event;
        session->kind = SESSION_RACE;
        session->part = 1;
    }
    session->progress = PROGRESS_FINISHED;
    return session->id;
}

static void refresh_calendar(const struct season_row *season)
{
    int round, i;

    for (round = 1; round <= min(rules.races_in_season, MOST_ROUNDS); round++) {
        struct event_row *event = event_for(season->id, round);
        struct venue_row *venue = FIND(TABLE_VENUE, venue_row, legacy_key, rules.season_tracks[round - 1] + 1);

        event->venue = venue ? venue->id : 0;
        event->progress = round <= race_index ? PROGRESS_FINISHED : PROGRESS_PLANNED;
    }
    for (i = model_count(&career, TABLE_EVENT) - 1; i >= 0; i--) { /* the player can make the calendar shorter */
        struct event_row *event = model_at(&career, TABLE_EVENT, i);

        if (event->season == season->id && event->round > rules.races_in_season
            && FIND(TABLE_SESSION, session_row, event, event->id) == NULL) {
            model_remove(&career, TABLE_EVENT, event->id);
        }
    }
}

static void refresh_results(const struct season_row *season, int rounds)
{
    int i, round;

    for (round = 1; round <= rounds; round++) {
        for (i = 0; i < DRIVERS; i++) {
            struct person_row *person;
            struct result_row *result;
            struct event_row *event;
            record_id race;

            if (drivers[i].result[round - 1] == NO_RESULT || !is_main_place(i)) {
                continue; /* not in the race, or did not finish it: the game does not keep which */
            }
            event = event_for(season->id, round);
            event->progress = PROGRESS_FINISHED;
            race = race_of(event->id);
            person = driver_person(drivers[i].id);
            result = FIND_TWO(TABLE_RESULT, result_row, session, race, person, person->id);
            if (result == NULL) {
                result = model_add(&career, TABLE_RESULT);
                result->session = race;
                result->person = person->id;
                result->team = team_ids[drivers[i].team]; /* it stays when the driver changes teams later */
            }
            result->position = drivers[i].result[round - 1] + 1;
            result->points = drivers[i].race_points[round - 1];
        }
    }
}

static void refresh_season(struct season_row *season)
{
    int has_raced = race_index > 0 || is_between_seasons(); /* before, everybody has position 0, which means first */
    int i, seat;

    for (i = 0; i < 22 && !is_between_seasons(); i++) {
        struct points_row *points = FIND_TWO(TABLE_POINTS, points_row, season, season->id, place, i + 1);

        if (points == NULL && points_for_place[i] != 0) {
            points = model_add(&career, TABLE_POINTS);
            points->season = season->id;
            points->place = i + 1;
        }
        if (points != NULL) {
            points->points = points_for_place[i];
        }
    }
    for (i = 0; i < TEAMS; i++) {
        const struct team *source = &teams[i];
        const struct engine *engine = &engines[source->engine & 15];
        struct account_row *account;
        struct entry_row *entry;

        if (source->control == 2) {
            continue; /* not in the championship; if it was at the start of the season, its entry stays */
        }
        entry = entry_for(season->id, team_ids[i]);
        entry->control = source->control == 0 ? CONTROL_COMPUTER : CONTROL_PLAYER; /* 5: a player whose career ended */
        entry->position = has_raced && source->position < TEAMS ? source->position + 1 : 0;
        entry->points = source->points;
        entry->wins = source->season_wins;
        entry->seconds = source->season_seconds;
        entry->thirds = source->season_thirds;
        take_text(entry->engine, engine_names + (engine->name & 15) * 20, 20);
        account = FIND_TWO(TABLE_ACCOUNT, account_row, season, season->id, team, team_ids[i]);
        if (account == NULL) {
            account = model_add(&career, TABLE_ACCOUNT);
            account->season = season->id;
            account->team = team_ids[i];
        }
        account->cash = (int)source->cash; /* the game compares it with 0 */
        account->loan = source->loan;
        account->debt = source->total_debt;
        for (seat = 0; seat < 3; seat++) {
            struct car_row *car = NULL;
            int k;

            if (chassis[i][seat].season_built < 0) {
                continue;
            }
            for (k = model_count(&career, TABLE_CAR) - 1; k >= 0 && car == NULL; k--) {
                struct car_row *old = model_at(&career, TABLE_CAR, k);

                if (old->season == season->id && old->team == team_ids[i] && old->seat == seat + 1) {
                    car = old;
                }
            }
            if (car == NULL) {
                car = model_add(&career, TABLE_CAR);
                car->season = season->id;
                car->team = team_ids[i];
                car->seat = seat + 1;
            }
            take_text(car->name, chassis[i][seat].name, sizeof(chassis[i][seat].name));
            car->first_season = chassis[i][seat].season_built + 1;
        }
    }
    for (i = 0; i < DRIVERS; i++) {
        record_id team = team_ids[drivers[i].team];
        struct person_row *person;
        struct standing_row *standing;

        if (!is_main_place(i)) {
            continue;
        }
        person = driver_person(drivers[i].id);
        standing = FIND_TWO(TABLE_STANDING, standing_row, season, season->id, person, person->id);
        if (standing == NULL && team == 0 && drivers[i].season_races == 0) {
            continue;
        }
        if (standing == NULL) {
            standing = standing_for(season->id, person->id);
        }
        if (team != 0) { /* else the last one stays */
            standing->team = team;
        }
        standing->position = has_raced && drivers[i].position < DRIVERS ? drivers[i].position + 1 : 0;
        standing->points = drivers[i].season_points;
        standing->wins = drivers[i].season_wins;
        standing->poles = drivers[i].season_poles;
        standing->races = drivers[i].season_races;
    }
}

/* All of it ------------------------------------------------------------------------------------------------------- */

static struct season_row *refresh(void)
{
    struct career_row *head = FIND(TABLE_CAREER, career_row, id, 1);
    int is_new = head == NULL, is_between = is_between_seasons(), i;
    struct season_row *season = NULL;

    if (is_new) {
        head = model_add(&career, TABLE_CAREER);
        head->planned_seasons = CAREER_SEASONS;
    }
    refresh_packs();
    refresh_venues();
    refresh_teams();
    for (i = 0; i < model_count(&career, TABLE_CONTRACT); i++) {
        ((struct contract_row *)model_at(&career, TABLE_CONTRACT, i))->is_running = 0; /* until somebody still has it */
    }
    refresh_drivers();
    refresh_staff();
    take_over_history();
    if (season_number >= CAREER_SEASONS) {
        head->phase = PHASE_ENDED;
    } else {
        season = season_for(season_number + 1);
        season->progress = PROGRESS_RUNNING;
        head->season = season->id;
        head->phase = is_between ? PHASE_BETWEEN_SEASONS : PHASE_SEASON;
        if (!is_between) {
            season->engine_capacity = max(rules.engine_capacity, 0) * 100;
            season->minimum_weight = max(rules.minimum_weight, 0);
            refresh_calendar(season);
        }
        refresh_results(season, is_between ? MOST_ROUNDS : min(race_index, MOST_ROUNDS));
        refresh_season(season);
    }
    if (is_new) { /* from the game's own dice, not from the clock: the same start always gives the same career */
        head->seed = (int64_t)model_digest(&career);
    }
    return season;
}

void career_refresh(void)
{
    if (option(OPTION_MODERN_CAREER)) {
        refresh();
    }
}

void career_close_season(void)
{
    struct season_row *season;

    if (option(OPTION_MODERN_CAREER) && (season = refresh()) != NULL) {
        season->progress = PROGRESS_FINISHED;
        model_summarise(&career, DETAILED_SEASONS);
    }
}

/* Saved games ----------------------------------------------------------------------------------------------------- */

static int is_engine_state(const struct bytes *engine)
{
    return engine->size > sizeof(ENGINE_START) + sizeof(ENGINE_END)
        && memcmp(engine->data, ENGINE_START, sizeof(ENGINE_START) - 1) == 0
        && memcmp(engine->data + engine->size - sizeof(ENGINE_END), ENGINE_END, sizeof(ENGINE_END)) == 0;
}

int career_save(const char *name, const char *engine_file, char *why)
{
    struct bytes engine = {0}, file = {0};
    int is_good;

    refresh();
    is_good = save_read_file(engine_file, &engine, why);
    if (is_good && !is_engine_state(&engine)) {
        snprintf(why, WHY_SIZE, "The state of the game was not written completely.");
        is_good = 0;
    }
    is_good = is_good && save_encode(&career, engine.data, engine.size, &file, why) && save_write_file(name, &file, why);
    bytes_free(&engine);
    bytes_free(&file);
    if (career.has_failed) { /* records may be missing: start again from the tables the next time */
        career_forget();
    }
    return is_good;
}

int career_open(const char *name, const char *engine_file, char *why)
{
    struct bytes engine = {0}, file = {0};
    FILE *output;
    int is_good;

    model_free(&opened);
    is_good = save_read_file(name, &file, why) && save_decode(file.data, file.size, &opened, &engine, why);
    if (is_good && !is_engine_state(&engine)) {
        snprintf(why, WHY_SIZE, "This saved game needs a newer version of gpm2x.");
        is_good = 0;
    }
    if (is_good) {
        output = fopen(engine_file, "wb");
        is_good = output != NULL && fwrite(engine.data, 1, engine.size, output) == engine.size;
        is_good = (output == NULL || fclose(output) == 0) && is_good;
        if (!is_good) {
            snprintf(why, WHY_SIZE, "The state of the game cannot be unpacked. Is the disk full?");
        }
    }
    bytes_free(&engine);
    bytes_free(&file);
    if (!is_good) {
        model_free(&opened);
    }
    return is_good;
}

void career_loaded(int is_modern)
{
    career_forget();
    if (is_modern) {
        career = opened;
        memset(&opened, 0, sizeof(opened));
    }
    career_refresh();
}

/* A career as tables of records. Every record has a number (id) that stays its own for the whole career and is never given
 * out again, and records point at each other by that number. 0 is nobody and nothing.
 *
 * model.c describes each member once, in a list of fields. Saving, checking, comparing and sending to other computers all
 * work from that list, so a new member needs a line there and nothing else. docs/MODERN.md has the rules for changes.
 */
#ifndef GPM2X_MODEL_H
#define GPM2X_MODEL_H

#include "bytes.h"

#pragma pack(push, 8) /* the files of the game are compiled with 2 (CMakeLists.txt) */

#define MODEL_SCHEMA 1     /* raised when an old program would misunderstand what a new one writes */
#define TEXT_SIZE 48       /* bytes of UTF-8 with the 0 at the end */

typedef uint32_t record_id;

enum table_kind {
    TABLE_CAREER, TABLE_PACK, TABLE_STREAM, TABLE_SEASON, TABLE_POINTS, TABLE_VENUE, TABLE_EVENT, TABLE_SESSION,
    TABLE_TEAM, TABLE_ENTRY, TABLE_ACCOUNT, TABLE_PERSON, TABLE_DRIVER, TABLE_CONTRACT, TABLE_CAR, TABLE_RESULT,
    TABLE_STANDING, TABLE_RECORD, TABLE_COUNT
};

/* The values are in saved games: new ones go to the end. */
enum phase { PHASE_SEASON, PHASE_BETWEEN_SEASONS, PHASE_ENDED, PHASE_COUNT };
enum progress { PROGRESS_PLANNED, PROGRESS_RUNNING, PROGRESS_FINISHED, PROGRESS_COUNT };
enum session_kind { SESSION_PRACTICE, SESSION_QUALIFYING, SESSION_WARM_UP, SESSION_RACE, SESSION_KIND_COUNT };
enum role { ROLE_DRIVER, ROLE_DESIGNER, ROLE_ENGINEER, ROLE_MECHANIC, ROLE_COMMERCIAL_MANAGER, ROLE_COUNT };
enum person_state { PERSON_FREE, PERSON_EMPLOYED, PERSON_RETIRED, PERSON_STATE_COUNT };
enum control_kind { CONTROL_COMPUTER, CONTROL_PLAYER, CONTROL_COUNT };
enum record_kind { RECORD_RACE_LAP, RECORD_QUALIFYING_LAP, RECORD_KIND_COUNT };
enum skill {
    SKILL_CHARACTER, SKILL_QUICKNESS, SKILL_RELIABILITY, SKILL_WET_WEATHER, SKILL_STAMINA, SKILL_INTELLIGENCE,
    SKILL_AMBITION, SKILL_LUCK, SKILL_LEADERSHIP, SKILL_EXPERIENCE, SKILL_OVERTAKING, SKILL_MORALE, SKILL_COUNT
};

/* Money is in whole dollars, times in thousandths of a second, distances in metres. legacy_key is the number of the same
 * thing in the tables of the 1996 game, plus 1. Only src/port/career.c uses it. */
struct career_row {                /* one record */
    record_id id, season;      /* the season that is being played */
    int32_t phase;
    int32_t planned_seasons;   /* 0: no end */
    int64_t seed;              /* every stream of random numbers starts from it */
};
struct pack_row {                  /* the names, pictures and rules that the career was played with */
    record_id id;
    char name[TEXT_SIZE], version[TEXT_SIZE];
    int64_t digest;            /* of its files; 0 when nobody worked it out */
};
struct stream_row {                /* random.h */
    record_id id;
    char name[TEXT_SIZE];
    int64_t state;
};
struct season_row {
    record_id id;
    int32_t number;            /* from 1 */
    int32_t year, progress;
    int32_t is_summary;        /* 1: the results of its sessions are gone, the standings stay */
    int32_t engine_capacity;   /* cubic centimetres */
    int32_t minimum_weight;    /* kg */
};
struct points_row {                /* championship points for a place in the race */
    record_id id, season;
    int32_t place, points;
};
struct venue_row {
    record_id id;
    int32_t legacy_key;
    char name[TEXT_SIZE], country[TEXT_SIZE];
    int32_t laps, lap_length;
};
struct event_row {
    record_id id, season, venue; /* the venue is 0 for a past race whose place is not known */
    int32_t round;             /* from 1 */
    int32_t progress;
};
struct session_row {
    record_id id, event;
    int32_t kind, part;        /* the part counts from 1, for formats with several sessions of a kind */
    int32_t progress;
};
struct team_row {
    record_id id;
    int32_t legacy_key;
    char name[TEXT_SIZE], manager[TEXT_SIZE];
};
struct entry_row {                 /* a team in a season */
    record_id id, season, team;
    int32_t control, position; /* position from 1; 0 is none */
    int32_t points, wins, seconds, thirds;
    char engine[TEXT_SIZE];
};
struct account_row {               /* the money of a team, as it stood last in a season */
    record_id id, season, team;
    int64_t cash, loan, debt;
};
struct person_row {
    record_id id;
    int32_t legacy_key;
    char name[TEXT_SIZE], country[TEXT_SIZE];
    int32_t role, state;
    int32_t age, ability;      /* the ability of staff, 0 to 9; drivers have skills */
};
struct driver_row {                /* what only drivers have; one record for each person who is one */
    record_id id, person;
    int32_t skills[SKILL_COUNT];
    int32_t races, wins, poles, fastest_laps, points, championships;
};
struct contract_row {
    record_id id, person, team;
    int32_t seat;              /* drivers: from 1 */
    int32_t is_running;        /* 0: it is over */
    int32_t races_left;        /* drivers */
    int32_t seasons_left;      /* staff */
    int64_t salary, race_bonus, championship_bonus;
};
struct car_row {
    record_id id, season, team;
    int32_t seat;
    char name[TEXT_SIZE];
    int32_t first_season;      /* the number of the season that it was built for */
};
struct result_row {
    record_id id, session, person, team;
    int32_t position, points;  /* position from 1 */
};
struct standing_row {              /* a driver in a season */
    record_id id, season, person, team;
    int32_t position, points, wins, poles, races;
};
struct record_row {
    record_id id, venue;
    int32_t kind, time;
    char holder[TEXT_SIZE];    /* a name, since many holders never drive in the career */
};

/* The records are in the order of their numbers and stay at their address until they are removed. */
struct model {
    struct {
        void **rows;
        int count, room;
        record_id next_id;
    } tables[TABLE_COUNT];
    int has_failed;            /* memory ran out; see model_add */
    int unknown_fields;        /* members that a newer program wrote and this one left out */
};

struct field {                 /* one member of a record */
    int tag;                   /* its number in saved games; never used again for another member */
    int kind;                  /* enum field_kind */
    size_t offset;
    int64_t lowest, highest;   /* for FIELD_REF: the table, and 1 if 0 is not allowed */
};
enum field_kind { FIELD_INT, FIELD_LONG, FIELD_REF, FIELD_TEXT };

void model_free(struct model *model);
/* An empty record with the next number. Never NULL: without memory it is a spare one and has_failed is set. */
void *model_add(struct model *model, enum table_kind table);
void model_remove(struct model *model, enum table_kind table, record_id id);
int model_count(const struct model *model, enum table_kind table);
void *model_at(const struct model *model, enum table_kind table, int index);
void *model_get(const struct model *model, enum table_kind table, record_id id); /* NULL if there is none */
/* The newest record with these values in one or two members of 32 bits, which offsetof names; NULL if there is none. */
void *model_find(const struct model *model, enum table_kind table, size_t member, uint32_t value);
void *model_find_two(const struct model *model, enum table_kind table, size_t member, uint32_t value, size_t member_2,
                     uint32_t value_2);
/* Cuts at a whole letter and clears the rest, so that equal texts are equal bytes. */
void set_text(char target[TEXT_SIZE], const char *text);

const char *table_tag(enum table_kind table); /* four letters */
int model_check(const struct model *model, char *why, size_t size); /* 1: ranges, texts and references are all right */
void model_write_table(const struct model *model, enum table_kind table, struct bytes *bytes);
int model_read_table(struct model *model, enum table_kind table, struct reader reader); /* into an empty table */
void model_write(const struct model *model, struct bytes *bytes); /* all tables */
int model_read(struct model *model, struct reader reader);
uint64_t model_digest(const struct model *model);
/* What turns one model into the other: the records that are new, changed or gone. apply gives 0 for damaged changes, and
 * then the model may have some of them. */
void model_write_changes(const struct model *before, const struct model *after, struct bytes *bytes);
int model_apply_changes(struct model *model, struct reader reader);
/* Throws the results of sessions away for all but the newest finished seasons. Standings and calendars stay. */
void model_summarise(struct model *model, int seasons_to_keep);

#pragma pack(pop)

#endif

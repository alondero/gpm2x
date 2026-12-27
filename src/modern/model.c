#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "model.h"

#define MOST_ROWS 1000000 /* in one table: a damaged file cannot ask for more */

#define MEMBER(kind, tag, type, name, low, high) {tag, kind, offsetof(struct type##_row, name), low, high}
#define NUMBER(tag, type, name, low, high) MEMBER(FIELD_INT, tag, type, name, low, high)
#define ANY(tag, type, name) MEMBER(FIELD_INT, tag, type, name, INT32_MIN, INT32_MAX)
#define COUNT(tag, type, name) MEMBER(FIELD_INT, tag, type, name, 0, INT32_MAX)
#define SWITCH(tag, type, name) MEMBER(FIELD_INT, tag, type, name, 0, 1)
#define LONG(tag, type, name) MEMBER(FIELD_LONG, tag, type, name, INT64_MIN, INT64_MAX)
#define TEXT(tag, type, name) MEMBER(FIELD_TEXT, tag, type, name, 0, 0)
#define TO(tag, type, name, table) MEMBER(FIELD_REF, tag, type, name, table, 1)
#define MAYBE_TO(tag, type, name, table) MEMBER(FIELD_REF, tag, type, name, table, 0)
#define SKILL(tag, number) MEMBER(FIELD_INT, tag, driver, skills[number], 0, 100)

/* Tags are in saved games: keep them rising in each list, and never use one again for something else. */
static const struct field career_fields[] = {
    MAYBE_TO(1, career, season, TABLE_SEASON), NUMBER(2, career, phase, 0, PHASE_COUNT - 1),
    COUNT(3, career, planned_seasons), LONG(4, career, seed)};
static const struct field pack_fields[] = {TEXT(1, pack, name), TEXT(2, pack, version), LONG(3, pack, digest)};
static const struct field stream_fields[] = {TEXT(1, stream, name), LONG(2, stream, state)};
static const struct field season_fields[] = {
    NUMBER(1, season, number, 1, INT32_MAX), ANY(2, season, year), NUMBER(3, season, progress, 0, PROGRESS_COUNT - 1),
    SWITCH(4, season, is_summary), COUNT(5, season, engine_capacity), COUNT(6, season, minimum_weight)};
static const struct field points_fields[] = {
    TO(1, points, season, TABLE_SEASON), NUMBER(2, points, place, 1, INT32_MAX), ANY(3, points, points)};
static const struct field venue_fields[] = {
    COUNT(1, venue, legacy_key), TEXT(2, venue, name), TEXT(3, venue, country), COUNT(4, venue, laps),
    COUNT(5, venue, lap_length)};
static const struct field event_fields[] = {
    TO(1, event, season, TABLE_SEASON), MAYBE_TO(2, event, venue, TABLE_VENUE), NUMBER(3, event, round, 1, INT32_MAX),
    NUMBER(4, event, progress, 0, PROGRESS_COUNT - 1)};
static const struct field session_fields[] = {
    TO(1, session, event, TABLE_EVENT), NUMBER(2, session, kind, 0, SESSION_KIND_COUNT - 1),
    NUMBER(3, session, part, 1, INT32_MAX), NUMBER(4, session, progress, 0, PROGRESS_COUNT - 1)};
static const struct field team_fields[] = {COUNT(1, team, legacy_key), TEXT(2, team, name), TEXT(3, team, manager)};
static const struct field entry_fields[] = {
    TO(1, entry, season, TABLE_SEASON), TO(2, entry, team, TABLE_TEAM), NUMBER(3, entry, control, 0, CONTROL_COUNT - 1),
    COUNT(4, entry, position), ANY(5, entry, points), COUNT(6, entry, wins), COUNT(7, entry, seconds),
    COUNT(8, entry, thirds), TEXT(9, entry, engine)};
static const struct field account_fields[] = {
    TO(1, account, season, TABLE_SEASON), TO(2, account, team, TABLE_TEAM), LONG(3, account, cash),
    LONG(4, account, loan), LONG(5, account, debt)};
static const struct field person_fields[] = {
    COUNT(1, person, legacy_key), TEXT(2, person, name), TEXT(3, person, country),
    NUMBER(4, person, role, 0, ROLE_COUNT - 1), NUMBER(5, person, state, 0, PERSON_STATE_COUNT - 1),
    COUNT(6, person, age), ANY(7, person, ability)};
static const struct field driver_fields[] = {
    TO(1, driver, person, TABLE_PERSON), COUNT(2, driver, races), COUNT(3, driver, wins), COUNT(4, driver, poles),
    COUNT(5, driver, fastest_laps), COUNT(6, driver, points), COUNT(7, driver, championships),
    SKILL(16, SKILL_CHARACTER), SKILL(17, SKILL_QUICKNESS), SKILL(18, SKILL_RELIABILITY), SKILL(19, SKILL_WET_WEATHER),
    SKILL(20, SKILL_STAMINA), SKILL(21, SKILL_INTELLIGENCE), SKILL(22, SKILL_AMBITION), SKILL(23, SKILL_LUCK),
    SKILL(24, SKILL_LEADERSHIP), SKILL(25, SKILL_EXPERIENCE), SKILL(26, SKILL_OVERTAKING), SKILL(27, SKILL_MORALE)};
static const struct field contract_fields[] = {
    TO(1, contract, person, TABLE_PERSON), TO(2, contract, team, TABLE_TEAM), COUNT(3, contract, seat),
    SWITCH(4, contract, is_running), COUNT(5, contract, races_left), COUNT(6, contract, seasons_left),
    LONG(7, contract, salary), LONG(8, contract, race_bonus), LONG(9, contract, championship_bonus)};
static const struct field car_fields[] = {
    TO(1, car, season, TABLE_SEASON), TO(2, car, team, TABLE_TEAM), NUMBER(3, car, seat, 1, INT32_MAX),
    TEXT(4, car, name), ANY(5, car, first_season)};
static const struct field result_fields[] = {
    TO(1, result, session, TABLE_SESSION), TO(2, result, person, TABLE_PERSON), MAYBE_TO(3, result, team, TABLE_TEAM),
    COUNT(4, result, position), ANY(5, result, points)};
static const struct field standing_fields[] = {
    TO(1, standing, season, TABLE_SEASON), TO(2, standing, person, TABLE_PERSON),
    MAYBE_TO(3, standing, team, TABLE_TEAM), COUNT(4, standing, position), ANY(5, standing, points),
    COUNT(6, standing, wins), COUNT(7, standing, poles), COUNT(8, standing, races)};
static const struct field record_fields[] = {
    TO(1, record, venue, TABLE_VENUE), NUMBER(2, record, kind, 0, RECORD_KIND_COUNT - 1), COUNT(3, record, time),
    TEXT(4, record, holder)};

#define TABLE(tag, type) {tag, sizeof(struct type##_row), type##_fields, (int)(sizeof(type##_fields) / sizeof(type##_fields[0]))}
static const struct {
    const char *tag;
    size_t size;
    const struct field *fields;
    int field_count;
} kinds[TABLE_COUNT] = {
    [TABLE_CAREER] = TABLE("CARE", career), [TABLE_PACK] = TABLE("PACK", pack), [TABLE_STREAM] = TABLE("RAND", stream),
    [TABLE_SEASON] = TABLE("SEAS", season), [TABLE_POINTS] = TABLE("PNTS", points), [TABLE_VENUE] = TABLE("VENU", venue),
    [TABLE_EVENT] = TABLE("EVNT", event), [TABLE_SESSION] = TABLE("SESS", session), [TABLE_TEAM] = TABLE("TEAM", team),
    [TABLE_ENTRY] = TABLE("ENTR", entry), [TABLE_ACCOUNT] = TABLE("ACCT", account),
    [TABLE_PERSON] = TABLE("PERS", person), [TABLE_DRIVER] = TABLE("DRIV", driver),
    [TABLE_CONTRACT] = TABLE("CONT", contract), [TABLE_CAR] = TABLE("CARS", car), [TABLE_RESULT] = TABLE("RSLT", result),
    [TABLE_STANDING] = TABLE("STND", standing), [TABLE_RECORD] = TABLE("RECS", record),
};

static record_id id_of(const void *row) /* the first member of every record */
{
    return *(const record_id *)row;
}

/* Records ------------------------------------------------------------------------------------------------------- */

static void clear_table(struct model *model, int table)
{
    int i;

    for (i = 0; i < model->tables[table].count; i++) {
        free(model->tables[table].rows[i]);
    }
    free(model->tables[table].rows);
    memset(&model->tables[table], 0, sizeof(model->tables[table]));
}

void model_free(struct model *model)
{
    int table;

    for (table = 0; table < TABLE_COUNT; table++) {
        clear_table(model, table);
    }
    memset(model, 0, sizeof(*model));
}

/* The place of the record, or where one with this number would go. */
static int place_of(const struct model *model, int table, record_id id)
{
    int low = 0, high = model->tables[table].count, middle;

    while (low < high) {
        middle = low + (high - low) / 2;
        if (id_of(model->tables[table].rows[middle]) < id) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low;
}

/* NULL if there is no memory or no more room. The number must be free. */
static void *add_with_id(struct model *model, int table, record_id id)
{
    int count = model->tables[table].count, place = place_of(model, table, id);
    void **rows = model->tables[table].rows, *row;

    if (count == model->tables[table].room) {
        int room = count ? count * 2 : 16;

        rows = count >= MOST_ROWS ? NULL : realloc(rows, room * sizeof(*rows));
        if (rows == NULL) {
            return NULL;
        }
        model->tables[table].rows = rows;
        model->tables[table].room = room;
    }
    row = calloc(1, kinds[table].size);
    if (row == NULL) {
        return NULL;
    }
    memmove(rows + place + 1, rows + place, (count - place) * sizeof(*rows));
    rows[place] = row;
    *(record_id *)row = id;
    model->tables[table].count++;
    return row;
}

void *model_add(struct model *model, enum table_kind table)
{
    static uint64_t spare[64]; /* more than the largest record */
    record_id id = model->tables[table].next_id ? model->tables[table].next_id : 1;
    void *row = id == UINT32_MAX ? NULL : add_with_id(model, table, id);

    if (row == NULL) {
        model->has_failed = 1;
        memset(spare, 0, sizeof(spare));
        return spare;
    }
    model->tables[table].next_id = id + 1;
    return row;
}

void model_remove(struct model *model, enum table_kind table, record_id id)
{
    int place = place_of(model, table, id);
    void **rows = model->tables[table].rows;

    if (model_get(model, table, id) != NULL) {
        free(rows[place]);
        model->tables[table].count--;
        memmove(rows + place, rows + place + 1, (model->tables[table].count - place) * sizeof(*rows));
    }
}

int model_count(const struct model *model, enum table_kind table)
{
    return model->tables[table].count;
}

void *model_at(const struct model *model, enum table_kind table, int index)
{
    return model->tables[table].rows[index];
}

void *model_get(const struct model *model, enum table_kind table, record_id id)
{
    int place = place_of(model, table, id);

    return place < model->tables[table].count && id_of(model->tables[table].rows[place]) == id
               ? model->tables[table].rows[place] : NULL;
}

static uint32_t word_at(const void *row, size_t offset)
{
    uint32_t value;

    memcpy(&value, (const char *)row + offset, sizeof(value));
    return value;
}

void *model_find_two(const struct model *model, enum table_kind table, size_t member, uint32_t value, size_t member_2,
                     uint32_t value_2)
{
    int i;

    for (i = model->tables[table].count - 1; i >= 0; i--) { /* mostly somebody asks for the newest */
        void *row = model->tables[table].rows[i];

        if (word_at(row, member) == value && word_at(row, member_2) == value_2) {
            return row;
        }
    }
    return NULL;
}

void *model_find(const struct model *model, enum table_kind table, size_t member, uint32_t value)
{
    return model_find_two(model, table, member, value, member, value);
}

void set_text(char target[TEXT_SIZE], const char *text)
{
    size_t size = strlen(text);

    if (size >= TEXT_SIZE) {
        size = TEXT_SIZE - 1;
        while (size > 0 && ((unsigned char)text[size] & 0xc0) == 0x80) { /* not in the middle of a letter */
            size--;
        }
    }
    memmove(target, text, size);
    memset(target + size, 0, TEXT_SIZE - size);
}

const char *table_tag(enum table_kind table)
{
    return kinds[table].tag;
}

/* Checking ------------------------------------------------------------------------------------------------------ */

/* UTF-8 in its shortest form, without control characters, halves of UTF-16 pairs and numbers above 0x10ffff. */
static int is_good_text(const char *text)
{
    const unsigned char *letter = (const unsigned char *)text, *end = memchr(text, 0, TEXT_SIZE);

    if (end == NULL) {
        return 0;
    }
    while (letter < end) {
        /* After these four first bytes, not every second byte is allowed. */
        int lowest = *letter == 0xe0 ? 0xa0 : *letter == 0xf0 ? 0x90 : 0x80;
        int highest = *letter == 0xed ? 0x9f : *letter == 0xf4 ? 0x8f : 0xbf;
        int more = *letter < 0x20 ? -1 : *letter < 0x7f ? 0 : *letter < 0xc2 ? -1 : *letter < 0xe0 ? 1
                 : *letter < 0xf0 ? 2 : *letter < 0xf5 ? 3 : -1;

        if (more < 0) {
            return 0;
        }
        for (letter++; more > 0; more--) {
            if (*letter < lowest || *letter > highest) { /* the 0 at the end stops this too */
                return 0;
            }
            letter++;
            lowest = 0x80;
            highest = 0xbf;
        }
    }
    return 1;
}

int model_check(const struct model *model, char *why, size_t size)
{
    int table, i, f;

    if (model->has_failed) {
        snprintf(why, size, "there is not enough memory");
        return 0;
    }
    for (table = 0; table < TABLE_COUNT; table++) {
        for (i = 0; i < model->tables[table].count; i++) {
            const char *row = model->tables[table].rows[i];

            for (f = 0; f < kinds[table].field_count; f++) {
                const struct field *field = &kinds[table].fields[f];
                const char *member = row + field->offset;
                uint32_t word = field->kind == FIELD_TEXT ? 0 : word_at(row, field->offset);
                int is_good = 1;

                switch (field->kind) {
                case FIELD_INT:
                    is_good = (int32_t)word >= field->lowest && (int32_t)word <= field->highest;
                    break;
                case FIELD_REF:
                    is_good = word == 0 ? !field->highest : model_get(model, (enum table_kind)field->lowest, word) != NULL;
                    break;
                case FIELD_TEXT:
                    is_good = is_good_text(member);
                    break;
                }
                if (!is_good) {
                    snprintf(why, size, "record %lu of %s has a wrong value in member %d", (unsigned long)id_of(row),
                             kinds[table].tag, field->tag);
                    return 0;
                }
            }
        }
    }
    if (model->tables[TABLE_CAREER].count != 1) {
        snprintf(why, size, "there is no career in it");
        return 0;
    }
    return 1;
}

/* Bytes --------------------------------------------------------------------------------------------------------- */

/* A record is its number and a block with its members: the tag times two, plus 1 for a text, then the value. A member
 * that is 0 or empty is left out. So a reader can pass over a member that it does not know. */
static void write_row(int table, const void *row, struct bytes *bytes)
{
    struct bytes members = {0};
    int f;

    for (f = 0; f < kinds[table].field_count; f++) {
        const struct field *field = &kinds[table].fields[f];
        const char *member = (const char *)row + field->offset;
        int64_t value = 0;

        if (field->kind == FIELD_TEXT) {
            if (member[0] != 0) {
                put_number(&members, field->tag * 2 + 1);
                put_block(&members, member, strlen(member));
            }
            continue;
        }
        if (field->kind == FIELD_LONG) {
            memcpy(&value, member, sizeof(value));
        } else {
            value = word_at(row, field->offset);
            if (field->kind == FIELD_INT) {
                value = (int32_t)value;
            }
        }
        if (value != 0) {
            put_number(&members, field->tag * 2);
            put_signed(&members, value);
        }
    }
    put_number(bytes, id_of(row));
    put_block(bytes, members.data, members.size);
    bytes->has_failed |= members.has_failed;
    bytes_free(&members);
}

static int read_members(struct model *model, int table, struct reader reader, char *row)
{
    uint64_t last = 0;

    while (bytes_left(&reader) > 0) {
        uint64_t key = get_number(&reader), tag = key >> 1;
        struct reader text = {0};
        const struct field *field = NULL;
        int64_t value = 0;
        int32_t number;
        int f;

        if (tag <= last) { /* every record has one way to be written, so equal records are equal bytes */
            return 0;
        }
        last = tag;
        if (key & 1) {
            text = get_block(&reader);
        } else {
            value = get_signed(&reader);
        }
        for (f = 0; f < kinds[table].field_count; f++) {
            if ((uint64_t)kinds[table].fields[f].tag == tag) {
                field = &kinds[table].fields[f];
            }
        }
        if (reader.has_failed) {
            return 0;
        }
        if (field == NULL) {
            model->unknown_fields++;
            continue;
        }
        if ((field->kind == FIELD_TEXT) != (int)(key & 1)) {
            return 0;
        }
        switch (field->kind) {
        case FIELD_TEXT:
            if (text.size >= TEXT_SIZE || memchr(text.data, 0, text.size) != NULL) {
                return 0;
            }
            memcpy(row + field->offset, text.data, text.size);
            break;
        case FIELD_LONG:
            memcpy(row + field->offset, &value, sizeof(value));
            break;
        case FIELD_REF:
            if (value < 0 || value > UINT32_MAX) {
                return 0;
            }
            number = (int32_t)(uint32_t)value;
            memcpy(row + field->offset, &number, sizeof(number));
            break;
        default:
            if (value < INT32_MIN || value > INT32_MAX) {
                return 0;
            }
            number = (int32_t)value;
            memcpy(row + field->offset, &number, sizeof(number));
        }
    }
    return !reader.has_failed;
}

/* The next record of the data, into the model. One that is there already gives way. */
static int read_row(struct model *model, int table, struct reader *reader, record_id *last)
{
    uint64_t id = get_number(reader);
    struct reader members = get_block(reader);
    char *row;

    if (reader->has_failed || id <= *last || id >= UINT32_MAX) {
        return 0;
    }
    *last = (record_id)id;
    row = model_get(model, (enum table_kind)table, *last);
    if (row != NULL) {
        memset(row, 0, kinds[table].size);
        *(record_id *)row = *last;
    } else {
        row = add_with_id(model, table, *last);
        if (row == NULL) {
            model->has_failed = 1;
            return 0;
        }
    }
    return read_members(model, table, members, row);
}

void model_write_table(const struct model *model, enum table_kind table, struct bytes *bytes)
{
    int i;

    put_number(bytes, model->tables[table].next_id);
    put_number(bytes, model->tables[table].count);
    for (i = 0; i < model->tables[table].count; i++) {
        write_row(table, model->tables[table].rows[i], bytes);
    }
}

int model_read_table(struct model *model, enum table_kind table, struct reader reader)
{
    uint64_t next_id = get_number(&reader), count = get_number(&reader);
    record_id last = 0;

    if (reader.has_failed || next_id > UINT32_MAX || count > MOST_ROWS || model->tables[table].count != 0) {
        return 0;
    }
    while (count-- > 0) {
        if (!read_row(model, table, &reader, &last)) {
            return 0;
        }
    }
    model->tables[table].next_id = (record_id)next_id;
    return bytes_left(&reader) == 0 && (last == 0 || last < next_id);
}

void model_write(const struct model *model, struct bytes *bytes)
{
    int table;

    for (table = 0; table < TABLE_COUNT; table++) {
        struct bytes part = {0};

        model_write_table(model, (enum table_kind)table, &part);
        put_block(bytes, part.data, part.size);
        bytes->has_failed |= part.has_failed;
        bytes_free(&part);
    }
}

int model_read(struct model *model, struct reader reader)
{
    int table;

    for (table = 0; table < TABLE_COUNT; table++) {
        struct reader part = get_block(&reader);

        if (reader.has_failed || !model_read_table(model, (enum table_kind)table, part)) {
            return 0;
        }
    }
    return bytes_left(&reader) == 0;
}

uint64_t model_digest(const struct model *model)
{
    struct bytes bytes = {0};
    uint64_t digest;

    model_write(model, &bytes);
    digest = bytes.has_failed ? 0 : digest_of(bytes.data, bytes.size);
    bytes_free(&bytes);
    return digest;
}

/* Changes ------------------------------------------------------------------------------------------------------- */

static int same_rows(int table, const void *row, const void *other)
{
    struct bytes a = {0}, b = {0};
    int same;

    write_row(table, row, &a);
    write_row(table, other, &b);
    same = !a.has_failed && !b.has_failed && a.size == b.size && memcmp(a.data, b.data, a.size) == 0;
    bytes_free(&a);
    bytes_free(&b);
    return same;
}

void model_write_changes(const struct model *before, const struct model *after, struct bytes *bytes)
{
    int table, i;

    for (table = 0; table < TABLE_COUNT; table++) {
        struct bytes gone = {0}, changed = {0};
        int gone_count = 0, changed_count = 0;

        for (i = 0; i < before->tables[table].count; i++) {
            record_id id = id_of(before->tables[table].rows[i]);

            if (model_get(after, (enum table_kind)table, id) == NULL) {
                put_number(&gone, id);
                gone_count++;
            }
        }
        for (i = 0; i < after->tables[table].count; i++) {
            const void *row = after->tables[table].rows[i], *old = model_get(before, (enum table_kind)table, id_of(row));

            if (old == NULL || !same_rows(table, old, row)) {
                write_row(table, row, &changed);
                changed_count++;
            }
        }
        if (gone_count || changed_count || before->tables[table].next_id != after->tables[table].next_id) {
            put_byte(bytes, table + 1);
            put_number(bytes, after->tables[table].next_id);
            put_number(bytes, gone_count);
            put_data(bytes, gone.data, gone.size);
            put_number(bytes, changed_count);
            put_data(bytes, changed.data, changed.size);
        }
        bytes->has_failed |= gone.has_failed | changed.has_failed;
        bytes_free(&gone);
        bytes_free(&changed);
    }
    put_byte(bytes, 0);
}

int model_apply_changes(struct model *model, struct reader reader)
{
    unsigned int table, last_table = 0;

    while ((table = get_byte(&reader)) != 0) {
        uint64_t next_id = get_number(&reader), count = get_number(&reader), id;
        record_id last = 0;

        if (table > TABLE_COUNT || table <= last_table || next_id > UINT32_MAX) {
            return 0;
        }
        last_table = table--;
        for (; count > 0 && !reader.has_failed; count--) {
            id = get_number(&reader);
            if (id > UINT32_MAX || model_get(model, (enum table_kind)table, (record_id)id) == NULL) {
                return 0;
            }
            model_remove(model, (enum table_kind)table, (record_id)id);
        }
        for (count = get_number(&reader); count > 0; count--) {
            if (!read_row(model, table, &reader, &last)) {
                return 0;
            }
        }
        if (model->tables[table].count != 0) { /* also a record that these changes do not name */
            last = id_of(model->tables[table].rows[model->tables[table].count - 1]);
        }
        if (last != 0 && last >= next_id) {
            return 0;
        }
        model->tables[table].next_id = (record_id)next_id;
    }
    return !reader.has_failed && bytes_left(&reader) == 0;
}

/* Keeping saved games small -------------------------------------------------------------------------------------- */

static struct season_row *season_of_result(const struct model *model, const struct result_row *result)
{
    const struct session_row *session = model_get(model, TABLE_SESSION, result->session);
    const struct event_row *event = session ? model_get(model, TABLE_EVENT, session->event) : NULL;

    return event ? model_get(model, TABLE_SEASON, event->season) : NULL;
}

void model_summarise(struct model *model, int seasons_to_keep)
{
    int i, kept = 0, is_changed = 0;

    for (i = model_count(model, TABLE_SEASON) - 1; i >= 0; i--) { /* a later season has a higher number */
        struct season_row *season = model_at(model, TABLE_SEASON, i);

        if (season->progress == PROGRESS_FINISHED && ++kept > seasons_to_keep && !season->is_summary) {
            season->is_summary = is_changed = 1;
        }
    }
    if (is_changed) {
        void **rows = model->tables[TABLE_RESULT].rows;
        int count = 0;

        for (i = 0; i < model->tables[TABLE_RESULT].count; i++) {
            const struct season_row *season = season_of_result(model, rows[i]);

            if (season != NULL && season->is_summary) {
                free(rows[i]);
            } else {
                rows[count++] = rows[i];
            }
        }
        model->tables[TABLE_RESULT].count = count;
    }
}

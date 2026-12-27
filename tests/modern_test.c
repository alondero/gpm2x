/* src/modern/ alone: records, random numbers, saved games and network games, without the game and without a window.
 * CMake builds this for Windows, and tests/test_modern.py for 64 bits with the compiler's checks for wrong memory use.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/modern/random.h"
#include "../src/modern/save.h"
#include "../src/modern/session.h"

static int failures;

static void check(int passed, const char *what)
{
    printf("%s: %s\n", passed ? "ok" : "FAILED", what);
    failures += !passed;
}

static void same(long found, long expected, const char *what)
{
    printf("%s: %s", found == expected ? "ok" : "FAILED", what);
    if (found != expected) {
        printf(" (%ld instead of %ld)", found, expected);
        failures++;
    }
    printf("\n");
}

/* A career with more of everything than the 1996 game can hold: 18 teams, 24 races, any number of seasons. */
#define TEAMS 18
#define ROUNDS 24

static void play_seasons(struct model *model, int count)
{
    struct career_row *career = model_at(model, TABLE_CAREER, 0);
    struct stream_row *dice = stream_for(model, "race");
    int round, i, last = model_count(model, TABLE_SEASON);

    while (count-- > 0) {
        struct season_row *season = model_add(model, TABLE_SEASON);

        season->number = ++last;
        season->year = 1995 + last;
        career->season = season->id;
        for (round = 1; round <= ROUNDS; round++) {
            struct event_row *event = model_add(model, TABLE_EVENT);
            struct session_row *race = model_add(model, TABLE_SESSION);

            event->season = season->id;
            event->venue = ((struct venue_row *)model_at(model, TABLE_VENUE, round - 1))->id;
            event->round = round;
            race->event = event->id;
            race->kind = SESSION_RACE;
            race->part = 1;
            for (i = 0; i < TEAMS; i++) {
                struct result_row *result = model_add(model, TABLE_RESULT);

                result->session = race->id;
                result->person = ((struct person_row *)model_at(model, TABLE_PERSON, i))->id;
                result->team = ((struct team_row *)model_at(model, TABLE_TEAM, i))->id;
                result->position = i + 1;
                result->points = stream_below(dice, 11);
            }
        }
        season->progress = PROGRESS_FINISHED;
    }
}

static void make_career(struct model *model, int64_t seed, int seasons)
{
    struct career_row *career;
    int i;

    memset(model, 0, sizeof(*model));
    career = model_add(model, TABLE_CAREER);
    career->seed = seed;
    set_text(((struct pack_row *)model_add(model, TABLE_PACK))->name, "season97");
    for (i = 0; i < ROUNDS; i++) {
        struct venue_row *venue = model_add(model, TABLE_VENUE);

        set_text(venue->name, "Interlagos \xc3\xa3");
        venue->lap_length = 4325;
    }
    for (i = 0; i < TEAMS; i++) {
        struct person_row *person = model_add(model, TABLE_PERSON);

        set_text(person->name, "Driver");
        person->ability = -i;
        set_text(((struct team_row *)model_add(model, TABLE_TEAM))->name, "Team");
    }
    play_seasons(model, seasons);
}

static void check_records(void)
{
    struct model model = {0};
    struct person_row *first, *second;
    char why[WHY_SIZE], text[TEXT_SIZE];
    record_id id;
    int i;

    first = model_add(&model, TABLE_PERSON);
    second = model_add(&model, TABLE_PERSON);
    id = second->id;
    check(first->id != 0 && id > first->id, "every record gets a higher number");
    for (i = 0; i < 1000; i++) {
        model_add(&model, TABLE_PERSON);
    }
    check(model_get(&model, TABLE_PERSON, id) == second, "a record stays at its address when others come");
    id = ((struct person_row *)model_at(&model, TABLE_PERSON, 1001))->id;
    model_remove(&model, TABLE_PERSON, id);
    check(model_get(&model, TABLE_PERSON, id) == NULL, "a record is removed");
    check(((struct person_row *)model_add(&model, TABLE_PERSON))->id > id, "the number of a removed record is never used again");
    model_remove(&model, TABLE_PERSON, 5);
    id = ((struct person_row *)model_add(&model, TABLE_PERSON))->id;
    check(((struct person_row *)model_add(&model, TABLE_PERSON))->id > id, "nor after one from the middle is gone");
    model_free(&model);

    make_career(&model, 1, 1);
    check(model_check(&model, why, sizeof(why)), "a career is right");
    ((struct event_row *)model_at(&model, TABLE_EVENT, 3))->venue = 999;
    check(!model_check(&model, why, sizeof(why)) && strstr(why, "EVNT") != NULL, "a reference to nothing is found");
    ((struct event_row *)model_at(&model, TABLE_EVENT, 3))->venue = 0;
    check(model_check(&model, why, sizeof(why)), "a race without a known venue is allowed");
    ((struct season_row *)model_at(&model, TABLE_SEASON, 0))->progress = PROGRESS_COUNT;
    check(!model_check(&model, why, sizeof(why)), "a value outside its range is found");
    model_free(&model);

    memset(text, 'x', sizeof(text));
    set_text(text, "12345678901234567890123456789012345678901234567\xc3\xa3");
    same((long)strlen(text), 47, "a text that is too long is cut");
    set_text(text, "1234567890123456789012345678901234567890123456\xc3\xa3");
    same((long)strlen(text), 46, "and not in the middle of a letter");
}

/* Changes that would let a number be given out twice, and texts that are not UTF-8. */
static void check_bad_records(void)
{
    static const char *const good[] = {"\xc3\xa3", "\xe0\xa0\x80", "\xed\x9f\xbf", "\xee\x80\x80", "\xf0\x90\x80\x80",
                                       "\xf4\x8f\xbf\xbf"};
    static const char *const bad[] = {"\xc1\xbf", "\xe0\x9f\xbf", "\xed\xa0\x80", "\xed\xbf\xbf", "\xf0\x8f\xbf\xbf",
                                      "\xf4\x90\x80\x80", "\xf5\x80\x80\x80", "\xe2\x82", "\x80"};
    struct model model;
    struct team_row *team;
    char why[WHY_SIZE];
    int next_id, i, refused = 0, accepted = 0;

    make_career(&model, 1, 0); /* teams 1 to 18 */
    for (next_id = TEAMS; next_id <= TEAMS + 1; next_id++) {
        struct bytes changes = {0};

        put_byte(&changes, TABLE_TEAM + 1);
        put_number(&changes, next_id);
        put_number(&changes, 0); /* none gone, none changed */
        put_number(&changes, 0);
        put_byte(&changes, 0);
        same(model_apply_changes(&model, read_from(changes.data, changes.size)), next_id > TEAMS,
             next_id > TEAMS ? "a next number above all records is taken" : "a next number that a record has already is refused");
        bytes_free(&changes);
    }
    team = model_at(&model, TABLE_TEAM, 0);
    for (i = 0; i < (int)(sizeof(good) / sizeof(*good)); i++) {
        memset(team->name, 0, TEXT_SIZE);
        strcpy(team->name, good[i]);
        refused += !model_check(&model, why, sizeof(why));
    }
    for (i = 0; i < (int)(sizeof(bad) / sizeof(*bad)); i++) {
        memset(team->name, 0, TEXT_SIZE);
        strcpy(team->name, bad[i]);
        accepted += model_check(&model, why, sizeof(why));
    }
    same(refused, 0, "letters at the limits of UTF-8 that are refused");
    same(accepted, 0, "texts that are not UTF-8 and are taken");
    model_free(&model);
}

static void check_random(void)
{
    static struct model model, other;
    struct stream_row *drivers, *weather;
    uint64_t expected;
    int counts[6] = {0}, i, is_even = 1;

    make_career(&model, 7, 0);
    make_career(&other, 7, 0);
    drivers = stream_for(&model, "drivers");
    for (i = 0; i < 100; i++) {
        stream_bits(stream_for(&model, "weather"));
    }
    expected = stream_bits(stream_for(&other, "drivers"));
    check(stream_bits(drivers) == expected, "a stream does not depend on what the others rolled");
    weather = stream_for(&model, "weather");
    check(stream_bits(weather) != stream_bits(drivers), "two streams differ");
    for (i = 0; i < 60000; i++) {
        counts[stream_below(drivers, 6)]++;
    }
    for (i = 0; i < 6; i++) {
        is_even &= counts[i] > 9500 && counts[i] < 10500;
    }
    check(is_even, "a die falls on each side equally often");
    model_free(&model);
    model_free(&other);
}

static void check_save(void)
{
    static const char name[] = "modern_test.gps";
    struct model model, loaded = {0}, other;
    struct bytes engine = {0}, file = {0}, again = {0}, read = {0};
    char state[5000], why[WHY_SIZE] = "";
    uint64_t digest;
    size_t i;
    int accepted = 0, left_over = 0;
    FILE *output;

    for (i = 0; i < sizeof(state); i++) {
        state[i] = (char)(i % 700 < 600 ? 0 : i * i / 7);
    }
    make_career(&model, 42, 3);
    digest = model_digest(&model);
    check(save_encode(&model, state, sizeof(state), &file, why), "a career becomes a file");
    check(save_decode(file.data, file.size, &loaded, &engine, why), "the file becomes a career");
    check(model_digest(&loaded) == digest, "the career is the same");
    check(engine.size == sizeof(state) && memcmp(engine.data, state, sizeof(state)) == 0, "the state of the 1996 game too");
    check(save_encode(&loaded, engine.data, engine.size, &again, why) && again.size == file.size
              && memcmp(again.data, file.data, file.size) == 0, "the same career gives the same bytes");
    play_seasons(&model, 1);
    play_seasons(&loaded, 1);
    check(model_digest(&model) == model_digest(&loaded), "a loaded career goes on like the one that was saved");
    make_career(&other, 42, 4);
    check(model_digest(&model) == model_digest(&other), "and like one that was never saved");
    model_free(&other);

    /* Every byte counts, and no damage may end the program. */
    for (i = 0; i < file.size; i += file.size / 1500 + 1) {
        struct model damaged = {0};
        struct bytes rest = {0};

        file.data[i] ^= 1 << i % 8;
        accepted += save_decode(file.data, file.size, &damaged, &rest, why);
        file.data[i] ^= 1 << i % 8;
        accepted += save_decode(file.data, i, &damaged, &rest, why);
        left_over += model_count(&damaged, TABLE_PERSON) + (int)rest.size;
    }
    same(left_over, 0, "what is left in memory of damaged files");
    same(accepted, 0, "damaged and cut files that load");
    file.data[8]++; /* the format */
    check(!save_decode(file.data, file.size, &other, &read, why) && strstr(why, "newer version") != NULL,
          "a newer format says so");
    file.data[8]--;
    file.data[17] = 1; /* a feature that this version does not know */
    check(!save_decode(file.data, file.size, &other, &read, why) && strstr(why, "newer version") != NULL,
          "a feature that is needed and unknown says so");
    file.data[17] = 0;

    remove(name);
    check(!save_read_file(name, &read, why), "a file that is not there cannot be read");
    check(save_write_file(name, &file, why) && is_modern_save(name), "the file is written and recognised");
    put_byte(&again, 0);
    check(save_write_file(name, &again, why) && save_read_file(name, &read, why) && read.size == again.size,
          "a second save takes its place");
    bytes_free(&read);
    check(save_read_file("modern_test.gps.bak", &read, why) && read.size == file.size
              && memcmp(read.data, file.data, file.size) == 0, "and the first one stays as a backup");
#ifdef _WIN32 /* elsewhere an open file can be replaced */
    output = fopen(name, "rb");
    check(!save_write_file(name, &file, why), "a save that another program has open is not replaced");
    fclose(output);
    bytes_free(&read);
    check(save_read_file(name, &read, why) && read.size == again.size && memcmp(read.data, again.data, again.size) == 0,
          "and stays as it was");
#endif
    check(!save_write_file("no_such_folder/modern_test.gps", &file, why), "a file that cannot be written gives 0");
    output = fopen(name, "wb");
    fputs("X12", output);
    fclose(output);
    check(!is_modern_save(name), "a file of the 1996 game is not a modern one");
    remove(name);
    remove("modern_test.gps.bak");
    bytes_free(&read);
    bytes_free(&engine);
    bytes_free(&file);
    bytes_free(&again);
    model_free(&model);
    model_free(&loaded);
}

/* Members that a later version adds: this one passes over them, and says that it did. */
static void check_later_members(void)
{
    struct model model = {0};
    struct bytes row = {0}, table = {0};
    const struct team_row *team;

    put_number(&row, 2 * 2 + 1); /* the name */
    put_block(&row, "Team", 4);
    put_number(&row, 77 * 2);
    put_signed(&row, -5);
    put_number(&row, 78 * 2 + 1);
    put_block(&row, "new", 3);
    put_number(&table, 10); /* next number, count, number */
    put_number(&table, 1);
    put_number(&table, 9);
    put_block(&table, row.data, row.size);
    check(model_read_table(&model, TABLE_TEAM, read_from(table.data, table.size)), "a record with unknown members is read");
    team = model_get(&model, TABLE_TEAM, 9);
    check(team != NULL && strcmp(team->name, "Team") == 0, "with those that are known");
    same(model.unknown_fields, 2, "and the others are counted");
    model_free(&model);
    bytes_free(&row);
    bytes_free(&table);
}

static void check_random_bytes(void)
{
    struct stream_row dice = {0};
    static unsigned char data[600];
    int round, i, size;

    for (round = 0; round < 20000; round++) {
        struct model model = {0};
        struct bytes result = {0};

        size = stream_below(&dice, (int)sizeof(data));
        for (i = 0; i < size; i++) {
            data[i] = (unsigned char)(stream_below(&dice, 3) ? stream_below(&dice, 6) : (int)(stream_bits(&dice) & 0xff));
        }
        model_read_table(&model, (enum table_kind)stream_below(&dice, TABLE_COUNT), read_from(data, size));
        model_free(&model);
        model_read(&model, read_from(data, size));
        model_apply_changes(&model, read_from(data, size));
        model_free(&model);
        unsqueeze(data, size, 5000, &result);
        bytes_free(&result);
        squeeze(data, size, &result);
        {
            struct bytes back = {0};
            if (!unsqueeze(result.data, result.size, size, &back) || (size && memcmp(back.data, data, size) != 0)) {
                check(0, "compression gives back what went in");
            }
            bytes_free(&back);
        }
        bytes_free(&result);
    }
    check(1, "random bytes do not end the program");
}

static void check_summary(void)
{
    struct model model;
    struct bytes file = {0};
    char why[WHY_SIZE];

    make_career(&model, 3, 100);
    same(model_count(&model, TABLE_RESULT), 100L * ROUNDS * TEAMS, "results of 100 seasons");
    model_summarise(&model, 20);
    same(model_count(&model, TABLE_RESULT), 20L * ROUNDS * TEAMS, "results of the last 20");
    same(model_count(&model, TABLE_SEASON), 100, "all seasons stay");
    check(((struct season_row *)model_at(&model, TABLE_SEASON, 79))->is_summary
              && !((struct season_row *)model_at(&model, TABLE_SEASON, 80))->is_summary, "the old ones are summaries");
    check(save_encode(&model, NULL, 0, &file, why), "100 seasons can be saved");
    check(file.size < 1000000, "in less than a megabyte");
    printf("   (%lu bytes)\n", (unsigned long)file.size);
    bytes_free(&file);
    model_free(&model);
}

/* Network games -------------------------------------------------------------------------------------------------- */

#define GUESTS 3
enum { ACTION_RENAME = 1 };

/* A network in memory. Connection i belongs to guests[i - 1]; packets wait until deliver(). */
static struct wire {
    struct host host;
    struct guest guests[GUESTS];
    struct { int from, to; size_t size; unsigned char *data; } queue[5000];
    int count;
} wire;

static void queue_packet(int from, int to, const void *packet, size_t size)
{
    if (wire.count == 5000 || size > PACKET_SIZE) {
        check(0, "the packets fit");
        return;
    }
    wire.queue[wire.count].from = from;
    wire.queue[wire.count].to = to;
    wire.queue[wire.count].size = size;
    wire.queue[wire.count].data = malloc(size);
    memcpy(wire.queue[wire.count++].data, packet, size);
}

static void host_sends(void *context, int connection, const void *packet, size_t size)
{
    (void)context;
    queue_packet(0, connection, packet, size);
}

static void guest_sends(void *context, int connection, const void *packet, size_t size)
{
    (void)connection;
    queue_packet((int)((struct guest *)context - wire.guests) + 1, 0, packet, size);
}

static void deliver(void)
{
    int i;

    for (i = 0; i < wire.count; i++) { /* new ones join at the end */
        if (wire.queue[i].to == 0) {
            host_receive(&wire.host, wire.queue[i].from, wire.queue[i].data, wire.queue[i].size);
        } else {
            guest_receive(&wire.guests[wire.queue[i].to - 1], wire.queue[i].data, wire.queue[i].size);
        }
        free(wire.queue[i].data);
    }
    wire.count = 0;
}

static void drop_packets(void)
{
    while (wire.count > 0) {
        free(wire.queue[--wire.count].data);
    }
}

/* Gives a guest each waiting packet with one byte too many, and throws them away. The number of those that it takes, or -1
 * if one changed something in the guest. */
static int deliver_too_long(int guest)
{
    struct guest before = wire.guests[guest];
    int i, taken = 0;

    for (i = 0; i < wire.count; i++) {
        if (wire.queue[i].to == guest + 1) {
            unsigned char packet[PACKET_SIZE] = {0};

            if (wire.queue[i].size >= sizeof(packet)) {
                continue;
            }
            memcpy(packet, wire.queue[i].data, wire.queue[i].size);
            taken += guest_receive(&wire.guests[guest], packet, wire.queue[i].size + 1);
        }
    }
    drop_packets();
    return memcmp(&before, &wire.guests[guest], sizeof(before)) == 0 ? taken : -1;
}

/* Player n may rename team n and nothing else. */
static int act(void *context, struct model *model, int player, uint32_t kind, const void *data, size_t size)
{
    struct team_row *team = model_get(model, TABLE_TEAM, player);
    char name[TEXT_SIZE] = "";

    (void)context;
    if (kind != ACTION_RENAME || team == NULL || size == 0 || size >= TEXT_SIZE) {
        return 0;
    }
    memcpy(name, data, size);
    set_text(team->name, name);
    return 1;
}

static int is_equal(int guest)
{
    return wire.guests[guest].state == GUEST_PLAYING
        && model_digest(&wire.guests[guest].model) == model_digest(wire.host.model);
}

static enum refusal join_with(struct setup *setup, char detail[TEXT_SIZE])
{
    enum refusal refusal;

    guest_free(&wire.guests[2]);
    guest_start(&wire.guests[2], setup, "Stranger", 0, guest_sends, &wire.guests[2]);
    guest_join(&wire.guests[2]);
    deliver();
    refusal = wire.guests[2].state == GUEST_REFUSED ? wire.guests[2].refusal : REFUSED_NOT;
    set_text(detail, wire.guests[2].refusal_detail);
    return refusal;
}

static void check_network(void)
{
    struct model model, small_model;
    struct host small_host;
    struct setup setup, other;
    struct shared_control control = {1, 400, 0};
    struct stream_row dice = {0};
    unsigned char noise[200];
    char detail[TEXT_SIZE];
    uint64_t token, before;
    int i, k;

    make_career(&model, 5, 4);
    setup_start(&setup, 0, 1234, &model);
    check(host_start(&wire.host, &model, &setup, 2, 99, host_sends, NULL), "a host starts");
    wire.host.act = act;
    for (i = 0; i < 2; i++) {
        guest_start(&wire.guests[i], &setup, "Guest", 0, guest_sends, &wire.guests[i]);
    }
    guest_join(&wire.guests[0]);
    deliver();
    check(is_equal(0) && wire.guests[0].player == 1, "a guest gets the career");

    play_seasons(&model, 1);
    check(host_publish(&wire.host), "the host tells of changes");
    model_remove(&model, TABLE_RESULT, 1);
    host_publish(&wire.host);
    deliver();
    check(is_equal(0) && wire.guests[0].repairs == 0, "new, changed and removed records arrive");
    host_publish(&wire.host);
    same(wire.count, 0, "nothing is sent when nothing changed");
    guest_join(&wire.guests[1]);
    deliver();
    check(is_equal(1) && wire.guests[1].player == 2, "a guest that comes late gets the career of now");
    host_set_control(&wire.host, &control);
    deliver();
    check(wire.guests[1].control.is_paused && wire.guests[1].control.speed == 400, "pause and speed count for everybody");

    guest_act(&wire.guests[0], ACTION_RENAME, "New", 3);
    check(strcmp(((struct team_row *)model_get(&wire.guests[0].model, TABLE_TEAM, 1))->name, "Team") == 0,
          "a guest does not change its own copy");
    deliver();
    check(is_equal(0) && is_equal(1) && wire.guests[0].last_action_was_allowed
              && strcmp(((struct team_row *)model_get(&wire.guests[1].model, TABLE_TEAM, 1))->name, "New") == 0,
          "what the host allows reaches everybody");
    before = model_digest(&model);
    k = (int)guest_act(&wire.guests[1], 2, "x", 1);
    deliver();
    check((int)wire.guests[1].answered_action == k && !wire.guests[1].last_action_was_allowed
              && model_digest(&model) == before, "what the host refuses changes nothing");

    /* Messages with something behind their end: control, answer, refusal, and welcome with the career. */
    control.speed = 200;
    host_set_control(&wire.host, &control);
    same(deliver_too_long(1), 0, "a control message that is too long is refused");
    guest_act(&wire.guests[1], 2, "x", 1);
    host_receive(&wire.host, wire.queue[0].from, wire.queue[0].data, wire.queue[0].size);
    same(deliver_too_long(1), 0, "an answer that is too long too");
    wire.host.is_open = 0;
    guest_start(&wire.guests[2], &setup, "Late", 0, guest_sends, &wire.guests[2]);
    guest_join(&wire.guests[2]);
    host_receive(&wire.host, wire.queue[0].from, wire.queue[0].data, wire.queue[0].size);
    same(deliver_too_long(2), 0, "a refusal too");
    wire.host.is_open = 1;
    make_career(&small_model, 5, 0);
    setup_start(&other, 0, 1234, &small_model);
    check(host_start(&small_host, &small_model, &other, 1, 99, host_sends, NULL), "a second host starts");
    guest_start(&wire.guests[2], &other, "Late", 0, guest_sends, &wire.guests[2]);
    guest_join(&wire.guests[2]);
    host_receive(&small_host, wire.queue[0].from, wire.queue[0].data, wire.queue[0].size);
    check(wire.count >= 3, "it answers with a welcome and the career");
    same(deliver_too_long(2), 0, "a welcome and a career too");
    host_free(&small_host);
    model_free(&small_model);

    ((struct team_row *)model_get(&wire.guests[0].model, TABLE_TEAM, 5))->manager[0] = '?';
    ((struct team_row *)model_get(&model, TABLE_TEAM, 6))->manager[0] = 'A';
    host_publish(&wire.host);
    deliver();
    check(wire.guests[0].repairs == 1 && is_equal(0), "a copy that went wrong is noticed and replaced");
    ((struct team_row *)model_get(&model, TABLE_TEAM, 6))->manager[0] = 'B';
    host_publish(&wire.host);
    deliver();
    check(wire.guests[0].repairs == 1 && is_equal(0) && wire.guests[1].repairs == 0, "and then it is right");

    /* A connection breaks. */
    token = wire.guests[0].token;
    check(token != 0 && token != wire.guests[1].token, "every guest has a token of its own");
    host_lost(&wire.host, 1);
    ((struct team_row *)model_get(&model, TABLE_TEAM, 7))->manager[0] = 'C';
    host_publish(&wire.host);
    deliver();
    check(!is_equal(0) && is_equal(1), "without a connection the others play on");
    check(join_with(&setup, detail) == REFUSED_FULL, "the seat is kept for the one who left");
    guest_free(&wire.guests[0]);
    guest_start(&wire.guests[0], &setup, "Guest", token, guest_sends, &wire.guests[0]);
    guest_join(&wire.guests[0]);
    deliver();
    check(is_equal(0) && wire.guests[0].player == 1, "a guest with its token gets its seat back");
    wire.host.is_open = 0;
    host_dismiss(&wire.host, 2);
    check(join_with(&setup, detail) == REFUSED_CLOSED, "a closed game takes nobody new");
    wire.host.is_open = 1;

    other = setup;
    other.protocol++;
    check(join_with(&other, detail) == REFUSED_VERSION, "another protocol is refused");
    other = setup;
    other.schema++;
    check(join_with(&other, detail) == REFUSED_VERSION, "other records are refused");
    other = setup;
    other.rules++;
    check(join_with(&other, detail) == REFUSED_RULES, "other rules are refused");
    other = setup;
    other.packs[0].digest++;
    check(join_with(&other, detail) == REFUSED_PACKS && strcmp(detail, "season97") == 0, "a different pack is refused by name");
    other = setup;
    other.pack_count = 0;
    check(join_with(&other, detail) == REFUSED_PACKS && strcmp(detail, "season97") == 0, "a missing pack too");
    other = setup;
    set_text(other.packs[other.pack_count++].name, "extra");
    check(join_with(&other, detail) == REFUSED_PACKS && strcmp(detail, "extra") == 0, "and one too many");
    check(join_with(&setup, detail) == REFUSED_NOT && is_equal(2), "with the same setup it works");

    /* Noise closes the connection of the one who sent it, and nobody else notices. */
    before = model_digest(&model);
    for (i = 0; i < 20000; i++) {
        int size = stream_below(&dice, sizeof(noise));

        for (k = 0; k < size; k++) {
            noise[k] = (unsigned char)(k < 2 ? stream_below(&dice, 20) : (int)(stream_bits(&dice) & 0xff));
        }
        host_receive(&wire.host, 50, noise, size);
        if (i % 2 && wire.host.seats[1].is_connected) {
            host_receive(&wire.host, 3, noise, size);
        }
        guest_receive(&wire.guests[2], noise, size);
        drop_packets();
    }
    ((struct team_row *)model_get(&model, TABLE_TEAM, 8))->manager[0] = 'D';
    host_publish(&wire.host);
    deliver();
    check(is_equal(0) && wire.guests[0].repairs == 0, "noise from others does not reach a guest");
    for (i = 0; i < GUESTS; i++) {
        guest_free(&wire.guests[i]);
    }
    host_free(&wire.host);
    model_free(&model);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    check_records();
    check_bad_records();
    check_random();
    check_later_members();
    check_save();
    check_random_bytes();
    check_summary();
    check_network();
    return failures != 0;
}

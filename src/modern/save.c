#include <errno.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#include <io.h>
#else
#include <unistd.h>
#endif

#include "save.h"

#define FORMAT 1                          /* raised when the list of sections itself changes */
#define LARGEST_FILE ((size_t)64 << 20)
#define LARGEST_SECTION ((size_t)256 << 20)
#define MOST_SECTIONS 256
#define ENGINE_TAG "ENGN"

enum codec { CODEC_PLAIN, CODEC_SQUEEZED };

/* The first byte is neither the X nor the Z that a compressed file of the 1996 game starts with, and the rest shows
 * whether something changed the ends of lines. */
static const unsigned char mark[8] = {'G', 'P', 'M', '2', 'X', '\r', '\n', 0x1a};

struct section {
    char tag[5];
    uint32_t codec, stored, size, sum; /* the sum is that of the stored bytes */
};

static int fail(char why[WHY_SIZE], const char *text)
{
    snprintf(why, WHY_SIZE, "%s", text);
    return 0;
}

static void add_section(const char *tag, const void *data, size_t size, struct bytes *list, struct bytes *contents)
{
    struct bytes small = {0};
    int is_smaller;

    squeeze(data, size, &small);
    is_smaller = !small.has_failed && small.size < size;
    put_data(list, tag, 4);
    put_u32(list, is_smaller ? CODEC_SQUEEZED : CODEC_PLAIN);
    put_u32(list, (uint32_t)(is_smaller ? small.size : size));
    put_u32(list, (uint32_t)size);
    put_u32(list, checksum(is_smaller ? small.data : data, is_smaller ? small.size : size));
    put_data(contents, is_smaller ? small.data : data, is_smaller ? small.size : size);
    bytes_free(&small);
}

int save_encode(const struct model *model, const void *engine, size_t engine_size, struct bytes *file, char why[WHY_SIZE])
{
    struct bytes list = {0}, contents = {0};
    char problem[WHY_SIZE - 40];
    int table, is_good;

    if (!model_check(model, problem, sizeof(problem))) { /* better no file than one that cannot be loaded */
        snprintf(why, WHY_SIZE, "The career cannot be saved: %s.", problem);
        return 0;
    }
    for (table = 0; table < TABLE_COUNT; table++) {
        struct bytes rows = {0};

        model_write_table(model, (enum table_kind)table, &rows);
        add_section(table_tag((enum table_kind)table), rows.data, rows.size, &list, &contents);
        list.has_failed |= rows.has_failed;
        bytes_free(&rows);
    }
    if (engine_size != 0) {
        add_section(ENGINE_TAG, engine, engine_size, &list, &contents);
    }
    put_data(file, mark, sizeof(mark));
    put_u32(file, FORMAT);
    put_u32(file, MODEL_SCHEMA);
    put_u64(file, engine_size != 0 ? FEATURE_ENGINE_1996 : 0);
    put_u32(file, TABLE_COUNT + (engine_size != 0));
    put_data(file, list.data, list.size);
    put_u32(file, file->has_failed ? 0 : checksum(file->data, file->size));
    put_data(file, contents.data, contents.size);
    is_good = !file->has_failed && !list.has_failed && !contents.has_failed;
    bytes_free(&list);
    bytes_free(&contents);
    if (is_good && file->size > LARGEST_FILE) {
        return fail(why, "The career is too large to save.");
    }
    return is_good ? 1 : fail(why, "There is not enough memory to save the career.");
}

static int read_section(const struct section *section, struct reader *reader, struct bytes *content)
{
    const unsigned char *stored = get_data(reader, section->stored);

    if (stored == NULL || checksum(stored, section->stored) != section->sum) {
        return 0;
    }
    if (section->codec == CODEC_SQUEEZED) {
        if (!unsqueeze(stored, section->stored, section->size, content)) {
            return 0;
        }
    } else if (section->codec != CODEC_PLAIN || section->size != section->stored) {
        return 0;
    } else {
        put_data(content, stored, section->stored);
    }
    return !content->has_failed;
}

static int decode(const void *file, size_t size, struct model *model, struct bytes *engine, char why[WHY_SIZE])
{
    static const char damaged[] = "This saved game is damaged.";
    struct section sections[MOST_SECTIONS];
    struct reader reader = read_from(file, size);
    const unsigned char *start = get_data(&reader, sizeof(mark));
    char seen[TABLE_COUNT + 1] = {0}, problem[WHY_SIZE - 40];
    uint32_t format, schema, count, i;
    uint64_t features;

    if (start == NULL || memcmp(start, mark, sizeof(mark)) != 0) {
        return fail(why, "This is not a saved game of gpm2x.");
    }
    format = get_u32(&reader);
    schema = get_u32(&reader);
    features = get_u64(&reader);
    count = get_u32(&reader);
    if (reader.has_failed || format == 0 || schema == 0) {
        return fail(why, damaged);
    }
    if (format > FORMAT || schema > MODEL_SCHEMA || (features & ~(uint64_t)FEATURES_KNOWN) != 0) {
        return fail(why, "This saved game was made by a newer version of gpm2x.");
    }
    if (count > MOST_SECTIONS) {
        return fail(why, damaged);
    }
    for (i = 0; i < count; i++) {
        const unsigned char *tag = get_data(&reader, 4);

        if (tag == NULL) {
            return fail(why, damaged);
        }
        memcpy(sections[i].tag, tag, 4);
        sections[i].tag[4] = 0;
        sections[i].codec = get_u32(&reader);
        sections[i].stored = get_u32(&reader);
        sections[i].size = get_u32(&reader);
        sections[i].sum = get_u32(&reader);
    }
    if (reader.has_failed || checksum(file, reader.place) != get_u32(&reader) || reader.has_failed) {
        return fail(why, damaged);
    }
    for (i = 0; i < count; i++) {
        struct bytes content = {0};
        int table, is_good;

        for (table = 0; table < TABLE_COUNT && strcmp(table_tag((enum table_kind)table), sections[i].tag) != 0; table++) {
        }
        if (table == TABLE_COUNT && strcmp(sections[i].tag, ENGINE_TAG) != 0) { /* of a newer version, not needed */
            if (get_data(&reader, sections[i].stored) == NULL) {
                return fail(why, damaged);
            }
            model->unknown_fields++;
            continue;
        }
        if (seen[table]++ || sections[i].size > LARGEST_SECTION) {
            return fail(why, damaged);
        }
        is_good = read_section(&sections[i], &reader, table == TABLE_COUNT ? engine : &content);
        if (is_good && table < TABLE_COUNT) {
            is_good = model_read_table(model, (enum table_kind)table, read_from(content.data, content.size));
        }
        bytes_free(&content);
        if (!is_good) {
            return fail(why, damaged);
        }
    }
    if (bytes_left(&reader) != 0 || ((features & FEATURE_ENGINE_1996) != 0) != (engine->size != 0)) {
        return fail(why, damaged);
    }
    if (!model_check(model, problem, sizeof(problem))) {
        snprintf(why, WHY_SIZE, "This saved game is damaged: %s.", problem);
        return 0;
    }
    return 1;
}

int save_decode(const void *file, size_t size, struct model *model, struct bytes *engine, char why[WHY_SIZE])
{
    if (decode(file, size, model, engine, why)) {
        return 1;
    }
    model_free(model);
    bytes_free(engine);
    return 0;
}

/* Files --------------------------------------------------------------------------------------------------------- */

int is_modern_save(const char *name)
{
    unsigned char start[sizeof(mark)];
    FILE *file = fopen(name, "rb");
    int is_modern;

    if (file == NULL) {
        return 0;
    }
    is_modern = fread(start, 1, sizeof(start), file) == sizeof(start) && memcmp(start, mark, sizeof(mark)) == 0;
    fclose(file);
    return is_modern;
}

/* On the disk, not only on its way there: else a power cut can leave the new name with nothing behind it. */
static int flush_to_disk(FILE *file)
{
#ifdef _WIN32
    return fflush(file) == 0 && _commit(_fileno(file)) == 0;
#else
    return fflush(file) == 0 && fsync(fileno(file)) == 0;
#endif
}

static int move_file(const char *name, const char *new_name)
{
#ifdef _WIN32
    return MoveFileExA(name, new_name, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    return rename(name, new_name) == 0;
#endif
}

int save_write_file(const char *name, const struct bytes *file, char why[WHY_SIZE])
{
    char new_name[1024], old_name[1024];
    FILE *output;
    int is_written, had_old;

    if (snprintf(new_name, sizeof(new_name), "%s.tmp", name) >= (int)sizeof(new_name)
        || snprintf(old_name, sizeof(old_name), "%s.bak", name) >= (int)sizeof(old_name)) {
        return fail(why, "The name of the file is too long.");
    }
    output = fopen(new_name, "wb");
    if (output == NULL) {
        return fail(why, "The file cannot be written.");
    }
    is_written = fwrite(file->data, 1, file->size, output) == file->size && flush_to_disk(output);
    is_written &= fclose(output) == 0;
    if (!is_written) {
        remove(new_name);
        return fail(why, "The file cannot be written. Is the disk full?");
    }
    had_old = move_file(name, old_name);
    if (!move_file(new_name, name)) {
        if (had_old) {
            move_file(old_name, name);
        }
        remove(new_name);
        return fail(why, "The saved game cannot be replaced. Is it open in another program?");
    }
    return 1;
}

int save_read_file(const char *name, struct bytes *file, char why[WHY_SIZE])
{
    unsigned char part[4096];
    FILE *input = fopen(name, "rb");
    size_t size;
    int has_error;

    if (input == NULL) {
        return fail(why, "The file cannot be opened.");
    }
    while ((size = fread(part, 1, sizeof(part), input)) > 0 && file->size <= LARGEST_FILE) {
        put_data(file, part, size);
    }
    has_error = ferror(input);
    fclose(input);
    if (has_error || file->has_failed || file->size > LARGEST_FILE) {
        bytes_free(file);
        return fail(why, "The file cannot be read.");
    }
    return 1;
}

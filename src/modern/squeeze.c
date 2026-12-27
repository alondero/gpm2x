/* Repeats: number of plain bytes, these bytes, length of the repeat, how far back. Made for the state of the 1996 game,
 * which is mostly zeros and tables of similar records. */
#include <stdlib.h>
#include <string.h>

#include "save.h"

#define SHORTEST 4
#define PLACES 16384 /* where the last bytes with this hash began */

static uint32_t hash_at(const unsigned char *data)
{
    return (data[0] | (uint32_t)data[1] << 8 | (uint32_t)data[2] << 16 | (uint32_t)data[3] << 24) * 2654435761u >> 18;
}

void squeeze(const void *data, size_t size, struct bytes *result)
{
    const unsigned char *bytes = data;
    size_t *places = calloc(PLACES, sizeof(*places)); /* plus 1; 0 is none */
    size_t start = 0, i = 0, length, before;

    if (places == NULL) {
        result->has_failed = 1;
        return;
    }
    while (i + SHORTEST <= size) {
        uint32_t hash = hash_at(bytes + i);

        before = places[hash];
        places[hash] = i + 1;
        length = 0;
        if (before != 0) {
            while (i + length < size && bytes[before - 1 + length] == bytes[i + length]) {
                length++;
            }
        }
        if (length < SHORTEST) {
            i++;
            continue;
        }
        put_block(result, bytes + start, i - start);
        put_number(result, length);
        put_number(result, i - (before - 1));
        i += length;
        start = i;
    }
    if (start < size) {
        put_block(result, bytes + start, size - start);
    }
    free(places);
}

int unsqueeze(const void *data, size_t size, size_t result_size, struct bytes *result)
{
    struct reader reader = read_from(data, size);
    size_t start = result->size;

    while (bytes_left(&reader) > 0) {
        struct reader plain = get_block(&reader);
        uint64_t length, back;

        if (reader.has_failed || plain.size > result_size - (result->size - start)) {
            return 0;
        }
        put_data(result, plain.data, plain.size);
        if (bytes_left(&reader) == 0) {
            break;
        }
        length = get_number(&reader);
        back = get_number(&reader);
        if (reader.has_failed || result->has_failed || length > result_size - (result->size - start) || back == 0
            || back > result->size - start) {
            return 0;
        }
        while (length-- > 0 && !result->has_failed) { /* one by one: a repeat may run into itself */
            put_byte(result, result->data[result->size - (size_t)back]);
        }
    }
    return !reader.has_failed && !result->has_failed && result->size - start == result_size;
}

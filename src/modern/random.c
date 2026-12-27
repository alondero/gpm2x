#include <string.h>

#include "random.h"

uint64_t stream_bits(struct stream_row *stream) /* SplitMix64 */
{
    uint64_t value = (uint64_t)stream->state + 0x9e3779b97f4a7c15ull;

    stream->state = (int64_t)value;
    value = (value ^ value >> 30) * 0xbf58476d1ce4e5b9ull;
    value = (value ^ value >> 27) * 0x94d049bb133111ebull;
    return value ^ value >> 31;
}

int stream_below(struct stream_row *stream, int count)
{
    uint64_t range = count > 0 ? count : 1, last = UINT64_MAX - UINT64_MAX % range, value;

    do {
        value = stream_bits(stream);
    } while (value >= last); /* the numbers up there would favour the low ones */
    return (int)(value % range);
}

struct stream_row *stream_for(struct model *model, const char *name)
{
    const struct career_row *career;
    struct stream_row *stream;
    char whole[TEXT_SIZE];
    int i;

    set_text(whole, name);
    for (i = 0; i < model_count(model, TABLE_STREAM); i++) {
        stream = model_at(model, TABLE_STREAM, i);
        if (strcmp(stream->name, whole) == 0) {
            return stream;
        }
    }
    career = model_count(model, TABLE_CAREER) ? model_at(model, TABLE_CAREER, 0) : NULL;
    stream = model_add(model, TABLE_STREAM);
    set_text(stream->name, whole);
    stream->state = (int64_t)(digest_of(whole, strlen(whole)) ^ (uint64_t)(career ? career->seed : 0));
    stream_bits(stream); /* so that similar seeds part at once */
    return stream;
}

#include <stdlib.h>
#include <string.h>

#include "bytes.h"

void bytes_free(struct bytes *bytes)
{
    free(bytes->data);
    memset(bytes, 0, sizeof(*bytes));
}

void put_data(struct bytes *bytes, const void *data, size_t size)
{
    if (bytes->has_failed || size == 0) {
        return;
    }
    if (size > bytes->room - bytes->size) {
        size_t room = bytes->room ? bytes->room : 256;
        unsigned char *larger;

        while (room - bytes->size < size && room <= SIZE_MAX / 2) {
            room *= 2;
        }
        larger = room - bytes->size < size ? NULL : realloc(bytes->data, room);
        if (larger == NULL) {
            bytes->has_failed = 1;
            return;
        }
        bytes->data = larger;
        bytes->room = room;
    }
    memcpy(bytes->data + bytes->size, data, size);
    bytes->size += size;
}

void put_byte(struct bytes *bytes, unsigned int value)
{
    unsigned char byte = (unsigned char)value;

    put_data(bytes, &byte, 1);
}

void put_u32(struct bytes *bytes, uint32_t value)
{
    int i;

    for (i = 0; i < 4; i++) {
        put_byte(bytes, value >> 8 * i & 0xff);
    }
}

void put_u64(struct bytes *bytes, uint64_t value)
{
    put_u32(bytes, (uint32_t)value);
    put_u32(bytes, (uint32_t)(value >> 32));
}

void put_number(struct bytes *bytes, uint64_t value)
{
    for (; value >= 0x80; value >>= 7) {
        put_byte(bytes, (unsigned int)(value & 0x7f) | 0x80);
    }
    put_byte(bytes, (unsigned int)value);
}

void put_signed(struct bytes *bytes, int64_t value)
{
    put_number(bytes, value < 0 ? ~((uint64_t)value << 1) : (uint64_t)value << 1);
}

void put_block(struct bytes *bytes, const void *data, size_t size)
{
    put_number(bytes, size);
    put_data(bytes, data, size);
}

struct reader read_from(const void *data, size_t size)
{
    struct reader reader = {0};

    reader.data = data;
    reader.size = size;
    return reader;
}

size_t bytes_left(const struct reader *reader)
{
    return reader->has_failed ? 0 : reader->size - reader->place;
}

const unsigned char *get_data(struct reader *reader, size_t size)
{
    if (reader->has_failed || size > reader->size - reader->place) {
        reader->has_failed = 1;
        return NULL;
    }
    reader->place += size;
    return reader->data + (reader->place - size);
}

unsigned int get_byte(struct reader *reader)
{
    const unsigned char *data = get_data(reader, 1);

    return data ? *data : 0;
}

uint32_t get_u32(struct reader *reader)
{
    const unsigned char *data = get_data(reader, 4);

    return data ? data[0] | (uint32_t)data[1] << 8 | (uint32_t)data[2] << 16 | (uint32_t)data[3] << 24 : 0;
}

uint64_t get_u64(struct reader *reader)
{
    uint64_t low = get_u32(reader);

    return low | (uint64_t)get_u32(reader) << 32;
}

uint64_t get_number(struct reader *reader)
{
    uint64_t value = 0;
    unsigned int byte;
    int shift;

    for (shift = 0; shift < 64; shift += 7) {
        byte = get_byte(reader);
        if (shift == 63 && byte > 1) {
            break;
        }
        value |= (uint64_t)(byte & 0x7f) << shift;
        if (byte < 0x80) {
            return reader->has_failed ? 0 : value;
        }
    }
    reader->has_failed = 1;
    return 0;
}

int64_t get_signed(struct reader *reader)
{
    uint64_t value = get_number(reader);

    return (int64_t)(value >> 1 ^ (0 - (value & 1)));
}

struct reader get_block(struct reader *reader)
{
    uint64_t size = get_number(reader);
    const unsigned char *data = size > bytes_left(reader) ? NULL : get_data(reader, (size_t)size);
    struct reader block = read_from(data, data ? (size_t)size : 0);

    if (data == NULL) {
        block.has_failed = reader->has_failed = 1;
    }
    return block;
}

uint32_t checksum(const void *data, size_t size)
{
    const unsigned char *byte = data;
    uint32_t value = 0xffffffffu;
    int bit;

    while (size-- > 0) {
        value ^= *byte++;
        for (bit = 0; bit < 8; bit++) {
            value = value >> 1 ^ (0xedb88320u & (0 - (value & 1)));
        }
    }
    return ~value;
}

uint64_t digest_of(const void *data, size_t size)
{
    const unsigned char *byte = data;
    uint64_t value = 14695981039346656037ull;

    while (size-- > 0) {
        value = (value ^ *byte++) * 1099511628211ull;
    }
    return value;
}

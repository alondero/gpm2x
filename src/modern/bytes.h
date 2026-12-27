/* Growing buffers, and reading from data that may be damaged. src/modern/ is plain C99 without headers of Windows or of the
 * game, for 32 and 64 bits; docs/MODERN.md describes it.
 */
#ifndef GPM2X_BYTES_H
#define GPM2X_BYTES_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 8) /* the files of the game are compiled with 2 (CMakeLists.txt) */

/* A failed allocation sets has_failed, and all later writes do nothing. So it is enough to ask once, at the end. */
struct bytes {
    unsigned char *data;
    size_t size, room;
    int has_failed;
};

void bytes_free(struct bytes *bytes);
void put_data(struct bytes *bytes, const void *data, size_t size);
void put_byte(struct bytes *bytes, unsigned int value);
void put_u32(struct bytes *bytes, uint32_t value);       /* four bytes, the lowest first */
void put_u64(struct bytes *bytes, uint64_t value);
void put_number(struct bytes *bytes, uint64_t value);    /* seven bits to a byte: small numbers are short */
void put_signed(struct bytes *bytes, int64_t value);     /* the same, small on both sides of 0 */
void put_block(struct bytes *bytes, const void *data, size_t size); /* its size, then the data */

/* Reading past the end or a number that is too long sets has_failed; from then on everything reads as 0. */
struct reader {
    const unsigned char *data;
    size_t size, place;
    int has_failed;
};

struct reader read_from(const void *data, size_t size);
size_t bytes_left(const struct reader *reader);
const unsigned char *get_data(struct reader *reader, size_t size); /* NULL if there are not so many */
unsigned int get_byte(struct reader *reader);
uint32_t get_u32(struct reader *reader);
uint64_t get_u64(struct reader *reader);
uint64_t get_number(struct reader *reader);
int64_t get_signed(struct reader *reader);
struct reader get_block(struct reader *reader);          /* a reader of its own for what put_block wrote */

uint32_t checksum(const void *data, size_t size);        /* CRC-32, as in ZIP files */
uint64_t digest_of(const void *data, size_t size);       /* FNV-1a, 64 bits; finds differences, not forgeries */

#pragma pack(pop)

#endif

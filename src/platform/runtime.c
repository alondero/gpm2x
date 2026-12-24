/* Functions that the original took from its C runtime or its serial port library, where today's behave differently. */
#include <string.h>

typedef int(__cdecl *comparison)(const void *, const void *);

#define SHORT_RUN 8 /* entries; a run of this length or less is sorted by selection */

static void swap(char *a, char *b, size_t width)
{
    char kept;

    while (a != b && width-- != 0) {
        kept = *a;
        *a++ = *b;
        *b++ = kept;
    }
}

/* Entries that compare equal come out in an order that depends on the exact steps, and the game sorts teams, times and
 * drivers that are equal. These are the steps of the runtime of 1994; the qsort of today takes others.
 */
void __cdecl qsort(void *start, size_t count, size_t width, comparison compare)
{
    char *lows[30], *highs[30];
    char *low = start, *high, *left, *right, *largest;
    int waiting = 0;

    if (count < 2 || width == 0) {
        return;
    }
    high = low + (count - 1) * width;
    for (;;) {
        count = (high - low) / width + 1;
        if (count <= SHORT_RUN) {
            for (; high > low; high -= width) {
                largest = low;
                for (left = low + width; left <= high; left += width) {
                    if (compare(left, largest) > 0) {
                        largest = left;
                    }
                }
                swap(largest, high, width);
            }
        } else {
            swap(low + count / 2 * width, low, width);
            left = low;
            right = high + width;
            for (;;) {
                do {
                    left += width;
                } while (left <= high && compare(left, low) <= 0);
                do {
                    right -= width;
                } while (right > low && compare(right, low) >= 0);
                if (right < left) {
                    break;
                }
                swap(left, right, width);
            }
            swap(low, right, width);
            /* Go on with the shorter part and keep the longer one for later. */
            if (right - low - 1 >= high - left) {
                if (low + width < right) {
                    lows[waiting] = low;
                    highs[waiting++] = right - width;
                }
                if (left < high) {
                    low = left;
                    continue;
                }
            } else {
                if (left < high) {
                    lows[waiting] = left;
                    highs[waiting++] = high;
                }
                if (low + width < right) {
                    high = right - width;
                    continue;
                }
            }
        }
        if (--waiting < 0) {
            return;
        }
        low = lows[waiting];
        high = highs[waiting];
    }
}

void *fill_memory(void *target, int value, size_t size)
{
    return memset(target, value, size);
}

/* The 16-bit check of XMODEM: polynomial 0x1021, highest bit first. Every packet between players ends with it. */
int __fastcall block_checksum(int count, int start, const unsigned char *data)
{
    unsigned short check = (unsigned short)start;
    int bit;

    while (count-- != 0) {
        check ^= (unsigned short)(*data++ << 8);
        for (bit = 0; bit < 8; bit++) {
            check = (unsigned short)(check & 0x8000 ? (check << 1) ^ 0x1021 : check << 1);
        }
    }
    return check;
}

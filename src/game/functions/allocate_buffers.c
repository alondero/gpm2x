/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407f50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

typedef unsigned long SIZE_T;

extern unsigned char text_buffer[];
extern unsigned int buffer_handles[];
extern unsigned char title_buffer[];
extern unsigned int app_instance;
int lock_buffers(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);

unsigned int allocate_buffers(void)
{
    int counter_9 = 0;
    int sizes_8[14] = {
        0x47b80, 0xce40, 0xa4cc, 0xf610, 0x9790, 64000, 0x6780, 0xd480, 62000, 62000, 60000, 62000, 62000, 0
    };

    for (; counter_9 < 0xe; counter_9 = counter_9 + 1) {
        if (sizes_8[counter_9] != 0) {
            buffer_handles[counter_9] = GlobalAlloc(0, sizes_8[counter_9]);
            if (buffer_handles[counter_9] == 0) {
                while (0 < counter_9) {
                    counter_9 = counter_9 - 1;
                    GlobalFree((HGLOBAL)buffer_handles[counter_9]);
                }
                show_message(0, load_text(0x12f7), load_title(0x12f8), 0);
                return 0;
            }
        }
        else {
            buffer_handles[counter_9] = 0;
        }
    }
    lock_buffers();
    return 1;
}

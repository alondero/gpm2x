/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e7850.

#include "news.h"

unsigned int news_is_new(struct news_list *list, unsigned char kind)
{
    int i;

    for (i = 0; i < list->count; i = i + 1) {
        if (list->stories[i].kind == kind) {
            return 0;
        }
    }
    return 1;
}

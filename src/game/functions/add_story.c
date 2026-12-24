/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e77e0.

#include "news.h"

int memcpy();

int add_story(struct news_list *list, void *story)
{
    if (list->count >= 58) {
        return 0;
    }
    else {
        memcpy(&list->stories[list->count], story, 0xf0);
        list->count++;
    }
    return 1;
}

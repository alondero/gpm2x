/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e8390.

#include "news.h"

void write_news_story();

void write_every_story()
{
    int i;

    for (i = 0; i < 0x36; i = i + 1) {
        write_news_story(latest_news.stories, 5, i, 0);
    }
}

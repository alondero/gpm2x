/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e78c0.

#include "news.h"

int show_news_page();

void show_race_news()
{
    show_news_page(0, race_news.stories);
}

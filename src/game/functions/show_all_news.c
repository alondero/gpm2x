/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e78e0.

#include "news.h"

int show_news_page();

void show_all_news(int story)
{
    show_news_page(story, latest_news.stories);
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e8320.

#include "news.h"

int add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);
int write_news_story(unsigned int list, unsigned int kind, int subject, unsigned int other_subject);

void add_team_stories(void)
{
    int i;

    for (i = 0; i < 0xd; i = i + 1) {
        add_news(0x23, i, 0);
        add_news(0x24, i, 0);
        write_news_story(latest_news.stories, 0x13, i, 0);
    }
}

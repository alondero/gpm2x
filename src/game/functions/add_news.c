/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e59b0.

#include "news.h"

extern unsigned char shown_news_count;
extern unsigned char more_news_waiting;
extern unsigned char waiting_news_count;
extern unsigned short spare_news[];
int write_news_story(unsigned int list, unsigned int kind, int subject, unsigned int other_subject);
unsigned int news_is_new(int list, unsigned char kind);

void add_news(unsigned int story, unsigned int driver, unsigned int team)
{
    switch(story) {
    case 0:
        latest_news.count = 0;
        race_news.count = 0;
        spare_news[6960] = 0;
        news_flash.count = 0;
        shown_news_count = 0;
        waiting_news_count = 0;
        more_news_waiting = 0;
        break;
    case 0x22:
        write_news_story(race_news.stories, story, driver, team);
        break;
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
        write_news_story(latest_news.stories, story, driver, team);
        break;
    default:
        if (news_is_new(latest_news.stories, story) != 0) {
            write_news_story(latest_news.stories, story, driver, team);
        }
        break;
    }
}

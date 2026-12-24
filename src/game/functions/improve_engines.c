/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bf630.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define rand rand_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memset
#undef rand
#undef sprintf
#undef strcpy
#include "text.h"
#include "news.h"
#include "engine.h"

extern short race_index;
extern unsigned char season_number;
extern char manufacturer_names;
extern char text_buffer[];
extern int app_instance;
char * trim_name(char *name, char *trimmed);
char add_story(int list, void *story);
int memset();
int rand();
int sprintf();
int strcpy();

void improve_engines(void)
{
    unsigned char manufacturer_done[16];
    struct news_story story;
    int other_engine;
    unsigned char trimmed_2[72];

    memset(manufacturer_done, 0, 0x10);
    strcpy(story.picture, "img63.pcx");
    story.unread_dc = 0x139;
    story.unread_de = 0x96;
    story.kind = 0x29;
    story.flags = 0;
    for (other_engine = 0; other_engine < 0x10; other_engine = other_engine + 1) {
        if (((rand() * 3) / 0x7fff == 0) && (manufacturer_done[engines[other_engine].manufacturer] == 0))
        {
            engines[other_engine].horsepower = engines[other_engine].horsepower + 10
                ;
            engines[other_engine].age = 0;
            if ((season_number != 9) || (race_index != 0)) {
                trim_name(&manufacturer_names + engines[other_engine].name * 0x14, trimmed_2);
                sprintf(story.text, load_text(0x25f7), trimmed_2);
                add_story(&latest_news, &story);
            }
        }
        manufacturer_done[engines[other_engine].manufacturer] = 1;
    }
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e7a80.

extern unsigned char cheats_on;
extern unsigned int pressed_key;
int add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);
int add_every_story(void);
int add_team_stories(void);
int write_every_story(void);

void news_page_key(void)
{
    if (cheats_on != 0) {
        if (pressed_key == 0x61) {
            add_every_story();
        }
        if (pressed_key == 100) {
            write_every_story();
        }
        if (pressed_key == 0x74) {
            add_team_stories();
        }
        if (pressed_key == 99) {
            add_news(0, 0, 0);
        }
    }
}

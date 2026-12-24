/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e8160.

extern unsigned char news_page_stories;
extern unsigned char news_page_teams;
extern unsigned char news_page_values;
extern unsigned char news_flash_story;
extern unsigned int page_choice_1;
int draw_news_page(void);

void draw_news_flash_page(void)
{
    int kept_values;
    unsigned int kept_choice;
    int kept_stories;
    int old_teams;

    kept_stories = news_page_stories;
    old_teams = news_page_teams;
    kept_values = news_page_values;
    kept_choice = page_choice_1;
    page_choice_1 = 0;
    news_page_stories = news_flash_story;
    draw_news_page();
    page_choice_1 = kept_choice;
    news_page_stories = kept_stories;
    news_page_teams = old_teams;
    news_page_values = kept_values;
}

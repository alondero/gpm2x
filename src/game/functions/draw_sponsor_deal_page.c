/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047a5e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "team.h"

extern unsigned char offered_sponsor;
extern unsigned int deal_amount;
extern unsigned int page_choice_1;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern short player_team;
extern unsigned int app_instance;
extern unsigned char * sponsor_names[];
int draw_text(unsigned char *text, int x, int y, int font);
char * trim_name(char *name, char *trimmed);
int draw_sponsor_zones_page(void);
int restore_area(int x, int y, int width, int height);
char * prefixed_money_text(int prefix, int amount);
int sprintf();

void draw_sponsor_deal_page(void)
{
    int saved_mode_6;
    char this_text[100];
    int i;
    unsigned char sponsor_name_2[32];

    i = 0xea;
    saved_mode_6 = page_choice_1;
    page_choice_1 = (unsigned int)offered_sponsor;
    draw_sponsor_zones_page();
    page_choice_1 = saved_mode_6;
    restore_area(0xd6, 0x136, 0xfa, 0x6b);
    trim_name(sponsor_names[offered_sponsor], sponsor_name_2);
    sprintf(this_text, load_text(0x1888), sponsor_name_2);
    draw_text(this_text, i, 0x13a, 0);
    sprintf(this_text, load_text(0x1889),
        prefixed_money_text("", deal_amount),
        &team_names + (unsigned int)teams[player_team].name * 0x14);
    draw_text(this_text, i, 0x14a, 0);
    sprintf(this_text, load_text(0x188a));
    draw_text(this_text, i, 0x15a, 0);
    sprintf(this_text, load_text(0x188b));
    draw_text(this_text, i, 0x168, 0);
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004248d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strchr
#undef strcpy
#include "text.h"
#include "team.h"

extern short page_context;
extern char team_names;
extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int panel_x;
extern char staff_kind;
extern int app_instance;
extern unsigned char * manager_names[];
int draw_text(unsigned char *text, int x, int y, int font);
int load_backdrop(char *name, unsigned int flags);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
int find_department_head(unsigned int kind, unsigned int team);
char * trim_name(char *name, char *trimmed);
int sign_staff_member();
int sprintf();
int strcat();
int strchr();
int strcpy();

void draw_letter_page(void)
{
    int the_count;
    int person_2;
    char *name;
    int this_saved;
    int i;
    int ability;
    UINT stringid_2;
    char this_text[200];

    i = 0x41;
    this_saved = panel_x;
    panel_x = 0x6e;
    panel_y = 0x19;
    text_colour = 0xb;
    load_backdrop("peracc.pcx", 0x34);
    strcpy(this_text, load_text(0x1979));
    trim_name(manager_names[teams[player_team].manager],
        strchr(this_text, 0));
    strcat(this_text, ",");
    text_colour = 0xb;
    draw_text(this_text, panel_x + 0x1e, 0x32, 0);
    person_2 = teams[player_team].contracts[staff_kind - 4].person;
    name = teams[player_team].contracts[staff_kind - 4].name;
    ability = teams[player_team].contracts[staff_kind - 4].ability;
    if (page_context == 10) {
        sign_staff_member((int)player_team, (int)staff_kind,
            find_department_head((int)staff_kind, (int)player_team), person_2);
    }
    switch(ability) {
    case 0:
    case 1:
        the_count = 5;
        stringid_2 = 0x36f;
        break;
    case 2:
    case 3:
        the_count = 4;
        stringid_2 = 0x368;
        break;
    case 4:
    case 5:
        the_count = 2;
        stringid_2 = 0x360;
        break;
    case 6:
    case 7:
        the_count = 3;
        stringid_2 = 0x35a;
        break;
    case 8:
    case 9:
        the_count = 4;
        stringid_2 = 0x353;
        break;
    }
    text_colour = 0xb;
    while ((the_count--) > 0) {
        sprintf(this_text, load_text(stringid_2++),
            &team_names + (unsigned int)teams[player_team].name * 0x14);
        i = i + 0x10;
        draw_text(this_text, panel_x + 0x1e, i, 0);
    }
    i = i + 0x10;
    i = i + 0x10;
    draw_text(load_text(0x197a), panel_x + 0x1e, i, 0);
    i = i + 0x10;
    draw_coloured_panel_text(name, 0x50, i, 0xb);
    panel_x = this_saved;
}

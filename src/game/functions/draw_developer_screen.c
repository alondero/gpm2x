/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d2dd0.

#include "team.h"

extern int page_choice_2;
extern char mechanic_names;
extern char team_names;
extern char engineer_names;
extern char designer_names;
extern char driver_names;
extern char commercial_manager_names;
extern short player_team;
extern char text_colour;
extern unsigned char * research_line_names[];
extern unsigned char * component_names[];
extern unsigned char * manager_names[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int fill_area(int x, int y, int width, int height, int colour);
int show_developer_row(int team, int redraw);

void draw_developer_screen(unsigned int screen)
{
    int team;

    team = 0;
    text_colour = 0xb;
    switch(screen) {
    case 0:
        draw_text("OPTION 13 - SYSTEM SECURITY", 0xfa, 0x23, 0);
        draw_text("TEAM", 0x96, 0x50, 0);
        draw_text("MANAGER", 0x96, 0x6e, 0);
        draw_text("ENTER PASSWORD", 0x96, 0x8c, 0);
        draw_text("---->", 0x122, 0x50, 0);
        draw_text("---->", 0x122, 0x6e, 0);
        draw_text("---->", 0x122, 0x8c, 0);
        draw_text(&team_names + (unsigned int)teams[player_team].name * 0x14, 0x15e, 0x50
            , 0);
        draw_text(manager_names[teams[player_team].manager],
            0x15e, 0x6e, 0);
        draw_text("Please enter your password:", 0x96, 0xd7, 0);
        break;
    case 1:
        draw_text("OPTION 13 - MAIN MENU", 0xfa, 0x23, 0);
        draw_text("1. DRIVER AIDS", 200, 0x50, 0);
        draw_text("2. INTERNAL PARTS", 200, 100, 0);
        draw_text("3. EXTERNAL PARTS", 200, 0x78, 0);
        draw_text("4. EXIT", 200, 0x8c, 0);
        draw_text("Please select 1 to 4", 0x1b8, 300, 0);
        break;
    case 2:
        draw_text("OPTION 13 - DRIVER AIDS", 0xfa, 0x23, 0);
        for (; team < 9; team = team + 1) {
            draw_number(team + 1, 200, team * 0x14 + 0x50, 0);
            draw_text(research_line_names[team], 0xdc, team * 0x14 + 0x50, 0);
            show_developer_row(team, 0);
        }
        draw_text("Return to main menu", 0x1b8, 300, 0);
        break;
    case 3:
        draw_text("OPTION 13 - CAR INTERNALS", 0xfa, 0x23, 0);
        for (; team < 0xb; team = team + 1) {
            draw_number(team + 1, 200, team * 0x14 + 0x50, 0);
            if (team == 10) {
                draw_text("Ballast", 0xdc, team * 0x14 + 0x50, 0);
            }
            else {
                draw_text(component_names[team], 0xdc, team * 0x14 + 0x50, 0);
            }
            show_developer_row(team, 0);
        }
        draw_text("Return to main menu", 0x1b8, 300, 0);
        break;
    case 4:
        draw_text("OPTION 13 - CAR EXTERNALS", 0xfa, 0x23, 0);
        for (; team < 6; team = team + 1) {
            draw_number(team + 1, 200, team * 0x14 + 0x50, 0);
            draw_text(component_names[team + 11], 0xdc, team * 0x14 + 0x50, 0);
            show_developer_row(team, 0);
        }
        draw_text("Return to main menu", 0x1b8, 300, 0);
        break;
    case 10:
        switch(page_choice_2) {
        case 0:
            draw_text("OPTION 13 - TEAM DATA", 0xfa, 0x23, 0);
            for (; team < 0x10; team = team + 1) {
                draw_text(&team_names + (unsigned int)teams[team].name * 0x14, 100,
                    team * 0xf + 0x3c, 0);
            }
            break;
        case 1:
            draw_text("OPTION 13 - DESIGNERS", 0xfa, 0x23, 0);
            for (; team < 0x10; team = team + 1) {
                draw_text(&designer_names + team * 0x14, 100, team * 0xf + 0x3c, 0);
            }
            break;
        case 2:
            draw_text("OPTION 13 - ENGINEERS", 0xfa, 0x23, 0);
            for (; team < 0x10; team = team + 1) {
                draw_text(&engineer_names + team * 0x14, 100, team * 0xf + 0x3c, 0);
            }
            break;
        case 3:
            draw_text("OPTION 13 - COMMERCIAL", 0xfa, 0x23, 0);
            for (; team < 0x10; team = team + 1) {
                draw_text(&commercial_manager_names + team * 0x14, 100, team * 0xf + 0x3c, 0);
            }
            break;
        case 4:
            draw_text("OPTION 13 - MECHANIC", 0xfa, 0x23, 0);
            for (; team < 0x10; team = team + 1) {
                draw_text(&mechanic_names + team * 0x14, 100, team * 0xf + 0x3c, 0);
            }
            break;
        case 5:
            draw_text("OPTION 13 - DRIVERS (page 1)", 0xe6, 0x23, 0);
            for (; team < 0x10; team = team + 1) {
                draw_text(&driver_names + team * 0x15, 100, team * 0xf + 0x3c, 0);
            }
            break;
        case 6:
            draw_text("OPTION 13 - DRIVERS (page 2)", 0xe6, 0x23, 0);
            for (; team < 0x10; team = team + 1) {
                draw_text(&driver_names + (team + 0x10) * 0x15, 100, team * 0xf + 0x3c, 0);
            }
            break;
        case 7:
            draw_text("OPTION 13 - DRIVERS (page 3)", 0xe6, 0x23, 0);
            for (; team < 0x10; team = team + 1) {
                draw_text(&driver_names + (team + 0x20) * 0x15, 100, team * 0xf + 0x3c, 0);
            }
            break;
        }
        draw_text("Next...", 100, team * 0xf + 0x3c, 0);
        fill_area(0x140, 0x37, 0x104, 0x104, 10);
        break;
    case 0xb:
        draw_text("OPTION 13 - RAW/EDY IMPORT", 0xfa, 0x23, 0);
        fill_area(0xe6, 0x3c, 0x168, 0xfa, 0xe);
        draw_text("Filename", 0x32, 0x8c, 0);
        draw_text("Width", 0x32, 0xaa, 0);
        draw_text("Height", 0x32, 200, 0);
        draw_text("Frames", 0x32, 0xe6, 0);
        draw_text("Import", 0x32, 0x104, 0);
        draw_text("Animate", 0x32, 0x122, 0);
        break;
    }
}

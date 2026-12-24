/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e3510.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strcpy
#include "text.h"
#include "engine.h"
#include "track.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned int page_choice_1;
extern unsigned char mechanic_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
extern unsigned char manufacturer_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned char title_buffer[];
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned char *country_names;
extern unsigned char * manager_names[];
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
unsigned char * next_contract(int team, int role);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);
int find_driver(unsigned int team, unsigned int seat);
int icon_bar_action(void);
char * trim_name(char *name, char *trimmed);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);
int sprintf();
int strcat();
int strcpy();

void draw_personnel_summary_page(void)
{
    int the_head;
    unsigned int unread_2;
    int this_loopj;
    int switchi_2;
    int the_ypos;
    unsigned char *the_contract;
    int engine_seasons_8;
    char trimmed_3[92];
    char trimmed_2[92];

    switchi_2 = 0;
    draw_page_background(0x39);
    text_colour = 0xb;
    draw_text_pair(load_text(0x3b3a), load_title(0x3b3b), 0x2d, 0x38);
    text_colour = 0xb;
    draw_text(load_text(0x22c3), 0xa7, 0x79, 0);
    draw_text(load_text(0x22c4), 0x14e, 0x79, 0);
    draw_text(load_text(0x22c5), 0x7e, 0xf8, 0);
    draw_text(load_text(0x22c6), 0x13e, 0xf8, 0);
    draw_text(load_text(0x22c7), 0x129, 0x177, 0);
    draw_text(load_text(100), 0x32, 0x5a, 0);
    draw_text(load_text(0x65), 0x121, 0x5a, 0);
    the_ypos = 0x78;
    for (this_loopj = 0; this_loopj < 5; this_loopj = this_loopj + 1) {
        the_ypos = the_ypos + 0x14;
        draw_text(load_text(this_loopj + 0x66), 0x31, the_ypos, 0);
    }
    the_ypos = 0xf8;
    for (this_loopj = 0; this_loopj < 3; this_loopj = this_loopj + 1) {
        the_ypos = the_ypos + 0x14;
        draw_text(load_text(this_loopj + 0x6b), 0x31, the_ypos, 0);
    }
    the_ypos = 0x146;
    for (this_loopj = 0; this_loopj < 3; this_loopj = this_loopj + 1) {
        the_ypos = the_ypos + 0x14;
        draw_text(load_text(this_loopj + 0x6e), 0x31, the_ypos, 0);
    }
    draw_text(load_text(0x71), 0x129, 0x158, 0);
    text_colour = 0xdc;
    for (switchi_2 = 0; switchi_2 < 0xf; switchi_2 = switchi_2 + 1) {
        engine_seasons_8 = -1;
        unread_2 = -1;
        trimmed_2[0] = 0;
        switch(switchi_2) {
        case 0:
            strcpy(trimmed_3, manager_names[teams[page_choice_1].manager]
                );
            draw_text(trimmed_3, 0x9e, 0x5a, 0);
            break;
        case 1:
            sprintf(trimmed_3, "%s, %s",
                tracks[(unsigned int)teams[page_choice_1].home_circuit].name,
                (&country_names)
                [tracks[(unsigned int)teams[page_choice_1].home_circuit].country]
                );
            draw_text(trimmed_3, 0x169, 0x5a, 0);
            break;
        case 2:
            the_head = find_designer(page_choice_1);
            strcpy(trimmed_3, &designer_names + designers[the_head].id * 0x14);
            if (0 < designers[the_head].contract_left) {
                the_head = (unsigned int)teams[page_choice_1].contracts[0].person;
                if (the_head == 0x21) {
                    strcpy(trimmed_2, load_text(0x21ff));
                }
                else if (the_head == 0x20) {
                    strcpy(trimmed_2, (char *)&teams[page_choice_1] + 0x3c6);
                }
                else {
                    strcpy(trimmed_2, &designer_names + designers[the_head].id * 0x14);
                }
            }
            else {
                strcpy(trimmed_2, trimmed_3);
            }
            draw_text(trimmed_3, 0xa5, 0x8e, 0);
            draw_text(trimmed_2, 0x14d, 0x8e, 0);
            break;
        case 3:
            the_head = find_engineer(page_choice_1);
            strcpy(trimmed_3, &engineer_names + engineers[the_head].id * 0x14);
            if (0 < engineers[the_head].contract_left) {
                the_head = (unsigned int)teams[page_choice_1].contracts[1].person;
                if (the_head == 0x21) {
                    strcpy(trimmed_2, load_text(0x21ff));
                }
                else if (the_head == 0x20) {
                    strcpy(trimmed_2, (char *)&teams[page_choice_1] + 0x3fa);
                }
                else {
                    strcpy(trimmed_2, &engineer_names + engineers[the_head].id * 0x14);
                }
            }
            else {
                strcpy(trimmed_2, trimmed_3);
            }
            draw_text(trimmed_3, 0xa5, 0xa2, 0);
            draw_text(trimmed_2, 0x14d, 0xa2, 0);
            break;
        case 4:
            the_head = find_mechanic(page_choice_1);
            strcpy(trimmed_3, &mechanic_names + designers[the_head].id * 0x14);
            if (0 < mechanics[the_head].contract_left) {
                the_head = (unsigned int)teams[page_choice_1].contracts[2].person;
                if (the_head == 0x21) {
                    strcpy(trimmed_2, load_text(0x21ff));
                }
                else if (the_head == 0x20) {
                    strcpy(trimmed_2, (char *)&teams[page_choice_1] + 0x42e);
                }
                else {
                    strcpy(trimmed_2, &mechanic_names + mechanics[the_head].id * 0x14);
                }
            }
            else {
                strcpy(trimmed_2, trimmed_3);
            }
            draw_text(trimmed_3, 0xa5, 0xb6, 0);
            draw_text(trimmed_2, 0x14d, 0xb6, 0);
            break;
        case 5:
            the_head = find_commercial_manager(page_choice_1);
            strcpy(trimmed_3, &commercial_manager_names + designers[the_head].id * 0x14);
            if (0 < commercial_managers[the_head].contract_left) {
                the_head = (unsigned int)teams[page_choice_1].contracts[3].person;
                if (the_head == 0x21) {
                    strcpy(trimmed_2, load_text(0x21ff));
                }
                else if (the_head == 0x20) {
                    strcpy(trimmed_2, (char *)&teams[page_choice_1] + 0x462);
                }
                else {
                    strcpy(trimmed_2, &commercial_manager_names + commercial_managers[the_head].id * 0x14);
                }
            }
            else {
                strcpy(trimmed_2, trimmed_3);
            }
            draw_text(trimmed_3, 0xa5, 0xca, 0);
            draw_text(trimmed_2, 0x14d, 0xca, 0);
            break;
        case 6:
            trim_name(&manufacturer_names +
                engines[(unsigned int)teams[page_choice_1].engine].manufacturer *
                0x14, trimmed_3);
            strcat(trimmed_3, ", ");
            strcat(trimmed_3, (&country_names)
                [engines[(unsigned int)teams[page_choice_1].engine].country]);
            engine_seasons_8 = teams[page_choice_1].engine_seasons;
            if (teams[page_choice_1].engine_races_left != 16) {
                trim_name(&manufacturer_names + (unsigned int)teams[page_choice_1].engine_races_left * 0x14,
                    trimmed_2);
                strcat(trimmed_2, ", ");
                strcat(trimmed_2, (&country_names)
                    [engines[(unsigned int)teams[page_choice_1].engine_races_left].country]);
            }
            else if (0 <= engine_seasons_8) {
                sprintf(trimmed_2, load_text(0x106a), (unsigned int)engine_seasons_8);
            }
            draw_text(trimmed_3, 0xa5, 0xde, 0);
            draw_text(trimmed_2, 0x14d, 0xde, 0);
            break;
        case 7:
        case 8:
        case 9:
            the_head = find_driver(page_choice_1, switchi_2 - 7) - 1;
            if (the_head < 0) break;
            sprintf(trimmed_3, load_text(0x22c8), driver_name(the_head),
                (unsigned int)drivers[the_head].contract_races_left);
            draw_text(trimmed_3, 0x7c, (switchi_2 - 7) * 0x14 + 0x10c, 0);
            the_contract = (unsigned char *)next_contract(page_choice_1, switchi_2 - 7);
            if (the_contract[0x30] != 0) {
                the_head = (unsigned int)*the_contract;
                if (the_head < 0x4e) {
                    sprintf(trimmed_3, load_text(0x22c8), driver_name(the_head), (unsigned int)the_contract[6]);
                    draw_text(trimmed_3, 0x143, (switchi_2 - 7) * 0x14 + 0x10c, 0);
                }
            }
            else {
                draw_text(load_text(0x21ff), 0x143, (switchi_2 - 7) * 0x14 + 0x10c, 0);
            }
            break;
        case 10:
            sprintf(trimmed_3, "%d", (unsigned int)teams[page_choice_1].season_wins);
            draw_text(trimmed_3, 0xd4, 0x158, 0);
            break;
        case 0xb:
            sprintf(trimmed_3, "%d", (unsigned int)teams[page_choice_1].season_seconds);
            draw_text(trimmed_3, 0xd4, 0x16c, 0);
            break;
        case 0xc:
            sprintf(trimmed_3, "%d", (unsigned int)teams[page_choice_1].season_thirds);
            draw_text(trimmed_3, 0xd4, 0x180, 0);
            break;
        case 0xd:
            sprintf(trimmed_3, "%d", (unsigned int)teams[page_choice_1].points);
            draw_text(trimmed_3, 0x1cc, 0x158, 0);
            break;
        case 0xe:
            sprintf(trimmed_3, "%d", teams[page_choice_1].position + 1);
            draw_text(trimmed_3, 0x1cc, 0x178, 0);
            break;
        default:
            icon_bar_action();
            break;
        }
    }
    draw_picture(teams[page_choice_1].livery, 0x192, 0x30, 0x80, 0x1e, graphics_buffer);
}

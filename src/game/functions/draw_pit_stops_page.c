/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00513da0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "car.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char team_names;
extern char text_buffer[];
extern char team_logo;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern char page_background;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int load_team_logo(void);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int restore_screen(void);
int load_helmet(unsigned int driver);
int draw_team_car(int team, int seat, int place, unsigned int flags);
int draw_laps_to_stop(int redraw);
int draw_driver_comments(int redraw);
int draw_empty_pit_laps(int draw);
int draw_tyre_sets(int redraw);
int car_number(int car);
int sprintf();

void draw_pit_stops_page(void)
{
    int this_dead78;
    int dead74_2;
    int x;
    int p;
    char text_9[100];
    int driver_a;

    dead74_2 = 0;
    this_dead78 = 0;
    p = 0x28;
    if (page_background != '_') {
        sprintf(text_9, "pit_scr.pcx");
        load_backdrop(text_9, 4);
        save_screen();
        page_background = '_';
    }
    else {
        restore_screen();
    }
    draw_team_car(page_choice_1, page_choice_2, 2, 0x7fff);
    load_backdrop("pit_men.pcx", 0x34);
    text_colour = 10;
    draw_text(&team_names + (unsigned int)teams[page_choice_1].name * 0x14,
        0x250 - text_width(&team_names + (unsigned int)teams[page_choice_1].name * 0x14, 9),
        0xe, 9);
    text_colour = 0xe0;
    draw_text(&team_names + (unsigned int)teams[page_choice_1].name * 0x14,
        0x24e - text_width(&team_names + (unsigned int)teams[page_choice_1].name * 0x14, 9),
        0xc, 9);
    player_team = (unsigned short)page_choice_1;
    load_team_logo();
    draw_picture(0, 600, 7, 0x20, 0x20, &team_logo);
    text_colour = 0xdc;
    p = 0x3d;
    driver_a = (int)cars[page_choice_3].driver;
    sprintf(text_9, "%d: ", car_number(page_choice_3));
    x = draw_text(text_9, 0x33, p, 0);
    if (0x5f < driver_a) {
        driver_a = 0;
    }
    load_helmet(driver_a);
    draw_picture(0, 0x113, 0x28, 0x40, 0x40, scratch_buffer);
    text_colour = 0xb;
    x = draw_text(driver_name(driver_a), x, p, 0);
    draw_text((char *)load_text(0x25ea), 0x33, 0x29, 4);
    if (cars[page_choice_3].status >= STATUS_NOT_RUNNING) {
        text_colour = 0xb;
        draw_text((char *)load_text(0x2407), 0x34, 0x88, 0);
    }
    else {
        p = 0x4e;
        text_colour = 100;
        x = draw_text((char *)load_text(0x23ab), 0xc1, p, 0);
        if (cars[page_choice_3].lap_target <
            (short)(unsigned short)cars[page_choice_3].lap) {
            cars[page_choice_3].lap =
                cars[page_choice_3].lap_target;
        }
        text_colour = 0xb;
        draw_number(cars[page_choice_3].lap, 0xfb, p, 0);
        p = p + 0x12;
        text_colour = 100;
        x = draw_text((char *)load_text(0x1c9f), 0xc1, p, 0);
        text_colour = 0xb;
        draw_number((int)cars[page_choice_3].lap_target, 0xfb, p, 0);
        x = draw_text((char *)load_text(0x277c), 0x33, 0x5a, 0);
        text_colour = 100;
        x = draw_text((char *)load_text(0x25eb), 0xc1, 0x72, 0);
        draw_laps_to_stop(0);
        text_colour = 0xdc;
        p = 0xca;
        draw_text((char *)load_text(0x25ec), 0x33, p, 0);
        draw_centred_text((char *)load_text(0x1c99), 0xb4, p, 0);
        draw_centred_text((char *)load_text(0x1c9a), 0xfa, p, 0);
        draw_centred_text((char *)load_text(0x1c9b), 0x139, p, 0);
        draw_tyre_sets(0);
        text_colour = 0xdc;
        draw_text((char *)load_text(0x1c9d), 0x33, 0x97, 0);
        draw_driver_comments(0);
        draw_empty_pit_laps(0);
    }
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fa210.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "track.h"
#include "car.h"
#include "team.h"

extern int testing_car;
extern int test_seat;
extern int test_team;
extern char weather_now;
extern char team_names;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern char page_background;
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int draw_text();
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int shade_area(int x, int y, int width, int height, int shade);
int load_team_logo(void);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int restore_screen(void);
int load_helmet(unsigned int driver);
int draw_page_title(void);
int draw_team_car(int team, int seat, int place, unsigned int flags);
int draw_test_tyres(int redraw);
int draw_training_area(int redraw);
int draw_test_results_summary(int redraw);
int sprintf();

void draw_testing_page(void)
{
    int i;
    int x;
    char this_text[200];
    int the_local8;

    if (page_background != '_') {
        sprintf(this_text, "test_scr.pcx");
        load_backdrop(this_text, 4);
        draw_page_title();
        draw_team_car(test_team, test_seat, 2, 0x7fff);
        load_backdrop("pit_men.pcx", 0x34);
        i = 0x2e;
        text_colour = 10;
        draw_text(&team_names + (unsigned int)teams[test_team].name * 0x14, i + 2, 0x1ab
            , 9);
        text_colour = 0xe0;
        draw_text(&team_names + (unsigned int)teams[test_team].name * 0x14, i, 0x1a9
            , 9);
        player_team = (unsigned short)test_team;
        load_team_logo();
        text_colour = 0xb;
        x = draw_text(load_text(0x2321), i, 0x37, 4);
        draw_text(session_track.name, x + 7, 0x37, 6);
        text_colour = 0xdc;
        draw_text(load_text(0x2720), i, 0x69, 0);
        text_colour = 0xdc;
        draw_text(load_text(0x2721), i, 0x82, 0);
        text_colour = 0xdc;
        draw_text(load_text(0x3b2d), i, 0x96, 0);
        save_screen();
        page_background = '_';
    }
    else {
        restore_screen();
    }
    load_file_block("racebutt.edy", scratch_buffer, 400, weather_now + 0x4e);
    shade_area(0x262, 0x19, 0x18, 0x18, 0x600);
    draw_bevel(0x262, 0x19, 0x27a, 0x31, 10, 10, 0);
    draw_picture(0, 0x265, 0x1b, 0x14, 0x14, scratch_buffer);
    if (test_seat == -1) {
    }
    else {
        the_local8 = (int)cars[testing_car].driver;
        load_helmet(the_local8);
        draw_picture(0, 0x113, 0x4c, 0x40, 0x40, scratch_buffer);
        text_colour = 0xdc;
        draw_text(load_text(0x271f), 0x2d, 0x50, 0);
        text_colour = 0xb;
        draw_text(driver_name(the_local8), 0x82, 0x50, 0);
        draw_test_tyres(0);
    }
    draw_training_area(0);
    draw_test_results_summary(0);
}

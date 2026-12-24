/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052e910.

#include "text.h"
#include "coverage.h"
#include "window.h"
#include "car.h"
#include "team.h"

extern char draw_two_cars_page[];
extern char shown_tv_text[];
extern unsigned short race_ticks;
extern short two_cars_view_on;
extern int two_cars_message_until;
extern short two_cars_message_count;
extern int page_draw;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern char ui_mode;
extern int app_instance;
extern int scratch_buffer;
extern int load_file_block(int, int, int, char);
extern int draw_text();
extern int driver_name();
extern int draw_picture();
extern int grey_out_screen();
extern int load_page_picture();
extern int load_helmet();
extern int show_area();
extern int stop_race_clock();
extern int play_movie();
extern int draw_weather_report_panel();
extern int end_two_cars_film();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcmp();
extern int strcpy();

void show_two_cars_message(void)
{
    int the_car;
    int other_car_o;
    int kind_4;
    char name_2[20];
    char this_other_name[100];

    if (two_cars_view_on == 0) {
    }
    else {
        if (two_cars_message_count != 0) {
            two_cars_message_count--;
            if (ui_mode != 0xb) {
                return;
            }
            if (page_draw != (int)draw_two_cars_page && windows[0].page_draw != (int)draw_two_cars_page) {
                return;
            }
            kind_4 = two_cars_messages[two_cars_message_count].kind;
            the_car = two_cars_messages[two_cars_message_count].car;
            other_car_o = two_cars_messages[two_cars_message_count].other_car;
            switch (kind_4) {
            case 0xb:
                draw_weather_report_panel();
                break;
            case 0xe:
                stop_race_clock();
                grey_out_screen(1);
                sprintf((int)this_other_name, "flis\\%d%c.fli", the_car, (char)(other_car_o + 0x61));
                if (strcmp((int)this_other_name, (int)shown_tv_text) == 0) {
                    return;
                }
                if (play_movie((int)this_other_name, "NULL", 0xa, 0x114, 0x24, 0, (int)end_two_cars_film) == 0) {
                    end_two_cars_film();
                }
                else {
                    strcpy((int)shown_tv_text, (int)this_other_name);
                    return;
                }
                break;
            default:
                this_other_name[0] = 0;
                sprintf((int)name_2, "tvs\\tyre%c.pcx", teams[cars[the_car].team].livery + 0x41);
                switch (kind_4) {
                case 1:
                case 2:
                    strcpy((int)this_other_name, load_text(0x3ad3));
                    if (the_car > 2 && cars[the_car].position != 0) {
                    }
                    sprintf((int)name_2, "tvs\\end%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    break;
                case 3:
                    sprintf((int)name_2, "tvs\\over%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    strcpy((int)this_other_name, load_text(0x3ad4));
                    break;
                case 4:
                    strcpy((int)this_other_name, load_text(0x3ad5));
                    sprintf((int)name_2, "tvs\\pits%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    break;
                case 5:
                    strcpy((int)this_other_name, load_text(0x3ad6));
                    if (rand() * 2 / 0x7fff == 0) {
                        sprintf((int)name_2, "tvs\\spin%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    }
                    else {
                        sprintf((int)name_2, "tvs\\engb%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    }
                    break;
                case 6:
                    strcpy((int)this_other_name, load_text(0x3ad7));
                    sprintf((int)name_2, "tvs\\end%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    break;
                case 8:
                    strcpy((int)this_other_name, load_text(0x3ad8));
                    sprintf((int)name_2, "tvs\\record_%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    break;
                case 0x11:
                    strcpy((int)this_other_name, load_text(0x3b04));
                    sprintf((int)name_2, "tvs\\record_%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    break;
                case 0x10:
                    sprintf((int)name_2, "tvs\\tens%c.pcx", teams[cars[the_car].team].livery + 0x41);
                case 7:
                case 9:
                case 0xa:
                    strcpy((int)this_other_name, load_text(0x3ad9));
                    break;
                case 0xc:
                    strcpy((int)this_other_name, load_text(0x3adb));
                    sprintf((int)name_2, "tvs\\stall%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    break;
                case 0xf:
                    if (other_car_o != 0) {
                        strcpy((int)this_other_name, load_text(0x3b36));
                    }
                    else {
                        strcpy((int)this_other_name, load_text(0x3b37));
                    }
                    sprintf((int)name_2, "tvs\\over%c.pcx", teams[cars[the_car].team].livery + 0x41);
                    break;
                }
                load_page_picture((int)name_2, 0x115, 0x25, 0x140, 0xc8, 0x14);
                text_colour = 0xb;
                draw_text((int)this_other_name, 0x19b, 0xb9, 0);
                draw_text((int)(team_names + teams[cars[the_car].team].name * 0x14), 0x119, 0xce, 9);
                draw_text(driver_name(cars[the_car].driver), 0x19b, 0xa9, 0);
                load_helmet(cars[the_car].driver);
                draw_picture(0, 0x213, 0xa6, 0x40, 0x40, scratch_buffer);
                load_file_block("resulcar.edy", scratch_buffer, 0xf00, teams[cars[the_car].team].livery);
                draw_picture(0, 0x119, 0xab, 0x80, 0x1e, scratch_buffer);
                break;
            }
            two_cars_message_until = race_ticks + 0xc8;
            if (two_cars_message_count == 0) {
                two_cars_message_count = 1;
            }
        }
        else {
            load_page_picture("tvtestno.pcx", 0x115, 0x25, 0x140, 0xc8, 0x14);
        }
        show_area(0x115, 0x25, 0x140, 0xc8);
    }
}

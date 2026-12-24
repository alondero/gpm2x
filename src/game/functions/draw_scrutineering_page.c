/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a7c00.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"
#include "team.h"

extern unsigned char scrutineer_picture_shown;
extern unsigned int page_choice_1;
extern unsigned char text_colour;
extern unsigned int graphics_buffer;
extern unsigned int scratch_buffer;
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
char * ordinal_text(int number, char *text);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
unsigned int helmet_number(int driver);
int draw_team_car(int team, int seat, int place, unsigned int flags);
char * last_name(char *name);

void draw_scrutineering_page(void)
{
    unsigned char this_text[100];
    int car;
    int this_loop;
    int temp_4;

    car = 0;
    load_backdrop("im0013_3.pcx", 4);
    for (this_loop = 0; this_loop < 3; this_loop = this_loop + 1) {
        car = (int)race_finishers.rows[this_loop].car;
        draw_team_car((int)cars[car].team,
            cars[car].seat, this_loop, 0x7fff);
        temp_4 = last_name(driver_name((int)cars[car].driver));
        text_colour = 10;
        draw_centred_text(temp_4, this_loop * 0xd6 + 0x72, 0xb, 9);
        text_colour = 0xdc;
        draw_centred_text(temp_4, this_loop * 0xd6 + 0x70, 9, 9);
        if (teams[cars[car].team].control == 1) {
            page_choice_1 = (int)cars[car].position;
        }
        text_colour = 0xb;
        draw_text(ordinal_text(this_loop + 1, this_text), this_loop * 0xd6 + 0x37, 0x19a, 9);
        load_file_block("helm1.edy", graphics_buffer, 0x1000, helmet_number((int)cars[car].driver));
        draw_picture(0, this_loop * 0xd6 + 0x78, 0x108, 0x40, 0x40, graphics_buffer);
    }
    page_choice_1 = page_choice_1 * 0xd6;
    page_choice_1 = page_choice_1 + 0x8c;
    save_screen();
    draw_picture(scrutineer_picture_shown, page_choice_1, 100, 0x46, 0x3c, scratch_buffer);
}

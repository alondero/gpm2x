/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043ecc0.

#include "text.h"
#include "team.h"
#include "driver.h"

extern int page_choice_2;
extern int app_instance;
extern char panel_text[];
extern char driver_names[];
extern char driver_name_before[];
extern char text_buffer[];
extern int main_window;
extern int scratch_buffer;
extern int panel_control;
extern int draw_panel_control();
extern int close_panel();
extern int driver_name();
extern int draw_driver_rating();
extern int show_driver_history_panel();
extern int show_driver_salary_panel();
extern int show_driver_nationality_panel();
extern int find_driver_with_number();
extern int show_customise_drivers_panel();
extern int show_message();
extern int next_panel_text_field();
extern int toggle_control();
extern int trim_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int memcpy();
extern int sprintf();
extern int strcpy();

void customise_driver_panel_action(void)
{
    char the_text[200];
    char the_trimmed[200];
    char *changed_rating;
    int entered_2;
    int row;
    int the_driver;

    switch (panel_control) {
    case -1:
        next_panel_text_field(0x1b, 0x1d);
        return;
    case 0:
    case 0x1a:
        close_panel(4);
        if (panel_control == 0x1a) {
            show_driver_nationality_panel();
        }
        else {
            show_customise_drivers_panel();
        }
        return;
    case 0x1e:
        toggle_control(panel_control, 0);
        if (drivers[page_choice_2].pays_to_drive != 0) {
            drivers[page_choice_2].pays_to_drive = 0;
        }
        else {
            drivers[page_choice_2].pays_to_drive = 1;
        }
        draw_panel_control(panel_control, 1);
        return;
    case 1:
        memcpy((int)(&drivers[page_choice_2]), scratch_buffer, 0xae);
        strcpy(driver_name(page_choice_2), (int)driver_name_before);
        close_panel(4);
        show_customise_drivers_panel();
        return;
    case 0x1c:
        entered_2 = atoi((int)(panel_text + 0x578));
        the_driver = find_driver_with_number(entered_2);
        if (the_driver == -1 || the_driver == page_choice_2) {
            teams[drivers[page_choice_2].team].car_number[drivers[page_choice_2].seat] = (char)entered_2;
        }
        else {
            trim_name(driver_name(the_driver), (int)the_trimmed);
            sprintf((int)the_text, load_text(0x235d), (int)the_trimmed);
            show_message(main_window, (int)the_text, load_text(0x116d), 0);
            sprintf((int)(panel_text + 0x578), "%d", teams[drivers[page_choice_2].team].car_number[drivers[page_choice_2].seat]);
            draw_panel_control(0x1c, 0);
        }
        return;
    case 0x1b:
        strcpy((int)(driver_names + drivers[page_choice_2].id * 0x15), (int)(panel_text + 0x546));
        return;
    case 0x1d:
        drivers[page_choice_2].age = atoi((int)(panel_text + 0x5aa));
        drivers[page_choice_2].age = (drivers[page_choice_2].age < 0x2d ? drivers[page_choice_2].age : 0x2d) > 0x12 ? (drivers[page_choice_2].age < 0x2d ? drivers[page_choice_2].age : 0x2d) : 0x12;
        sprintf((int)(panel_text + 0x5aa), "%d", drivers[page_choice_2].age);
        draw_panel_control(0x1d, 0);
        return;
    case 0x1f:
        close_panel(4);
        show_driver_history_panel();
        return;
    case 0x20:
        close_panel(4);
        show_driver_salary_panel();
        return;
    default:
        row = (panel_control - 2) / 2;
        changed_rating = &drivers[page_choice_2].character + row;
        if ((panel_control & 1) != 0) {
            if (*changed_rating < 4) {
                (*changed_rating)++;
            }
        }
        else {
            if (*changed_rating > 0) {
                (*changed_rating)--;
            }
        }
        draw_driver_rating(row, 1);
        return;
    }
}

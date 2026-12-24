/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046dd90.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "rules.h"
#include "part.h"
#include "chassis.h"
#include "team.h"

extern unsigned char DAT_0069ced4;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
int close_panel(unsigned char flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
unsigned int fit_part(int team, int seat, int component, int part, int show_picture);
unsigned int take_spare_parts(int team, int work);
int send_fitted_parts(int team, int seat);
unsigned int can_refit_car(int team, int work, unsigned int amount);
int reload_part_pictures(void);
unsigned char * money_text(unsigned int amount);
unsigned int part_can_be_changed(unsigned int team, unsigned int seat, int component);
int sprintf();

void replace_worn_parts(int team, int seat, int first_component, int end_component)
{
    int component_index;
    int the_amount;
    char this_text[200];
    int this_part;
    int the_work;

    the_amount = 0;
    the_work = 0;
    for (component_index = first_component; component_index < end_component; component_index = component_index + 1) {
        if ((part_can_be_changed(team, seat, component_index) != 0) &&
            (chassis[team][seat].condition[component_index] != 100)) {
            this_part = fitted_part(team, seat, component_index, 0, 2);
            the_amount = the_amount + parts[component_index * 0x10 + this_part].cost;
            the_work = the_work + 10;
        }
    }
    if (can_refit_car(team, the_work, the_amount) != 0) {
        sprintf(this_text, (char *)load_text(0x26fc), money_text(the_amount));
        if (show_message(main_window, this_text, (char *)load_title(0x26fa), 1) == 1) {
            for (component_index = first_component; component_index < end_component; component_index = component_index + 1) {
                if ((part_can_be_changed(team, seat, component_index) != 0) &&
                    (chassis[team][seat].condition[component_index] != 100)) {
                    this_part = fitted_part(team, seat, component_index, 0, 2);
                    if (fit_part(team, seat, component_index, this_part, 0) == 0) {
                        if (take_spare_parts(team, teams[team].part_owned[component_index][this_part]) != 0) {
                            fit_part(team, seat, component_index, teams[team].part_owned[component_index][rules.newest_legal_part[component_index]], 0);
                        }
                    }
                }
            }
            send_fitted_parts(team, seat);
            close_panel(4);
            reload_part_pictures();
        }
    }
}

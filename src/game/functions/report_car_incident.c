/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005126f0.

#include "text.h"
#include "car.h"
#include "team.h"

extern char car_incident[];
extern unsigned char car_incident_was_reported[];
extern short race_view_on;
extern unsigned char session_type;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int component_names[];
extern int driver_name();
extern int add_race_message();
extern int last_name();
extern int retirement_reason();
extern int car_number();
extern int show_network_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();

void report_car_incident(int car, int other_car, int incident, int component)
{
    int name_9;
    int incident_4;
    int number_p;
    char text_9[152];

    incident_4 = incident;
    number_p = car_number(car);
    name_9 = last_name(driver_name(cars[car].driver));
    switch (incident) {
    case 0x67:
    case 0x69:
    case 0x6a:
    case 0x71:
        if (session_type != 5 && teams[cars[car].team].control == 1 && car_incident_was_reported[car] == 0) {
            sprintf((int)text_9, load_text(0x242d), name_9);
            if (car_incident[car] == 0) {
                car_incident[car] = 1;
                retirement_reason(car_incident[car], strchr((int)text_9, 0));
            }
            else {
                retirement_reason(car_incident[car], strchr((int)text_9, 0));
            }
            if (session_type == 2 && race_view_on == 0 && car_incident[car] == 2) {
            }
            else {
                show_network_message(main_window, (int)text_9, load_text(0x2404), 0);
            }
            car_incident_was_reported[car] = 1;
        }
    case 0x68:
        break;
    default:
        if (session_type != 5) {
            return;
        }
    }
    switch (incident) {
    case 0x77:
        sprintf((int)text_9, load_text(0x26ba), number_p);
        break;
    case 0x76:
        sprintf((int)text_9, load_text(0x26bb), number_p);
        break;
    case 0x65:
        sprintf((int)text_9, load_text(0x230b), number_p);
        break;
    case 0x66:
        sprintf((int)text_9, load_text(0x230c), number_p);
        break;
    case 0x73:
        sprintf((int)text_9, load_text(0x230d));
        break;
    case 0x67:
        sprintf((int)text_9, load_text(0x230e), name_9);
        break;
    case 0x68:
        sprintf((int)text_9, load_text(0x230f), name_9);
        break;
    case 0x69:
        sprintf((int)text_9, load_text(0x2310), name_9);
        break;
    case 0x6a:
        sprintf((int)text_9, load_text(0x2311), name_9);
        break;
    case 0x6b:
        sprintf((int)text_9, load_text(0x230f), name_9);
        break;
    case 0x6c:
        sprintf((int)text_9, load_text(0x2313), name_9);
        break;
    case 0x6f:
        sprintf((int)text_9, load_text(0x2314), name_9);
        break;
    case 0x70:
        sprintf((int)text_9, load_text(0x2317), number_p);
        break;
    case 0x71:
        sprintf((int)text_9, load_text(0x2318), name_9);
        break;
    case 0x72:
        sprintf((int)text_9, load_text(0x2319), number_p);
        break;
    case 0x74:
        sprintf((int)text_9, load_text(0x231a), number_p, component_names[component]);
        break;
    case 0x75:
        sprintf((int)text_9, load_text(0x25e8), number_p);
        break;
    case 0x78:
        sprintf((int)text_9, load_text(0x2747), number_p);
        break;
    case 0x79:
        sprintf((int)text_9, load_text(0x2748), number_p);
        break;
    default:
        return;
    }
    add_race_message((int)text_9);
}

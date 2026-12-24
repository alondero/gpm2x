/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f6370.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "car.h"

extern short focus_car;
extern unsigned short view_follows_focus;
extern short view_car;
extern char text_buffer[];
extern int app_instance;
unsigned char * driver_name(int driver);
unsigned int car_is_running(int car);
int sprintf();
int strcpy();

void helicopter_view_title(char *text)
{
    int car_2;

    car_2 = (int)focus_car;
    if (car_2 == -1) {
        strcpy(text, load_text(0x2521));
    }
    else {
        if (view_follows_focus == 0) {
            if (car_is_running((int)view_car) == 1) {
                car_2 = (int)view_car;
            }
        }
        sprintf(text, "%s - %s", load_text(0x2521), driver_name((int)cars[car_2].driver));
    }
}

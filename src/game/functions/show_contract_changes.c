/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cb750.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern int stand_in_drivers;
extern int ended_contracts;
extern unsigned char mechanic_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern int app_instance;
unsigned char * driver_name(int driver);
int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags);
char * trim_name(char *name, char *trimmed);
int sprintf();

void show_contract_changes(void)
{
    struct mid_frame {
        unsigned char trimmed [132];
        int change;
        UINT string_id;
        int *entry;
    } mm;
    struct head_frame {
        int driver;
    } ww;
    int c;
    char text_9 [400];
    mm.entry = &ended_contracts + 1;
    for (c = 0; c < ended_contracts; c = c + 1) {
        mm.change = *mm.entry;
        mm.entry = mm.entry + 1;
        ww.driver = *mm.entry;
        mm.entry = mm.entry + 1;
        switch(mm.change) {
        case 0:
            trim_name(&designer_names + ww.driver * 0x14, mm.trimmed);
            mm.string_id = 0x23fd;
            break;
        case 1:
            trim_name(&engineer_names + ww.driver * 0x14, mm.trimmed);
            mm.string_id = 0x23fe;
            break;
        case 2:
            trim_name(&mechanic_names + ww.driver * 0x14, mm.trimmed);
            mm.string_id = 0x23ff;
            break;
        case 3:
            trim_name(&commercial_manager_names + ww.driver * 0x14, mm.trimmed);
            mm.string_id = 0x2400;
            break;
        }
        sprintf(text_9, load_text(mm.string_id), mm.trimmed);
        show_message_box(main_window, text_9, load_title(0x2201), 0);
    }
    mm.entry = &stand_in_drivers + 1;
    for (c = 0; c < stand_in_drivers; c = c + 1) {
        mm.change = *mm.entry;
        mm.entry = mm.entry + 1;
        ww.driver = *mm.entry;
        mm.entry = mm.entry + 1;
        sprintf(text_9, load_text(0x23a0), load_title(mm.change + 0x134), driver_name(ww.driver));
        show_message_box(main_window, text_9, load_title(0x2201), 0);
    }
    stand_in_drivers = 0;
    ended_contracts = stand_in_drivers;
}

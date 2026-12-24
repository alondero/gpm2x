/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040b590.

#include "text.h"
#include "team.h"

extern char team_names[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

char ready_to_race(int team, int session)
{
    int unread_a;
    char this_format[100];
    int unread_m;
    int the_title;
    char format[100];
    int unread_j;
    char the_format[100];
    int unread_9;
    char text_9[200];
    char format_3[100];
    int unread_8;

    unread_9 = 0;
    unread_m = 0;
    unread_j = 0;
    unread_a = 0;
    unread_8 = 0;
    if (session == 1) {
        strcpy((int)this_format, load_text(0x21f1));
        strcpy((int)format, load_text(0x21f3));
        strcpy((int)format_3, load_text(0x21f2));
        strcpy((int)the_format, load_text(0x21f4));
        LoadStringA(app_instance, 0x21f0, (int)title_buffer, 0xff);
        the_title = (int)title_buffer;
    }
    else {
        strcpy((int)this_format, load_text(0x21eb));
        strcpy((int)format, load_text(0x21ed));
        strcpy((int)format_3, load_text(0x21ef));
        strcpy((int)the_format, load_text(0x21ee));
        LoadStringA(app_instance, 0x21ec, (int)title_buffer, 0xff);
        the_title = (int)title_buffer;
    }
    text_9[0] = 0;
    if (team > -1) {
        if (teams[team].parts_supplier == 5) {
            sprintf((int)text_9, (int)this_format, (int)(team_names + teams[team].name * 0x14));
        }
        if (teams[team].tyre_supplier == 5) {
            sprintf((int)text_9, (int)format, (int)(team_names + teams[team].name * 0x14));
        }
        if (teams[team].fuel_supplier == 5) {
            sprintf((int)text_9, (int)format_3, (int)(team_names + teams[team].name * 0x14));
        }
        if (teams[team].engine_seasons == 4) {
            sprintf((int)text_9, (int)the_format, (int)(team_names + teams[team].name * 0x14));
        }
    }
    else {
        for (team = 0; team < 0xd; team++) {
            if (teams[team].control == 1) {
                if (teams[team].parts_supplier == 5) {
                    sprintf((int)text_9, (int)this_format, (int)(team_names + teams[team].name * 0x14));
                }
                else {
                    if (teams[team].tyre_supplier == 5) {
                        sprintf((int)text_9, (int)format, (int)(team_names + teams[team].name * 0x14));
                    }
                    else {
                        if (teams[team].fuel_supplier == 5) {
                            sprintf((int)text_9, (int)format_3, (int)(team_names + teams[team].name * 0x14));
                        }
                        else {
                            if (teams[team].engine_seasons == 4) {
                                sprintf((int)text_9, (int)the_format, (int)(team_names + teams[team].name * 0x14));
                            }
                        }
                    }
                }
            }
        }
    }
    if (text_9[0] != 0) {
        show_message(main_window, (int)text_9, the_title, 0);
        return 0;
    }
    else {
        return 1;
    }
}

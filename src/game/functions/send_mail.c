/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004de2e0.

#include "text.h"
#include "mail.h"
#include "team.h"

extern short mail_count[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
extern int remove_deleted_mail();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

int send_mail(int team, int param_2, int kind, int first_value)
{
    int this_count;
    int count;
    int *next_argument_5;
    int argument_value_3;

    count = 0;
    if (mail_count[team] == 0x46) {
        return 1;
    }
    if (teams[team].control != 1 && teams[team].control != 5) {
        return 0;
    }
    next_argument_5 = (int *)&first_value;
    do {
        next_argument_5++;
        argument_value_3 = next_argument_5[-1];
        ((int *)(mail[team][mail_count[team]].values))[count] = argument_value_3;
        count++;
    } while (argument_value_3 != -1 && (unsigned int)count < 0xa);
LAB_004de3c6:
    ;
    next_argument_5 = 0;
    mail[team][mail_count[team]].kind = kind;
    (mail_count[team])++;
    if (mail_count[team] == 0x46) {
        if (show_message(main_window, load_text(0x101d), load_title(0x101e), 0x34) == 6) {
            this_count = 0;
            goto LAB_004de4bb;
        LAB_004de48f:
            ;
            ((short (*)[21])(mail[team]))[this_count][0] = 0xffff;
            this_count++;
        LAB_004de4bb:
            ;
            if (this_count < 0x14) {
                goto LAB_004de48f;
            }
            remove_deleted_mail(team);
        }
        else {
            return 1;
        }
    }
    return 0;
}

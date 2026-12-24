/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004de850.

#include "mail.h"

extern unsigned char viewed_mail_message;
extern unsigned char viewed_mail_team;
extern short page_context;
extern unsigned int active_control;
int advance_game(char key);
int show_mail_list_page(void);
int show_new_mail_page(void);
int remove_deleted_mail(int team);
int abs();

void mail_from_action(void)
{
    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        mail[(unsigned int)viewed_mail_team][(unsigned int)viewed_mail_message].kind =
            -abs((int)mail[(unsigned int)viewed_mail_team][(unsigned int)viewed_mail_message].kind);
        remove_deleted_mail(viewed_mail_team);
    case 2:
        if (page_context == 10) {
            show_new_mail_page();
        }
        else {
            show_mail_list_page();
        }
        break;
    }
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00424d10.

extern short page_context;
extern int letter_staff_kind;
int close_panel(unsigned char flags);
int load_team_drivers_page(void);
int show_staff_page(void);
int next_event(void);

void letter_page_action(void)
{
    close_panel(4);
    if (page_context == 10) {
        next_event();
    }
    else {
        switch (letter_staff_kind) {
        case 8:
            load_team_drivers_page();
            break;
        default:
            show_staff_page();
            break;
        }
    }
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047f430.

int open_sponsor_zones_page(void);
int show_merchandise_page(void);
int load_sponsor_buttons(void);
int open_sponsors_time_page(void);
int show_sponsor_contracts_page(void);

void open_sponsor_page(unsigned int icon)
{
    load_sponsor_buttons();
    switch(icon) {
    case 0:
        open_sponsors_time_page();
        break;
    case 1:
        show_sponsor_contracts_page();
        break;
    case 2:
        open_sponsor_zones_page();
        break;
    case 3:
        show_merchandise_page();
        break;
    }
}

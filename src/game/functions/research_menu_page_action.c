/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00477dc0.

extern unsigned int setup_is_for_testing;
extern unsigned short page_context;
extern unsigned int active_control;
int load_internals_page(void);
int load_externals_page(void);
int load_driver_aids_page(void);
int load_car_setup_page(void);
int open_acquire_technology_page(void);

void research_menu_page_action(void)
{
    page_context = 6;
    switch(active_control) {
    case 1:
        load_internals_page();
        break;
    case 2:
        load_externals_page();
        break;
    case 3:
        load_driver_aids_page();
        break;
    case 4:
        setup_is_for_testing = 0;
        load_car_setup_page();
        break;
    case 5:
        open_acquire_technology_page();
        break;
    }
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00453970.

extern int setup_is_for_testing;
extern int page_choice_1;
extern short player_team;
int load_internals_page(void);
int load_externals_page(void);
int load_driver_aids_page(void);
int show_facilities_page(void);
int load_manufacturing_page(void);
int show_seat_and_car_page(void);
int load_car_setup_page(void);

void open_car_page(unsigned int icon)
{
    page_choice_1 = (int)player_team;
    switch(icon) {
    case 0:
        load_internals_page();
        break;
    case 1:
        load_externals_page();
        break;
    case 2:
        load_driver_aids_page();
        break;
    case 3:
        setup_is_for_testing = 0;
        load_car_setup_page();
        break;
    case 4:
        show_seat_and_car_page();
        break;
    case 5:
        show_facilities_page();
        break;
    case 6:
        load_manufacturing_page();
        break;
    }
}

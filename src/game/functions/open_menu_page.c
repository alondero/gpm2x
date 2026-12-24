/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040b450.

extern short page_context;
extern unsigned int sponsors_time_opened;
extern unsigned char season_number;
int open_personnel_page(unsigned int icon);
int open_car_page(unsigned int icon);
int open_finance_page(int icon);
int open_research_page(int icon);
int open_sponsor_page(unsigned int icon);
int order_computer_drivers(void);
int open_office_page(unsigned int icon);
int open_results_page(unsigned int icon);
int open_contract_page(unsigned int icon);

void open_menu_page(char icon, unsigned char page)
{
    if (icon != -1) {
        switch(page) {
        case 0:
            open_car_page((int)icon);
            break;
        case 1:
            if (season_number > 0) {
                order_computer_drivers();
            }
            open_personnel_page((int)icon);
            break;
        case 2:
            page_context = 0;
            open_results_page((int)icon);
            break;
        case 3:
            open_research_page((int)icon);
            break;
        case 4:
            sponsors_time_opened = 0;
            open_sponsor_page((int)icon);
            break;
        case 7:
            page_context = 0;
            open_finance_page((int)icon);
            break;
        case 9:
            page_context = 0;
            open_office_page((int)icon);
            break;
        case 10:
            page_context = 0;
            open_contract_page((int)icon);
            break;
        }
    }
}

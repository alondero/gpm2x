/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00467da0.

extern unsigned char report_from_design;
void show_car_report_page();

void return_to_car_report()
{
    if (report_from_design == 1) {
        show_car_report_page(4);
    } else {
        show_car_report_page(3);
    }
}

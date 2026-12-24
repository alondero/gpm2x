/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041f930.

#include "text.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char title_buffer[];
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int close_panel();
extern int show_driver_offer_page();
extern int show_staff_offer_page();
extern int show_area();
extern int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void open_offer_after_transfer(int worked)
{

    if (worked != 0) {
        if (staff_kind == 8) {
            show_driver_offer_page();
        }
        else {
            page_choice_1 += page_choice_2;
            close_panel(4);
            show_staff_offer_page();
        }
    }
    else {
        show_area(0, 0, 0x280, 0x1cc);
        show_message(main_window, load_text(0x3aa3), load_title(0x2201), 0);
    }
}

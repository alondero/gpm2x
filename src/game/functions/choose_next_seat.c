/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00459df0.

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
int next_seat_with_car(int seat);
int next_running_seat(unsigned int team, int seat);

unsigned int choose_next_seat(int seat)
{
    if (page_context == 5) {
        page_choice_2 = next_running_seat(page_choice_1, seat + 1);
        if (seat == page_choice_2) {
            return 0;
        }
        else {
            return 1;
        }
    }
    else if (page_context == 7) {
        page_choice_2 = next_seat_with_car(page_choice_2);
        return 1;
    }
    else {
        page_choice_2 = page_choice_2 + 1;
        if (page_choice_2 == 3) {
            page_choice_2 = 0;
        }
        return 1;
    }
}

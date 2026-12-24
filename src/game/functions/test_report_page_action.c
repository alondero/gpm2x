/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fbbf0.

extern unsigned int testing_car;
extern unsigned int test_seat;
extern unsigned int test_team;
extern unsigned int active_control;
int team_car(int seat, int team);
int next_seat_with_car(int seat);
int show_testing_page(void);
int FUN_004fbcb0(void);
int leave_testing(void);

void test_report_page_action(void)
{
    switch(active_control) {
    case 0:
        break;
    case 1:
        if (test_seat == 0) {
            test_seat = 2;
        }
        else {
            test_seat = test_seat - 1;
        }
        test_seat = next_seat_with_car(test_seat);
        if (test_seat == -1) {
            FUN_004fbcb0();
            leave_testing();
        }
        else {
            testing_car = team_car(test_seat, test_team);
            show_testing_page();
        }
        break;
    default:
        ;
    }
}

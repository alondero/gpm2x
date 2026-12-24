/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00412b30.

#include "staff.h"

extern int page_subject;
extern char staff_kind;

void order_assistant_salaries(void)
{
    int i;

    switch (staff_kind) {
    case 4:
        for (i = 0; i < 4; i++) {
            if (designers[page_subject].assistant_salary[i + 1] < designers[page_subject].assistant_salary[i]) {
                designers[page_subject].assistant_salary[i + 1] = designers[page_subject].assistant_salary[i];
            }
        }
        if (designers[page_subject].assistant_salary[4] > designers[page_subject].salary) {
            designers[page_subject].salary = designers[page_subject].assistant_salary[4];
        }
        return;
    case 5:
        for (i = 0; i < 4; i++) {
            if (engineers[page_subject].assistant_salary[i + 1] < engineers[page_subject].assistant_salary[i]) {
                engineers[page_subject].assistant_salary[i + 1] = engineers[page_subject].assistant_salary[i];
            }
        }
        if (engineers[page_subject].assistant_salary[4] > engineers[page_subject].salary) {
            engineers[page_subject].salary = engineers[page_subject].assistant_salary[4];
        }
        return;
    case 6:
        for (i = 0; i < 4; i++) {
            if (mechanics[page_subject].assistant_salary[i + 1] < mechanics[page_subject].assistant_salary[i]) {
                mechanics[page_subject].assistant_salary[i + 1] = mechanics[page_subject].assistant_salary[i];
            }
        }
        if (mechanics[page_subject].assistant_salary[4] > mechanics[page_subject].salary) {
            mechanics[page_subject].salary = mechanics[page_subject].assistant_salary[4];
        }
        return;
    case 7:
        for (i = 0; i < 4; i++) {
            if (commercial_managers[page_subject].assistant_salary[i + 1] < ((int *)(commercial_managers[page_subject].assistant_salary))[i]) {
                commercial_managers[page_subject].assistant_salary[i + 1] = ((int *)(commercial_managers[page_subject].assistant_salary))[i];
            }
        }
        if (commercial_managers[page_subject].assistant_salary[4] > commercial_managers[page_subject].salary) {
            commercial_managers[page_subject].salary = commercial_managers[page_subject].assistant_salary[4];
        }
        return;
    }
}

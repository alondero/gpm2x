/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041d550.

#include "staff.h"

extern char page_text;
extern int page_subject;
extern char staff_kind;
int order_assistant_salaries(void);
int draw_term_values(void);
int draw_department_wages(unsigned char redraw);
int find_salary_ranges(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int atol();
int sprintf();

void set_salary_fields(int read_first)
{
    int i;

    i = 1;
    switch(staff_kind) {
    case 4:
        if (read_first != 0) {
            for (i = 1; i < 6; i = i + 1) {
                designers[page_subject].assistant_salary[5 - i] = atol(&page_text + i * 0x32);
            }
            order_assistant_salaries();
        }
        for (i = 1; i < 6; i = i + 1) {
            sprintf(&page_text + i * 0x32, "%ld",
                designers[page_subject].assistant_salary[5 - i]);
        }
        find_salary_ranges();
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        draw_department_wages(2);
        break;
    case 5:
        if (read_first != 0) {
            for (; i < 6; i = i + 1) {
                engineers[page_subject].assistant_salary[5 - i] = atol(&page_text + i * 0x32);
            }
            order_assistant_salaries();
        }
        for (i = 1; i < 6; i = i + 1) {
            sprintf(&page_text + i * 0x32, "%ld",
                engineers[page_subject].assistant_salary[5 - i]);
        }
        find_salary_ranges();
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        draw_department_wages(2);
        break;
    case 6:
        if (read_first != 0) {
            for (; i < 6; i = i + 1) {
                mechanics[page_subject].assistant_salary[5 - i] = atol(&page_text + i * 0x32);
            }
            order_assistant_salaries();
        }
        for (i = 1; i < 6; i = i + 1) {
            sprintf(&page_text + i * 0x32, "%ld",
                mechanics[page_subject].assistant_salary[5 - i]);
        }
        find_salary_ranges();
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        draw_department_wages(2);
        break;
    case 7:
        if (read_first != 0) {
            for (; i < 6; i = i + 1) {
                commercial_managers[page_subject].assistant_salary[5 - i] = atol(&page_text + i * 0x32);
            }
            order_assistant_salaries();
        }
        for (i = 1; i < 6; i = i + 1) {
            sprintf(&page_text + i * 0x32, "%ld",
                commercial_managers[page_subject].assistant_salary[5 - i]);
        }
        find_salary_ranges();
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        draw_department_wages(2);
        break;
    }
}

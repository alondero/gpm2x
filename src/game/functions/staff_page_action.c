/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041c8d0.

#include "text.h"
#include "staff.h"
#include "team.h"

extern short page_context;
extern char page_text[];
extern char unsaved_changes;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern short current_year;
extern int active_control;
extern int advance_game();
extern int leave_staff_pages();
extern int draw_term_values();
extern int set_salary_fields();
extern int draw_assistant_counts();
extern int draw_department_wages();
extern int count_assistants();
extern int find_salary_ranges();
extern int keep_or_restore_assistants();
extern int show_recruitment_panel();
extern int show_salary_panel();
extern int refresh_area();
extern int show_message();
extern int release_control();
extern int icon_bar_action();
extern int next_page_text_field();
extern int take_mechanics_away();
extern int take_designers_away();
extern int take_engineers_away();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atol();
extern int sprintf();

void staff_page_action(void)
{
    int flag_2;
    char this_text[200];

    flag_2 = 1;
    switch (active_control) {
    case -1:
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        next_page_text_field(1, 5);
        return;
    case 0:
        if (page_context == 0xa) {
        }
        else {
            advance_game(0);
        }
        return;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        switch (staff_kind) {
        case 4:
            if (designers[page_subject].assistant_salary[6 - active_control] < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && designers[page_subject].assistant_salary[5 - active_control] > atol((int)(page_text + active_control * 0x32)))) {
                show_salary_panel();
            }
            else {
                set_salary_fields(1);
            }
            break;
        case 5:
            if (engineers[page_subject].assistant_salary[6 - active_control] < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && engineers[page_subject].assistant_salary[5 - active_control] > atol((int)(page_text + active_control * 0x32)))) {
                show_salary_panel();
            }
            else {
                set_salary_fields(1);
            }
            break;
        case 6:
            if (mechanics[page_subject].assistant_salary[6 - active_control] < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && mechanics[page_subject].assistant_salary[5 - active_control] > atol((int)(page_text + active_control * 0x32)))) {
                show_salary_panel();
            }
            else {
                set_salary_fields(1);
            }
            break;
        case 7:
            if (commercial_managers[page_subject].assistant_salary[6 - active_control] < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && commercial_managers[page_subject].assistant_salary[5 - active_control] > atol((int)(page_text + active_control * 0x32)))) {
                show_salary_panel();
            }
            else {
                set_salary_fields(1);
            }
            break;
        }
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
        switch (staff_kind) {
        case 4:
            if (designers[page_subject].assistants[0xa - active_control] < 0x32) {
                unsaved_changes = 1;
                designers[page_subject].assistants[0xa - active_control]++;
                find_salary_ranges();
                draw_assistant_counts(2);
                draw_department_wages(2);
            }
            break;
        case 5:
            if (engineers[page_subject].assistants[0xa - active_control] < 0x32) {
                unsaved_changes = 1;
                engineers[page_subject].assistants[0xa - active_control]++;
                find_salary_ranges();
                draw_assistant_counts(2);
                draw_department_wages(2);
            }
            break;
        case 6:
            if (mechanics[page_subject].assistants[0xa - active_control] < 0x32) {
                unsaved_changes = 1;
                mechanics[page_subject].assistants[0xa - active_control]++;
                find_salary_ranges();
                draw_assistant_counts(2);
                draw_department_wages(2);
            }
            break;
        case 7:
            if (commercial_managers[page_subject].assistants[0xa - active_control] < 0x32) {
                unsaved_changes = 1;
                commercial_managers[page_subject].assistants[0xa - active_control]++;
                find_salary_ranges();
                draw_assistant_counts(2);
                draw_department_wages(2);
            }
            break;
        }
        return;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
        switch (staff_kind) {
        case 4:
            if (designers[page_subject].assistants[0xf - active_control] > 0) {
                if (count_assistants(player_team, staff_kind) == 1) {
                    release_control();
                    show_message(main_window, load_text(0x1934), load_title(0x1935), 0x30);
                }
                else {
                    take_designers_away(player_team, 0xf - active_control, 1);
                    unsaved_changes = 1;
                    designers[page_subject].assistants[0xf - active_control]--;
                    find_salary_ranges();
                    draw_assistant_counts(2);
                    draw_department_wages(2);
                }
            }
            break;
        case 5:
            if (engineers[page_subject].assistants[0xf - active_control] > 0) {
                if (count_assistants(player_team, staff_kind) == 2) {
                    release_control();
                    show_message(main_window, load_text(0x1936), load_title(0x1935), 0x30);
                }
                else {
                    take_engineers_away(player_team, 0xf - active_control, 1);
                    unsaved_changes = 1;
                    engineers[page_subject].assistants[0xf - active_control]--;
                    find_salary_ranges();
                    draw_assistant_counts(2);
                    draw_department_wages(2);
                }
            }
            break;
        case 6:
            if (mechanics[page_subject].assistants[0xf - active_control] > 0) {
                if (count_assistants(player_team, staff_kind) == 3) {
                    release_control();
                    show_message(main_window, load_text(0x1937), load_title(0x1935), 0x30);
                }
                else {
                    take_mechanics_away(player_team, 0xf - active_control, 1);
                    unsaved_changes = 1;
                    mechanics[page_subject].assistants[0xf - active_control]--;
                    find_salary_ranges();
                    draw_assistant_counts(2);
                    draw_department_wages(2);
                }
            }
            break;
        case 7:
            if (commercial_managers[page_subject].assistants[0xf - active_control] > 0) {
                if (count_assistants(player_team, staff_kind) == 1) {
                    release_control();
                    show_message(main_window, load_text(0x1938), load_title(0x1935), 0x30);
                }
                else {
                    unsaved_changes = 1;
                    commercial_managers[page_subject].assistants[0xf - active_control]--;
                    find_salary_ranges();
                    draw_assistant_counts(2);
                    draw_department_wages(2);
                }
            }
            break;
        }
        return;
    case 0x11:
        keep_or_restore_assistants(staff_kind, page_subject, 2);
    case 0x10:
        leave_staff_pages();
        return;
    case 0x12:
        flag_2 = 1;
        if (teams[player_team].contracts[staff_kind - 4].person == 0x21) {
            flag_2 = 0;
        }
        if (flag_2 == 1) {
            sprintf((int)this_text, load_text(0x2008), current_year + 1);
            show_message(main_window, (int)this_text, load_title(0x2201), 0);
        }
        else {
            show_recruitment_panel();
        }
        return;
    default:
        icon_bar_action();
        return;
    }
}

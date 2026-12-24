/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00428180.

extern int panel_control;
void close_panel();
void set_salary_fields();

void salary_panel_action()
{
    close_panel(0);
    if (panel_control == 0) {
        set_salary_fields(1);
    } else {
        set_salary_fields(0);
    }
}

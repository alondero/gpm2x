/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047b000.

extern int panel_control;
void close_panel();
void show_sponsorship_revenue_panel();

void race_income_panel_action()
{
    if (panel_control != 0) {
        close_panel(4);
        show_sponsorship_revenue_panel();
    } else {
        close_panel(0);
    }
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cf1b0.

extern int active_control;
extern short page_context;
void show_high_scores_page();

void career_end_page_action()
{
    if (active_control != 1) {
    } else {
        page_context = 0xb;
        show_high_scores_page();
    }
}

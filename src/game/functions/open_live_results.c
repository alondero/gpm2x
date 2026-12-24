/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00525ac0.

extern int page_choice_1;
int request_race_list_page();

void open_live_results()
{
    page_choice_1 = 10;
    request_race_list_page();
}

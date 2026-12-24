/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00477e50.

extern short page_context;
int load_research_pictures();
int show_acquire_technology_page();

void open_acquire_technology_page()
{
    page_context = 0;
    load_research_pictures();
    show_acquire_technology_page();
}

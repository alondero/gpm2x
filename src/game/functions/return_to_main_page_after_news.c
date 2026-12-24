/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475710.

void show_main_page();
void load_research_pictures();
void leave_research_pages();

void return_to_main_page_after_news()
{
    show_main_page();
    goto done;
    load_research_pictures();
    leave_research_pages();
done:
    ;
}

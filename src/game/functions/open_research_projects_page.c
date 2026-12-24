/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00477e70.

extern int page_button_pictures;
int load_file();
int show_research_projects_page();

void open_research_projects_page()
{
    load_file("radgfx.edy", page_button_pictures, 0x1388);
    show_research_projects_page();
}

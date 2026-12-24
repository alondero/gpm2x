/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern int page_button_pictures;
extern int control_pictures;
extern unsigned char race_page_open;
extern int graphics_buffer;
int load_file();
void open_live_results();

void leave_race_page()
{
    int unread;

    unread = 0;
    control_pictures = page_button_pictures;
    race_page_open = 0;
    load_file("compicon.edy", graphics_buffer, 0xa000);
    open_live_results();
}

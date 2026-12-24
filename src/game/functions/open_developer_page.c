/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d21d0.

extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
extern int scratch_buffer;
int load_file();
int work_out_performance();
int show_developer_page();

void open_developer_page()
{
    control_pictures = page_button_pictures;
    page_choice_1 = 0;
    page_choice_2 = 0;
    load_file("opt13but.edy", scratch_buffer, 0xc78);
    load_file("general.edy", page_button_pictures, 0x14a0);
    show_developer_page();
    work_out_performance(0);
}

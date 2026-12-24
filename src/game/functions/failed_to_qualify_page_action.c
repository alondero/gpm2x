/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004aae50.

extern unsigned int active_control;
int remove_failed_qualifiers(void);
int show_start_lights_page(void);
int choose_race_drivers(void);

void failed_to_qualify_page_action(void)
{
    if (active_control != 0) {
        remove_failed_qualifiers();
        choose_race_drivers();
        show_start_lights_page();
    }
}

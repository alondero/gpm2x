/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00444db0.

extern int active_control;
void drag_main_button();

void main_picture_page_action()
{
    switch (active_control) {
    case 1:
        drag_main_button();
        break;
    }
}

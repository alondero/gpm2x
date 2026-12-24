/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00494050.

extern int car_out_text;
int draw_panel_text();
int load_backdrop();

void draw_qualifying_news_panel()
{
    load_backdrop("qualdlog.pcx", 0x34);
    draw_panel_text(&car_out_text, 0x14, 0x78, 0, 0xdc);
}

/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern char *scratch_buffer;
int load_file();

void load_slider_picture()
{
    load_file("lrgslide.edy", scratch_buffer + 0x61a8, 0xae);
}

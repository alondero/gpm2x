/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00410f70.

extern int credits_page;
extern int credits_pages;
extern int credits_page_lines[];
extern int credits_page_first[];
extern int panel_y;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_centred_text();
extern int show_panel();
extern int refresh_panel();
extern int capitalise_words();
extern int palette_is_black();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_credits_text(int flags)
{
    int line;
    int string_id_5;
    int y;
    char *the_text;

    string_id_5 = 0x1388;
    if ((flags & 4) != 0) {
    }
    else {
        show_panel(4);
    }
    string_id_5 += credits_page_first[credits_page];
    y = panel_y + 0x28;
    y += (0xc - credits_page_lines[credits_page]) / 2 << 4;
    line = 0;
    for (; credits_page_lines[credits_page] > line; line++, string_id_5++) {
        LoadStringA(app_instance, string_id_5, (int)text_buffer, 0xff);
        the_text = text_buffer;
        if (*the_text == 0x2a) {
            if (palette_is_black() != 0) {
                text_colour = 0x8e;
            }
            else {
                text_colour = 0x64;
            }
            the_text++;
        }
        else {
            text_colour = 0xdc;
        }
        capitalise_words(the_text);
        draw_centred_text(the_text, 0x140, y, 0);
        y += 0x10;
    }
    if (credits_pages < credits_page++) {
        credits_page = 0;
    }
    if ((flags & 4) != 0) {
    }
    else {
        refresh_panel();
    }
}

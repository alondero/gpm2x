/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004533b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "engine.h"

extern int page_choice_3;
extern unsigned char text_buffer[];
extern int page_subject;
extern int app_instance;
extern unsigned char * nationality_names[];
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int sprintf();

void draw_engine_reply_panel(void)
{

    int i;
    UINT the_string_id;
    char text [200];

    for (i = 0, the_string_id = page_choice_3 * 3 + 0x8c6; i < 3; i = i + 1) {
        sprintf(text, load_text(the_string_id),
            nationality_names[engines[page_subject].country]);
        draw_panel_text(text, 0x12, i * 0x10 + 0x20, 0, 0xdc);
        the_string_id = the_string_id + 1;
    }
}

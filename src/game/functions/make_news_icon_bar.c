/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004508d0.

#include "control.h"

void make_icon_bar();

void make_news_icon_bar()
{
    page_controls[0].flags |= 1;
    make_icon_bar(0, 0);
}

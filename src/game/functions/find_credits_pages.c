/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eede0.

#define WIN32_LEAN_AND_MEAN
#define strncpy strncpy_hidden
#include <windows.h>
#undef strncpy
#include "text.h"

extern unsigned int credits_page;
extern unsigned int credits_pages;
extern int credits_page_lines[];
extern int credits_page_first[];
extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern unsigned int credits_countdown;
int strncpy();

void find_credits_pages(void)
{

    int start;
    int count_j;
    int count_k;
    int this_flag;
    char text_9 [4];

    count_j = 0;
    count_k = 0;
    start = 0;
    this_flag = 0;
    do {
        strncpy(text_9, load_text(count_j + 5000), 3);
        if (text_9[0] == '-') {
            credits_page_first[count_k] = start;
            credits_page_lines[count_k] = count_j - start;
            count_k = count_k + 1;
            start = count_j + 1;
        }
        else if (text_9[0] == '!') {
            this_flag = 1;
        }
        count_j = count_j + 1;
    } while (this_flag == 0);
    credits_pages = count_k;
    credits_page = 0;
    credits_countdown = 0;
}

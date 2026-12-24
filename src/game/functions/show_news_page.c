/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e7900.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "news.h"

extern short page_context;
extern int page_choice_1;
extern int control_pictures;
extern int page_button_pictures;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int disable_control(int control);
int make_news_icon_bar(void);
int random_music(void);
int news_page_key(void);
int draw_news_page(void);
int news_page_action(void);

void show_news_page(int story, struct news_list *list)
{
    shown_news = list;
    if (page_context != 10) {
        random_music();
    }
    page_choice_1 = story;
    control_pictures = page_button_pictures;
    load_file("general.edy", control_pictures, 0x3de0);
    open_page(draw_news_page, news_page_action, news_page_key);
    add_control(1, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (1 < shown_news->count) {
        add_control(2, "", 500, 0x199, 0, 0x4027, 0, 5, 0);
        add_control(3, "", 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        add_hotspot(4, 0x82, 0x28, 10, 10);
        if (story == 0) {
            dim_control(3, 0);
        }
        else if (shown_news->count - 1 <= story) {
            dim_control(2, 0);
        }
    }
    add_hotspot(5, 10, 0x1b8, 10, 10);
    if (page_context != 10) {
        make_news_icon_bar();
    }
    disable_control(0);
    show_page(0);
}

/* The look of everything that lies above the page: notices, questions, dialogs and the options. Dark cards with round
 * corners, gold titles and texts in the font of the HD buttons, drawn into pictures of 32 bits a pixel.
 */
#ifndef GPM2X_CARD_H
#define GPM2X_CARD_H

#include <windows.h>

/* 0xRRGGBB, as in the memory of a picture */
#define CARD_COLOUR 0x141B27
#define EDGE_COLOUR 0x3A4A62
#define GOLD 0xFFDE3C
#define DARK 0x12161C
#define WHITE 0xF8FAFC
#define GREY 0xAEB9C8
#define FIELD_COLOUR 0x0C111A
#define BUTTON_COLOUR 0x2A374A

struct picture {
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ old;
    DWORD *pixels;
    int width, height;
};

void card_free_picture(struct picture *picture);
int card_make_picture(struct picture *picture, int width, int height);
COLORREF card_gdi_colour(DWORD colour);
double card_distance(const RECT *area, double radius, int x, int y);
DWORD card_blend(DWORD under, DWORD over, int share); /* share of 256 */
void card_fill_round(struct picture *picture, const RECT *area, double radius, double soft, DWORD colour, int share);
void card_fill_framed(struct picture *picture, const RECT *area, double radius, int line, DWORD colour, DWORD edge);
HFONT card_make_font(int height, int weight);
int card_scaled(int measure, int percent);
int card_lay_out_text(HDC dc, const char *text, int left, int top, int width, int percent, int size, int is_drawn);
void card_draw_line(HDC dc, const char *text, const RECT *place, int size, int weight, DWORD colour, UINT flags);
int card_percent(void);
int card_belongs_to_us(HWND window);
int card_game_is_shown(void);
void card_register_class(const char *name, WNDPROC procedure, LPCSTR cursor);
int card_take_page(struct picture *page, const RECT *area);

#endif

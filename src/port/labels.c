/* See labels.h. */
#include "hud_bridge.h"
#include "labels.h"

int draw_text(unsigned char *text, int x, int y, int font);
int label_letter_width(unsigned char letter);

int underlined_letter(const char *label, int underline_x, int underline_width)
{
    int start = 0, letter;

    if (label == 0 || underline_width <= 0) {
        return -1;
    }
    for (letter = 0; label[letter] != 0; letter++) {
        if (start >= underline_x) {
            return letter;
        }
        start += label_letter_width((unsigned char)label[letter]);
    }
    return -1;
}

int draw_label(const char *label, int x, int y, int font, int underline_x, int underline_width)
{
    char marked[256];
    int letter = option(OPTION_MODERN_FONTS) ? underlined_letter(label, underline_x, underline_width) : -1;
    int from, to = 0;

    if (letter < 0) {
        draw_text((unsigned char *)label, x, y, font);
        return 0;
    }
    for (from = 0; label[from] != 0 && to < (int)sizeof(marked) - 3; from++) {
        if (from == letter) { /* the mark of draw_text for an underlined letter */
            marked[to++] = '\\';
            marked[to++] = '&';
        }
        marked[to++] = label[from];
    }
    marked[to] = 0;
    draw_text((unsigned char *)marked, x, y, font);
    return 1;
}

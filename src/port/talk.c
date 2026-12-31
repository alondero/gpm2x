/* See talk.h. */
#include <stdio.h>
#include <string.h>

#include "talk.h"

#define PAGE_TOP 0xf4 /* letter_y of a page that nothing has been said on (show_driver_offer_page) */

extern int letter_y;

static struct talk_line lines[32];
static int count;

void talk_note(int is_answer, const char *text)
{
    if (letter_y == PAGE_TOP) {
        count = 0;
    }
    if (count < (int)(sizeof(lines) / sizeof(lines[0]))) {
        lines[count].is_answer = is_answer;
        snprintf(lines[count].text, sizeof(lines[count].text), "%s", text);
        count++;
    }
}

int talk_lines(const struct talk_line **out)
{
    *out = lines;
    return letter_y == PAGE_TOP ? 0 : count;
}

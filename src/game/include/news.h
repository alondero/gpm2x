/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* News: lists of up to 58 stories of 0xf0 bytes, each followed by its count.
 *
 * write_news_story (0x004e5b00) fills in a story and draw_news_page (0x004e7af0) shows it.
 */
#ifndef NEWS_H
#define NEWS_H

struct news_story {
    char text[200];                     /* +0x00 */
    char picture[20];                   /* +0xc8 file name */
    short unread_dc;                    /* +0xdc never read; improve_engines sets it to 0x139, write_news_story leaves it unset */
    short unread_de;                    /* +0xde the same with 0x96 */
    char unknown_e0[6];                 /* +0xe0 */
    short kind;                         /* +0xe6 write_news_story has a case for each */
    short subject;                      /* +0xe8 a driver or a team, depending on kind */
    short other_subject;                /* +0xea a team or an amount, depending on kind */
    int flags;                          /* +0xec 1 tall picture beside the text, 2 with the subject's helmet */
};

struct news_list {
    struct news_story stories[58];      /* +0x0000 */
    short count;                        /* +0x3660 */
};

extern struct news_list latest_news;
extern struct news_list race_news;
extern struct news_list news_flash;
extern struct news_list *shown_news;

#endif

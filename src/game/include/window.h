/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The main window and up to six windows beside it: 7 records at virtual address 0x0058abc0.
 *
 * FUN_004f7d80 stores the state of the screen in a record and FUN_004f81f0 brings it back,
 * so each member from page_open on has the name of the global variable it holds
 * (docs/CONTROL-SYSTEM.md). The members that hold functions are declared as int, the way
 * the code uses them. A member called field_XX or unknown_XX is one whose meaning is not
 * proven yet.
 */
#ifndef WINDOW_H
#define WINDOW_H

#include "control.h"

struct window {
    int kind;                           /* +0x0000 which window this is; FUN_004f58c0 looks it up */
    int unread_04;                      /* +0x0004 */
    int in_use;                         /* +0x0008 */
    int handle;                         /* +0x000c */
    int previous;                       /* +0x0010 index of the window in front when this one opened */
    int flags;                          /* +0x0014 bits; fourth argument of FUN_004f78a0 */
    int page_right_click;               /* +0x0018 */
    int page_after_draw;                /* +0x001c */
    int page_draw;                      /* +0x0020 */
    int page_handler;                   /* +0x0024 */
    int page_key_handler;               /* +0x0028 */
    int panel_draw;                     /* +0x002c */
    int panel_handler;                  /* +0x0030 */
    int unread_panel_number;            /* +0x0034 */
    int control_count;                  /* +0x0038 */
    int focused_control;                /* +0x003c */
    int active_control;                 /* +0x0040 */
    int page_flags;                     /* +0x0044 */
    int page_event;                     /* +0x0048 */
    int page_x;                         /* +0x004c */
    int page_y;                         /* +0x0050 */
    int page_width;                     /* +0x0054 */
    int page_height;                    /* +0x0058 */
    struct control controls[190];       /* +0x005c */
    char page_data[50];                 /* +0x2fdc copy of kept_page_data */
    char text[190][50];                 /* +0x300e */
    int toolbar_pictures;               /* +0x552a kept while another window is active */
    char unknown_552e[16];              /* +0x552e */
    int ui_mode;                        /* +0x553e */
    int framebuffer;                    /* +0x5542 */
    int memory_dc;                      /* +0x5546 */
    int saved_screen;                   /* +0x554a */
    int saved_screen_memory;            /* +0x554e GlobalAlloc handle */
    int width;                          /* +0x5552 */
    int height;                         /* +0x5556 */
};

extern struct window windows[7];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int window_padding_0, window_padding_1, window_padding_2, window_padding_3, window_padding_4,
    window_padding_5, window_padding_6, window_padding_7, window_padding_8, window_padding_9,
    window_padding_10, window_padding_11, window_padding_12, window_padding_13, window_padding_14;

#endif

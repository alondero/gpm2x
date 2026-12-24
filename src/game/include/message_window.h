/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The window with one message and an OK button, at virtual address 0x0057b3d0.
 *
 * show_message_window (0x00505030) fills it and message_window_proc (0x005053e0) draws the text. The code adds 4 to
 * the address of the window to reach the text, as it does only for an array inside a structure.
 */
#ifndef MESSAGE_WINDOW_H
#define MESSAGE_WINDOW_H

struct message_window {
    int window;                         /* +0x00 0 while it is closed */
    char text[200];                     /* +0x04 the next variable starts 204 bytes further on */
};

extern struct message_window message_window;

#endif

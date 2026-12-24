/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Text from the string table of the program.
 *
 * load_text(5) is the address of text_buffer after string 5 was read into it, so it can stand in a call:
 *
 *     draw_text(load_text(0x3b5c), x, y, 0);
 *
 * The compiler keeps the value of such an expression in a stack slot of its own. A call with two texts
 * takes the second from title_buffer.
 */
#ifndef TEXT_H
#define TEXT_H

#define load_text(number) (LoadStringA(app_instance, number, text_buffer, 0xff), (int)text_buffer)
#define load_title(number) (LoadStringA(app_instance, number, title_buffer, 0xff), (int)title_buffer)

#endif

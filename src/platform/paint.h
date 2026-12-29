/* True colour over the 256 colours of the game.
 *
 * The game draws into framebuffers of one byte a pixel, and every picture of a car has its colours from the same 256.
 * A livery of the player's own needs more colours than that. So the port marks the pixels of such a picture as it draws
 * them (paint_mark): which picture they came from, and which byte of it. When the window shows that part of the
 * framebuffer (view_blit), the marked pixels that still hold their byte get the colour of a table (paint_context_open)
 * instead of the colour of the palette. Everything else is shown as the game drew it.
 *
 * A mark is dropped as soon as another byte stands in its place, so a writer that knows nothing of this needs no
 * change; writers that put back what was there before (restore_area and the like) say so here.
 *
 * Plain C, without a header of Windows, so that files of the game can use it as well (src/port/livery.c).
 */
#ifndef GPM2X_PAINT_H
#define GPM2X_PAINT_H

/* The size of the framebuffer of the game: 640 a row, of which the picture shows 638 by 459. */
#define PAINT_WIDTH 640
#define PAINT_HEIGHT 460

/* Watch a framebuffer, which is 640 by 460, or one of another size whose rows are width bytes apart. Nothing is
 * allocated until a pixel of it is marked. */
int paint_open(unsigned char *bits);
int paint_open_size(unsigned char *bits, int width, int height);
void paint_close(unsigned char *bits);
int paint_any(void); /* how many framebuffers are watched */

/* A colour as the 32-bit picture of a window holds it, 0x00RRGGBB: blue, green, red and what is left, in that order
 * of bytes. */
unsigned int paint_colour(int red, int green, int blue);
/* A table of 256 colours, each as paint_colour makes it. Returns a number above 0, or 0. */
int paint_context_open(const unsigned int *colours);
void paint_context_set(int context, const unsigned int *colours);
void paint_context_close(int context);

/* The pixels of the rectangle that the picture has (non-zero) get the context, or lose their mark with context 0. */
void paint_mark(unsigned char *bits, int x, int y, int width, int height, int context, const unsigned char *picture,
                int stride);
void paint_clear(unsigned char *bits, int x, int y, int width, int height);
/* A picture was just drawn into the framebuffer at (x, y), every pixel of it `step` times as large (1, 2, 4 ...), with a
 * row of `stride` bytes. Each pixel that it wrote loses its mark, or gets the context where the mask has a byte other
 * than 0 (a mask of NULL is paint everywhere). With `transparent`, the pixels of a byte of 0 were not written. */
void paint_drawn(unsigned char *bits, int x, int y, int width, int height, int context, const unsigned char *picture,
                 int stride, const unsigned char *mask, int step, int transparent);
/* A picture was just drawn into the framebuffer at (x, y), every pixel of it `step` times as large (1, 2, 4 ...), with a
 * row of `stride` bytes, and `groups` says which part of the paint every pixel of it belongs to (0 for none, else the
 * group + 1). The pixels of `group` get the context; with `clear`, the other pixels that it wrote lose their mark, and
 * without it they keep the mark they have, so that a picture can be drawn part by part. With `transparent`, the pixels
 * of a byte of 0 were not written. */
void paint_drawn_group(unsigned char *bits, int x, int y, int width, int height, int context,
                       const unsigned char *picture, int stride, const unsigned char *groups, int group, int step,
                       int transparent, int clear);
/* A picture was just drawn into the framebuffer at (x, y), with a row of `stride` bytes. Every pixel of it gets the
 * context that `owners` has for it, or loses its mark where that is 0, and the byte of the picture as the byte it
 * was drawn from. */
void paint_drawn_by(unsigned char *bits, int x, int y, int width, int height, const unsigned char *owners,
                    const unsigned char *picture, int stride);

/* One pixel of the framebuffer was written. */
void paint_forget(const unsigned char *bits, const unsigned char *at);
/* A rectangle in one colour of a context: every pixel of it gets the context and the byte. */
void paint_fill(unsigned char *bits, int x, int y, int width, int height, int context, unsigned char byte);

/* Beside saved_screen: what is saved from the framebuffer, and what comes back from it. */
void paint_save(unsigned char *bits, int x, int y, int width, int height);
void paint_restore(unsigned char *bits, int x, int y, int width, int height);
/* Beside the bitmap of save_or_restore_area, which holds an area of any place. */
void paint_save_area(unsigned char *bits, int x, int y, int width, int height);
void paint_restore_area(unsigned char *bits, int x, int y, int width, int height);
void paint_discard_area(unsigned char *bits);

/* Is a pixel of this framebuffer marked? */
int paint_has(const unsigned char *bits);
/* Writes the colours of the marked pixels into a 32-bit picture, for the part of the framebuffer that was drawn
 * from (source_x, source_y, source_width, source_height) to (x, y, width, height). Returns how many pixels that were. */
int paint_present(const unsigned char *bits, unsigned int *target, int target_width, int target_height, int x, int y,
                  int width, int height, int source_x, int source_y, int source_width, int source_height);

#endif

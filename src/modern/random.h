/* Random numbers of the modern game. Each part of the game has a stream with a name of its own, so a part that rolls more
 * often does not change what the others get. The streams are records of the career: a loaded game goes on with the same
 * numbers. The 1996 game keeps its own generator, rand(), which nothing here calls.
 */
#ifndef GPM2X_RANDOM_H
#define GPM2X_RANDOM_H

#include "model.h"

struct stream_row *stream_for(struct model *model, const char *name); /* made from the career's seed at the first call */
uint64_t stream_bits(struct stream_row *stream);
int stream_below(struct stream_row *stream, int count); /* 0 to count - 1, each equally likely */

#endif

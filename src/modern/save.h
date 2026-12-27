/* Saved games of the modern career: a list of sections, then their contents (docs/MODERN.md has the layout). */
#ifndef GPM2X_SAVE_H
#define GPM2X_SAVE_H

#include "model.h"

/* What a program has to understand to load the file. Unknown sections and members that are not here only get lost. */
#define FEATURE_ENGINE_1996 1u /* the file also has the state of the 1996 game, which still plays the career */
#define FEATURES_KNOWN (FEATURE_ENGINE_1996)

#define WHY_SIZE 200 /* for a sentence that says to the player what is wrong */

/* engine is what the 1996 game writes into its own file, before compression; its size is 0 for a career without it. */
int save_encode(const struct model *model, const void *engine, size_t engine_size, struct bytes *file, char why[WHY_SIZE]);
/* The model has to be empty. After a failure, model and engine are empty again. */
int save_decode(const void *file, size_t size, struct model *model, struct bytes *engine, char why[WHY_SIZE]);

int is_modern_save(const char *name);
/* Writes a new file and puts it in place of the old one only when it is whole; the old one stays as NAME.bak. */
int save_write_file(const char *name, const struct bytes *file, char why[WHY_SIZE]);
int save_read_file(const char *name, struct bytes *file, char why[WHY_SIZE]);

/* Compression by repeating earlier bytes. unsqueeze gives 0 if the data does not give exactly this size. */
void squeeze(const void *data, size_t size, struct bytes *result);
int unsqueeze(const void *data, size_t size, size_t result_size, struct bytes *result);

#endif

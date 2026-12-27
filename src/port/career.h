/* The 1996 game and the modern career (career.c). */
#ifndef GPM2X_CAREER_H
#define GPM2X_CAREER_H

struct model;

/* The career that is being played, or NULL before the first career_refresh. */
struct model *career_model(void);
void career_forget(void);       /* a new game starts */
void career_refresh(void);      /* takes over what changed in the tables of the 1996 game; without the option, nothing */
void career_close_season(void); /* before the 1996 game clears the season */

/* engine_file is the file of the 1996 game before compression. Both give 1, or 0 and the reason in why. */
int career_save(const char *name, const char *engine_file, char *why);
int career_open(const char *name, const char *engine_file, char *why);
/* After the 1996 game has read engine_file. is_modern is 1 if career_open made that file: then the career it found takes the
 * place of the old one. Else the file was one of the 1996 game, and the career starts from its tables. */
void career_loaded(int is_modern);

#endif

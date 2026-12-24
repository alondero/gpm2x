/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee2b0.

#define WIN32_LEAN_AND_MEAN
#define fgets fgets_hidden
#define fopen fopen_hidden
#define strcat strcat_hidden
#define strcmp strcmp_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include <stdio.h>
#undef fgets
#undef fopen
#undef strcat
#undef strcmp
#undef strcpy

extern unsigned int movie_script;
extern unsigned char media_folder;
int read_movie_script_line(void);
int fgets();
int fopen();
int strcat();
int strcmp();
int strcpy();

unsigned int open_movie_script(char *name)
{
    char the_line[80];
    char the_path[200];

    if (((name == (char *)0x0) || (*name == 0)) ||
        (strcmp(name, "NULL") == 0)) {
        if (name == (char *)0x0) {
        }
        movie_script = 0;
        return 1;
    }
    movie_script = fopen(name, "r");
    if (movie_script == 0) {
        strcpy(the_path, &media_folder);
        strcat(the_path, name);
        movie_script = fopen(the_path, "r");
        if (movie_script == 0) {
            return 0;
        }
    }
    fgets(the_line, 0x4e, movie_script);
    if (strcmp(the_line, "#FLI_snd\n") != 0) {
        return 0;
    }
    read_movie_script_line();
    return 1;
}

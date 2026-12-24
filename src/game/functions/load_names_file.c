/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043b340.

#define WIN32_LEAN_AND_MEAN
#define fclose fclose_hidden
#define fgets fgets_hidden
#define fopen fopen_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include <stdio.h>
#undef fclose
#undef fgets
#undef fopen
#undef strchr
#undef strcpy

extern unsigned char mechanic_names;
extern unsigned char team_names;
extern unsigned char engine_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char driver_names;
extern unsigned char commercial_manager_names;
extern unsigned char invented_names;
extern unsigned char manufacturer_names;
char * trim_name(char *name, char *trimmed);
int fclose();
int fgets();
int fopen();
int strchr();
int strcpy();

void load_names_file(void)
{
    char this_text[80];
    FILE *the_file;
    int the_counter;
    char *the_newline;

    the_counter = 0;
    the_file = fopen("persname.dat", "r");
    while ((fgets(this_text, 0x50, the_file) != 0) && (the_counter < 0xe)) {
        if (this_text[0] != '/') {
            the_newline = strchr(this_text, 10);
            if (the_newline != (char *)0x0) {
                *the_newline = 0;
            }
            trim_name(this_text, this_text);
            strcpy(&team_names + the_counter++ * 0x14, this_text);
        }
    }
    the_counter = 0;
    while ((fgets(this_text, 0x50, the_file) != 0) && (the_counter < 0x4e)) {
        if (this_text[0] != '/') {
            the_newline = strchr(this_text, 10);
            if (the_newline != (char *)0x0) {
                *the_newline = 0;
            }
            trim_name(this_text, this_text);
            strcpy(&driver_names + the_counter++ * 0x15, this_text);
        }
    }
    the_counter = 0;
    while ((fgets(this_text, 0x50, the_file) != 0) && (the_counter < 0x20)) {
        if (this_text[0] != '/') {
            the_newline = strchr(this_text, 10);
            if (the_newline != (char *)0x0) {
                *the_newline = 0;
            }
            trim_name(this_text, this_text);
            strcpy(&designer_names + the_counter++ * 0x14, this_text);
        }
    }
    the_counter = 0;
    while ((fgets(this_text, 0x50, the_file) != 0) && (the_counter < 0x20)) {
        if (this_text[0] != '/') {
            the_newline = strchr(this_text, 10);
            if (the_newline != (char *)0x0) {
                *the_newline = 0;
            }
            trim_name(this_text, this_text);
            strcpy(&engineer_names + the_counter++ * 0x14, this_text);
        }
    }
    the_counter = 0;
    while ((fgets(this_text, 0x50, the_file) != 0) && (the_counter < 0x20)) {
        if (this_text[0] != '/') {
            the_newline = strchr(this_text, 10);
            if (the_newline != (char *)0x0) {
                *the_newline = 0;
            }
            trim_name(this_text, this_text);
            strcpy(&mechanic_names + the_counter++ * 0x14, this_text);
        }
    }
    the_counter = 0;
    while ((fgets(this_text, 0x50, the_file) != 0) && (the_counter < 0x20)) {
        if (this_text[0] != '/') {
            the_newline = strchr(this_text, 10);
            if (the_newline != (char *)0x0) {
                *the_newline = 0;
            }
            trim_name(this_text, this_text);
            strcpy(&commercial_manager_names + the_counter++ * 0x14, this_text);
        }
    }
    the_counter = 0;
    while ((fgets(this_text, 0x50, the_file) != 0) && (the_counter < 0x10)) {
        if (this_text[0] != '/') {
            the_newline = strchr(this_text, 10);
            if (the_newline != (char *)0x0) {
                *the_newline = 0;
            }
            trim_name(this_text, this_text);
            strcpy(&engine_names + the_counter++ * 0x14, this_text);
        }
    }
    the_counter = 0;
    while ((fgets(this_text, 0x50, the_file) != 0) && (the_counter < 0x10)) {
        if (this_text[0] != '/') {
            the_newline = strchr(this_text, 10);
            if (the_newline != (char *)0x0) {
                *the_newline = 0;
            }
            trim_name(this_text, this_text);
            strcpy(&manufacturer_names + the_counter++ * 0x14, this_text);
        }
    }
    the_counter = 0;
    while ((fgets(this_text, 0x50, the_file) != 0) && (the_counter < 0x32)) {
        if (this_text[0] != '/') {
            the_newline = strchr(this_text, 10);
            if (the_newline != (char *)0x0) {
                *the_newline = 0;
            }
            trim_name(this_text, this_text);
            strcpy(&invented_names + the_counter++ * 0x14, this_text);
        }
    }
    fclose(the_file);
}

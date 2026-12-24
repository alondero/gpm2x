/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3f80.

extern char speech_file_name;
extern char media_folder;
extern char mixer_loaded;
int strcat();
int strcpy();

void set_speech_path(char *text)
{
    char the_text[100];

    if (mixer_loaded == 1) {
        strcpy(the_text, "spchexc\\");
        the_text[8] = 0;
    }
    else {
        strcpy(the_text, &media_folder);
        the_text[3] = 0;
        strcat(the_text, "gpm2\\spchexc\\");
    }
    strcat(the_text, text);
    strcpy(&speech_file_name, the_text);
    return;
}

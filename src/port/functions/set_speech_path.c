/* Replaces src/game/functions/set_speech_path.c.
 *
 * Changed: the speech is in the folder spchexc of the game folder. Without a full installation the original took it from
 * its CD.
 */
extern char speech_file_name;
int strcat();
int strcpy();

void set_speech_path(char *text)
{
    char the_text[100];

    strcpy(the_text, "spchexc\\");
    strcat(the_text, text);
    strcpy(&speech_file_name, the_text);
    return;
}

/* Replaces src/game/functions/find_media_folder.c.
 *
 * Changed: the original looked for its CD-ROM, drive by drive, and read marks at the end of four large sound files as
 * copy protection. All files are in the game folder now, which src/platform/main.c has made the current folder.
 */

extern char media_folder[];

int find_media_folder(void)
{
    media_folder[0] = 0;
    return 1;
}

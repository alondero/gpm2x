/* Replaces src/game/functions/load_file_block.c.

 * Changed: with the option image_files, a block of a sprite sheet can come from a common-format image
 * (images\\<sheet>\\<block>.png; docs/IMAGES.md) instead of the .edy file. The original lookup is used when there is
 * no such image, or it cannot be read.
 */
#include <windows.h>
#include "../../platform/image.h"
#include "../../platform/options.h"

extern char media_folder[];

int load_file_block(char *name, void *buffer, int size, char block)
{
    char buf[200];
    char found[IMAGE_PATH_MAX];
    int fd;

    if (option(OPTION_IMAGE_FILES) && size > 0
        && image_find_block(name, (int)(unsigned char)block, found, sizeof(found)) == 1
        && image_decode_block(name, found, size, (unsigned char *)buffer)) {
        return 1;
    }
    fd = _lopen(name, 0);
    if (fd == -1) {
        strcpy(buf, media_folder);
        strcat(buf, name);
        fd = _lopen(buf, 0);
        if (fd == -1) {
            return 0;
        }
    }
    _llseek(fd, block * size, 0);
    _lread(fd, buffer, size);
    _lclose(fd);
    return 1;
}

/* Replaces src/game/functions/load_file.c.

 * Changed: with the option image_files, a sprite sheet read whole (compicon.edy and the like) has its blocks replaced
 * from common-format images (images\\<sheet>\\<block>.png; docs/IMAGES.md); a sheet that is not there can be built
 * from them; a raw PCX such as mtcstrip.pcx is rebuilt from its common-format image; and a one-byte check for a page
 * picture finds one in images\\ as well.
 */
#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy
#include "../../platform/image.h"
#include "../../platform/options.h"

extern unsigned char media_folder;
int strcat();
int strcpy();

unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size)
{
    char the_name[100];
    char found[IMAGE_PATH_MAX];
    HFILE file;

    if (option(OPTION_IMAGE_FILES) && size > 0 && size <= 0x7fffffff
        && image_encode_pcx(name, (unsigned char *)buffer, (int)size)) {
        return 1;
    }
    file = _lopen(name, 0);
    if (file == -1) {
        strcpy(the_name, &media_folder);
        strcat(the_name, name);
        file = _lopen(the_name, 0);
        if (file == -1) {
            if (option(OPTION_IMAGE_FILES)) {
                if (size == 1 && image_find_page(name, found, sizeof(found)) == 1
                    && image_is_picture_file(found)) {
                    *((unsigned char *)buffer) = 0;
                    return 1;
                }
                if (image_load_sheet_only(name, buffer, (int)size)) {
                    return 1;
                }
            }
            return 0;
        }
    }
    _lread(file, buffer, size);
    _lclose(file);
    if (option(OPTION_IMAGE_FILES) && size > 0) {
        image_apply_sheet(name, buffer, (int)size);
    }
    return 1;
}

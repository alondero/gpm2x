/* Common-format images (PNG, JPEG, BMP, TGA and GIF) for the pictures of the game.
 *
 * docs/IMAGES.md describes where gpm2x looks for them and how they are mapped to the palette of the game. Plain C
 * with the headers of the platform, so that files of the game can use it.
 */
#ifndef GPM2X_IMAGE_H
#define GPM2X_IMAGE_H

#define IMAGE_PATH_MAX 600

struct image_pixels {
    int width, height;
    unsigned char *pixels;      /* width * height palette indices; 0 is see-through */
    unsigned char palette[768]; /* R, G, B for indices 0..255 */
};

/* The current palette of the game (768 bytes R, G, B), from WinGSetDIBColorTable (src/platform/wing.c). */
void image_set_palette(const unsigned char *rgb);
const unsigned char *image_current_palette(void);

/* True when name ends in .png, .jpg, .jpeg, .bmp, .tga or .gif (in any case). */
int image_is_common_name(const char *name);

/* Looks for a common-format image that takes the place of a PCX picture: images\\<name without extension>.png (in
 * mods too, and beside the original). Returns 1 and writes its path in found; 2 when a mod has the original file
 * itself, so that the caller uses the game's own loader; 0 when there is none. */
int image_find_page(const char *name, char *found, int size);

/* Looks for a block of an EDY sprite sheet: images\\<sheet without extension>\\<block>.png (in mods too, and beside
 * the sheet). The same return values as image_find_page. */
int image_find_block(const char *sheet, int block, char *found, int size);

/* True when path is a decodable image in one of the common formats. */
int image_is_picture_file(const char *path);

/* Decodes a common-format image to palette indices. width and height scale it when both are above 0; 0 uses the
 * image's own size. palette is 768 bytes R, G, B that the pixels are mapped to; NULL builds a palette from the
 * image, written to out->palette. Pixels with alpha below 128 become 0; the rest use indices 10..244 or 255. */
int image_load(const char *path, int width, int height, const unsigned char *palette, struct image_pixels *out);
void image_free(struct image_pixels *image);

/* Decodes a common-format image as one block of a sprite sheet (name such as "helm1.edy" or "spons\\visor.edy").
 * out holds block_size bytes. Returns 1 when the block was read and mapped. */
int image_decode_block(const char *sheet, const char *path, int block_size, unsigned char *out);

/* Replaces the blocks of a sprite sheet that load_file reads whole (compicon.edy and the like) from common-format
 * images. Returns the number of blocks replaced. */
int image_apply_sheet(const char *sheet, void *buffer, int size);

/* True when a known sheet of size bytes has at least one block as a common-format image. */
int image_sheet_has_overrides(const char *sheet, int size);

/* Fills buffer (size bytes) from common-format blocks when the original sheet is not there. Returns 1 when at
 * least one block was read. */
int image_load_sheet_only(const char *sheet, void *buffer, int size);

/* Writes into out the bytes of a PCX picture when a common-format image replaces the PCX named name. Used by
 * load_file for callers that read a PCX file whole (mtcstrip.pcx). Returns 1 when it was written. */
int image_encode_pcx(const char *name, unsigned char *out, int size);

#endif

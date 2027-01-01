/* Liveries of the player's own: the 13 paint layouts of 1996 in the colours that the player chooses.
 *
 * Every picture of a car in the game takes its paint from one palette of 256 colours, and the 13 liveries of 1996 are
 * the same shapes in different colours. A livery is therefore a layout (one of the 13) and, for each group of paint
 * colours of that layout, the colour the player wants instead. livery.c finds the groups and the parts of each picture
 * that carry paint when the editor is opened for the first time. It reads the pictures of the player's game and needs
 * no data of its own.
 *
 * The chosen colours are shown through the paint layer (src/platform/paint.h). The replacements in
 * src/port/functions/ tell livery.c what they draw; livery.c marks the paint pixels of a car picture, and the window
 * shows them in the colours of the livery.
 *
 * Plain C with the headers of the platform, so that files of the game can use it.
 */
#ifndef GPM2X_LIVERY_H
#define GPM2X_LIVERY_H

#include <stdio.h>

#define LIVERY_COUNT 13
#define LIVERY_GROUPS 8
#define LIVERY_PRESETS 40
#define LIVERY_DESIGNS 15 /* the layouts that are not of 1996 (livery_designs.h) */
#define LIVERY_LAYOUTS (LIVERY_COUNT + LIVERY_DESIGNS)
/* What livery_get_all and livery_set_all exchange: the layout of every livery and the colours of its groups. */
#define LIVERY_STATE (LIVERY_COUNT * (LIVERY_GROUPS * 3 + 1))

/* The pictures that show a livery. From LIVERY_FAMILY_FRONT on they are scenes: a car in front of other things. */
enum livery_family {
    LIVERY_FAMILY_NONE = 0,
    LIVERY_FAMILY_TOP,       /* cars\carovr%d.pcx: the car from above */
    LIVERY_FAMILY_SCARS,     /* cars\scars%d.pcx: the parts of a damaged car */
    LIVERY_FAMILY_SUIT,      /* cars\suitcl%d.pcx: the suit of the driver */
    LIVERY_FAMILY_SIDE,      /* resulcar.edy: the car from the side */
    LIVERY_FAMILY_SPRITE_A,  /* tcars16a.edy: the car on the track */
    LIVERY_FAMILY_SPRITE_B,  /* tcars16b.edy */
    LIVERY_FAMILY_FRONT,     /* helm1.edy: the helmet of a driver of the team */
    LIVERY_FAMILY_TYRE,      /* tvs\tyre%c.pcx, and the other pictures of a race message */
    LIVERY_FAMILY_END,
    LIVERY_FAMILY_OVER,
    LIVERY_FAMILY_PITS,
    LIVERY_FAMILY_SPIN,
    LIVERY_FAMILY_ENGB,
    LIVERY_FAMILY_RECORD,
    LIVERY_FAMILY_TENS,
    LIVERY_FAMILY_STALL,
    LIVERY_FAMILY_NEWS,      /* news\13%c.pcx */
    LIVERY_FAMILY_NEWS_WIDE, /* news\13%c%c.pcx */
    LIVERY_FAMILY_LEAVES     /* news\leaves%c.pcx */
};

/* What the editor shows. A sprite has 16 headings. */
enum livery_view { LIVERY_VIEW_TOP, LIVERY_VIEW_SIDE, LIVERY_VIEW_FRONT, LIVERY_VIEW_SPRITE_A, LIVERY_VIEW_SPRITE_B };

/* Reads the pictures of the game and finds the paint of every livery. 1 when that worked; 0 when the option is off or
 * the pictures are not there. */
int livery_open(void);
int livery_active(void);
void livery_close(void);

/* The layout a livery drives: 0 to 12 are the layouts of 1996, whose paint is that of the pictures of the livery;
 * from LIVERY_COUNT on are the designs of livery_designs.h, which are drawn over the pictures of the livery. */
int livery_layout(int livery);
int livery_set_layout(int livery, int layout);
const char *livery_layout_name(int layout);

/* The paint groups of a layout, the largest first. */
int livery_group_count(int livery);
int livery_group_share(int livery, int group); /* parts per thousand of the paint */
int livery_group_colour(int livery, int group, int *red, int *green, int *blue);   /* what the player chose */
/* How dark and how bright the paint of a group of 1996 is beside the colour that leads it: the least and the most of
 * the luma of its colours over the luma of that colour. A colour of a scene is shown no darker and no brighter. */
int livery_group_shades(int livery, int group, double *least, double *most);
int livery_group_original(int livery, int group, int *red, int *green, int *blue); /* the colour of 1996 */
int livery_set_colour(int livery, int group, int red, int green, int blue);
/* livery_reset puts the colours of a livery back to what they were before the player changed them: a layout of 1996
 * its colours of 1996, a design the colours it comes with. The layout stays as it is. livery_reset_all puts every
 * livery back to its layout and colours of 1996. */
void livery_reset(int livery);
void livery_reset_all(void);
int livery_is_custom(int livery);
int livery_custom_count(void);

/* The 256 colours of the car pictures. */
int livery_palette_colour(int index, int *red, int *green, int *blue);
int livery_palette_index(int red, int green, int blue); /* the nearest of them */

/* Liveries of the seasons since 1996. A preset gives a layout its colours; the layout is what the team then drives. */
const char *livery_preset_name(int preset);
int livery_preset_year(int preset);
int livery_preset_layout(int preset);
int livery_apply_preset(int livery, int preset); /* how many groups took a colour */

/* A picture of a livery and where its paint is, for the editor: the mask is 1 where the colour belongs to a group of
 * the layout of 1996, and with a design it is the group + 1 of every pixel of paint, 0 for the rest. */
const unsigned char *livery_view(int view, int livery, int heading, int *width, int *height, const unsigned char **mask);
/* The picture of a view in the colours that the livery is shown in, for the modern interface: out takes width by height
 * pixels of 0xAARRGGBB, 0 where the picture is see-through. out may be NULL to ask for the size only. 1 when there is
 * such a view, and then *width and *height say how large it is. */
int livery_view_pixels(int view, int livery, int heading, unsigned int *out, int *width, int *height);
/* The paint mask of a scene, which is made when it is first asked for. */
const unsigned char *livery_scene_mask(enum livery_family family, int *width, int *height);
/* The picture of a scene as livery.c reads it, which the caller frees. */
unsigned char *livery_scene_picture(enum livery_family family, int livery, int *width, int *height);
/* The colours that a livery is drawn with: 256 of 0x00RRGGBB. With scene set, every colour belongs to its nearest group.
 * With a design, the table is that of a scene: every colour takes the group that the design gives the groups of 1996;
 * a picture of the car with the groups of a design is drawn by livery_picture_drawn() from the map of livery_view(). */
void livery_table(int livery, int scene, unsigned int *colours);
/* The editor has drawn a picture of a livery into the framebuffer at (x, y), every pixel of it step times as large
 * (width by height is the picture itself, 0 is see-through); mask says where its paint is, or NULL for all of it.
 * With a design the mask is the map of livery_view() (group + 1), which is drawn group by group; with scene set it is
 * instead the binary mask of a scene (livery_scene_mask()), drawn in the scene colours of the design. For a layout of
 * 1996, scene chooses the colours of a scene. */
void livery_picture_drawn(int livery, int scene, const unsigned char *picture, const unsigned char *mask, int x, int y,
                          int width, int height, int step);
/* The layout and the colours of every livery, LIVERY_STATE bytes, to put back what a cancel must undo. */
void livery_get_all(unsigned char *colours);
void livery_set_all(const unsigned char *colours);

/* draw_picture has just drawn the picture at source (width by height, 0 is see-through) at (x, y). */
void livery_drawn(const unsigned char *source, int x, int y, int width, int height);
/* load_page_picture has just drawn the rows of the PCX file name at (x, y); data is what follows the header. */
void livery_page_drawn(const char *name, const unsigned char *data, int size, int x, int y, int width, int height,
                       unsigned int flags);
/* load_page_picture has just drawn a common-format picture as palette indices at (x, y). */
void livery_page_pixels(const char *name, const unsigned char *pixels, int x, int y, int width, int height,
                        unsigned int flags);

/* The movies of the race messages, which show the liveries of the teams as well: play_movie has just begun to play
 * the movie of that name (flis\pitsApal.fli has one car, flis\abpal.fli two); next_movie_frame has just drawn its
 * frame number `frame` into the picture of the game, which is width by height bytes; paint_movie shows that picture
 * again; stop_movie has stopped the movie. */
void livery_movie_start(const char *name);
void livery_movie_frame(int frame, unsigned char *pixels, int width, int height);
void livery_movie_repaint(unsigned char *pixels, int width, int height);
void livery_movie_stop(void);

/* A livery as text, to share it or to keep it beside a saved game.
 *
 *     gpm2x-livery 1
 *     name Williams FW19
 *     livery 1
 *     design 3
 *     colour 51,103,171 0,40,140
 *
 * Every colour line says which colour the group had and which it has now. A design line, which a file of an earlier
 * version does not have, names the design of livery_designs.h that the livery drives; without it the livery has the
 * layout of 1996. livery_write writes the livery only, or
 * with -1 every livery that is not the one of 1996; it returns how many it wrote. livery_read reads such a file: with
 * first set it takes the first livery of the file and says in *layout which that is, without it takes all of them and
 * puts the other layouts back to 1996; a file that holds none leaves every livery as it is. */
int livery_write(FILE *file, int only, const char *name);
int livery_read(FILE *file, int first, int *layout);
/* The same text in a file beside a saved game, whose name it takes with .liv in place of the extension. */
void livery_sidecar_save(const char *save_name);
void livery_sidecar_load(const char *save_name);

#endif
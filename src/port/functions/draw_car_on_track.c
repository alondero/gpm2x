/* Replaces src/game/functions/draw_car_on_track.c.
 *
 * Changed: when the picture of the car stands for every team but the one the player follows, it keeps the colours it
 * has in the game instead of those of the livery whose picture it borrows (src/port/livery.c). Only the pixels
 * that the picture wrote lose the marks of that livery: what shows through its see-through parts belongs to
 * what was drawn there before, and keeps its own.
 */
#include "network_state.h"
#include "car.h"
#include "team.h"
#include "../../platform/paint.h"

extern short race_team;
extern unsigned char car_pictures;
extern unsigned short race_flags;
extern unsigned int framebuffer;
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
unsigned int car_is_running(int car);

/* What draw_picture does before it writes a pixel of a picture of 8 by 8: nothing when the picture does not lie
 * on the screen altogether. */
static int picture_is_drawn(int x, int y)
{
    return x >= 0 && x + 8 <= 0x27f && y >= 0 && y + 8 <= 0x1cb;
}

unsigned int draw_car_on_track(unsigned int car)
{
    int car_picture;
    int picture;
    int stands_for_every_team;
    unsigned char *sprite;

    if ((car_is_running(car) != 0) && (cars[car].hidden == 0)) {
        picture = (unsigned int)teams[cars[car].team].livery
            * 0x10 + (int)cars[car].heading;
        stands_for_every_team = 0;
        if ((race_flags & 0x10) != 0) {
            if (cars[car].team != race_team) {
                car_picture = 0;
                picture = cars[car].heading + 0x50;
                if ((network.mode != 0) &&
                    (teams[cars[car].team].control == 1)) {
                    car_picture = 4;
                }
                stands_for_every_team = 1;
            }
            else {
                car_picture = cars[car].seat + 1;
            }
        }
        if ((cars[car].track_position & 3) != 0) {
            sprite = &car_pictures + picture * 64;
            draw_picture(picture, (int)cars[car].x,
                (int)cars[car].y, 8, 8, &car_pictures);
        }
        else {
            sprite = &car_pictures + 0x36b0 + picture * 64;
            draw_picture(picture, (int)cars[car].x,
                (int)cars[car].y, 8, 8, &car_pictures + 0x36b0);
        }
        if (stands_for_every_team != 0 && picture_is_drawn((int)cars[car].x, (int)cars[car].y)) {
            paint_drawn((unsigned char *)framebuffer, (int)cars[car].x, (int)cars[car].y, 8, 8, 0, sprite, 8, 0, 1, 1);
        }
        if ((race_flags & 0x10) != 0) {
            switch(car_picture) {
            case 1:
                draw_bevel((int)cars[car].x,
                    (int)cars[car].y,
                    cars[car].x + 7,
                    cars[car].y + 7, 0xe0, 0xe0, 0);
                break;
            case 2:
                draw_bevel((int)cars[car].x,
                    (int)cars[car].y,
                    cars[car].x + 7,
                    cars[car].y + 7, 0xdc, 0xdc, 0);
                break;
            case 3:
                draw_bevel((int)cars[car].x,
                    (int)cars[car].y,
                    cars[car].x + 7,
                    cars[car].y + 7, 0xb, 0xb, 0);
                break;
            case 4:
                draw_bevel((int)cars[car].x,
                    (int)cars[car].y,
                    cars[car].x + 7,
                    cars[car].y + 7, 0x16, 0x16, 0);
                break;
            }
        }
        return 1;
    }
    else {
        return 0;
    }
}

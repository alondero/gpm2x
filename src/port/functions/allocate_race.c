/* Replaces src/game/functions/allocate_race.c.
 *
 * Changed: the memory has room for one car more than the 39 of the game. In every step of practice, qualifying and
 * warm-up, race_step writes the position of car number 39, one behind the last. In the original that fell into the memory
 * behind the cars and did no harm. Today it damages the header of the next block, and Windows ends the game when it
 * notices. write_race_state leaves the spare car out of saved games, so they keep the size of the original's.
 */
#include "car.h"

#define CARS 39

extern int track_picture;
extern int allocated_cars;
extern int allocated_track_picture;
int free_track_pictures();
int free_race_cars();
int calloc();

void allocate_race()
{
    free_race_cars();
    free_track_pictures();
    *(int *)&cars = calloc(CARS + 1, sizeof(struct car));
    allocated_cars = (int)&cars[0];
    track_picture = calloc(1, 0x47b80);
    allocated_track_picture = track_picture;
}

/* Replaces src/game/functions/find_track_point.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the number of points,
 * when the point is not on the track.
 */
extern short track_points;
extern short track_path[];
extern short track_path_y[];

int find_track_point(int x, int y)
{
    int index;

    for (index = 0; index < (int)track_points; index = index + 2) {
        if (((int)track_path[index] == x) &&
            ((int)track_path_y[index] == y)) {
            return index;
        }
    }
    return track_points;
}

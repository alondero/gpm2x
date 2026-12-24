/* Replaces src/game/functions/switch_system_colours.c.
 *
 * Changed: does nothing. The original set the colours of all of Windows to those of the game while its window was in
 * front, because every program shared one table of 256 colours.
 */

void switch_system_colours(int on)
{
    (void)on;
}

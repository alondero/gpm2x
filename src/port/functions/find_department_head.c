/* Replaces src/game/functions/find_department_head.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);

int find_department_head(unsigned int kind, unsigned int team)
{
    switch(kind) {
    case 4:
        return find_designer(team);
    case 5:
        return find_engineer(team);
    case 6:
        return find_mechanic(team);
    case 7:
        return find_commercial_manager(team);
    }
    return kind;
}

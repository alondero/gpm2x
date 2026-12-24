/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00410870.

extern short player_team;
int achievement_level();
int sprintf();

void office_picture_name(int text)
{
    int level;

    level = 0;
    level = achievement_level(player_team);
    sprintf(text, "phot%c.pcx", level + 0x61);
}

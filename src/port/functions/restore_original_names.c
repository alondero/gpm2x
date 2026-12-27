/* Replaces src/game/functions/restore_original_names.c.
 *
 * Changed: only reset_game_data calls this, for a new game, so the records of the last career (src/port/career.c) end here.
 */
#include "../career.h"

extern unsigned char mechanic_names;
extern unsigned char team_names;
extern unsigned char original_driver_names;
extern unsigned char engine_names;
extern unsigned char original_team_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char original_engineer_names;
extern unsigned char driver_names;
extern unsigned char original_mechanic_names;
extern unsigned char commercial_manager_names;
extern unsigned char original_manager_names;
extern unsigned char original_manufacturer_names;
extern unsigned char manufacturer_names;
extern unsigned char original_engine_names;
extern unsigned char original_designer_names;
extern unsigned char original_commercial_manager_names;
extern unsigned char * manager_names[];
int strcpy();

void restore_original_names(void)
{
    int i;

    career_forget();
    for (i = 0; i <= 0x4e; i = i + 1) {
        strcpy(&driver_names + i * 0x15, &original_driver_names + i * 0x15);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&designer_names + i * 0x14, &original_designer_names + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&engineer_names + i * 0x14, &original_engineer_names + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&mechanic_names + i * 0x14, &original_mechanic_names + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&commercial_manager_names + i * 0x14, &original_commercial_manager_names + i * 0x14);
    }
    for (i = 0; i < 0xe; i = i + 1) {
        strcpy(&team_names + i * 0x14, &original_team_names + i * 0x14);
    }
    for (i = 0; i < 0x10; i = i + 1) {
        strcpy(&engine_names + i * 0x14, &original_engine_names + i * 0x14);
        strcpy(&manufacturer_names + i * 0x14, &original_manufacturer_names + i * 0x14);
    }
    for (i = 0; i < 0xd; i = i + 1) {
        strcpy(manager_names[i], &original_manager_names + i * 0x14);
    }
}

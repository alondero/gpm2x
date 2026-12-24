/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043ae60.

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
char * trim_name(char *name, char *trimmed);
int strcpy();

void keep_original_names(void)
{
    int i;

    for (i = 0; i <= 0x4e; i = i + 1) {
        strcpy(&original_driver_names + i * 0x15, &driver_names + i * 0x15);
        trim_name(&original_driver_names + i * 0x15, &original_driver_names + i * 0x15);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&original_designer_names + i * 0x14, &designer_names + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&original_engineer_names + i * 0x14, &engineer_names + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&original_mechanic_names + i * 0x14, &mechanic_names + i * 0x14);
    }
    for (i = 0; i <= 0x20; i = i + 1) {
        strcpy(&original_commercial_manager_names + i * 0x14, &commercial_manager_names + i * 0x14);
    }
    for (i = 0; i < 0xe; i = i + 1) {
        strcpy(&original_team_names + i * 0x14, &team_names + i * 0x14);
    }
    for (i = 0; i < 0x10; i = i + 1) {
        strcpy(&original_engine_names + i * 0x14, &engine_names + i * 0x14);
        strcpy(&original_manufacturer_names + i * 0x14, &manufacturer_names + i * 0x14);
    }
    for (i = 0; i < 0xd; i = i + 1) {
        strcpy(&original_manager_names + i * 0x14, manager_names[i]);
    }
}

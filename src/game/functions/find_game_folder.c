/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004056c0.

#define WIN32_LEAN_AND_MEAN
#define _chdir _chdir_hidden
#define _getdcwd _getdcwd_hidden
#define _getdrive _getdrive_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _chdir
#undef _getdcwd
#undef _getdrive
#undef sprintf
#undef strcat
#undef strcpy

extern unsigned char game_path;
extern unsigned int save_to_load;
extern unsigned char game_folder;
extern unsigned int game_drive;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int _chdir();
int _getdcwd();
int _getdrive();
int sprintf();
int strcat();
int strcpy();

void find_game_folder(void)
{
    char text[2] = "\\";
    CHAR this_name [200];

    if (save_to_load != 0) {
        GetPrivateProfileStringA
            ("GPM_PATHS", "GAME", "c:\\gpm2", this_name, 200,
            "GPM2MICP.INI");
        _chdir(this_name);
    }
    game_drive = _getdrive();
    _getdcwd(game_drive, &game_folder, 0x104);
    strcpy(&game_path, &game_folder);
    strcat(&game_path, text);
    sprintf(this_name, "%stunnel1.wtd", &game_path);
    if (load_file(this_name, this_name, 0) == 0) {
        GetPrivateProfileStringA
            ("GPM_PATHS", "GAME", "c:\\gpm2", &game_path, 0x104,
            "GPM2MICP.INI");
        strcat(&game_path, text);
    }
    return;
}

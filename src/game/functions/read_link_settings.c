/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00503d30.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define atol atol_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#define strncpy strncpy_hidden
#include <windows.h>
#undef atoi
#undef atol
#undef strcat
#undef strcpy
#undef strlen
#undef strncpy

extern char settings_file_name[];
int atoi();
int atol();
int strcat();
int strcpy();
int strlen();
int strncpy();

void read_link_settings(int *settings)
{
    char text[200];

    GetPrivateProfileStringA
        ("NETWORK", "PHONE", "", (LPSTR)text, 200,
        settings_file_name);
    strncpy((char *)(settings + 8), text, 0x14);
    GetPrivateProfileStringA
        ("NETWORK", "BAUD", "19200", (LPSTR)text, 200,
        settings_file_name);
    settings[2] = atol(text);
    GetPrivateProfileStringA
        ("NETWORK", "COM", "1", (LPSTR)text, 200,
        settings_file_name);
    settings[1] = atoi(text);
    if ((settings[1] < 0) || (3 < settings[1])) {
        settings[1] = 1;
    }
    GetPrivateProfileStringA
        ("NETWORK", "TYPE", "1", (LPSTR)text, 200,
        settings_file_name);
    *settings = atoi(text);
    if (*settings < 0) {
        *settings = 0;
    }
    GetPrivateProfileStringA
        ("NETWORK", "PATH", "c:\\", (LPSTR)text, 200,
        settings_file_name);
    if (text[strlen(text) - 1] != '\\') {
        strcat(text, "\\");
    }
    strcpy((char *)(settings + 0xd), text);
    *(unsigned char *)(settings + 0xd) = 0;
    GetPrivateProfileStringA
        ("NETWORK", "MASTER", "", (LPSTR)(settings + 0x3f), 0x32,
        settings_file_name);
    switch (settings[2]) {
    default:
        settings[3] = 0;
        break;
    case 0x3840:
        settings[3] = 1;
        break;
    case 0x4b00:
        settings[3] = 2;
        break;
    case 0x7080:
        settings[3] = 3;
        break;
    }
}

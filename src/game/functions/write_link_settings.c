/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00503f90.

#include <windows.h>

extern char settings_file_name[];
int sprintf();

typedef struct {
    int type;
    int com;
    int baud;
    char padding1[0x14];
    char phone[0x14];
    char path[0xc8];
    char master[1];
} Record;

void write_link_settings(Record *record)
{
    char buf[200];

    WritePrivateProfileStringA("NETWORK", "PHONE", record->phone, settings_file_name);
    sprintf(buf, "%ld", record->baud);
    WritePrivateProfileStringA("NETWORK", "BAUD", buf, settings_file_name);
    sprintf(buf, "%d", record->com);
    WritePrivateProfileStringA("NETWORK", "COM", buf, settings_file_name);
    sprintf(buf, "%d", record->type);
    WritePrivateProfileStringA("NETWORK", "TYPE", buf, settings_file_name);
    WritePrivateProfileStringA("NETWORK", "PATH", record->path, settings_file_name);
    WritePrivateProfileStringA("NETWORK", "MASTER", record->master, settings_file_name);
}

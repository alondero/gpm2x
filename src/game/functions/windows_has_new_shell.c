/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a740.

__declspec(dllimport) int __stdcall GetVersion();

int windows_has_new_shell()
{
    int windows_version;

    windows_version = GetVersion();
    if ((unsigned char)windows_version >= 4 || (((unsigned short)windows_version) & 0xff00) == 0x5f00) {
        return 1;
    }
    return 0;
}

#include "dialogs.h"
#include "original.h"

#define IMAGE_BASE 0x00400000
#define ORIGINAL_SIZE 1651712 /* version 1.02b, the one that the addresses of this port belong to */

static HMODULE resources;
static const BYTE *file_bytes;

int open_original(const char **problem)
{
    HANDLE file, mapping;
    DWORD size;

    *problem = "GPM2.EXE could not be opened.";
    file = CreateFileA("GPM2.EXE", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        return 0;
    }
    size = GetFileSize(file, NULL);
    mapping = CreateFileMappingA(file, NULL, PAGE_READONLY, 0, 0, NULL);
    CloseHandle(file);
    if (size != ORIGINAL_SIZE) {
        *problem = "GPM2.EXE is not version 1.02b of the game. Install the 1.02b update first.";
        return 0;
    }
    file_bytes = mapping ? MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0) : NULL;
    resources = LoadLibraryExA("GPM2.EXE", NULL, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    return file_bytes != NULL && resources != NULL;
}

int read_original(DWORD address, void *target, DWORD size)
{
    const IMAGE_NT_HEADERS32 *headers = (const void *)(file_bytes + ((const IMAGE_DOS_HEADER *)file_bytes)->e_lfanew);
    const IMAGE_SECTION_HEADER *section = IMAGE_FIRST_SECTION(headers);
    DWORD offset;
    int i;

    for (i = 0; i < headers->FileHeader.NumberOfSections; i++, section++) {
        offset = address - IMAGE_BASE - section->VirtualAddress;
        if (address - IMAGE_BASE >= section->VirtualAddress && offset + size <= section->SizeOfRawData) {
            memcpy(target, file_bytes + section->PointerToRawData + offset, size);
            return 1;
        }
    }
    return 0;
}

/* The game asks for resources of itself; compat.h sends the calls here. */

int WINAPI original_LoadStringA(HINSTANCE instance, UINT number, LPSTR text, int size)
{
    (void)instance;
    return LoadStringA(resources, number, text, size);
}

HMENU WINAPI original_LoadMenuA(HINSTANCE instance, LPCSTR name)
{
    (void)instance;
    return LoadMenuA(resources, name);
}

HICON WINAPI original_LoadIconA(HINSTANCE instance, LPCSTR name)
{
    /* Without an instance the game asks for an icon of Windows. */
    return LoadIconA(instance ? resources : NULL, name);
}

INT_PTR WINAPI original_DialogBoxParamA(HINSTANCE instance, LPCSTR name, HWND owner, DLGPROC handler, LPARAM parameter)
{
    (void)instance;
    return dialog_box(resources, name, owner, handler, parameter);
}

HWND WINAPI original_CreateDialogParamA(HINSTANCE instance, LPCSTR name, HWND owner, DLGPROC handler, LPARAM parameter)
{
    (void)instance;
    return dialog_create(resources, name, owner, handler, parameter);
}

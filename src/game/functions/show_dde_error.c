/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00534f80.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern char app_title[];
int strcpy();

void show_dde_error(HWND handle, unsigned int text, int error)
{
    char the_text [128];

    if (error == 0) {
    }
    else {
        switch(error) {
        case 0x4000:
            strcpy(the_text, "DMLERR_ADVACKTIMEOUT");
            break;
        case 0x4001:
            strcpy(the_text, "DMLERR_BUSY");
            break;
        case 0x4002:
            strcpy(the_text, "DMLERR_DATAACKTIMEOUT");
            break;
        case 0x4003:
            strcpy(the_text, "DMLERR_DLL_NOT_INITIALIZED");
            break;
        case 0x4004:
            strcpy(the_text, "DMLERR_DLL_USAGE");
            break;
        case 0x4005:
            strcpy(the_text, "DMLERR_EXECACKTIMEOUT");
            break;
        case 0x4006:
            strcpy(the_text, "DMLERR_INVALIDPARAMETER");
            break;
        case 0x4007:
            strcpy(the_text, "DMLERR_LOW_MEMORY");
            break;
        case 0x4008:
            strcpy(the_text, "DMLERR_MEMORY_ERROR");
            break;
        case 0x4009:
            strcpy(the_text, "DMLERR_NOTPROCESSED");
            break;
        case 0x400a:
            strcpy(the_text, "DMLERR_NO_CONV_ESTABLISHED");
            break;
        case 0x400b:
            strcpy(the_text, "DMLERR_POKEACKTIMEOUT");
            break;
        case 0x400c:
            strcpy(the_text, "DMLERR_POSTMSG_FAILED");
            break;
        case 0x400d:
            strcpy(the_text, "DMLERR_REENTRANCY");
            break;
        case 0x400e:
            strcpy(the_text, "DMLERR_SERVER_DIED");
            break;
        case 0x400f:
            strcpy(the_text, "DMLERR_SYS_ERROR");
            break;
        case 0x4010:
            strcpy(the_text, "DMLERR_UNADVACKTIMEOUT");
            break;
        case 0x4011:
            strcpy(the_text, "DMLERR_UNFOUND_QUEUE_ID");
            break;
        default:
            strcpy(the_text, "None");
            break;
        }
        MessageBoxA(handle, the_text, app_title, 0);
    }
LAB_005351d1:
    ;
}

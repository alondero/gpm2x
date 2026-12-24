/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00533d50.

#define WIN32_LEAN_AND_MEAN
#define DdeCreateStringHandleA DdeCreateStringHandleA_hidden
#define DdeFreeStringHandle DdeFreeStringHandle_hidden
#define DdeInitializeA DdeInitializeA_hidden
#define DdeNameService DdeNameService_hidden
#include <windows.h>
#include "network_state.h"
#include "text.h"

typedef void *HDDEDATA;
typedef void *HSZ;
#undef DdeCreateStringHandleA
#undef DdeFreeStringHandle
#undef DdeInitializeA
#undef DdeNameService

extern int connection_window;
extern unsigned int dde_share_window;
extern int dde_instance_handle;
extern unsigned int dde_queue_place;
extern int network_dde_library;
extern int packet_topic_name;
extern unsigned char dde_service_name;
extern unsigned char computer_name;
extern int dde_topic_name;
extern unsigned char text_buffer[];
extern int app_instance;
extern unsigned char dde_is_ready;
extern unsigned char computer_name_size;
extern unsigned int dde_connections;
extern int dde_instance;
extern unsigned int dde_queue_length;
extern char app_title[];
int __stdcall DdeCreateStringHandleA(int, int, int);
int __stdcall DdeFreeStringHandle(int, int);
int __stdcall DdeInitializeA(int, int, int, int);
int __stdcall DdeNameService(int, int, int, int);
int set_cursor(int cursor_id);
HDDEDATA dde_callback();
int share_dde_name(int handle, char *share_name, int application, int topic);
int create_dde_strings(int instance);
int clear_machine_names();

unsigned int start_dde(void)
{
    HSZ this_hsz1;

    set_cursor(0x7f02);
    network_dde_library = LoadLibraryA("NDDEAPI.DLL");
    if (network_dde_library == (HMODULE)0x0) {
        set_cursor(0x7f00);
        MessageBoxA((HWND)0x0, load_text(0x3e88), app_title, 0);
        return 0;
    }
    connection_window = network.window;
    dde_share_window = connection_window;
    dde_instance_handle = network.instance;
    dde_connections = 0;
    dde_queue_length = 0;
    dde_queue_place = dde_queue_length;
    dde_is_ready = 1;
    clear_machine_names();
    LoadStringA(dde_instance_handle, 0x3b55, &dde_service_name, 0x40);
    LoadStringA(dde_instance_handle, 0x3b56, &dde_topic_name, 0xff);
    LoadStringA(dde_instance_handle, 0x3b57, &packet_topic_name, 0xff);
    if (share_dde_name(dde_share_window, &dde_service_name, app_title, &dde_topic_name) == 0) {
        set_cursor(0x7f00);
        MessageBoxA(dde_share_window, load_text(0x3e89), app_title, 0x10);
        return 0;
    }
    if (DdeInitializeA(&dde_instance, (void *)dde_callback, 0x9000, 0) != 0) {
        set_cursor(0x7f00);
        MessageBoxA(dde_share_window, load_text(0x3e8a), app_title, 0x10);
        return 0;
    }
    create_dde_strings(dde_instance);
    this_hsz1 = DdeCreateStringHandleA(dde_instance, app_title, 0);
    DdeNameService(dde_instance, this_hsz1, (HSZ)0x0, 1);
    DdeFreeStringHandle(dde_instance, this_hsz1);
    GetComputerNameA(&computer_name, (LPDWORD)&computer_name_size);
    set_cursor(0x7f00);
    return 1;
}

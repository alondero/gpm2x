/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00536ce0.

extern char dde_service_name[];
extern int dde_instance;
__declspec(dllimport) int __cdecl wsprintfA(char *, char *, ...);
int __stdcall DdeCreateStringHandleA();
int __stdcall DdeConnect();
int __stdcall DdeFreeStringHandle();

int connect_dde(int name)
{
    int the_server;
    int the_conversation;
    char text_6[24];
    int the_service;

    wsprintfA(text_6, "\\\\%s\\NDDE$", name);
    the_server = DdeCreateStringHandleA(dde_instance, text_6, 0);
    the_service = DdeCreateStringHandleA(dde_instance, dde_service_name, 0);
    the_conversation = DdeConnect(dde_instance, the_server, the_service, 0);
    DdeFreeStringHandle(dde_instance, the_server);
    DdeFreeStringHandle(dde_instance, the_service);
    return the_conversation;
}

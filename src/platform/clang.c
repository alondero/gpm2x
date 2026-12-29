/* Seven functions of Windows that the game declares without parameters. Their names for the linker end in the bytes of
 * their parameters: Visual C++ counts them in the call, Clang in the declaration, where it finds none.
 */
#ifdef __clang__
#pragma comment(linker, "/alternatename:_DdeConnect@0=_DdeConnect@16")
#pragma comment(linker, "/alternatename:_DdeCreateDataHandle@0=_DdeCreateDataHandle@28")
#pragma comment(linker, "/alternatename:_DdeCreateStringHandleA@0=_DdeCreateStringHandleA@12")
#pragma comment(linker, "/alternatename:_DdeFreeStringHandle@0=_DdeFreeStringHandle@8")
#pragma comment(linker, "/alternatename:_DirectPlayCreate@0=_DirectPlayCreate@12")
#pragma comment(linker, "/alternatename:_dialog_GetOpenFileNameA@0=_dialog_GetOpenFileNameA@4")
#pragma comment(linker, "/alternatename:_dialog_GetSaveFileNameA@0=_dialog_GetSaveFileNameA@4")
#else
typedef int only_for_clang;
#endif

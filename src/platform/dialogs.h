/* The dialogs of the game in the look of its notices and questions (OPTION_MODERN_MESSAGES). See dialogs.c. */
#ifndef GPM2X_DIALOGS_H
#define GPM2X_DIALOGS_H

#include <windows.h>
#include <commdlg.h>

/* DialogBoxParamA and CreateDialogParamA for the dialogs of GPM2.EXE. With the option off they are those of Windows. */
INT_PTR dialog_box(HINSTANCE resources, LPCSTR name, HWND owner, DLGPROC handler, LPARAM parameter);
HWND dialog_create(HINSTANCE resources, LPCSTR name, HWND owner, DLGPROC handler, LPARAM parameter);
int dialog_is_drawn(HWND dialog); /* 1 for a dialog that has the new look */

/* For dialogs that draw their text themselves: draws it and returns 1, or returns 0 when the dialog is one of Windows. */
int dialog_draw_text(HWND dialog, HDC dc, const char *text);

/* What the game's own calls for the name of a file become (compat.h): a list of the files in the folder. The button for
 * another folder leads to the dialog of Windows. */
#ifndef GetSaveFileNameA /* with compat.h, windows.h has declared them under these names */
BOOL WINAPI dialog_GetSaveFileNameA(LPOPENFILENAMEA wanted);
BOOL WINAPI dialog_GetOpenFileNameA(LPOPENFILENAMEA wanted);
#endif

#define FILE_LIST 1000 /* parts of the list of files */
#define FILE_NAME 1001
#define FILE_OTHER 1002

#endif

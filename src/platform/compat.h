/* Included before every file of the game (CMakeLists.txt): what a current compiler and a current Windows need to take
 * source that was written for 1997. Platform files do not include it.
 */
#ifndef GPM2X_COMPAT_H
#define GPM2X_COMPAT_H

#pragma warning(disable : 4013) /* a function that is called before it is declared */
#pragma warning(disable : 4018 4244) /* mixed signs and sizes, which the original meant */
#pragma warning(disable : 4020 4022 4024 4047 4133) /* addresses passed as integers */
#pragma warning(disable : 4101 4102) /* locals and labels that only the byte match needs */
#pragma warning(disable : 4217)

/* The program starts in src/platform/main.c, which then calls the one of the game. */
#define WinMain game_main

/* Texts, menus, icons and dialogs come from the player's GPM2.EXE (src/platform/original.c). */
#define LoadStringA original_LoadStringA
#define LoadMenuA original_LoadMenuA
#define LoadIconA original_LoadIconA
#define DialogBoxParamA original_DialogBoxParamA
#define CreateDialogParamA original_CreateDialogParamA

/* The game asks for a screen with 256 colours, 20 of them fixed by Windows (src/platform/screen.c). */
#define GetDeviceCaps screen_GetDeviceCaps
#define GetSystemPaletteUse screen_GetSystemPaletteUse
#define GetSystemPaletteEntries screen_GetSystemPaletteEntries

/* The size that the game believes a window has (src/platform/view.c). */
#define GetClientRect view_GetClientRect

/* Questions of the game, drawn by the port (src/platform/messages.c). */
#define MessageBoxA message_MessageBoxA

#define GetSaveFileNameA dialog_GetSaveFileNameA /* src/platform/dialogs.c */
#define GetOpenFileNameA dialog_GetOpenFileNameA

/* Mods may have the file (src/platform/mods.c). */
#define _lopen mod_lopen

#endif

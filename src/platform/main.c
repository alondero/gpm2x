/* Where the program starts: find the game's files, prepare what the original program had built in, start the game. */
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "folder.h"
#include "mods.h"
#include "options.h"
#include "original.h"

void stage_start(void); /* src/ui/stage.c */

#define TAG_PLAYER_PICTURE 0x00719A20 /* virtual address in the original */

int WINAPI game_main(HINSTANCE instance, HINSTANCE previous_instance, LPSTR text, int show_command);

/* src/game/variables.asm keeps these records in their place; src/game/data/season.c has the values they start with. */
extern char game_settings[], game_settings_end[], game_settings_at_start[];
extern char currency_choice[], currency_choice_end[], currency_choice_at_start[];
unsigned char tag_player_picture[1280];

/* The folder on the command line (the folder or its GPM2.EXE), the folder in GPM2_FOLDER, the folder in gpm2x.ini
 * beside the program, the program's own folder, the current folder. A command line that names no folder is passed to
 * the game as the save to load, as in the original. */
static int enter_game_folder(const char *text, const char **save)
{
    char own[MAX_PATH], folder[MAX_PATH];
    char *end;

    *save = text;
    if (game_folder_from_command_line(text, folder, sizeof(folder))) {
        *save = "";
        return SetCurrentDirectoryA(folder);
    }
    if (GetEnvironmentVariableA("GPM2_FOLDER", folder, sizeof(folder)) != 0 && is_game_folder(folder)) {
        return SetCurrentDirectoryA(folder);
    }
    GetModuleFileNameA(NULL, own, sizeof(own));
    end = strrchr(own, '\\');
    if (end) {
        *end = 0;
    }
    GetPrivateProfileStringA("gpm2x", "folder", "", folder, sizeof(folder), settings_file());
    if (is_game_folder(folder)) {
        return SetCurrentDirectoryA(folder);
    }
    if (is_game_folder(own)) {
        return SetCurrentDirectoryA(own);
    }
    return is_game_folder(".");
}

/* Else Windows enlarges the finished picture on a screen with many pixels, which blurs it. */
static void ask_for_sharp_windows(void)
{
    BOOL(WINAPI * set_aware)(void) = (void *)GetProcAddress(GetModuleHandleA("user32.dll"), "SetProcessDPIAware");

    if (option(OPTION_SHARP_SCREEN) && set_aware != NULL) {
        set_aware();
    }
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous_instance, LPSTR text, int show_command)
{
    const char *problem = "The files of Grand Prix Manager 2 were not found.\n\nPut gpm2x.exe into the folder with "
                          "GPM2.EXE, pass that folder on the command line (gpm2x.exe C:\\GPM2), or name it in "
                          "gpm2x.ini:\n\n[gpm2x]\nfolder=C:\\GPM2";
    const char *save;

    load_options();
    ask_for_sharp_windows();
    if (!enter_game_folder(text, &save) || !open_original(&problem)) {
        MessageBoxA(NULL, problem, "gpm2x", MB_ICONERROR);
        return 1;
    }
    find_mods();
    CreateDirectoryA("SaveGame", NULL); /* the original's installer made it, and the game saves there */
    memcpy(game_settings, game_settings_at_start, game_settings_end - game_settings);
    memcpy(currency_choice, currency_choice_at_start, currency_choice_end - currency_choice);
    stage_start();
    read_original(TAG_PLAYER_PICTURE, tag_player_picture, sizeof(tag_player_picture));
    return game_main(instance, previous_instance, (LPSTR)save, show_command);
}

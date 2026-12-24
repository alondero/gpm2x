/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3770.

#define WIN32_LEAN_AND_MEAN
#define mciGetErrorStringA mciGetErrorStringA_hidden
#define mciSendCommandA mciSendCommandA_hidden
#include <windows.h>
#include <mmsystem.h>
typedef unsigned long DWORD_PTR;
#undef mciGetErrorStringA
#undef mciSendCommandA

extern unsigned int sound_result;
extern unsigned int sound_is_playing;
extern unsigned short music_device;
int stop_wave(void);
int __stdcall mciGetErrorStringA(int, int, int);
int __stdcall mciSendCommandA(int, int, int, int);

MCIERROR play_with_mci(int flags, unsigned int handle, unsigned int file_name)
{
    MCIERROR result;
    char error_text_2[200];
    MCI_OPEN_PARMSA open_2;
    MCI_PLAY_PARMS play_2;

    Sleep(3);
    stop_wave();
    if (music_device == 0) {
        open_2.lpstrDeviceType = "waveaudio";
        open_2.lpstrElementName = (LPCSTR)file_name;
        result = mciSendCommandA(0, 0x803, 0x2200, (DWORD_PTR)&open_2);
        if (result != 0) {
            mciGetErrorStringA(result, error_text_2, 200);
            return result;
        }
        else {
            music_device = open_2.wDeviceID;
        }
    }
    play_2.dwCallback = handle;
    if ((flags & 1) != 0) {
        play_2.dwFrom = sound_result;
    }
    else {
        play_2.dwFrom = 0;
    }
    Sleep(3);
    result = mciSendCommandA((unsigned int)music_device, 0x806, 1, (DWORD_PTR)&play_2);
    if (result != 0) {
        sound_is_playing = 0;
        mciGetErrorStringA(result, error_text_2, 200);
        return result;
    }
    else {
        sound_is_playing = 1;
    }
    Sleep(3);
    return 0;
}

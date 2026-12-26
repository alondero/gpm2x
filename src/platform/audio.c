/* A small mixer on top of waveOut. One thread keeps a few short buffers in flight; audio_mix fills them. See audio.h. */
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <mmsystem.h>

#include "audio.h"
#include "mods.h"
#include "options.h"

#define RATE 44100
#define BUFFERS 4
#define BUFFER_FRAMES 1024 /* 23 milliseconds */
#define QUIET_UNDER_SPEECH 45 /* percent of the music's volume that is left while somebody speaks */

struct sound {
    unsigned char *file;        /* the whole WAV file */
    const unsigned char *data;  /* its samples */
    unsigned int frames;
    int channels, bits;
    unsigned long long place, step; /* in frames, with 32 bits behind the point */
    int paused;
    HWND notify;
};

static struct sound sounds[CHANNELS];
static int volumes[CHANNELS]; /* percent */
static int music_level = 100 * 256; /* slides between full and quiet, in 256ths of a percent */
static CRITICAL_SECTION lock;
static HANDLE thread, wake;
static HWAVEOUT card;
static int is_ready, is_ending, is_test;

/* The samples in a WAV file. The sizes in some files of the game are wrong, so no size is trusted. */
static int read_wave(struct sound *sound, unsigned int size)
{
    const unsigned char *file = sound->file;
    unsigned int at = 12, length, frame, rate = 0;

    if (size < 12 || memcmp(file, "RIFF", 4) != 0 || memcmp(file + 8, "WAVE", 4) != 0) {
        return 0;
    }
    while (at + 8 <= size) {
        length = *(const unsigned int *)(file + at + 4);
        if (memcmp(file + at, "fmt ", 4) == 0 && at + 24 <= size) {
            if (*(const unsigned short *)(file + at + 8) != WAVE_FORMAT_PCM) {
                return 0;
            }
            sound->channels = *(const unsigned short *)(file + at + 10);
            rate = *(const unsigned int *)(file + at + 12);
            sound->bits = *(const unsigned short *)(file + at + 22);
        }
        else if (memcmp(file + at, "data", 4) == 0) {
            if (rate < 1000 || rate > 192000 || sound->channels < 1 || sound->channels > 2
                || (sound->bits != 8 && sound->bits != 16)) {
                return 0;
            }
            frame = sound->channels * sound->bits / 8;
            sound->data = file + at + 8;
            sound->frames = min(length, size - at - 8) / frame;
            sound->place = 0;
            sound->step = ((unsigned long long)rate << 32) / RATE;
            return sound->frames > 0;
        }
        if (length > size - at - 8) {
            return 0;
        }
        at += 8 + length + (length & 1);
    }
    return 0;
}

static int sample(const struct sound *sound, unsigned int frame, int side)
{
    unsigned int at = frame * sound->channels + (sound->channels == 2 ? side : 0);

    return sound->bits == 8 ? (sound->data[at] - 128) * 256 : ((const short *)sound->data)[at];
}

static void end_sound(struct sound *sound)
{
    free(sound->file);
    memset(sound, 0, sizeof(*sound));
}

void audio_mix(short *samples, int count)
{
    HWND finished[CHANNELS] = {0};
    int i, side, frame, sum, level, target;

    EnterCriticalSection(&lock);
    for (frame = 0; frame < count; frame++) {
        int sums[2] = {0, 0};
        target = sounds[CHANNEL_SPEECH].file && !sounds[CHANNEL_SPEECH].paused ? QUIET_UNDER_SPEECH * 256 : 100 * 256;
        music_level += target > music_level ? 1 : target < music_level ? -2 : 0; /* slide, or it clicks */
        for (i = 0; i < CHANNELS; i++) {
            struct sound *sound = &sounds[i];
            unsigned int at = (unsigned int)(sound->place >> 32);
            int part = (int)((sound->place >> 16) & 0xFFFF);

            if (sound->file == NULL || sound->paused) {
                continue;
            }
            level = volumes[i];
            for (side = 0; side < 2; side++) {
                int first = sample(sound, at, side);
                int second = at + 1 < sound->frames ? sample(sound, at + 1, side) : first;
                int value = first + (int)(((long long)(second - first) * part) >> 16);

                value = value * level / 100;
                if (i == CHANNEL_MUSIC) {
                    value = (int)((long long)value * music_level / (100 * 256));
                }
                sums[side] += value;
            }
            sound->place += sound->step;
            if ((sound->place >> 32) >= sound->frames) {
                finished[i] = sound->notify;
                end_sound(sound);
            }
        }
        for (side = 0; side < 2; side++) {
            sum = sums[side];
            samples[frame * 2 + side] = (short)(sum > 32767 ? 32767 : sum < -32768 ? -32768 : sum);
        }
    }
    LeaveCriticalSection(&lock);
    for (i = 0; i < CHANNELS; i++) {
        if (finished[i] != NULL) {
            PostMessageA(finished[i], MM_MCINOTIFY, MCI_NOTIFY_SUCCESSFUL, 0);
        }
    }
}

static int something_plays(void)
{
    int i, result = 0;

    EnterCriticalSection(&lock);
    for (i = 0; i < CHANNELS; i++) {
        result |= sounds[i].file != NULL && !sounds[i].paused;
    }
    LeaveCriticalSection(&lock);
    return result;
}

static DWORD WINAPI feed_card(void *unused)
{
    static short samples[BUFFERS][BUFFER_FRAMES * 2];
    static WAVEHDR headers[BUFFERS];
    int i, waiting;

    (void)unused;
    for (i = 0; i < BUFFERS; i++) {
        headers[i].lpData = (char *)samples[i];
        headers[i].dwBufferLength = sizeof(samples[i]);
        waveOutPrepareHeader(card, &headers[i], sizeof(headers[i]));
        headers[i].dwFlags |= WHDR_DONE;
    }
    while (!is_ending) {
        waiting = 0;
        for (i = 0; i < BUFFERS && !is_ending; i++) {
            if ((headers[i].dwFlags & WHDR_DONE) == 0) {
                waiting = 1;
            } else if (something_plays()) {
                audio_mix(samples[i], BUFFER_FRAMES);
                headers[i].dwFlags &= ~WHDR_DONE;
                if (waveOutWrite(card, &headers[i], sizeof(headers[i])) != MMSYSERR_NOERROR) {
                    headers[i].dwFlags |= WHDR_DONE;
                    Sleep(20); /* the card is gone; the music still ends in time */
                }
                waiting = 1;
            }
        }
        WaitForSingleObject(wake, waiting ? 500 : INFINITE);
    }
    waveOutReset(card);
    for (i = 0; i < BUFFERS; i++) {
        waveOutUnprepareHeader(card, &headers[i], sizeof(headers[i]));
    }
    return 0;
}

static int start(void)
{
    static int tried;
    WAVEFORMATEX format = {WAVE_FORMAT_PCM, 2, RATE, RATE * 4, 4, 16, 0};

    if (!tried) {
        tried = 1;
        InitializeCriticalSection(&lock);
        audio_options_changed();
        if (is_test) {
            is_ready = 1;
            return 1;
        }
        wake = CreateEventA(NULL, FALSE, FALSE, NULL);
        if (waveOutOpen(&card, WAVE_MAPPER, &format, (DWORD_PTR)wake, 0, CALLBACK_EVENT) == MMSYSERR_NOERROR) {
            thread = CreateThread(NULL, 0, feed_card, NULL, 0, NULL);
            SetThreadPriority(thread, THREAD_PRIORITY_TIME_CRITICAL);
            is_ready = thread != NULL;
        }
    }
    return is_ready;
}

static int play(enum channel channel, unsigned char *file, unsigned int size, int notify)
{
    struct sound sound = {0};

    sound.file = file;
    sound.notify = (HWND)notify;
    if (!read_wave(&sound, size)) {
        free(file);
        return 0;
    }
    EnterCriticalSection(&lock);
    end_sound(&sounds[channel]);
    sounds[channel] = sound;
    LeaveCriticalSection(&lock);
    if (wake) {
        SetEvent(wake);
    }
    return 1;
}

int audio_play_file(enum channel channel, const char *name, int notify)
{
    unsigned char *file = NULL;
    DWORD size, read = 0;
    HANDLE handle;

    if (!start()) {
        return 0;
    }
    handle = CreateFileA(mod_file(name), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (handle == INVALID_HANDLE_VALUE) {
        return 0;
    }
    size = GetFileSize(handle, NULL);
    if (size != INVALID_FILE_SIZE && size > 0) {
        file = malloc(size);
    }
    if (file != NULL && !ReadFile(handle, file, size, &read, NULL)) {
        read = 0;
    }
    CloseHandle(handle);
    return file != NULL && play(channel, file, read, notify);
}

int audio_play_memory(enum channel channel, const void *wave, unsigned int size)
{
    unsigned char *copy;

    if (!start() || (copy = malloc(size)) == NULL) {
        return 0;
    }
    memcpy(copy, wave, size);
    return play(channel, copy, size, 0);
}

void audio_stop(enum channel channel)
{
    if (is_ready) {
        EnterCriticalSection(&lock);
        end_sound(&sounds[channel]);
        LeaveCriticalSection(&lock);
    }
}

void audio_pause(enum channel channel, int paused)
{
    if (is_ready) {
        EnterCriticalSection(&lock);
        sounds[channel].paused = paused;
        LeaveCriticalSection(&lock);
        if (wake) {
            SetEvent(wake);
        }
    }
}

int audio_is_playing(enum channel channel)
{
    int result = 0;

    if (is_ready) {
        EnterCriticalSection(&lock);
        result = sounds[channel].file != NULL;
        LeaveCriticalSection(&lock);
    }
    return result;
}

void audio_options_changed(void)
{
    volumes[CHANNEL_MUSIC] = volumes[CHANNEL_FILM] = option(OPTION_MUSIC_VOLUME);
    volumes[CHANNEL_SPEECH] = option(OPTION_SPEECH_VOLUME);
    volumes[CHANNEL_EFFECT] = option(OPTION_EFFECTS_VOLUME);
}

void audio_shut_down(void)
{
    if (thread != NULL) {
        is_ending = 1;
        is_ready = 0;
        SetEvent(wake);
        if (WaitForSingleObject(thread, 1000) == WAIT_OBJECT_0) { /* else the thread still uses them */
            waveOutClose(card);
            CloseHandle(wake);
            wake = NULL;
            DeleteCriticalSection(&lock);
        }
        CloseHandle(thread);
        thread = NULL;
    }
}

void audio_test_without_card(void)
{
    is_test = 1;
}

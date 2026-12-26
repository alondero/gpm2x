/* Sounds that play at the same time, each kind with its own volume. The game's functions for sound in
 * src/port/functions/ use this when the option mixer is on.
 */
#ifndef GPM2X_AUDIO_H
#define GPM2X_AUDIO_H

enum channel { CHANNEL_MUSIC, CHANNEL_FILM, CHANNEL_SPEECH, CHANNEL_EFFECT, CHANNELS };

/* Play a WAV file from the disk or from memory (which is copied) and stop what the channel played before. When it ends,
 * notify gets the message that MCI, the old sound interface of Windows, would send. Returns 0 if it cannot be played. */
int audio_play_file(enum channel channel, const char *name, int notify);
int audio_play_memory(enum channel channel, const void *wave, unsigned int size);
void audio_stop(enum channel channel);
void audio_pause(enum channel channel, int paused);
int audio_is_playing(enum channel channel);
void audio_options_changed(void);
void audio_shut_down(void);

/* For tests: play without a sound card, and take what would go to it (44100 Hz, stereo, 16 bits). */
void audio_test_without_card(void);
void audio_mix(short *samples, int count);

#endif

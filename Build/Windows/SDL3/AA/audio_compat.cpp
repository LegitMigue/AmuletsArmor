/* SOUND.C (Source/SOUND.C) calls the classic SDL 1.2 "simple audio" API:
 * SDL_OpenAudio/SDL_PauseAudio/SDL_CloseAudio with a fill-the-buffer
 * callback. SDL3 removed that API entirely in favor of audio streams, so
 * SOUND.C is compiled against the real (vendored) SDL 1.2 headers for
 * type-checking, and this file provides the actual symbols it links
 * against, implemented on top of SDL3's audio stream API.
 *
 * SOUND.C's SDL_AudioSpec is compiled with /Zp1 (1-byte struct packing);
 * mirror its exact layout here with an explicit #pragma pack so this file
 * (compiled without /Zp1, since it also needs SDL3's own headers, which
 * are not /Zp1-safe) reads/writes the same bytes SOUND.C does. */
#define AA_SDL3_NATIVE_FILE
#include <SDL3/SDL.h>
#include <stdint.h>

#pragma pack(push, 1)
struct SDL1_AudioSpec {
    int freq;
    uint16_t format;
    uint8_t channels;
    uint8_t silence;
    uint16_t samples;
    uint16_t padding;
    uint32_t size;
    void (*callback)(void *userdata, uint8_t *stream, int len);
    void *userdata;
};
#pragma pack(pop)

#define AA_AUDIO_S16LSB 0x8010

static SDL_AudioStream *G_audioStream = NULL;
static SDL1_AudioSpec G_audioSpec;

extern "C" {

static void AudioCompatCallback(void *userdata, SDL_AudioStream *stream, int additional_amount, int /*total_amount*/)
{
    SDL1_AudioSpec *spec = (SDL1_AudioSpec *)userdata;
    static uint8_t *buffer = NULL;
    static int bufferSize = 0;

    if (additional_amount <= 0 || spec->callback == NULL)
        return;

    if (additional_amount > bufferSize) {
        buffer = (uint8_t *)SDL_realloc(buffer, additional_amount);
        bufferSize = additional_amount;
    }
    if (buffer == NULL)
        return;

    spec->callback(spec->userdata, buffer, additional_amount);
    SDL_PutAudioStreamData(stream, buffer, additional_amount);
}

int SDL_OpenAudio(SDL1_AudioSpec *desired, SDL1_AudioSpec *obtained)
{
    SDL_AudioSpec spec;

    SDL_zero(spec);
    spec.freq = desired->freq;
    spec.channels = desired->channels;
    spec.format = (desired->format == AA_AUDIO_S16LSB) ? SDL_AUDIO_S16LE : SDL_AUDIO_S16;

    G_audioSpec = *desired;

    G_audioStream = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, AudioCompatCallback, &G_audioSpec);
    if (G_audioStream == NULL)
        return -1;

    if (obtained != NULL)
        *obtained = *desired;

    return 0;
}

void SDL_PauseAudio(int pause_on)
{
    if (G_audioStream == NULL)
        return;
    if (pause_on)
        SDL_PauseAudioStreamDevice(G_audioStream);
    else
        SDL_ResumeAudioStreamDevice(G_audioStream);
}

void SDL_CloseAudio(void)
{
    if (G_audioStream != NULL) {
        SDL_DestroyAudioStream(G_audioStream);
        G_audioStream = NULL;
    }
}

} // extern "C"

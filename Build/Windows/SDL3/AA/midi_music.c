/*-------------------------------------------------------------------------*
 * File:  midi_music.c (SDL3 platform layer, Windows)
 *-------------------------------------------------------------------------*
 * Plays the game's original MIDI songs (*.HMI, the format of the DOS
 * sound library the 1997 release used) on the Windows MIDI synthesizer.
 * A thread of its own keeps time, so loading screens do not stall the
 * music.
 *-------------------------------------------------------------------------*/
#define AA_SDL3_NATIVE_FILE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <mmsystem.h>
#include <SDL3/SDL.h>

#define HMI_MAGIC           "HMI-MIDISONG061595"
#define HMI_TRACK_MAGIC     "HMI-MIDITRACK"
#define HMI_BPM             212     /* ticks per second of the song */
#define HMI_TRACK_COUNT     228
#define HMI_TRACK_TABLE     232
#define HMI_EVENTS_OFFSET   0x57    /* within a track */
#define HMI_MAX_SIZE        (1024 * 1024)

typedef struct {
    Uint32 tick;
    Uint32 order;       /* note offs first, then the order of the file */
    Uint32 message;     /* as midiOutShortMsg takes it */
} T_midiEvent;

static HMIDIOUT G_device = NULL;
static SDL_Thread *G_thread = NULL;
static SDL_AtomicInt G_quit;
static SDL_AtomicInt G_volume;      /* 0 to 255, as the game's music volume */
static T_midiEvent *G_events = NULL;
static int G_numEvents = 0;
static int G_maxEvents = 0;
static Uint32 G_length = 0;         /* in ticks */
static Uint32 G_ticksPerSecond = 120;
static int G_channelVolume[16];     /* what the song asked for */

static Uint32 IRead32(const Uint8 *p)
{
    return p[0] | (p[1] << 8) | (p[2] << 16) | ((Uint32)p[3] << 24);
}

/* MIDI variable length number.  Returns 0 at the end of the data. */
static int IReadNumber(const Uint8 *d, size_t size, size_t *p_pos, Uint32 *p_value)
{
    Uint32 value = 0;
    int i;

    for (i = 0; (i < 4) && (*p_pos < size); i++) {
        Uint8 b = d[(*p_pos)++];
        value = (value << 7) | (b & 0x7F);
        if (!(b & 0x80)) {
            *p_value = value;
            return 1;
        }
    }
    return 0;
}

static void IAddEvent(Uint32 tick, int isOff, Uint32 message)
{
    if (G_numEvents == G_maxEvents) {
        int bigger = G_maxEvents ? G_maxEvents * 2 : 4096;
        T_midiEvent *p_new = (T_midiEvent *)realloc(G_events, bigger * sizeof(T_midiEvent));
        if (p_new == NULL)
            return;
        G_events = p_new;
        G_maxEvents = bigger;
    }
    G_events[G_numEvents].tick = tick;
    G_events[G_numEvents].order = (isOff ? 0 : 0x80000000u) | (Uint32)G_numEvents;
    G_events[G_numEvents].message = message;
    G_numEvents++;
    if (tick > G_length)
        G_length = tick;
}

static void IReadTrack(const Uint8 *d, size_t size)
{
    size_t pos;
    Uint32 tick = 0, delta, length;
    Uint8 status = 0;

    if ((size < HMI_EVENTS_OFFSET + 4) ||
            (memcmp(d, HMI_TRACK_MAGIC, strlen(HMI_TRACK_MAGIC)) != 0))
        return;
    pos = IRead32(d + HMI_EVENTS_OFFSET);

    while (pos < size) {
        if (!IReadNumber(d, size, &pos, &delta) || (pos >= size))
            return;
        tick += delta;
        if (d[pos] & 0x80)
            status = d[pos++];
        if (pos + 1 >= size)
            return;

        switch (status & 0xF0) {
            case 0x90: {
                /* HMI stores how long each note lasts. */
                Uint8 note = d[pos], velocity = d[pos + 1];
                pos += 2;
                if (!IReadNumber(d, size, &pos, &length))
                    return;
                IAddEvent(tick, velocity == 0, status | (note << 8) | (velocity << 16));
                if (velocity)
                    IAddEvent(tick + length, 1, (0x80 | (status & 15)) | (note << 8));
                break;
            }
            case 0x80:
            case 0xA0:
            case 0xB0:
            case 0xE0:
                IAddEvent(tick, (status & 0xF0) == 0x80,
                          status | (d[pos] << 8) | (d[pos + 1] << 16));
                pos += 2;
                break;
            case 0xC0:
            case 0xD0:
                IAddEvent(tick, 0, status | (d[pos] << 8));
                pos += 1;
                break;
            default:
                /* A meta event; the one that matters ends the track. */
                if ((status != 0xFF) || (d[pos] == 0x2F)) {
                    if (tick > G_length)
                        G_length = tick;
                    return;
                }
                pos++;
                if (!IReadNumber(d, size, &pos, &length))
                    return;
                pos += length;
                break;
        }
    }
}

static int ICompareEvents(const void *p_a, const void *p_b)
{
    const T_midiEvent *a = (const T_midiEvent *)p_a;
    const T_midiEvent *b = (const T_midiEvent *)p_b;

    if (a->tick != b->tick)
        return (a->tick < b->tick) ? -1 : 1;
    if (a->order != b->order)
        return (a->order < b->order) ? -1 : 1;
    return 0;
}

static int ILoadSong(const char *p_filename)
{
    FILE *fp;
    Uint8 *d;
    size_t size;
    Uint32 count, table, i;

    G_numEvents = 0;
    G_length = 0;

    fp = fopen(p_filename, "rb");
    if (fp == NULL)
        return 0;
    d = (Uint8 *)malloc(HMI_MAX_SIZE);
    size = (d != NULL) ? fread(d, 1, HMI_MAX_SIZE, fp) : 0;
    fclose(fp);

    if ((size > HMI_TRACK_TABLE + 4) && (memcmp(d, HMI_MAGIC, strlen(HMI_MAGIC)) == 0)) {
        G_ticksPerSecond = d[HMI_BPM] | (d[HMI_BPM + 1] << 8);
        count = d[HMI_TRACK_COUNT] | (d[HMI_TRACK_COUNT + 1] << 8);
        table = IRead32(d + HMI_TRACK_TABLE);
        for (i = 0; (i < count) && (table + 4 * i + 4 <= size); i++) {
            Uint32 start = IRead32(d + table + 4 * i);
            Uint32 end = (Uint32)size;
            if ((i + 1 < count) && (table + 4 * i + 8 <= size))
                end = IRead32(d + table + 4 * i + 4);
            if ((start < end) && (end <= size))
                IReadTrack(d + start, end - start);
        }
    }
    free(d);

    if ((G_numEvents == 0) || (G_ticksPerSecond == 0) || (G_length == 0))
        return 0;
    qsort(G_events, G_numEvents, sizeof(T_midiEvent), ICompareEvents);
    return 1;
}

static void ISendControl(int channel, int control, int value)
{
    midiOutShortMsg(G_device, (0xB0 | channel) | (control << 8) | (value << 16));
}

static void ISendChannelVolume(int channel)
{
    ISendControl(channel, 7, G_channelVolume[channel] * SDL_GetAtomicInt(&G_volume) / 255);
}

static void ISilence(void)
{
    int channel;

    for (channel = 0; channel < 16; channel++) {
        ISendControl(channel, 64, 0);       /* release the pedal */
        ISendControl(channel, 123, 0);      /* all notes off */
        ISendControl(channel, 120, 0);      /* all sound off */
    }
}

/* Puts the synthesizer as a song expects to find it. */
static void IResetChannels(void)
{
    int channel;

    ISilence();
    for (channel = 0; channel < 16; channel++) {
        ISendControl(channel, 121, 0);      /* reset controllers */
        ISendControl(channel, 10, 64);      /* centered */
        midiOutShortMsg(G_device, 0xC0 | channel);
        G_channelVolume[channel] = 100;
        ISendChannelVolume(channel);
    }
}

static int SDLCALL IPlayThread(void *p_unused)
{
    Uint64 start;
    int next = 0;
    int volume = SDL_GetAtomicInt(&G_volume);

    (void)p_unused;
    IResetChannels();
    start = SDL_GetTicks();

    while (!SDL_GetAtomicInt(&G_quit)) {
        Uint64 tick = (SDL_GetTicks() - start) * G_ticksPerSecond / 1000;

        if (volume != SDL_GetAtomicInt(&G_volume)) {
            int channel;
            volume = SDL_GetAtomicInt(&G_volume);
            for (channel = 0; channel < 16; channel++)
                ISendChannelVolume(channel);
        }

        while ((next < G_numEvents) && (G_events[next].tick <= tick)) {
            Uint32 message = G_events[next++].message;
            if (((message & 0xF0) == 0xB0) && (((message >> 8) & 0xFF) == 7)) {
                G_channelVolume[message & 15] = (message >> 16) & 0x7F;
                ISendChannelVolume(message & 15);
            } else {
                midiOutShortMsg(G_device, message);
            }
        }

        if ((next >= G_numEvents) && (tick >= G_length)) {
            /* The songs repeat for as long as they are wanted. */
            IResetChannels();
            next = 0;
            start = SDL_GetTicks();
        }
        SDL_Delay(2);
    }

    ISilence();
    return 0;
}

void PlatformMidiStop(void)
{
    if (G_thread != NULL) {
        SDL_SetAtomicInt(&G_quit, 1);
        SDL_WaitThread(G_thread, NULL);
        G_thread = NULL;
    }
}

/* volume goes from 0 to 255. */
void PlatformMidiSetVolume(int volume)
{
    SDL_SetAtomicInt(&G_volume, volume);
}

static void IClose(void)
{
    PlatformMidiStop();
    if (G_device != NULL) {
        midiOutReset(G_device);
        midiOutClose(G_device);
        G_device = NULL;
    }
}

/* Starts the song, replacing any other.  Returns 0 if it cannot be played,
 * so the caller can use the recorded music instead. */
int PlatformMidiPlay(const char *p_filename, int volume)
{
    static int registered = 0;

    PlatformMidiStop();
    if (!ILoadSong(p_filename))
        return 0;
    if (G_device == NULL) {
        if (midiOutOpen(&G_device, MIDI_MAPPER, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
            G_device = NULL;
            return 0;
        }
        if (!registered) {
            atexit(IClose);     /* or notes could hang after quitting */
            registered = 1;
        }
    }
    SDL_SetAtomicInt(&G_volume, volume);
    SDL_SetAtomicInt(&G_quit, 0);
    G_thread = SDL_CreateThread(IPlayThread, "midi", NULL);
    return G_thread != NULL;
}

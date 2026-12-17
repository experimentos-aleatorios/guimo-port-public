#ifndef GUIMO_AUDIO_H
#define GUIMO_AUDIO_H

#include "guimo_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ProTracker .MOD sample descriptor */
typedef struct GuimoModSample {
    char    *data;
    char     name[22];
    uint16_t len;
    int8_t   finetune;
    uint8_t  volume;
    uint16_t loop_start;
    uint16_t loop_len;
} GuimoModSample;

/* ProTracker .MOD song descriptor */
typedef struct GuimoModSong {
    char            title[20];
    GuimoModSample *samples;
    uint8_t         song_len;
    uint8_t         restart;
    uint8_t         order[128];
    char            magic[4];
    uint8_t        *patterns;
    int32_t         num_samples;
    int32_t         num_channels;
} GuimoModSong;

/* ProTracker .MOD playback channel */
typedef struct GuimoModChannel {
    int32_t   inst;
    int8_t   *data;
    uint32_t  pos;
    uint16_t *pos_hi;
    uint32_t  step;
    int32_t   len;
    int32_t   volume;
    int32_t   delay;
    int32_t   effect_state[18];
} GuimoModChannel;

/* Sound Blaster PCM SFX sample descriptor */
typedef struct GuimoSbSample {
    char    *data;
    int32_t  length;
    int32_t  rate;
    int32_t  flags;
    int32_t  left_vol;
    int32_t  right_vol;
    void   (*callback)(void);
} GuimoSbSample;

/* Sound Blaster active playback slot */
typedef struct GuimoSbSlot {
    GuimoSbSample *sample;
    int32_t        pos;
    int32_t        len;
} GuimoSbSlot;

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_AUDIO_H */

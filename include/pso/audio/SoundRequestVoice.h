#ifndef PSO_SOUND_REQUEST_VOICE_H
#define PSO_SOUND_REQUEST_VOICE_H
#include "types.h"

struct Vec;

class TSeSound;

// SoundRequestVoice::state, as tick_sound_voice steps it (get_sound_voice_state).
enum sound_voice_state {
    SOUND_VOICE_FREE = 0,
    SOUND_VOICE_PLAYING = 1,
    // Set up by init_sound_voice: started by the next tick_sound_voice once its delay runs out.
    SOUND_VOICE_STARTING = -1,
};

struct SoundRequestVoice {
    SoundRequestVoice();
    ~SoundRequestVoice();

    void set_owner(TSeSound *owner);
    void clamp_reverb(f32 scale);
    void clamp_params();
    void update();
    void update_random_flip_flag();
    s32 init_sound_voice(s32 kind, s32 bank, s32 index, s32 flags);

    TSeSound *owner;
    sound_voice_state state;
    u32 flags;
    s32 kind, bank, index, effect;
    const void *actor;
    u32 token;
    s32 previousVolume, volume, previousPan, pan, previousSurround, surround;
    s32 base, extra, spatial, fade, fadeStep;
    s32 panExtra, panSpatial, surroundExtra, unused5C, surroundSpatial;
    s32 pitch, previousPitch, pitchStatic, pitchMoving, pitchVelocity;
    s32 pitchSlide, pitchTarget, pitchDuration, pitchRemaining;
    const Vec *position;
    s16 pitchLimit;
    u8 previousReverb, unused8F;
    s16 delay, refresh;
    s32 studio, age;
    f32 reverb;
};

#include <stddef.h>
LAYOUT_ASSERT(SoundRequestVoice_size, sizeof(SoundRequestVoice) == 0xA0);
LAYOUT_ASSERT(SoundRequestVoice_actor_offset, offsetof(SoundRequestVoice, actor) == 0x1C);
LAYOUT_ASSERT(SoundRequestVoice_position_offset, offsetof(SoundRequestVoice, position) == 0x88);
LAYOUT_ASSERT(SoundRequestVoice_previousReverb_offset, offsetof(SoundRequestVoice, previousReverb) == 0x8E);
LAYOUT_ASSERT(SoundRequestVoice_studio_offset, offsetof(SoundRequestVoice, studio) == 0x94);
LAYOUT_ASSERT(SoundRequestVoice_reverb_offset, offsetof(SoundRequestVoice, reverb) == 0x9C);

void send_sound_request_reverb(SoundRequestVoice *voice);
void voice_start_stub(SoundRequestVoice *v);
void voice_pitch_stub(SoundRequestVoice *v);

inline void SoundRequestVoice::set_owner(TSeSound *owner) {
    this->owner = owner;
}

#endif

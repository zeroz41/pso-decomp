#ifndef MUSYX_SOUNDREVERB_H
#define MUSYX_SOUNDREVERB_H
#include "types.h"

struct SoundReverbDelay {
    s32 writeOffset, readOffset, byteLength;
    f32* samples;
    f32 last;
};
// The reverb's working state (the SDK's _SND_REVHI_WORK); ReverbHICreate clears and sets it up.
struct SoundReverbWork {
    SoundReverbDelay allPass[9];
    SoundReverbDelay comb[9];
    f32 coloration;
    f32 feedback[9];
    f32 lowPassLast[3];
    f32 mix;
    f32 damping;
    s32 preDelayFrames;
    f32 crossTalk;
    f32* preDelay[3];
    f32* preDelayCurrent[3];
};
// The high-quality reverb aux effect (the SDK's SND_AUX_REVERBHI): its working state, then the parameters
// sndAuxCallbackPrepareReverbHI hands to ReverbHICreate.
struct SoundReverb {
    SoundReverbWork rv;
    u8 disabled;
    f32 parameterColoration;
    f32 parameterMix;
    f32 parameterTime;
    f32 parameterDamping;
    f32 parameterPreDelay;
    f32 parameterCrossTalk;
};
LAYOUT_ASSERT(SoundReverbDelaySize, sizeof(SoundReverbDelay) == 0x14);
LAYOUT_ASSERT(SoundReverbWorkSize, sizeof(SoundReverbWork) == 0x1C4);
LAYOUT_ASSERT(SoundReverbSize, sizeof(SoundReverb) == 0x1E0);
extern "C" {
s32 ReverbHICreate(SoundReverbWork*, f32 coloration, f32 time,
    f32 mix, f32 damping, f32 preDelay, f32 crossTalk);
void sndAuxCallbackPrepareReverbHI(SoundReverb *rev);
}
#endif

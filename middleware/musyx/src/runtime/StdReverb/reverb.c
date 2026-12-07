#include <math.h>
#include <string.h>
#include <musyx/runtime/musyx_internal.h>
#include <musyx/SoundReverb.h>

extern "C" {

#pragma push
#pragma dont_inline off
static inline void DLsetdelay(SoundReverbDelay * dl, s32 lag) {
    dl->readOffset = dl->writeOffset - (lag * 4);
    while (dl->readOffset < 0) {
        dl->readOffset += dl->byteLength;
    }
}

static inline void DLcreate(SoundReverbDelay * dl, s32 max_byteLength) {
    dl->byteLength = (max_byteLength * 4);
    dl->samples = salMalloc( max_byteLength << 2);
    memset(dl->samples, 0, max_byteLength << 2);
    dl->last = 0.0f;
    DLsetdelay(dl, max_byteLength >> 1);
    dl->writeOffset = 0;
    dl->readOffset = 0;
}

s32 ReverbHICreate(SoundReverbWork * rv, float coloration, float time, float mix, float damping, float preDelay, float crossTalk) {
    u8 i;
    u8 k;
    static s32 lens[] = {1789, 1999, 2333, 433, 149, 47, 73, 67};

    if ((coloration < 0.0f ) || (coloration > 1.0f )
     || (time       < 0.01f) || (time       > 10.0f)
     || (mix        < 0.0f ) || (mix        > 1.0f )
     || (crossTalk  < 0.0f ) || (crossTalk  > 1.0f )
     || (damping    < 0.0f ) || (damping    > 1.0f )
     || (preDelay   < 0.0f ) || (preDelay   > 0.1f )) {
        return 0;
    }
    memset(rv, 0, sizeof(SoundReverbWork));
    for(k = 0; k < 3; k++) {
        for(i = 0; i < 3; i++) {
            DLcreate(&rv->comb[i + (k * 3)], lens[i] + 2);
            DLsetdelay(&rv->comb[i + (k * 3)], lens[i]);
            rv->feedback[i + (k * 3)] = powf(10.0f, (lens[i] * -3) / (32000.0f * time));
        }
        for(i = 0; i < 2; i++) {
            DLcreate(&rv->allPass[i + (k * 3)], lens[i + 3] + 2);
            DLsetdelay(&rv->allPass[i + (k * 3)], lens[i + 3]);
        }
        DLcreate(&rv->allPass[2 + (k * 3)], lens[k + 5] + 2);
        DLsetdelay(&rv->allPass[2 + (k * 3)], lens[k + 5]);
        rv->lowPassLast[k] = 0.0f;
    }
    rv->coloration = coloration;
    rv->mix = mix;
    rv->crossTalk = crossTalk;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = (1.0f - (0.05f + (0.8f * rv->damping)));
    if (0.0f != preDelay) {
        rv->preDelayFrames = (32000.0f * preDelay);
        for(i = 0; i < 3; i++) {
            rv->preDelay[i] = salMalloc( rv->preDelayFrames * 4);
            memset(rv->preDelay[i], 0, rv->preDelayFrames * 4);
            rv->preDelayCurrent[i] = rv->preDelay[i];
        }
    } else {
        rv->preDelayFrames = 0;
        for(i = 0; i < 3; i++) {
            rv->preDelayCurrent[i] = 0;
            rv->preDelay[i] = 0;
        }
    }
    return 1;
}

#pragma pop

static const float value0_3 = 0.3f;
static const float value0_6 = 0.6f;
static const double i2fMagic = 4.503601774854144E15;

asm void DoCrossTalk(s32 *a, s32 *b, f32 start, f32 end) {
#include "orig_asm/runtime/StdReverb/reverb/DoCrossTalk.inc"
}

asm void HandleReverb(s32 *sptr, SoundReverbWork *rv, s32 k) {
#include "orig_asm/runtime/StdReverb/reverb/HandleReverb.inc"
}

#pragma push
#pragma peephole off
void ReverbHICallback(s32 *left, s32 *right, s32 *surround, SoundReverbWork *rv) {
    u8 i;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            if (0.0f != rv->crossTalk) {
                f32 t = 0.5f * rv->crossTalk;
                DoCrossTalk(left, right, t, 1.0f - t);
            }
            HandleReverb(left, rv, 0);
            break;
        case 1:
            HandleReverb(right, rv, 1);
            break;
        case 2:
            HandleReverb(surround, rv, 2);
            break;
        }
    }
}

}

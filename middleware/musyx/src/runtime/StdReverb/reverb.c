#include <math.h>
#include <string.h>
#include <musyx/runtime/musyx_internal.h>

#ifdef __cplusplus
extern "C" {
#endif

static inline void DLsetdelay(_SND_REVHI_DELAYLINE * dl, s32 lag) {
    dl->outPoint = dl->inPoint - (lag * 4);
    while (dl->outPoint < 0) {
        dl->outPoint += dl->length;
    }
}

static inline void DLcreate(_SND_REVHI_DELAYLINE * dl, s32 max_byteLength) {
    dl->length = (max_byteLength * 4);
    dl->inputs = salMalloc( max_byteLength << 2);
    memset(dl->inputs, 0, max_byteLength << 2);
    dl->lastOutput = 0.0f;
    DLsetdelay(dl, max_byteLength >> 1);
    dl->inPoint = 0;
    dl->outPoint = 0;
}

s32 ReverbHICreate(_SND_REVHI_WORK * rv, float coloration, float time, float mix, float damping, float preDelay, float crossTalk) {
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
    memset(rv, 0, sizeof(_SND_REVHI_WORK));
    for(k = 0; k < 3; k++) {
        for(i = 0; i < 3; i++) {
            DLcreate(&rv->C[i + (k * 3)], lens[i] + 2);
            DLsetdelay(&rv->C[i + (k * 3)], lens[i]);
            rv->combCoef[i + (k * 3)] = powf(10.0f, (lens[i] * -3) / (32000.0f * time));
        }
        for(i = 0; i < 2; i++) {
            DLcreate(&rv->AP[i + (k * 3)], lens[i + 3] + 2);
            DLsetdelay(&rv->AP[i + (k * 3)], lens[i + 3]);
        }
        DLcreate(&rv->AP[2 + (k * 3)], lens[k + 5] + 2);
        DLsetdelay(&rv->AP[2 + (k * 3)], lens[k + 5]);
        rv->lpLastout[k] = 0.0f;
    }
    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->crosstalk = crossTalk;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = (1.0f - (0.05f + (0.8f * rv->damping)));
    if (preDelay != 0.0f) {
        rv->preDelayTime = (32000.0f * preDelay);
        for(i = 0; i < 3; i++) {
            rv->preDelayLine[i] = salMalloc( rv->preDelayTime * 4);
            memset(rv->preDelayLine[i], 0, rv->preDelayTime * 4);
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for(i = 0; i < 3; i++) {
            rv->preDelayPtr[i] = 0;
            rv->preDelayLine[i] = 0;
        }
    }
    return 1;
}

static const float value0_3 = 0.3f;
static const float value0_6 = 0.6f;
static const double i2fMagic = 4.503601774854144E15;

asm void DoCrossTalk(s32 *a, s32 *b, f32 start, f32 end) {
#include "orig_asm/runtime/StdReverb/reverb/DoCrossTalk.inc"
}

asm void HandleReverb(s32 *sptr, _SND_REVHI_WORK *rv, s32 k) {
#include "orig_asm/runtime/StdReverb/reverb/HandleReverb.inc"
}

void ReverbHICallback(s32 *left, s32 *right, s32 *surround, _SND_REVHI_WORK *rv) {
    u8 i;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            if (rv->crosstalk != 0.0f) {
                f32 t = 0.5f * rv->crosstalk;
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

#ifdef __cplusplus
}
#endif

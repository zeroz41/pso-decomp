#include <musyx/musyx.h>
#include <musyx/runtime/musyx_internal.h>

#ifdef __cplusplus
extern "C" {
#endif

void sndAuxCallbackReverbHI(u8 reason, SND_AUX_INFO *info, void *user) {
    SND_AUX_REVERBHI *rev = (SND_AUX_REVERBHI *)user;
    switch (reason) {
    case 0:
        if (rev->tempDisableFX == 0) {
            ReverbHICallback(info->data.bufferUpdate.left, info->data.bufferUpdate.right,
                             info->data.bufferUpdate.surround, &rev->rv);
        }
    case 1:
        return;
    }
}

void sndAuxCallbackPrepareReverbHI(SND_AUX_REVERBHI *rev) {
    rev->tempDisableFX = 0;
    ReverbHICreate(&rev->rv, rev->coloration, rev->time, rev->mix,
                   rev->damping, rev->preDelay, rev->crosstalk);
}

#ifdef __cplusplus
}
#endif

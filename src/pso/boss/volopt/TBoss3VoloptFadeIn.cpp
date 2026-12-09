#include "pso/boss/volopt/TBoss3VoloptFadeIn.h"
#include "pso/system/task/TMainTask.h"

s32 volopt_fade_out_done;
s32 volopt_fade_in_done;

TFade::TFade(TObject *parent) : TObject(parent) {}

TFadeWhiteOut::TFadeWhiteOut(TObject *, VoloptFadeCallback on_done) : TFade(tl_fade) {
    this->on_done = on_done;
    alpha = 0.0f;
    color.r = 255;
    color.g = 255;
    color.b = 255;
    volopt_fade_out_done = 0;
}

TFadeWhiteOut::~TFadeWhiteOut() {}

void TFadeWhiteOut::run_task() {
    alpha += 8.0f;
    if (alpha >= 255.0f) {
        alpha = 255.0f;
        if (on_done != NULL) {
            on_done();
        } else {
            queue_destruction();
        }
        volopt_fade_out_done = 1;
    }
}

TFadeWhiteIn::TFadeWhiteIn(TObject *, VoloptFadeCallback on_done) : TFade(tl_fade) {
    this->on_done = on_done;
    alpha = 255.0f;
    color.r = 255;
    color.g = 255;
    color.b = 255;
    volopt_fade_in_done = 0;
}

TFade::~TFade() {}

TFadeWhiteIn::~TFadeWhiteIn() {}

void TFadeWhiteIn::run_task() {
    alpha -= 8.0f;
    if (alpha <= 0.0f) {
        alpha = 0.0f;
        if (on_done != NULL) {
            on_done();
        } else {
            queue_destruction();
        }
        volopt_fade_in_done = 1;
    }
}

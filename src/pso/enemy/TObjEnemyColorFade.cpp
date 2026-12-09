#include "types.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include <ginja/ChunkModelDraw.h>

TAppearAlpha::TAppearAlpha() : value(0.0f) {}

TAppearAlpha::~TAppearAlpha() {}

void TAppearAlpha::start_fade_in() {
    set_rate_from_divisor(10);
    value = -(30.0f * rate);
    color.a = -1.0f;
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
}

void TAppearAlpha::init_death_params() {
    set_rate_from_divisor(10);
    value = __fmadds(10.0f, rate, 2.0f);
    color.a = 1.0f;
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
}

void TAppearAlpha::set_rate_from_divisor(s32 divisor) {
    this->rate = 2.0f / (f32)divisor;
}

void TAppearAlpha::set_rate(f32 new_rate) {
    this->rate = new_rate;
}

void TAppearAlpha::reset_color() {
    this->value = 2.0f;
    this->color.a = 0.0f;
    this->color.r = 0.0f;
    this->color.g = 0.0f;
    this->color.b = 0.0f;
}

void TAppearAlpha::reset_obstruction_fade() {
    this->value = 0.0f;
    this->color.a = -1.0f;
    this->color.r = 0.0f;
    this->color.g = 0.0f;
    this->color.b = 0.0f;
}

void TAppearAlpha::copy_color(NJS_ARGB *src) {
    this->value = src->a;
    this->color.a = src->a;
    this->color.r = src->r;
    this->color.g = src->g;
    this->color.b = src->b;
}

void TAppearAlpha::update_fade_alpha() {
    f32 fade_value = this->value;
    if (fade_value <= 0.0f) {
        this->color.a = -1.0f;
        return;
    }
    if (fade_value < 2.0f) {
        this->color.a = fade_value - 1.0f;
        if (this->color.a == 0.0f) {
            this->color.a = 0.01f;
        }
        return;
    }
    this->color.a = 1.0f;
}

s32 TAppearAlpha::decay_value_toward_floor() {
    this->value -= this->rate;
    update_fade_alpha();
    return this->value <= 0.0f;
}

s32 TAppearAlpha::advance_toward_max() {
    this->value += this->rate;
    update_fade_alpha();
    return this->value >= 2.0f;
}

s32 TAppearAlpha::advance_timer(f32 limit) {
    this->value += this->rate;
    update_fade_alpha();
    return this->value >= limit;
}

void TAppearAlpha::set_flags_and_apply_damage_color() {
    TFadeBase::set_flags_and_apply_damage_color();
    set_chunk_blend(0x2100);
}

s32 TAppearAlpha::has_visible_opacity() {
    return this->value > 0.0f;
}

s32 TAppearAlpha::has_partial_opacity() {
    return value > 0.0f && value < 2.0f;
}

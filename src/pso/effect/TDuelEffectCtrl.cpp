#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/player/TPlayerBattleCtrl.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/system/SoundEffect.h"
#include "pso/effect/TDuelEffectCtrl.h"
#include "pso/effect/TDuelEffectNumber.h"
#include "pso/effect/TDuelEffectString.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"

const char *TDuelEffectCtrl::class_name = "TDuelEffectCtrl";

// Screen positions of the countdown digits and of the end banner (both the screen centre).
extern const f32 duel_countdown_pos[2] = { 320.0f, 221.0f };
extern const f32 duel_end_banner_pos[2] = { 320.0f, 221.0f };

Vec duel_start_countdown_effect_pos = { 320.0f, 221.0f, 0.5f };

TDuelEffectCtrl::TDuelEffectCtrl(TObject *parent, u8 state) : TObject(parent) {
    m_name = class_name;
    m_state = state;
    m_frameCount = 0;
    m_effect = new TObject(tl_clipout);
}

TDuelEffectCtrl::~TDuelEffectCtrl() {
    if (m_effect != NULL) {
        m_effect->queue_destruction();
        m_effect = NULL;
    }
}

void TDuelEffectCtrl::run_task() {
    switch (m_state) {
    case DUEL_EFFECT_START_COUNTDOWN:
        update_duel_start_countdown();
        break;
    case DUEL_EFFECT_END:
        update_duel_end_effect();
        break;
    }
    ++m_frameCount;
}

void TDuelEffectCtrl::render() {}

void TDuelEffectCtrl::update_duel_start_countdown() {
    switch (m_frameCount) {
    case 0:
        new TDuelEffectNumber(m_effect, (f32 *)duel_countdown_pos, 5);
        play_sound_effect(0x4B210, 0, 0, 0);
        break;
    case 30:
        new TDuelEffectNumber(m_effect, (f32 *)duel_countdown_pos, 4);
        play_sound_effect(0x4B210, 0, 0, 0);
        break;
    case 60:
        new TDuelEffectNumber(m_effect, (f32 *)duel_countdown_pos, 3);
        play_sound_effect(0x4B210, 0, 0, 0);
        break;
    case 90:
        new TDuelEffectNumber(m_effect, (f32 *)duel_countdown_pos, 2);
        play_sound_effect(0x4B210, 0, 0, 0);
        break;
    case 120:
        new TDuelEffectNumber(m_effect, (f32 *)duel_countdown_pos, 1);
        play_sound_effect(0x4B210, 0, 0, 0);
        break;
    case 150:
        new TDuelEffectString(m_effect, (f32 *)duel_countdown_pos, DUEL_BANNER_START);
        break;
    case 160:
        spawn_particle_effect_with_flags(&duel_start_countdown_effect_pos, 497, 0x48C0);
        play_cue_stream_file("start.adx");
        break;
    case 180:
        queue_destruction();
        break;
    }
}

void TDuelEffectCtrl::update_duel_end_effect() {
    switch (m_frameCount) {
    case 0:
        new TDuelEffectString(m_effect, (f32 *)duel_end_banner_pos, DUEL_BANNER_END);
        play_duel_result_stream("end.adx", 150);
        break;
    case 30:
        queue_destruction();
        break;
    }
}

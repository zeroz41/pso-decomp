#include "pso/system/SoundEffect.h"
#include "pso/audio/TSeSound.h"
#include "pso/audio/SoundRequestVoice.h"
#include "types.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/network/TLobby.h"
#include "pso/technique/TTecRaFoie.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/system/vector.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/network/client_id.h"
#include "pso/object/trap/TOTrapAncient01.h"
#include "pso/object/base/TObjAction.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/PlayerSlots.h"
#include <dolphin/os/OSRtc.h>
#include "pso/render/NinjaUtil.h"
#include "ArrayCount.h"

s8 sound_mode_value = SOUND_MODE_OPTION_MONO;
s32 last_sound_effect_slot = -1;

s8 lbl_805D6278;
// Nonzero stops update_sound_request_slots ageing and releasing the slots.
s8 sound_request_expiry_suspended;
s32 music_gain_offset;
s32 music_user_gain;
int music_gain_adjust;
s32 music_stream_base_gain;
s32 music_stream_gain;
// The cue stream's counterpart of music_gain_offset.
s32 cue_gain_offset;
s32 cue_stream_user_gain;
int lobby_layout_offset_c;
// cue_gain_offset + cue_stream_user_gain + lobby_layout_offset_c, as music_stream_base_gain is for music.
s32 cue_stream_base_gain;
// cue_gain_offset + lobby_layout_offset_c: the cue stream gain without the user gain.
s32 cue_stream_offset_gain;
s32 lobby_layout_start_position;
s32 cue_stream_scaled_gain;
s32 cue_stream_gain;
s32 sound_requests_enabled;
int lbl_805D62B4;
int music_muted;
s32 lbl_805D62BC;
s32 lbl_805D62C0;
s32 lbl_805D62C4;
s32 lbl_805D62C8;
s16 lbl_805D62CC;
s8 lbl_805D62CE;
s8 lbl_805D62CF;
s8 lbl_805D62D0;
s8 lbl_805D62D1;

extern SetSoundPitchRequestSndEnt sound_pitch_requests[];
// The request flags a released or reused slot keeps. Defined here: CodeWarrior emits it in definition order.
static const u32 sound_pitch_request_keep_mask = 1;
s32 check_sound_pitch_request_range(s32 slot, s32);
s32 check_sound_admission(const Vec *position, s32 flags);

s32 check_sound_admission_range(const Vec *pos);

SetSoundPitchRequestSndEnt sound_pitch_requests[40];
u8 lbl_80514C30[32];
Vec sound_listener_position;

s32 reset_sound_request_state(void) {
    s32 i;
    lbl_805D6278 = 0;
    lbl_805D62C4 = 0;
    lbl_805D62CC = 0;
    lbl_805D62C8 = 0;
    lbl_805D62C0 = 0;
    lbl_805D62BC = 0;
    lbl_805D62D0 = 0;
    lbl_805D62CE = 0;
    lbl_805D62CF = 0;
    lbl_805D62D1 = 0;
    sound_requests_enabled = 1;
    sound_request_expiry_suspended = 0;
    music_muted = 0;
    lbl_80514C30[0] = 0;
    music_user_gain = 0;
    cue_stream_scaled_gain = 0;
    cue_stream_user_gain = 0;
    init_layout_positions();
    for (i = 0; i < ARRAY_COUNT(sound_pitch_requests); i++) {
        sound_pitch_requests[i].flags = 1;
    }
    return 1;
}

int enable_sound_requests(s32) {
    update_lobby_subsystems();
    init_layout_positions();
    init_sound_output_mode();
    lbl_805D62B4 = 0;
    music_muted = 0;
    sound_requests_enabled = 1;
    return 0;
}

void update_sound_request_slots(void) {
    s32 i;
    s32 r;
    TObjPlayer *p;
    SetSoundPitchRequestSndEnt *e;
    s16 *t;
    if (sound_requests_enabled != 0) {
        p = get_player_by_client_id(local_client_id);
        if (p != NULL) {
            VecCopy(&sound_listener_position, &p->position);
        } else if (camera_ctrl_instance != NULL) {
            VecCopy(&sound_listener_position, &camera_ctrl_instance->pos);
        } else {
            sound_listener_position.x = sound_listener_position.y = sound_listener_position.z = 0.0f;
        }
        if (sound_request_expiry_suspended == 0) {
            for (i = 0; i < ARRAY_COUNT(sound_pitch_requests); i++) {
                r = get_sound_voice_state(i);
                if (r == SOUND_VOICE_STARTING || r == SOUND_VOICE_PLAYING) {
                    e = &sound_pitch_requests[i];
                    t = &e->timer;
                    e->flags &= ~0x200;
                    if (*t > 0) {
                        (*t)--;
                        if ((e->flags & 0x1000) && e->src != NULL && check_sound_pitch_request_range(i, 1) == 0) {
                            *t = 0;
                            stop_sound_request(i);
                            e->flags &= ~0x400;
                        }
                    } else {
                        stop_sound_request(i);
                        e->flags &= ~0x400;
                    }
                } else {
                    e = &sound_pitch_requests[i];
                    if (!(e->flags & 0x200)) {
                        e->flags &= ~0x400;
                    } else {
                        e->timer--;
                        if (e->timer <= 0) {
                            e->flags &= ~0x600;
                            stop_sound_request(i);
                        }
                    }
                }
            }
        }
        update_music_fade();
    }
}

s32 check_sound_admission_range(const Vec *pos) {
    if (pos == NULL) {
        return 0;
    }
    if (camera_ctrl_instance == NULL) {
        return 0;
    }
    f32 dist_sq = xz_distance_squared(pos, &sound_listener_position);
    if (dist_sq < 90000.0f) {
        f32 t = (newton_sqrtf(dist_sq) - 40.0f) / 260.0f;
        return (s32) - (127.0f * (t > 0.0f ? t : 0.0f));
    }
    return -256;
}

// Dead-stripped from the DOL: no code of it survives. Minimal body: it clears the sound listener position the way
// update_sound_request_slots does when there is neither a player nor a camera.
// Name inferred from that role.
void clear_sound_listener_position(void) {
    sound_listener_position.x = sound_listener_position.y = sound_listener_position.z = 0.0f;
}

void update_lobby_subsystems() {
    reset_sound_pitch_requests();
    stop_cue_stream();
}

s32 play_sound_effect(s32 id, const Vec *position, s32 volume, s32 flags) {
    s32 i;
    s32 idx;
    Vec *pos;
    last_sound_effect_slot = -1;
    if (sound_requests_enabled == 0) {
        return -1;
    }
    if (id == 0xF0000) {
        return -1;
    }
    idx = -1;
    for (i = 0; i < ARRAY_COUNT(sound_pitch_requests); i++) {
        if ((sound_pitch_requests[i].flags & 0x400) && id == sound_pitch_requests[i].id &&
            sound_pitch_requests[i].timer >= 148) {
            return -1;
        }
    }
    if (idx < 0) {
        idx = play_packed_sound_once(id, position, volume, flags);
    }
    if (idx >= 0) {
        if (position != NULL) {
            pos = &sound_pitch_requests[idx].pos;
            VecCopy(pos, position);
            set_sound_request_position(idx, pos);
        }
        sound_pitch_requests[idx].flags &= sound_pitch_request_keep_mask;
        if (flags & 1) {
            sound_pitch_requests[idx].flags |= 0x2000;
        }
        sound_pitch_requests[idx].src = position;
        sound_pitch_requests[idx].timer = 150;
        sound_pitch_requests[idx].volume = volume;
        sound_pitch_requests[idx].id = id;
        sound_pitch_requests[idx].actor = NULL;
        if (check_sound_pitch_request_range(idx, 0) == 1) {
            last_sound_effect_slot = idx;
            sound_pitch_requests[idx].flags |= 0x600;
            return idx;
        }
    }
    return -1;
}

s32 play_persistent_sound(s32 id, const void *actor, const Vec *position, s32 volume, s32 flags) {
    s32 idx = -1;
    s32 i;
    s32 ok;
    SetSoundPitchRequestSndEnt *e;

    last_sound_effect_slot = -1;
    if (sound_requests_enabled == 0) {
        return -1;
    }
    if (id == 0xF0000) {
        return -1;
    }
    for (i = 0; i < ARRAY_COUNT(sound_pitch_requests); i++) {
        if ((sound_pitch_requests[i].flags & 0x400) && id == sound_pitch_requests[i].id) {
            idx = i;
            break;
        }
    }
    if (idx >= 0) {
        if (position != NULL) {
            ok = check_sound_admission(position, sound_pitch_requests[idx].flags);
        } else {
            ok = check_sound_pitch_request_range(idx, 1);
        }
        last_sound_effect_slot = idx;
        if (ok != 0) {
            e = &sound_pitch_requests[idx];
            e->src = position;
            e->volume = volume;
            e->timer = 5;
            idx = normalize_sound_request(id, e->actor, e->src, e->volume, flags);
        }
        return idx;
    }
    if (check_sound_admission(position, flags)) {
        idx = normalize_sound_request(id, actor, position, volume, flags);
        last_sound_effect_slot = idx;
        if (idx >= 0) {
            sound_pitch_requests[idx].flags &= sound_pitch_request_keep_mask;
            if (flags & 1) {
                sound_pitch_requests[idx].flags |= 0x2000;
            }
            sound_pitch_requests[idx].src = position;
            sound_pitch_requests[idx].volume = volume;
            sound_pitch_requests[idx].id = id;
            sound_pitch_requests[idx].actor = actor;
            sound_pitch_requests[idx].timer = 5;
            sound_pitch_requests[idx].flags |= 0x1600;
        } else {
            return -1;
        }
    }
    return idx;
}

s32 check_sound_admission(const Vec *position, s32 flags) {
    s32 range;

    if (flags & 0x2000) {
        range = 0;
    } else {
        range = check_sound_admission_range(position);
    }
    if (range == -256) {
        return 0;
    }
    return 1;
}

s32 check_sound_pitch_request_range(s32 slot, s32) {
    s32 r;
    if (sound_pitch_requests[slot].flags & 0x2000) {
        r = 0;
    } else {
        r = check_sound_admission_range(sound_pitch_requests[slot].src);
    }
    if (r == -256) {
        sound_pitch_requests[slot].flags |= 0x100;
        return 0;
    }
    sound_pitch_requests[slot].flags &= ~0x100;
    return 1;
}

void reset_sound_pitch_requests(void) {
    s32 i;
    if (sound_requests_enabled != 0) {
        fade_all_voice_channels();
    }
    for (i = 0; i < 40; i++) {
        sound_pitch_requests[i].flags &= sound_pitch_request_keep_mask;
        sound_pitch_requests[i].timer = 0;
        sound_pitch_requests[i].src = 0;
    }
}

void set_sound_mode_option(sound_mode_option mode) {
    s32 mode_id;
    SystemSaveData *global_state = TAdSinglePlyChrSelectGC::get_global_state();
    if (global_state != NULL) {
        global_state->surround_sound = 0;
    }
    switch (mode) {
    case SOUND_MODE_OPTION_STEREO:
        mode_id = SOUND_OUTPUT_STEREO;
        OSSetSoundMode(OS_SOUND_MODE_STEREO);
        break;
    case SOUND_MODE_OPTION_SURROUND:
        OSSetSoundMode(OS_SOUND_MODE_STEREO);
        if (global_state != NULL) {
            global_state->surround_sound = 1;
        }
        mode_id = SOUND_OUTPUT_SURROUND;
        break;
    case SOUND_MODE_OPTION_MONO:
        OSSetSoundMode(OS_SOUND_MODE_MONO);
        mode_id = SOUND_OUTPUT_MONO;
        break;
    }
    apply_sound_output_mode(mode_id);
}

sound_mode_option init_sound_mode() {
    SystemSaveData *p;
    if (OSGetSoundMode() == OS_SOUND_MODE_MONO) {
        sound_mode_value = SOUND_MODE_OPTION_MONO;
        apply_sound_output_mode(SOUND_OUTPUT_MONO);
    } else {
        apply_sound_output_mode(SOUND_OUTPUT_STEREO);
        sound_mode_value = SOUND_MODE_OPTION_STEREO;
        p = TAdSinglePlyChrSelectGC::get_global_state();
        if (p != NULL && p != NULL && p->surround_sound != 0) {
            sound_mode_value = SOUND_MODE_OPTION_SURROUND;
            apply_sound_output_mode(SOUND_OUTPUT_SURROUND);
        }
    }
    return (sound_mode_option)sound_mode_value;
}

int init_sound_output_mode(void) {
    return init_sound_mode();
}

void stop_sound_request(s32 idx) {
    if (sound_requests_enabled == 0) {
        return;
    }
    if (idx < 0) {
        return;
    }
    if (idx >= 40) {
        return;
    }
    release_sound_with_fade(idx);
    sound_pitch_requests[idx].flags &= sound_pitch_request_keep_mask;
    sound_pitch_requests[idx].timer = 0;
    sound_pitch_requests[idx].src = 0;
}

void set_sound_pitch_request(s32 slot, s32 pitch, s32 duration) {
    if (sound_requests_enabled == 0) {
        return;
    }
    if (slot < 0) {
        return;
    }
    if (slot >= 40) {
        return;
    }
    set_sound_slot_pitch(slot, pitch, duration);
}

void cleanup_city_area_stub(void) {}

void update_music_stream_gain(s32 user) {
    unsigned int offset = music_gain_offset;
    s32 total = user + (music_gain_adjust);
    if (music_gain_offset && music_gain_offset) {
    }
    total = offset + total;
    music_user_gain = user;
    music_stream_base_gain = total;
    music_stream_gain = (s32)(0.42333332f * ((f32)total));
    set_music_streams_volume(total);
}

void set_cue_stream_user_gain(s32 gain) {
    set_menu_index_main(gain);
    cue_stream_user_gain = gain;
    cue_stream_base_gain = cue_gain_offset + cue_stream_user_gain + lobby_layout_offset_c;
    cue_stream_offset_gain = cue_gain_offset + lobby_layout_offset_c;
    cue_stream_scaled_gain = (s32)(2.3622048f * (f32)gain);
    cue_stream_gain = lobby_layout_start_position + cue_stream_scaled_gain;
    set_cue_stream_gain(cue_stream_gain);
}

int get_music_user_gain() {
    return music_user_gain;
}

void init_layout_positions() {
    music_gain_offset = -80;
    lobby_layout_start_position = -90;
    if (init_sound_mode() == SOUND_MODE_OPTION_MONO) {
        music_gain_offset -= 50;
    }
    cue_gain_offset = -10;
    close_option_window();
    reset_global();
}

void close_option_window() {
    music_gain_adjust = 0;
    update_music_stream_gain(music_user_gain);
}

void reset_global() {
    lobby_layout_offset_c = 0;
    set_cue_stream_user_gain(cue_stream_user_gain);
}

void set_and_notify(int a0) {
    music_gain_adjust = a0;
    update_music_stream_gain(music_user_gain);
}

void play_effect_if_v2(s32 pitch) {
    if (TObjEneDD::check_v2_mode()) {
        set_sound_pitch_request(last_sound_effect_slot, pitch, 0);
    }
}

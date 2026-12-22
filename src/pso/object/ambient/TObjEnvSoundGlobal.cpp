#include "pso/render/NinjaUtil.h"
#include "pso/system/SoundEffect.h"
#include "pso/network/FloorEventCommand.h"
#include "types.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/object/ambient/TObjEnvSound.h"
#include "pso/object/ambient/TObjEnvSoundEx.h"
#include "pso/object/ambient/TObjEnvSoundGlobal.h"

#include "pso/object/base/TObjMotion.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/hud/SplitScreenQuery.h"

// Per-area {sound cue, mode} rows, indexed by the object's set parameter.
const EnvSoundRow env_sound_table_pioneer2[] = {
    { 0x4004B200, ENV_SOUND_POSITIONAL },
    { 0x4004C101, ENV_SOUND_POSITIONAL },
    { 0x4004CB02, ENV_SOUND_POSITIONAL },
};
const EnvSoundRow env_sound_table_forest[] = {
    { 0x4A801, ENV_SOUND_VOLUME_DRIVEN }, { 0x4B202, ENV_SOUND_VOLUME_DRIVEN }, { 0x4BC00, ENV_SOUND_VOLUME_DRIVEN },
    { 0x43704, ENV_SOUND_VOLUME_DRIVEN }, { 0x4BC05, ENV_SOUND_VOLUME_DRIVEN }, { 0x4AD06, ENV_SOUND_VOLUME_DRIVEN },
};
const EnvSoundRow env_sound_table_cave[] = {
    { 0x46400, ENV_SOUND_VOLUME_DRIVEN }, { 0x42A01, ENV_SOUND_VOLUME_DRIVEN }, { 0x42F02, ENV_SOUND_VOLUME_DRIVEN },
    { 0x43C03, ENV_SOUND_VOLUME_DRIVEN }, { 0x43C04, ENV_SOUND_VOLUME_DRIVEN }, { 0x42D05, ENV_SOUND_VOLUME_DRIVEN },
};
const EnvSoundRow env_sound_table_mine[] = {
    { 0x4004B715, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004BC16, ENV_SOUND_VOLUME_DRIVEN },
};
const EnvSoundRow env_sound_table_ruins[] = {
    { 0x4004B200, ENV_SOUND_VOLUME_DRIVEN }, { 0x4004CB01, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004BC02, ENV_SOUND_VOLUME_DRIVEN }, { 0x4004BC03, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004C604, ENV_SOUND_VOLUME_DRIVEN }, { 0x4004AA05, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004C606, ENV_SOUND_VOLUME_DRIVEN },
};
const EnvSoundRow env_sound_table_spaceship[] = {
    { 0x4004B40C, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004B40D, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004C10E, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004C10F, ENV_SOUND_VOLUME_DRIVEN },
};
const EnvSoundRow env_sound_table_palace[] = {
    { 0x4CB0C, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4BC0D, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4BC0E, ENV_SOUND_VOLUME_DRIVEN },
};
const EnvSoundRow env_sound_table_vr_temple[] = {
    { 0x4CB0C, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4BC0D, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4BC0E, ENV_SOUND_VOLUME_DRIVEN },
};
const EnvSoundRow env_sound_table_vr_spaceship[] = {
    { 0x4004B40C, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004B40D, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4C10E, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4C10F, ENV_SOUND_VOLUME_DRIVEN },
};
const EnvSoundRow env_sound_table_episode2_field[] = {
    { 0x4CB05, ENV_SOUND_VOLUME_DRIVEN }, { 0x4D506, ENV_SOUND_VOLUME_DRIVEN }, { 0x4BC07, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4C60A, ENV_SOUND_VOLUME_DRIVEN }, { 0x4CB0B, ENV_SOUND_VOLUME_DRIVEN }, { 0x4CB0C, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4CB0D, ENV_SOUND_VOLUME_DRIVEN }, { 0x4BC0E, ENV_SOUND_VOLUME_DRIVEN },
};
const EnvSoundRow env_sound_table_seabed[] = {
    { 0x4004BC00, ENV_SOUND_VOLUME_DRIVEN }, { 0x4004BC01, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004C603, ENV_SOUND_VOLUME_DRIVEN }, { 0x4004D504, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004B205, ENV_SOUND_VOLUME_DRIVEN }, { 0x4004B206, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004AD07, ENV_SOUND_VOLUME_DRIVEN }, { 0x4004B208, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004AD09, ENV_SOUND_VOLUME_DRIVEN }, { 0x4004B20A, ENV_SOUND_VOLUME_DRIVEN },
    { 0x4004B20B, ENV_SOUND_VOLUME_DRIVEN },
};

const char *env_sound_class_name = "TObjEnvSound";
const char *env_sound_ex_class_name = "TObjEnvSoundEx";
const char *env_sound_global_class_name = "TObjEnvSoundGlobal";

const EnvSoundRow *environment_sound_tables_by_area[AREA_COUNT] = {
    env_sound_table_pioneer2,
    env_sound_table_forest,
    env_sound_table_forest,
    env_sound_table_cave,
    env_sound_table_cave,
    env_sound_table_cave,
    env_sound_table_mine,
    env_sound_table_mine,
    env_sound_table_ruins,
    env_sound_table_ruins,
    env_sound_table_ruins,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    env_sound_table_spaceship,
    env_sound_table_palace,
    env_sound_table_pioneer2,
    env_sound_table_vr_temple,
    env_sound_table_vr_temple,
    env_sound_table_vr_spaceship,
    env_sound_table_vr_spaceship,
    env_sound_table_episode2_field,
    env_sound_table_episode2_field,
    env_sound_table_episode2_field,
    env_sound_table_episode2_field,
    env_sound_table_episode2_field,
    env_sound_table_seabed,
    env_sound_table_seabed,
    NULL,
    env_sound_table_seabed,
    NULL,
    NULL,
    env_sound_table_episode2_field,
    env_sound_table_episode2_field,
};

#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/render/NinjaUtil.h"

#include "pso/system/task/TMainTask.h"
#include "pso/system/SoundEffect.h"
#include "pso/map/FloorWaveEvents.h"

void handle_6x67_trigger_set_event(game_subcommand *subcommand) {
    G_FloorEvent_6x67 *pkt = static_cast<G_FloorEvent_6x67 *>(subcommand);
    pkt->bswap();
    if (pkt->floor != get_current_floor()) {
        set_floor_event_flags(pkt->floor, pkt->event_id, 4);
    } else {
        activate_first_floor_event(pkt->floor, pkt->event_id);
    }
}

TObjEnvSound::TObjEnvSound(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    const EnvSoundRow *table;
    m_name = env_sound_class_name;
    apply_object_set_data(set_data);
    table = environment_sound_tables_by_area[get_current_floor_area()];
    if (table != NULL) {
        TObjEnvSoundGlobal::copy_env_sound_row(&sound, const_cast<EnvSoundRow *>(&table[set_params[0]]));
    } else {
        queue_destruction();
        return;
    }
    radius = scale.z;
    if (radius <= 0.0f) {
        radius = 200.0f;
    }
    volume = set_params[1];
    if (volume < -127) {
        volume = -127;
    }
    if (volume > 127) {
        volume = 127;
    }
    disallow_rendering();
}

TObjEnvSound::~TObjEnvSound() {}

void TObjEnvSound::run_task() {
    f32 range = this->radius;
    if (is_within_camera_distance_sq(range * range) && is_sound_enabled(this->sound.cue)) {
        switch (this->sound.mode) {
        case ENV_SOUND_OFF:
            break;
        case ENV_SOUND_POSITIONAL:
            play_persistent_sound(this->sound.cue, this, &position, 0, 0);
            return;
        case ENV_SOUND_VOLUME_DRIVEN:
            play_persistent_sound(this->sound.cue, this, &position, this->volume, 2);
            break;
        }
    }
}

void TObjEnvSound::render() {}

TObjBase *TObjEnvSound::create(ObjectSetData *set_data) {
    if (is_split_screen_active() == 1) {
        return NULL;
    }
    return new TObjEnvSound(tl_05, set_data);
}

s32 TObjEnvSound::is_within_camera_distance_sq(f32 distance_sq) {
    return xyz_distance_squared(&camera_ctrl_instance->pos, &position) < distance_sq;
}

s32 TObjEnvSound::is_sound_enabled(s32 cue) {
    if (is_split_screen_active() == 1 && get_current_floor_area() == AREA_FOREST2) {
        switch (cue) {
        case 0x43704:
        case 0x4BC05:
            return 0;
        }
    }
    return 1;
}

TObjEnvSoundEx::TObjEnvSoundEx(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = env_sound_ex_class_name;
    apply_object_set_data(set_data);
    init_sound_params();
    volume = -127.0f;
    disallow_rendering();
}

TObjEnvSoundEx::~TObjEnvSoundEx() {}

void TObjEnvSoundEx::run_task() {
    if (xz_distance_squared(&camera_ctrl_instance->pos, &position) < range * range) {
        volume += volume_step;
        if (volume > (f32)max_volume) {
            volume = (f32)max_volume;
        }
        switch (sound.mode) {
        case ENV_SOUND_OFF:
            break;
        case ENV_SOUND_POSITIONAL:
            play_persistent_sound(sound.cue, this, &position, 0, 0);
            break;
        case ENV_SOUND_VOLUME_DRIVEN:
            play_persistent_sound(sound.cue, this, NULL, (s32)volume, 2);
            break;
        }
    } else {
        volume -= volume_step;
        if (volume < -127.0f) {
            volume = -127.0f;
        }
        if (volume > -127.0f) {
            switch (sound.mode) {
            case ENV_SOUND_OFF:
                break;
            case ENV_SOUND_POSITIONAL:
                play_persistent_sound(sound.cue, this, &position, 0, 0);
                break;
            case ENV_SOUND_VOLUME_DRIVEN:
                play_persistent_sound(sound.cue, this, NULL, (s32)volume, 2);
                break;
            }
        }
    }
}

void TObjEnvSoundEx::render() {}

s32 TObjEnvSoundEx::init_sound_params() {
    s32 ok = 1;
    const EnvSoundRow *table = environment_sound_tables_by_area[get_current_floor_area()];
    if (table != NULL) {
        TObjEnvSoundGlobal::copy_env_sound_row(&sound, const_cast<EnvSoundRow *>(&table[set_params[0]]));
    } else {
        ok = 0;
        sound.cue = -1;
        sound.mode = ENV_SOUND_NO_ROW;
    }
    volume_step = fabs_float(scale.y);
    range = scale.z;
    if (range <= 0.0f) {
        range = 200.0f;
    }
    max_volume = set_params[1];
    if (max_volume < -127) {
        max_volume = -127;
    }
    if (max_volume > 127) {
        max_volume = 127;
    }
    return ok;
}

TObjBase *TObjEnvSoundEx::create(ObjectSetData *set_data) {
    if (is_split_screen_active() == 1) {
        return NULL;
    }
    return new TObjEnvSoundEx(tl_05, set_data);
}

TObjEnvSoundGlobal::TObjEnvSoundGlobal(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = env_sound_global_class_name;
    apply_object_set_data(set_data);
    setup_sound();
}

TObjEnvSoundGlobal::~TObjEnvSoundGlobal() {}

void TObjEnvSoundGlobal::run_task() {
    switch (sound.mode) {
    case ENV_SOUND_OFF:
        break;
    case ENV_SOUND_POSITIONAL:
        play_persistent_sound(sound.cue, this, &position, 0, 0);
        break;
    case ENV_SOUND_VOLUME_DRIVEN:
        play_persistent_sound(sound.cue, this, NULL, (s32)volume, 2);
        break;
    }
}

void TObjEnvSoundGlobal::render() {}

void TObjEnvSoundGlobal::copy_env_sound_row(EnvSoundRow *dst, EnvSoundRow *src) {
    dst->cue = src->cue;
    dst->mode = src->mode;
}

s32 TObjEnvSoundGlobal::setup_sound() {
    s32 result = 1;
    const EnvSoundRow *table = environment_sound_tables_by_area[get_current_floor_area()];
    if (table != NULL) {
        copy_env_sound_row(&this->sound, const_cast<EnvSoundRow *>(&table[this->set_params[0]]));
    } else {
        result = 0;
        this->sound.cue = -1;
        this->sound.mode = ENV_SOUND_NO_ROW;
    }
    volume = (f32)set_params[1];
    if (volume < (-127.0f)) {
        volume = -127.0f;
    }
    if (volume > 127.0f) {
        volume = 127.0f;
    }
    return result;
}

TObjBase *TObjEnvSoundGlobal::create(ObjectSetData *set_data) {
    if (is_split_screen_active() == 1) {
        return NULL;
    }
    return new TObjEnvSoundGlobal(tl_05, set_data);
}

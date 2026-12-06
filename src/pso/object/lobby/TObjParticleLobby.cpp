#include "types.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/lobby/TObjParticleLobby.h"
#include "pso/object/lobby/LobbyThemeFade.h"
#include "pso/system/task/TMainTask.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/network/TLobby.h"
#include "pso/network/LobbyEventTheme.h"
#include "pso/player/TObjPlayer.h"

const char *obj_particle_lobby_class_name = "TObjParticleLobby";

TObjParticleLobby::TObjParticleLobby(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = obj_particle_lobby_class_name;
    apply_object_set_data(set_data);
    emitter = create_particle_emitter(&position, 1);
    setup_emitter();
    fade_scale = 1.0f;
}

TObjParticleLobby::~TObjParticleLobby() {
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
}

void TObjParticleLobby::load_resources() {}

void TObjParticleLobby::free_resources() {}

TObjBase *TObjParticleLobby::create(ObjectSetData *set_data) {
    return new TObjParticleLobby(tl_05, set_data);
}

void TObjParticleLobby::setup_emitter() {
    u16 flags;
    u16 base;
    s32 kind;
    f32 dir;
    flags = 0;
    switch (set_params[0]) {
    case 1:
        event_theme = LOBBY_EVENT_CHRISTMAS;
        break;
    case 2:
        event_theme = LOBBY_EVENT_HALLOWEEN;
        break;
    case 3:
        event_theme = LOBBY_EVENT_NEW_YEAR;
        break;
    case 4:
        event_theme = LOBBY_EVENT_VALENTINE;
        break;
    case 5:
        event_theme = LOBBY_EVENT_WHITE_DAY;
        break;
    case 6:
        event_theme = LOBBY_EVENT_SAKURA;
        break;
    case 7:
        event_theme = LOBBY_EVENT_EASTER;
        break;
    case 8:
        event_theme = LOBBY_EVENT_WEDDING;
        break;
    case 9:
        event_theme = LOBBY_EVENT_MOMIJI;
        break;
    default:
        event_theme = LOBBY_EVENT_NONE;
        break;
    }
    if (event_theme == get_event_theme_index()) {
        fade_state = LOBBY_FADE_SHOWN;
    } else {
        fade_state = LOBBY_FADE_HIDDEN;
    }
    kind = (s32)scale.x;
    if (kind < 0) {
        kind = 0;
    }
    if (kind >= 576) {
        kind = 575;
    }
    if (emitter != NULL) {
        emitter->set_param_ptr(kind);
    }
    dir = scale.z;
    if (dir < 0.0f) {
        base = 2;
        if (set_params[1] == 1) {
            base = 66;
        }
        flags = base;
        if (set_params[2] == 1) {
            flags = base | 0x2000;
        }
    } else if ((s32)dir == 2) {
        base = 8;
        if (set_params[1] == 1) {
            base = 72;
        }
        flags = base;
        if (set_params[2] == 1) {
            flags = base | 0x2000;
        }
    } else if ((s32)dir == 3) {
        base = 4;
        if (set_params[1] == 1) {
            base = 68;
        }
        flags = base;
        if (set_params[2] == 1) {
            flags = base | 0x2000;
        }
    } else {
        if (set_params[1] == 1) {
            flags = 0x40;
        }
        if (set_params[2] == 1) {
            flags |= 0x2000;
        }
    }
    if (emitter != NULL) {
        emitter->set_flags(flags);
    }
    if (emitter != NULL) {
        emitter->set_position(&position);
    }
}

void TObjParticleLobby::run_task() {
    if (check_demo_mode() == 1) {
        demo_step();
        return;
    }
    switch (fade_state) {
    case LOBBY_FADE_HIDDEN:
        if (event_theme == get_event_theme_index()) {
            fade_state = LOBBY_FADE_IN;
        }
        if (emitter != NULL) {
            emitter->skip_next_run();
        }
        break;
    case LOBBY_FADE_IN:
        fade_scale += 0.1f;
        if (fade_scale >= 1.0f) {
            fade_scale = 1.0f;
            fade_state = LOBBY_FADE_SHOWN;
        }
        if (emitter != NULL) {
            emitter->set_scale(fade_scale, 1.0f);
        }
        break;
    case LOBBY_FADE_OUT:
        fade_scale -= 0.1f;
        if (fade_scale <= 0.0f) {
            fade_scale = 0.0f;
            fade_state = LOBBY_FADE_HIDDEN;
            break;
        }
        if (emitter != NULL) {
            emitter->set_scale(fade_scale, 1.0f);
        }
        break;
    case LOBBY_FADE_SHOWN:
    default:
        if (event_theme != get_event_theme_index()) {
            fade_state = LOBBY_FADE_OUT;
        }
        break;
    }
}

void TObjParticleLobby::render() {}

void TObjParticleLobby::demo_step() {}

// The event theme whose particles this object shows: the Kouhaku pillars bring no particles of their own,
// so LOBBY_EVENT_KOUHAKU uses the LOBBY_EVENT_NONE set and LOBBY_EVENT_SAKURA_KOUHAKU the LOBBY_EVENT_SAKURA one.
s32 TObjParticleLobby::get_event_theme_index() {
    s32 theme = TLobby::get_filtered_event_theme();
    switch (theme) {
    case LOBBY_EVENT_KOUHAKU:
        return LOBBY_EVENT_NONE;
    case LOBBY_EVENT_SAKURA_KOUHAKU:
        return LOBBY_EVENT_SAKURA;
    }
    return theme;
}

#include "pso/system/memory.h"
#include "pso/system/BmlAccessors.h"
#include "pso/system/BmlResource.h"
#include "types.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/BmlResourceLoad.h"
#include <ginja/MatrixStack.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include <ginja/MatrixVector.h>
#include "pso/render/render_util.h"
#include <ginja/MatrixStack.h>

#include "pso/system/vector.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/key/TOKey.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/ambient/TObjFish.h"
#include "pso/object/key/TOKeyJungleMain.h"
#include "pso/map/FloorArea.h"
#include "pso/object/lobby/TLobbyEventTheme.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/network/TLobby.h"
#include "pso/network/client_id.h"
#include <stdlib.h>
#include <ginja/TextureState.h>
#include "AngleUnits.h"

BmlResource *fish_area_bml_resource;
fish_area_stage fish_area_event_stage;

extern const char fish_model_name_lobby_suisou_sakana01_yellow_gj[] = "lobby_suisou_sakana01_yellow.gj";
extern const char fish_model_name_lobby_suisou_sakana02_red_gj[] = "lobby_suisou_sakana02_red.gj";
extern const char fish_model_name_lobby_suisou_sakana03_bule_gj[] = "lobby_suisou_sakana03_bule.gj";
extern const char fish_motion_name_lobby_suisou_sakana01_yellow_njm[] = "lobby_suisou_sakana01_yellow.njm";
extern const char fish_motion_name_lobby_suisou_sakana02_red_njm[] = "lobby_suisou_sakana02_red.njm";
extern const char fish_motion_name_lobby_suisou_sakana03_bule_njm[] = "lobby_suisou_sakana03_bule.njm";
extern const char bm_sakana_obj_lobby_bml_filename[] = "bm_sakana_obj_lobby.bml";
extern const char fish_model_name_sakana_jungle21_gj[] = "sakana_jungle21.gj";
extern const char fish_model_name_sakana_jungle22_gj[] = "sakana_jungle22.gj";
extern const char fish_model_name_sakana_jungle23_gj[] = "sakana_jungle23.gj";
extern const char fish_motion_name_sakana_jungle21_njm[] = "sakana_jungle21.njm";
extern const char fish_motion_name_sakana_jungle22_njm[] = "sakana_jungle22.njm";
extern const char fish_motion_name_sakana_jungle23_njm[] = "sakana_jungle23.njm";
extern const char bm_sakana_obj_jungle2_bml_filename[] = "bm_sakana_obj_jungle2.bml";
extern const char fish_model_name_sakana_jungle51_gj[] = "sakana_jungle51.gj";
extern const char fish_model_name_sakana_jungle52_gj[] = "sakana_jungle52.gj";
extern const char fish_model_name_sakana_jungle53_gj[] = "sakana_jungle53.gj";
extern const char fish_motion_name_sakana_jungle51_njm[] = "sakana_jungle51.njm";
extern const char fish_motion_name_sakana_jungle52_njm[] = "sakana_jungle52.njm";
extern const char fish_motion_name_sakana_jungle53_njm[] = "sakana_jungle53.njm";
extern const char bm_sakana_obj_jungle5_bml_filename[] = "bm_sakana_obj_jungle5.bml";
extern const char fish_model_name_sakana01_obj1_gj[] = "sakana01_obj1.gj";
extern const char fish_model_name_sakana02_obj1_gj[] = "sakana02_obj1.gj";
extern const char fish_model_name_sakana03_obj1_gj[] = "sakana03_obj1.gj";
extern const char fish_motion_name_sakana01_obj1_njm[] = "sakana01_obj1.njm";
extern const char fish_motion_name_sakana02_obj1_njm[] = "sakana02_obj1.njm";
extern const char fish_motion_name_sakana03_obj1_njm[] = "sakana03_obj1.njm";
extern const char bm_sakana_obj_seabed1_bml_filename[] = "bm_sakana_obj_seabed1.bml";
extern const char fish_model_name_sakana04_obj1_gj[] = "sakana04_obj1.gj";
extern const char fish_model_name_sakana05_obj1_gj[] = "sakana05_obj1.gj";
extern const char fish_model_name_sakana06_obj1_gj[] = "sakana06_obj1.gj";
extern const char fish_motion_name_sakana04_obj1_njm[] = "sakana04_obj1.njm";
extern const char fish_motion_name_sakana05_obj1_njm[] = "sakana05_obj1.njm";
extern const char fish_motion_name_sakana06_obj1_njm[] = "sakana06_obj1.njm";
extern const char bm_sakana_obj_seabed2_bml_filename[] = "bm_sakana_obj_seabed2.bml";

// Per area stage and fish kind: animation frame step, then the motion's frame count.
extern const f32 fish_frame_step_table[FISH_AREA_COUNT][3] = {
    { 1.0f, 1.0f, 1.0f }, { 0.4f, 0.4f, 0.4f }, { 0.4f, 0.4f, 0.4f }, { 0.4f, 0.4f, 0.4f }, { 0.0f, 0.0f, 0.0f }
};
extern const f32 fish_frame_count_table[FISH_AREA_COUNT][3] = { { 30.0f, 30.0f, 30.0f },
                                                                { 5.0f, 20.0f, 30.0f },
                                                                { 5.0f, 5.0f, 5.0f },
                                                                { 30.0f, 30.0f, 30.0f },
                                                                { 30.0f, 30.0f, 30.0f } };
extern const char fish_class_name_string[] = "TObjFish";

const char *fish_class_name = fish_class_name_string;

extern "C" {

// clang-format off
TObjFishAreaResource fish_resource_name_table[FISH_AREA_COUNT] = {
    { { fish_model_name_lobby_suisou_sakana01_yellow_gj, fish_model_name_lobby_suisou_sakana02_red_gj, fish_model_name_lobby_suisou_sakana03_bule_gj, NULL },
      { fish_motion_name_lobby_suisou_sakana01_yellow_njm, fish_motion_name_lobby_suisou_sakana02_red_njm, fish_motion_name_lobby_suisou_sakana03_bule_njm, NULL },
      { bm_sakana_obj_lobby_bml_filename, fish_resource_name_table[FISH_AREA_LOBBY].models, fish_resource_name_table[FISH_AREA_LOBBY].motions, 3, 3 } },
    { { fish_model_name_sakana_jungle21_gj, fish_model_name_sakana_jungle22_gj, fish_model_name_sakana_jungle23_gj, NULL },
      { fish_motion_name_sakana_jungle21_njm, fish_motion_name_sakana_jungle22_njm, fish_motion_name_sakana_jungle23_njm, NULL },
      { bm_sakana_obj_jungle2_bml_filename, fish_resource_name_table[FISH_AREA_JUNGLE2].models, fish_resource_name_table[FISH_AREA_JUNGLE2].motions, 3, 3 } },
    { { fish_model_name_sakana_jungle51_gj, fish_model_name_sakana_jungle52_gj, fish_model_name_sakana_jungle53_gj, NULL },
      { fish_motion_name_sakana_jungle51_njm, fish_motion_name_sakana_jungle52_njm, fish_motion_name_sakana_jungle53_njm, NULL },
      { bm_sakana_obj_jungle5_bml_filename, fish_resource_name_table[FISH_AREA_JUNGLE5].models, fish_resource_name_table[FISH_AREA_JUNGLE5].motions, 3, 3 } },
    { { fish_model_name_sakana01_obj1_gj, fish_model_name_sakana02_obj1_gj, fish_model_name_sakana03_obj1_gj, NULL },
      { fish_motion_name_sakana01_obj1_njm, fish_motion_name_sakana02_obj1_njm, fish_motion_name_sakana03_obj1_njm, NULL },
      { bm_sakana_obj_seabed1_bml_filename, fish_resource_name_table[FISH_AREA_SEABED1].models, fish_resource_name_table[FISH_AREA_SEABED1].motions, 3, 3 } },
    { { fish_model_name_sakana04_obj1_gj, fish_model_name_sakana05_obj1_gj, fish_model_name_sakana06_obj1_gj, NULL },
      { fish_motion_name_sakana04_obj1_njm, fish_motion_name_sakana05_obj1_njm, fish_motion_name_sakana06_obj1_njm, NULL },
      { bm_sakana_obj_seabed2_bml_filename, fish_resource_name_table[FISH_AREA_SEABED2].models, fish_resource_name_table[FISH_AREA_SEABED2].motions, 3, 3 } },
};
// clang-format on

void TObjFish::load_area_resource() {
    // Use one base for every descriptor, as in the original loader.
    TObjFishAreaResource *base = fish_resource_name_table;
    BmlResource *p;
    switch (get_current_floor_area()) {
    case AREA_JUNGLE_NORTH:
        fish_area_event_stage = FISH_AREA_JUNGLE2;
        p = new BmlResource(1, &base[FISH_AREA_JUNGLE2].descriptor, 0, 0, NULL);
        fish_area_bml_resource = p;
        break;
    case AREA_SEASIDE:
    case AREA_SEASIDE_NIGHT:
        fish_area_event_stage = FISH_AREA_JUNGLE5;
        p = new BmlResource(1, &base[FISH_AREA_JUNGLE5].descriptor, 0, 0, NULL);
        fish_area_bml_resource = p;
        break;
    case AREA_SEABED_UPPER:
        fish_area_event_stage = FISH_AREA_SEABED1;
        p = new BmlResource(1, &base[FISH_AREA_SEABED1].descriptor, 0, 0, NULL);
        fish_area_bml_resource = p;
        break;
    case AREA_SEABED_LOWER:
        fish_area_event_stage = FISH_AREA_SEABED2;
        p = new BmlResource(1, &base[FISH_AREA_SEABED2].descriptor, 0, 0, NULL);
        fish_area_bml_resource = p;
        break;
    case AREA_LOBBY:
    default:
        fish_area_event_stage = FISH_AREA_LOBBY;
        p = new BmlResource(1, &base[FISH_AREA_LOBBY].descriptor, 0, 0, NULL);
        fish_area_bml_resource = p;
        break;
    }
}

void TObjFish::free_resource() {
    if (fish_area_bml_resource != NULL) {
        delete fish_area_bml_resource;
        fish_area_bml_resource = NULL;
    }
}

TObjBase *TObjFish::create(ObjectSetData *set_data) {
    if (is_split_screen()) {
        return NULL;
    }
    return new TObjFish(tl_05, set_data);
}

// The set entry's set_params are the counts of the three kinds of fish in the school.
TObjFish::TObjFish(TObject *parent, ObjectSetData *data) : TObjBase(parent) {
    f32 y;
    f32 radius_max;
    m_name = fish_class_name;
    fish = NULL;
    VecCopy(&position, &data->position);
    copy_xyz(&rotation, data->rotation);
    VecCopy(&scale, &data->scale);
    radius_max = scale.x;
    y = scale.y;
    if (radius_max < y) {
        radius_max = y;
    }
    // The original compares scale.y twice here, rather than reading scale.z.
    if (radius_max < y) {
        radius_max = y;
    }
    school_radius = radius_max;
    fish_count = data->set_params[0] + data->set_params[1] + data->set_params[2];
    frame_counter = 0;
    if ((s32)fish_count < 1) {
        fish_count = 1;
    }
    if (init_fish_school(&scale, data->set_params[0], data->set_params[1]) == 0) {
        queue_destruction();
    }
}

TObjFish::~TObjFish() {
    if (fish != NULL) {
        safe_free(fish);
        fish = NULL;
    }
}
}

s32 TObjFish::init_fish_school(Vec *extent, s32 anim0_count, s32 anim1_count) {
    TObjFishEntry *p;
    s32 i;

    if (fish_area_event_stage == FISH_AREA_LOBBY && is_lobby_event_active()) {
        school_state = SCHOOL_HIDDEN;
    } else {
        school_state = SCHOOL_SHOWN;
    }
    this->state_timer = 0;
    if ((s32)fish_count < 1) {
        return 0;
    }
    fish = (TObjFishEntry *)alloc((s32)fish_count * sizeof(TObjFishEntry));
    if (fish == NULL) {
        return 0;
    }
    p = fish;
    for (i = 0; i < (s32)fish_count; i++) {
        p->pos.x = 2.0f * (extent->x * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f));
        p->pos.y = 2.0f * (extent->y * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f));
        p->pos.z = 2.0f * (extent->z * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f));
        p->velocity.x = 0.0f;
        p->velocity.y = 0.0f;
        p->velocity.z = 0.0f;
        if (i < anim0_count) {
            p->anim = 0;
        } else if (i < anim0_count + anim1_count) {
            p->anim = 1;
        } else {
            p->anim = 2;
        }
        p->timer = 200.0f * ((1.0f / 32768.0f) * (f32)rand());
        p->yaw = 0;
        p->frame = (1.0f / 32768.0f) * (f32)rand();
        p->angle = 0;
        p->target_angle = 0;
        p->mode = TObjFishEntry::MODE_WANDER;
        p->seen = 0;
        p->target.x = 0.0f;
        p->target.y = 0.0f;
        p->target.z = 0.0f;
        p++;
    }
    return 1;
}

void TObjFish::run_task() {
    TObjFishEntry *f;
    s32 n;
    s32 k;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 best;
    s16 m;

    if (fish == NULL) {
        return;
    }
    n = fish_count;
    f = fish;
    while (n-- != 0) {
        k = frame_counter + n;
        if (--f->timer <= 0) {
            f->timer = 0;
        }
        f->pos.x += f->velocity.x;
        f->pos.y += f->velocity.y;
        f->pos.z += f->velocity.z;
        if (fabs_float(f->pos.x) >= scale.x) {
            f->pos.x -= f->velocity.x;
            f->velocity.x = -f->velocity.x;
        }
        if (fabs_float(f->pos.y) >= scale.y) {
            f->pos.y -= f->velocity.y;
            f->velocity.y = -f->velocity.y;
        }
        if (fabs_float(f->pos.z) >= scale.z) {
            f->pos.z -= f->velocity.z;
            f->velocity.z = -f->velocity.z;
        }
        f->velocity.y = 0.85f * (1e-05f + f->velocity.y);
        f->velocity.x *= 0.98f;
        f->velocity.z *= 0.98f;
        if (f->mode == TObjFishEntry::MODE_RETURN_TO_TARGET) {
            f32 ex;
            f32 ez;
            f32 ey;
            ex = f->target.x - f->pos.x;
            ey = f->target.y - f->pos.y;
            ez = f->target.z - f->pos.z;
            if (__fmadds(ez, ez, __fmadds(ex, ex, ey * ey)) < 10000.0f) {
                f->mode = TObjFishEntry::MODE_WANDER;
            } else if (k & 7) {
                k >>= 3;
            } else {
                f++;
                continue;
            }
        }
        if ((k & 7) == 0 && f->timer == 0) {
            TObjCollidable *pl;
            TLobby::get_game_mode();
            pl = find_entity_by_id(local_client_id);
            best = 900.0f;
            if (pl != NULL) {
                f32 d;
                dx = (pl->position.x - position.x) - f->pos.x;
                dy = (pl->position.y - position.y) - f->pos.y;
                dz = (pl->position.z - position.z) - f->pos.z;
                d = __fmadds(dz, dz, __fmadds(dx, dx, dy * dy));
                if (best > d) {
                    best = d;
                }
            }
            if (best < 900.0f) {
                f32 s;
                f->timer = 0.5f * (200.0f * ((1.0f / 32768.0f) * (f32)rand()));
                s = 0.9f / newton_sqrtf(best);
                dx *= s;
                dy *= s;
                dz *= s;
                f->velocity.x = -dx;
                f->velocity.y = -dy;
                f->velocity.z = -dz;
            } else {
                f32 a = f->velocity.x * f->velocity.x;
                f32 b = f->velocity.y * f->velocity.y;
                f32 c = f->velocity.z * f->velocity.z;
                if (c + (a + b) <= 0.0009f) {
                    f->timer = 200.0f * ((1.0f / 32768.0f) * (f32)rand());
                    f->velocity.x = __fmadds(0.9f, 2.0f * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), f->velocity.x);
                    f->velocity.y = __fmadds(0.9f, 2.0f * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), f->velocity.y);
                    f->velocity.z = __fmadds(0.9f, 2.0f * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), f->velocity.z);
                } else {
                    dx = f->pos.x - f->target.x;
                    dy = f->pos.y - f->target.y;
                    dz = f->pos.z - f->target.z;
                    if (__fmadds(dz, dz, __fmadds(dx, dx, dy * dy)) > 10000.0f) {
                        f->mode = TObjFishEntry::MODE_RETURN_TO_TARGET;
                    }
                }
            }
            if ((1.0f / 32768.0f) * (f32)rand() < 6.6666665f) {
                f->velocity.x = __fmadds(0.02f, 2.0f * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), f->velocity.x);
                f->velocity.y = __fmadds(0.02f, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), f->velocity.y);
                f->velocity.z = __fmadds(0.02f, 2.0f * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), f->velocity.z);
            }
        }
        if (fabs_float(f->velocity.z) > 0.0f && (k & 3) == 0) {
            f->target_angle = RADIANS_TO_ANGLE * atan2_float(f->velocity.x, f->velocity.z);
        }
        f32 turn = (s16)(f->target_angle - f->angle);
        turn *= 0.12f;
        f->angle += (s32)turn;
        if ((k & 3) == 0) {
            turn = (s16)((s16)((s32)(RADIANS_TO_ANGLE * atan2_float(f->target.x - f->pos.x, f->target.z - f->pos.z)) -
                               rotation.y) -
                         f->yaw);
            turn *= 0.8f;
            f->yaw += (s32)turn;
        }
        m = f->anim;
        if (m < 0 || m > 2) {
            f->frame += fish_frame_step_table[fish_area_event_stage][0];
            if (f->frame >= fish_frame_count_table[fish_area_event_stage][0]) {
                f->frame -= fish_frame_count_table[fish_area_event_stage][0];
            }
        } else {
            f->frame += fish_frame_step_table[fish_area_event_stage][m];
            if (f->frame >= fish_frame_count_table[fish_area_event_stage][f->anim]) {
                f->frame -= fish_frame_count_table[fish_area_event_stage][f->anim];
            }
        }
        f->seen = 0;
        f++;
    }
    frame_counter++;
}

void TObjFish::render() {
    TObjFishEntry *f;
    s32 n;

    struct {
        f32 x, y, z;
    } d;

    if (TMainTask::get_render_pass() != 1 && update_object_view_visibility(400.0f, 200.0f) != 0 && fish != NULL &&
        update_state() != 0) {
        f = fish;
        n = (s32)fish_count;
        push_matrix();
        translate_matrix_vec3(0, (u8 *)&position);
        rotate_matrix_y(0, rotation.y);
        if (camera_ctrl_instance != NULL) {
            d.x = camera_ctrl_instance->pos.x - position.x;
            d.y = camera_ctrl_instance->pos.y - position.y;
            d.z = camera_ctrl_instance->pos.z - position.z;
        }
        while (n-- != 0) {
            s16 a;
            s16 *pa;
            f32 r;
            pa = &a;
            *pa = (s16)f->yaw - f->angle;
            if (*pa > 0) {
                *pa -= ANGLE_DEGREES(90);
            } else {
                *pa += ANGLE_DEGREES(90);
            }
            r = 0.2f * a;
            {
                struct {
                    f32 x, y, z;
                } e, t;

                e.x = d.x - f->pos.x;
                e.y = d.y - f->pos.y;
                e.z = d.z - f->pos.z;
                t.x = f->target.x - f->pos.x;
                t.y = f->target.y - f->pos.y;
                t.z = f->target.z - f->pos.z;
                if (f->seen == 0 || __fmadds(e.z, e.z, __fmadds(e.x, e.x, e.y * e.y)) <
                                        __fmadds(t.z, t.z, __fmadds(t.x, t.x, t.y * t.y))) {
                    f->seen = 1;
                    f->target.x = d.x;
                    f->target.y = d.y;
                    f->target.z = d.z;
                }
            }
            push_matrix();
            post_translate_matrix(&f->pos.x);
            rotate_matrix_y(0, f->angle + (s32)r);
            set_draw_list_mask(3);
            if (get_current_floor_area() == AREA_SEABED_UPPER) {
                switch (f->anim) {
                case 1:
                    set_texture_list(get_bml_texlist(fish_area_bml_resource, 1));
                    draw_ginja_object(get_bml_model(fish_area_bml_resource, 1));
                    break;
                case 2:
                    set_texture_list(get_bml_texlist(fish_area_bml_resource, 2));
                    draw_ginja_object(get_bml_model(fish_area_bml_resource, 2));
                    break;
                default:
                    set_texture_list(get_bml_texlist(fish_area_bml_resource, 0));
                    draw_ginja_object(get_bml_model(fish_area_bml_resource, 0));
                    break;
                }
            } else {
                set_motion_packed_rotation();
                switch (f->anim) {
                case 1:
                    set_texture_list(get_bml_texlist(fish_area_bml_resource, 1));
                    draw_ginja_model_with_motion(get_bml_model(fish_area_bml_resource, 1),
                                                 get_bml_motion(fish_area_bml_resource, 1), f->frame);
                    break;
                case 2:
                    set_texture_list(get_bml_texlist(fish_area_bml_resource, 2));
                    draw_ginja_model_with_motion(get_bml_model(fish_area_bml_resource, 2),
                                                 get_bml_motion(fish_area_bml_resource, 2), f->frame);
                    break;
                default:
                    set_texture_list(get_bml_texlist(fish_area_bml_resource, 0));
                    draw_ginja_model_with_motion(get_bml_model(fish_area_bml_resource, 0),
                                                 get_bml_motion(fish_area_bml_resource, 0), f->frame);
                    break;
                }
                clear_motion_packed_rotation();
            }
            restore_draw_list_mask();
            pop_matrix();
            f++;
        }
        pop_matrix();
    }
}

s32 TObjFish::update_state() {
    if (fish_area_event_stage == FISH_AREA_LOBBY) {
        switch (school_state) {
        case SCHOOL_HIDDEN:
            if (!is_lobby_event_active()) {
                school_state = SCHOOL_APPEARING;
                this->state_timer = 40;
            }
            goto Lend;
        case SCHOOL_APPEARING:
            this->state_timer = (this->state_timer - 1);
            if (this->state_timer <= 0) {
                school_state = SCHOOL_SHOWN;
            }
            goto Lend;
        case SCHOOL_SHOWN:
        default:
            if (is_lobby_event_active()) {
                school_state = SCHOOL_HIDDEN;
            }
        }
    Lend:
        return (u8)(school_state == SCHOOL_SHOWN);
    }
    return 1U;
}

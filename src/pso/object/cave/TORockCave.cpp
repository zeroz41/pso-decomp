#include "pso/system/BmlAccessors.h"
#include <stddef.h>

#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/object/cave/TORockCave.h"
#include "pso/object/cave/TORockCaveSimple.h"
#include "pso/object/cave/TORockCaveBrakable.h"
#include "pso/object/cave/TORockCaveS01.h"
#include "pso/object/cave/TORockCaveM01.h"
#include "pso/object/cave/TORockCaveL01.h"
#include "pso/object/cave/TORockCaveS02.h"
#include "pso/object/cave/TORockCaveM02.h"
#include "pso/object/cave/TORockCaveL02.h"
#include "pso/object/cave/TORockCaveSS02.h"
#include "pso/object/cave/TORockCaveSM02.h"
#include "pso/object/cave/TORockCaveSL02.h"
#include "pso/object/cave/TORockCaveS03.h"
#include "pso/object/cave/TORockCaveM03.h"
#include "pso/object/cave/TORockCaveL03.h"
#include "pso/object/cave/TORockCaveBL01.h"
#include "pso/object/cave/TORockCaveBL02.h"
#include "pso/object/cave/TORockCaveBL03.h"
#include "pso/object/TObjChip.h"
#include "pso/system/task/TMainTask.h"
#include "pso/map/FloorArea.h"
#include "pso/object/switch/TSwitch.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/SoundEffect.h"
#include "pso/system/vector.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "ArrayCount.h"

extern const char *bm_o_rock_cave01_motion_names[1];
extern const char *bm_o_rock_cave02_motion_names[1];
extern const char *bm_o_rock_cave03_motion_names[1];
extern const char *bm_fe_obj_rb_liwa_motion_names[1];
extern const char *bm_fe_obj_rb2_liwa_motion_names[1];
extern const char *bm_fe_obj_rb3_liwa_motion_names[1];

// clang-format off
static CaveRockArchives rock_cave_resource_table = {
    { { "fe_obj_liwa01.gj", "fe_obj_miwa01.gj", "fe_obj_siwa01.gj", NULL },
      { "bm_o_rock_cave01.bml", rock_cave_resource_table.cave_one.model_filenames, bm_o_rock_cave01_motion_names, 3, 0 } },
    { { "fe_obj_liwa02.gj", "fe_obj_miwa02.gj", "fe_obj_siwa02.gj", "fs_obj_liwa025.gj", "fs_obj_miwa025.gj", "fs_obj_siwa025.gj", NULL },
      { "bm_o_rock_cave02.bml", rock_cave_resource_table.cave_two.model_filenames, bm_o_rock_cave02_motion_names, 6, 0 } },
    { { "fe_obj_liwa03.gj", "fe_obj_miwa03.gj", "fe_obj_siwa03.gj", NULL },
      { "bm_o_rock_cave03.bml", rock_cave_resource_table.cave_three.model_filenames, bm_o_rock_cave03_motion_names, 3, 0 } },
    { { "fe_obj_rb_liwa01.gj", "fe_obj_rb_liwa02.gj", "fe_obj_rb_liwa03.gj", "fe_obj_rb_liwa04.gj", "fe_obj_rb_liwa05.gj", "fe_obj_rb_liwa06.gj", NULL },
      { "bm_fe_obj_rb_liwa.bml", rock_cave_resource_table.debris_one.model_filenames, bm_fe_obj_rb_liwa_motion_names, 6, 0 } },
    { { "fe_obj_rb2_liwa01.gj", "fe_obj_rb2_liwa02.gj", "fe_obj_rb2_liwa03.gj", "fe_obj_rb2_liwa04.gj", "fe_obj_rb2_liwa05.gj", "fe_obj_rb2_liwa06.gj", NULL },
      { "bm_fe_obj_rb2_liwa.bml", rock_cave_resource_table.debris_two.model_filenames, bm_fe_obj_rb2_liwa_motion_names, 6, 0 } },
    { { "fe_obj_rb3_liwa01.gj", "fe_obj_rb3_liwa02.gj", "fe_obj_rb3_liwa03.gj", "fe_obj_rb3_liwa04.gj", "fe_obj_rb3_liwa05.gj", "fe_obj_rb3_liwa06.gj", NULL },
      { "bm_fe_obj_rb3_liwa.bml", rock_cave_resource_table.debris_three.model_filenames, bm_fe_obj_rb3_liwa_motion_names, 6, 0 } },
};
// clang-format on
const char *bm_o_rock_cave01_motion_names[1] = { NULL };
const char *bm_o_rock_cave02_motion_names[1] = { NULL };
const char *bm_o_rock_cave03_motion_names[1] = { NULL };
const char *bm_fe_obj_rb_liwa_motion_names[1] = { NULL };
const char *bm_fe_obj_rb2_liwa_motion_names[1] = { NULL };
const char *bm_fe_obj_rb3_liwa_motion_names[1] = { NULL };

// Class names of the rock family (each constructor stores its own).
const char *rock_cave_class_name = "TORockCave";
const char *rock_cave_simple_class_name = "TORockCaveSimple";
const char *rock_cave_brakable_name = "TORockCaveBrakable";
const char *rock_cave_s01_name = "TORockCaveS01";
const char *rock_cave_s02_name = "TORockCaveS02";
const char *rock_cave_ss02_name = "TORockCaveSS02";
const char *rock_cave_s03_name = "TORockCaveS03";
const char *rock_cave_m01_name = "TORockCaveM01";
const char *rock_cave_m02_name = "TORockCaveM02";
const char *rock_cave_sm02_class_name = "TORockCaveSM02";
const char *rock_cave_m03_name = "TORockCaveM03";
const char *TORockCaveL01_class_name = "TORockCaveL01";
const char *rock_cave_l02_name = "TORockCaveL02";
const char *rock_cave_sl02_name = "TORockCaveSL02";
const char *rock_cave_l03_name = "TORockCaveL03";
const char *rock_cave_bl01_name = "TORockCaveBL01";
const char *rock_cave_bl02_name = "TORockCaveBL02";
const char *rock_cave_bl03_name = "TORockCaveBL03";

// One sphere each for the small, middle and large rocks (S, M and L models).
// clang-format off
CollisionBody cave_rock_collision_body_templates[3] = {
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 25.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 30.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

BmlResource *cave_rock_resource_bundle; // the floor's rock models
BmlResource *rock_cave_model_resource;  // the floor's debris pieces

void TORockCave::post_draw() {}

void TORockCave::pre_draw() {}

TORockCave::TORockCave() : TObjCollidable(tl_05) {
    m_name = rock_cave_class_name;
    view_far_depth = 500.0f;
    view_radius = 0.0f;
}

TORockCave::~TORockCave() {}

void TORockCave::load_resources() {
    BmlResource *resource;
    // The loader addresses each descriptor from the same archive table base.
    u8 *archives = reinterpret_cast<u8 *>(&rock_cave_resource_table);

    switch (get_current_floor_area()) {
    case AREA_CAVE1:
        resource = new BmlResource(1,
                                   (BmlResourceDescriptor *)(archives + offsetof(CaveRockArchives, cave_one) +
                                                             offsetof(CaveRockArchive<4>, descriptor)),
                                   0, 0, NULL);
        cave_rock_resource_bundle = resource;
        resource = new BmlResource(1,
                                   (BmlResourceDescriptor *)(archives + offsetof(CaveRockArchives, debris_one) +
                                                             offsetof(CaveRockArchive<7>, descriptor)),
                                   0, 0, NULL);
        rock_cave_model_resource = resource;
        break;
    case AREA_CAVE2:
        resource = new BmlResource(1,
                                   (BmlResourceDescriptor *)(archives + offsetof(CaveRockArchives, cave_two) +
                                                             offsetof(CaveRockArchive<7>, descriptor)),
                                   0, 0, NULL);
        cave_rock_resource_bundle = resource;
        resource = new BmlResource(1,
                                   (BmlResourceDescriptor *)(archives + offsetof(CaveRockArchives, debris_two) +
                                                             offsetof(CaveRockArchive<7>, descriptor)),
                                   0, 0, NULL);
        rock_cave_model_resource = resource;
        break;
    case AREA_CAVE3:
        resource = new BmlResource(1,
                                   (BmlResourceDescriptor *)(archives + offsetof(CaveRockArchives, cave_three) +
                                                             offsetof(CaveRockArchive<4>, descriptor)),
                                   0, 0, NULL);
        cave_rock_resource_bundle = resource;
        resource = new BmlResource(1,
                                   (BmlResourceDescriptor *)(archives + offsetof(CaveRockArchives, debris_three) +
                                                             offsetof(CaveRockArchive<7>, descriptor)),
                                   0, 0, NULL);
        rock_cave_model_resource = resource;
        break;
    default:
        cave_rock_resource_bundle = NULL;
        rock_cave_model_resource = NULL;
        break;
    }
}

void TORockCave::free_instances() {
    if (rock_cave_model_resource != NULL) {
        delete rock_cave_model_resource;
        rock_cave_model_resource = NULL;
    }
    if (cave_rock_resource_bundle != NULL) {
        delete cave_rock_resource_bundle;
        cave_rock_resource_bundle = NULL;
    }
}

void TORockCave::render() {
    if (update_object_view_visibility(view_far_depth, view_radius) != 0) {
        pre_draw();
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        draw_ginja_object(model);
        pop_matrix();
        post_draw();
    }
}

TORockCaveSimple::TORockCaveSimple() {
    m_name = rock_cave_simple_class_name;
}

TORockCaveSimple::~TORockCaveSimple() {}

void TORockCaveSimple::render() {
    if (update_object_view_visibility(view_far_depth, view_radius) != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        draw_ginja_object(model);
        pop_matrix();
    }
}

TORockCaveBrakable::TORockCaveBrakable() {
    m_name = rock_cave_brakable_name;
    state = ROCK_CAVE_BRAKABLE_INTACT;
    switch_id = -1;
}

TORockCaveBrakable::~TORockCaveBrakable() {}

void TORockCaveBrakable::run_task() {
    if (check_demo_mode() == 1) {
        run_demo_task();
        return;
    }
    switch (state) {
    default:
        state = ROCK_CAVE_BRAKABLE_INTACT;
    case ROCK_CAVE_BRAKABLE_INTACT:
        if (switch_id >= 0 && switch_id < 256 && is_current_floor_switch_set((u16)switch_id) == 1) {
            state = ROCK_CAVE_BRAKABLE_BROKEN;
            spawn_break_effect();
            throw_debris();
        }
        break;
    case ROCK_CAVE_BRAKABLE_BROKEN:
        set_flag8();
        queue_destruction();
        break;
    }
}

void TORockCaveBrakable::spawn_break_effect() {
    play_break_sound();
    spawn_particle_effect(&position, 69);
    spawn_particle_effect(&position, 70);
}

// Throws the rock's six debris chips.
void TORockCaveBrakable::throw_debris() {
    Vec offsets[6] = {
        { 12.0f, 7.0f, 12.0f },  { -14.0f, 16.0f, 13.0f }, { -3.0f, 51.0f, 11.0f },
        { 7.0f, 49.0f, -11.0f }, { -7.0f, 38.0f, -14.0f }, { 8.0f, 16.0f, -16.0f },
    };
    TObjChipParams params = {
        0.25f, 0.07f, 0.26f, { 0.0f, 0.0f, 0.0f }, { 5.0f, 7.5f, 5.0f }, { 0x400, 0x100, 0x400 }, 1, 30, 0.0f, 0.6f,
        0,     0,     0x16,
    };
    Vec offset;
    s32 i;

    params.pos.x = position.x;
    params.pos.y = position.y;
    params.pos.z = position.z;
    params.floor_y = params.pos.y;
    for (i = 0; i < ARRAY_COUNT(offsets); i++) {
        VecCopy(&offset, &offsets[i]);
        push_matrix_from(identity_matrix);
        rotate_matrix_y(NULL, rotation.y);
        rotate_vector_by_matrix(0, &offset, &offset);
        pop_matrix();
        VecCopy(&params.pos, &position);
        vec3_add_to(&params.pos, &offset);
        params.model = get_bml_model(rock_cave_model_resource, i);
        params.textures = get_bml_texlist(rock_cave_model_resource, i);
        new TObjChip(tl_05, &params);
    }
}

void TORockCaveBrakable::play_break_sound() {
    play_sound_effect(0x43C11, &position, 0, 0);
}

void TORockCaveBrakable::run_demo_task() {}

TORockCaveS01::TORockCaveS01(ObjectSetData *set_data) {
    m_name = rock_cave_s01_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 2);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 2);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[0], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveS01::~TORockCaveS01() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveS01::create(ObjectSetData *set_data) {
    return new TORockCaveS01(set_data);
}

TORockCaveM01::TORockCaveM01(ObjectSetData *set_data) {
    m_name = rock_cave_m01_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 1);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 1);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[1], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveM01::~TORockCaveM01() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveM01::create(ObjectSetData *set_data) {
    return new TORockCaveM01(set_data);
}

TORockCaveL01::TORockCaveL01(ObjectSetData *set_data) {
    m_name = TORockCaveL01_class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 0);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 0);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[2], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveL01::~TORockCaveL01() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveL01::create(ObjectSetData *set_data) {
    return new TORockCaveL01(set_data);
}

TORockCaveS02::TORockCaveS02(ObjectSetData *set_data) {
    m_name = rock_cave_s02_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 2);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 2);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[0], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveS02::~TORockCaveS02() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveS02::create(ObjectSetData *set_data) {
    return new TORockCaveS02(set_data);
}

TORockCaveM02::TORockCaveM02(ObjectSetData *set_data) {
    m_name = rock_cave_m02_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 1);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 1);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[1], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveM02::~TORockCaveM02() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveM02::create(ObjectSetData *set_data) {
    return new TORockCaveM02(set_data);
}

TORockCaveL02::TORockCaveL02(ObjectSetData *set_data) {
    m_name = rock_cave_l02_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 0);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 0);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[2], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveL02::~TORockCaveL02() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveL02::create(ObjectSetData *set_data) {
    return new TORockCaveL02(set_data);
}

TORockCaveSS02::TORockCaveSS02(ObjectSetData *set_data) {
    m_name = rock_cave_ss02_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 5);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 5);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[0], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveSS02::~TORockCaveSS02() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveSS02::create(ObjectSetData *set_data) {
    return new TORockCaveSS02(set_data);
}

TORockCaveSM02::TORockCaveSM02(ObjectSetData *set_data) {
    m_name = rock_cave_sm02_class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 4);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 4);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[1], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveSM02::~TORockCaveSM02() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveSM02::create(ObjectSetData *set_data) {
    return new TORockCaveSM02(set_data);
}

TORockCaveSL02::TORockCaveSL02(ObjectSetData *set_data) {
    m_name = rock_cave_sl02_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 3);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 3);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[2], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveSL02::~TORockCaveSL02() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveSL02::create(ObjectSetData *set_data) {
    return new TORockCaveSL02(set_data);
}

TORockCaveS03::TORockCaveS03(ObjectSetData *set_data) {
    m_name = rock_cave_s03_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 2);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 2);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[0], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveS03::~TORockCaveS03() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveS03::create(ObjectSetData *set_data) {
    return new TORockCaveS03(set_data);
}

TORockCaveM03::TORockCaveM03(ObjectSetData *set_data) {
    m_name = rock_cave_m03_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 1);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 1);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[1], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveM03::~TORockCaveM03() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveM03::create(ObjectSetData *set_data) {
    return new TORockCaveM03(set_data);
}

TORockCaveL03::TORockCaveL03(ObjectSetData *set_data) {
    m_name = rock_cave_l03_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 0);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 0);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[2], 1);
    refresh_collision_body_centers();
    register_object_by_id();
}

TORockCaveL03::~TORockCaveL03() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveL03::create(ObjectSetData *set_data) {
    return new TORockCaveL03(set_data);
}

TORockCaveBL01::TORockCaveBL01(ObjectSetData *set_data) {
    m_name = rock_cave_bl01_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 0);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 0);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[2], 1);
    refresh_collision_body_centers();
    register_object_by_id();
    switch_id = set_params[0];
    if (switch_id < 0 || switch_id >= 256) {
        switch_id = -1;
    }
}

TORockCaveBL01::~TORockCaveBL01() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveBL01::create(ObjectSetData *set_data) {
    return new TORockCaveBL01(set_data);
}

TORockCaveBL02::TORockCaveBL02(ObjectSetData *set_data) {
    m_name = rock_cave_bl02_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 0);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 0);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[2], 1);
    refresh_collision_body_centers();
    register_object_by_id();
    switch_id = set_params[0];
    if (switch_id < 0 || switch_id >= 256) {
        switch_id = -1;
    }
}

TORockCaveBL02::~TORockCaveBL02() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveBL02::create(ObjectSetData *set_data) {
    return new TORockCaveBL02(set_data);
}

TORockCaveBL03::TORockCaveBL03(ObjectSetData *set_data) {
    m_name = rock_cave_bl03_name;
    apply_object_set_data(set_data);
    model = get_bml_model(cave_rock_resource_bundle, 0);
    texlist = get_bml_texlist(cave_rock_resource_bundle, 0);
    view_radius = 40.0f;
    init_collision_body_parts(this, &cave_rock_collision_body_templates[2], 1);
    refresh_collision_body_centers();
    register_object_by_id();
    switch_id = set_params[0];
    if (switch_id < 0 || switch_id >= 256) {
        switch_id = -1;
    }
}

TORockCaveBL03::~TORockCaveBL03() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void *TORockCaveBL03::create(ObjectSetData *set_data) {
    return new TORockCaveBL03(set_data);
}

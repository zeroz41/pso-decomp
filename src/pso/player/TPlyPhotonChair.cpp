#include "pso/npc/ChaoNpcSpawn.h"
#include "pso/system/BmlAccessors.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"
#include "pso/player/TPlyPhotonChair.h"
#include "pso/render/render_util.h"
#include "types.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/TDrawableModel.h"
#include "pso/object/base/TMotionModel.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/task/TMainTask.h"
#include "pso/ui/hud/TMainCursor.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/vector.h"
#include <ginja/MatrixStack.h>
#include "pso/system/task/TObject.h"
#include "pso/player/PlayerSlots.h"
#include "pso/npc/ChaoNpcSpawn.h"
#include "pso/player/SectionId.h"
#include "pso/macros.h"
#include "pso/player/PhotonChairSeat.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/object/base/EntityId.h"
#include "pso/player/TPlyMotionCtrl.h"

extern const char *bm_ply_photon_chair_model_names[3];
extern const char *bm_ply_photon_chair_motion_names[3];
extern BmlResourceDescriptor photon_chair_resource_descriptor;
const char *bm_ply_photon_chair_model_names[3] = { "fs_obj_isu_meka.nj", "fs_obj_lobby_isu.nj", NULL };
const char *bm_ply_photon_chair_motion_names[3] = { "fs_obj_isu_meka.njm", "fs_obj_lobby_isu.njm", NULL };
BmlResourceDescriptor photon_chair_resource_descriptor = { "bm_ply_photon_chair.bml", bm_ply_photon_chair_model_names,
                                                           bm_ply_photon_chair_motion_names, 2, 2 };
const char *TPlyPhotonChair::class_name = "TPlyPhotonChair";
/* radar marker colour (a, r, g, b) per section id */
const NJS_ARGB section_id_color_table[SECTION_ID_COUNT] = {
    { 1.0f, 0.2f, 0.6f, 0.2f }, { 1.0f, 0.0f, 1.0f, 0.3f }, { 1.0f, 0.0f, 1.0f, 1.0f }, { 1.0f, 0.0f, 0.0f, 1.0f },
    { 1.0f, 0.7f, 0.0f, 1.0f }, { 1.0f, 1.0f, 0.7f, 0.7f }, { 1.0f, 0.5f, 0.0f, 0.0f }, { 1.0f, 1.0f, 0.5f, 0.0f },
    { 1.0f, 0.6f, 0.5f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f },
};

void TDrawableModel::reset() {
    model = NULL;
}

TDrawableModel::TDrawableModel() {
    reset();
}

void TMotionModel::reset() {
    motion = NULL;
    frame = 0.0f;
    frame_count = 0.0f;
    speed = 0.0f;
    state = STATE_LOOP;
}

TMotionModel::TMotionModel() {
    reset();
}

void TDrawableModel::set_model(NJS_OBJECT *model) {
    this->model = model;
}

void TMotionModel::set_motion(NJS_MOTION *motion) {
    this->motion = motion;
}

void TMotionModel::set_frame_count_from_motion() {
    if (motion != NULL) {
        frame_count = motion->nbFrame;
    }
}

void TMotionModel::play_to_end() {
    state = STATE_PLAY_TO_END;
}

void TMotionModel::set_speed(f32 speed) {
    this->speed = speed;
}

void ConstantColorDraw::get_color(NJS_ARGB *out) {
    *out = color;
}

void TPlyPhotonChair::set_owner_id(s32 owner_id) {
    this->owner_id = owner_id;
}

u16 TPlyPhotonChair::get_owner_id() {
    return owner_id;
}

int TPlyPhotonChair::is_owner_seated() {
    return owner_dismounted == 0;
}

TPlyPhotonChair::TPlyPhotonChair(s32 owner_id, TObject *parent) : TObjBase(parent) {
    TObjPlayer *player;
    m_name = class_name;
    set_owner_id(owner_id);
    pad_92 = 0;
    owner_dismounted = 0;
    player = get_player_by_client_id((u16)owner_id);
    if (player == NULL) {
        queue_destruction();
        return;
    }
    color_draw.set_color(const_cast<NJS_ARGB *>(&section_id_color_table[player->get_section_id()]));
    texlist = get_bml_texlist(shared_model_resource, 1);
    lobby_seat.set_model(get_bml_model(shared_model_resource, 1));
    lobby_seat.set_motion(get_bml_motion(shared_model_resource, 1));
    lobby_seat.set_frame_count_from_motion();
    lobby_seat.set_speed(1.0f);
    lobby_seat.play_to_end();
    meka_seat.set_model(get_bml_model(shared_model_resource, 0));
    meka_seat.set_motion(get_bml_motion(shared_model_resource, 0));
    meka_seat.set_frame_count_from_motion();
    meka_seat.set_speed(1.0f);
    meka_seat.play_to_end();
}

TPlyPhotonChair::~TPlyPhotonChair() {}

s32 TPlyPhotonChair::load_resources() {
    BmlResource *resource = new BmlResource(5, &photon_chair_resource_descriptor, 0, 0, NULL);
    shared_model_resource = resource;
    if (resource == NULL) {
        return 0;
    }
    return 1;
}

void TPlyPhotonChair::free_static_model() {
    if (shared_model_resource != NULL) {
        delete shared_model_resource;
        shared_model_resource = NULL;
    }
}

void TPlyPhotonChair::run_task() {
    TObjPlayer *player;
    if ((player = get_player_by_client_id(get_owner_id())) == NULL) {
        queue_destruction();
        return;
    }
    if (owner_dismounted == 0 && !player->is_mounted()) {
        owner_dismounted = 1;
        lobby_seat.play_to_end();
        lobby_seat.set_speed(2.0f);
        meka_seat.play_to_end();
        meka_seat.set_speed(2.0f);
    }
    switch ((s32)owner_dismounted) {
    case 0:
        lobby_seat.play_forward();
        meka_seat.play_forward();
        return;
    case 1:
        lobby_seat.play_backward();
        meka_seat.play_backward();
        if (lobby_seat.get_frame() <= 0.0f) {
            queue_destruction();
        }
        return;
    }
}

void TPlyPhotonChair::render() {
    Vec node_pos;
    NJS_ARGB color;
    NJS_ARGB half_color;
    TObjPlayer *player = get_player_by_client_id(get_owner_id());
    if (player != NULL) {
        color_draw.get_color(&color);
        {
            half_color.a = color.a;
            half_color.r = 0.5f * color.r;
            half_color.g = 0.5f * color.g;
            half_color.b = 0.5f * color.b;
        }
        player->get_anim_node_position(2, &node_pos);
        position.x = node_pos.x;
        position.y = node_pos.y - 4.6f;
        position.z = node_pos.z;
        copy_xyz(&rotation, &player->rotation);
        if (player->is_inactive()) {
            color_draw.save_model_draw_state();
            set_texture_list(texlist);
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(NULL, rotation.y);
            scale_current_matrix(&scale.x);
            if (TMainTask::get_render_pass() != 0) {
                color_draw.begin_constant_color_draw(&color);
                lobby_seat.draw_model();
            } else {
                color_draw.begin_constant_color_draw(&half_color);
                meka_seat.draw_model();
            }
            pop_matrix();
            color_draw.restore_model_draw_state();
        }
    }
}

void PhotonChairSeat::reset() {
    animation = get_no_action();
    owner_id = NO_ENTITY_ID;
    delay_6xB0 = delay_6xAF = pad_4 = 0;
}

PhotonChairSeat::~PhotonChairSeat() {}

int PhotonChairSeat::create_chair() {
    TPlyPhotonChair *chair;

    for (TPlyPhotonChair *node = (TPlyPhotonChair *)tl_05->m_down; node != NULL;
         node = (TPlyPhotonChair *)node->m_next) {
        if (node->has_name(TPlyPhotonChair::class_name) && owner_id == node->get_owner_id() &&
            node->is_owner_seated()) {
            return 0;
        }
    }
    chair = new TPlyPhotonChair(owner_id, tl_05);
    if (chair == NULL) {
        return 0;
    }
    return 1;
}

void PhotonChairSeat::update() {}

BmlResource *TPlyPhotonChair::shared_model_resource;

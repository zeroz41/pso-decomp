#include <ginja/MatrixVector.h>
#include "pso/player/PlayerRequirementStats.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/player/PlayerActionProvider.h"
#include "pso/system/NinjaTypes.h"
#include "pso/player/PlayerCommands.h"
#include "pso/player/PlayerScaleState.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/player/TPlyOnCountOver.h"
#include "pso/system/data/FlagWord.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/render/MaterialColorFade.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/TPlyOnCreated.h"
#include "pso/player/TPlayerSoul.h"
#include "pso/player/TPlayerReadyCallback.h"
#include "pso/player/TPlayerLevelFeedback.h"
#include "pso/player/TPlayerLobbyMarker.h"
#include "types.h"
#include "pso/map/FloorArea.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjChara.h"
#include "pso/object/container/TObjContainerBase.h"
#include "pso/object/base/TObjBase.h"
#include "pso/network/client_id.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcommand_validation_player.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixVector.h>
#include "pso/effect/TEffect.h"
#include "pso/render/model_render_state.h"
#include <ginja/ChunkModelDraw.h>

#include "pso/player/TPlayerParticleOwner.h"
#include "pso/effect/particle/TParticleCtrl.h"

#include "pso/system/THeap.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/player/TForceOperate.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/player/MovementHistory.h"
#include "pso/player/PlayerState.h"
#include <ginja/MatrixVector.h>
#include "pso/ui/hud/TMainCursor.h"
#include "pso/ui/hud/TLockOnCursor.h"
#include "pso/ui/hud/TNowLoading.h"
#include <ginja/TextureState.h>
#include "pso/object/base/EntityId.h"

#undef get_player_by_client_id

#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/system/vector.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/byteswap.h"
#include "pso/network/protocol/subcommand_validation_player.h"
#include "pso/map/FloorPopulation.h"
#include "pso/object/base/TObjMotion.h"

#include "pso/camera/TCameraFollow.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/PlayerTaskEffects.h"
#include "pso/render/model_render_state.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixReflect.h>
#include "pso/effect/TEffect.h"
#include "pso/network/client_id.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/audio/MusicControl.h"

// The marker colours, indexed by TPlayerLobbyMarker::get_material_index().
extern const NJS_ARGB player_lobby_marker_color_table[13] = {
    { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 1.0f, 0.0f },
    { 1.0f, 1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.5f, 0.0f },
    { 1.0f, 1.0f, 0.5f, 0.8f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 0.0f, 0.0f },
};

const char *TPlyOnCreated::class_name = "TPlyOnCreated";
const char *TPlyOnCountOver::class_name = "TPlyOnCountOver";
const char *TForceOperate::class_name = "TForceOperate";

s32 TObjPlayer::interpolate_angle(s32 from_angle, s32 to_angle, s32 *step) {
    u16 from = from_angle;
    u16 to = to_angle;
    s16 diff;
    s32 turn;
    diff = (s16)(to - from);
    if (diff > -0x3000 && diff < 0x3000) {
        turn = (diff >> 4) - (diff >> 5);
    } else {
        turn = diff >> 4;
    }
    *step = turn;
    return (u16)(from + turn);
}

void PlayerShrinkPacket::send() {
    byte_swap();
    send_subcommand(this);
}

void PlayerShrinkPacket::initialize() {
    scalar = 1.0f;
    header.subcommand = SUBCMD_6x87_SHRINK_PLAYER;
    header.size = 2;
}

PlayerShrinkPacket *PlayerShrinkPacket::copy_from(const PlayerShrinkPacket &source) {
    copy_subcommand_header(this, &source);
    scalar = source.scalar;
    return this;
}

void PlayerShrinkPacket::byte_swap() {
    header.bswap();
    bswap_32((u32 *)&scalar);
}

void PlayerRestoreSizePacket::send() {
    bswap_g_client_id_header(&header);
    send_subcommand(this);
}

void PlayerRestoreSizePacket::initialize() {
    header.subcommand = SUBCMD_6x88_RESTORE_SHRUNKEN_PLAYER;
    header.size = 1;
}

PlayerRestoreSizePacket *PlayerRestoreSizePacket::copy_from(const PlayerRestoreSizePacket &source) {
    copy_subcommand_header(this, &source);
    return this;
}

s32 TObjPlayer::check_quest_control_flag() {
    return check_flag(0x8000);
}

void TObjPlayer::clear_quest_control_flag() {
    clear_state_flags(0x8000);
}

s32 TObjPlayer::check_flag_400000() {
    return check_flag(0x400000);
}

void TObjPlayer::set_visible_flag() {
    set_state_flags(0x200000);
}

TPlayerLobbyMarker::~TPlayerLobbyMarker() {}

TPlayerReadyCallback::~TPlayerReadyCallback() {}

TPlyOnCreated::~TPlyOnCreated() {}

TPlyOnCountOver::~TPlyOnCountOver() {}

int ContactSurfaceState::has_grass_ground_flag() {
    return word.test_flags_any(CONTACT_SURFACE_GRASS);
}

int ContactSurfaceState::has_sand_ground_flag() {
    return word.test_flags_any(CONTACT_SURFACE_SAND);
}

int ContactSurfaceState::has_foot_stamp_flag() {
    return word.test_flags_any(CONTACT_SURFACE_FOOT_STAMP);
}

TPlayerLobbyMarker::TPlayerLobbyMarker(TObject *parent, u16 player_id, u8 material_index) : TObject(parent) {
    this->material_index = material_index;
    flags = 0;
    this->player_id = player_id;
    rotation = 0;
}

u16 PlayerScaleState::get_actor_id() {
    return actor_id;
}

void PlayerCameraOffset::set(f32 x, f32 y, f32 z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

Vec *PlayerCameraOffset::get() {
    return this;
}

void PlayerMoveSpeed::set_run_counter(s32 v) {
    run_counter = v;
}

void PlayerMoveSpeed::set_unscaled_speed(f32 v) {
    unscaled_speed = v;
}

void PlayerMoveSpeed::set_speed(f32 v) {
    speed = v;
}

void TPlayerSoul::set_player_id(u16 value) {
    player_id = value;
}

void TPlayerSoul::set_particle(TParticleCtrl *value) {
    particle = value;
}

int BattleMusicState::is_quest_held() {
    return flags.test_flags_any(2);
}

int BattleMusicState::is_battle_music_requested() {
    return flags.test_flags_any(1);
}

void BattleMusicState::clear_battle_music_request() {
    flags.clear(1);
}

void BattleMusicState::set_stop_timer(s32 v) {
    timer = v;
}

BOOL PlayerAppearFade::is_fading() {
    return state == FADING_IN;
}

TForceOperate::~TForceOperate() {}

s32 ContactSurfaceState::get_contact_surface_type() {
    if (has_grass_ground_flag()) {
        return CONTACT_SURFACE_TYPE_GRASS;
    }
    if (has_water_ground_flag()) {
        return CONTACT_SURFACE_TYPE_WATER;
    }
    if (has_sand_ground_flag()) {
        return CONTACT_SURFACE_TYPE_SAND;
    }
    return has_foot_stamp_flag() ? (s32)CONTACT_SURFACE_TYPE_FOOT_STAMP : (s32)CONTACT_SURFACE_TYPE_NONE;
}

void *PlayerActionProvider::operator new(size_t size) {
    return obj_heap->heap_alloc(size);
}

void PlayerActionProvider::operator delete(void *p) {
    obj_heap->heap_free(p);
}

BOOL PlayerRef::resolve() {
    player = get_player_by_client_id(get_client_id());
    if (player != NULL) {
        return 1;
    }
    return 0;
}

TPlayerLobbyMarker *TPlayerLobbyMarker::create(u16 client, u8 material_index) {
    TObjPlayer *player = get_player_by_client_id(client);
    if (player == NULL) {
        return NULL;
    }
    return new TPlayerLobbyMarker(player, client, material_index);
}

void TPlayerLobbyMarker::run_task() {
    rotation += 0x800;
}

void TPlayerLobbyMarker::render() {
    TObjPlayer *player;
    player = get_player_by_client_id(player_id);
    if ((player != NULL) && player->all_parents_unqueued_for_destruction() && (get_material_index() != 0) &&
        !player->is_body_collision_inactive()) {
        push_matrix();
        begin_effect_render();
        saved_model_render_flags = model_render_flags;
        copy_argb(&saved_model_draw_color, &model_material_color);
        set_texture_list(&shared_effect_texture_list);
        model_render_flags |= 0x11;
        translate_matrix_vec3(0, reinterpret_cast<u8 *>(get_marker_position(&player->marker_position)));
        rotate_matrix_y(NULL, camera_ctrl_instance->yaw + rotation);
        scale_matrix(NULL, 1.3f, 1.3f, 1.3f);
        set_constant_material(&player_lobby_marker_color_table[get_material_index()]);
        draw_chunk_object(TMainCursor::get_cursor_model());
        copy_argb(&model_material_color, &saved_model_draw_color);
        model_render_flags = saved_model_render_flags;
        end_effect_render();
        pop_matrix();
    }
}

u8 TPlayerLobbyMarker::get_material_index() {
    if (material_index >= 13)
        material_index = 0;
    return material_index;
}

void PlayerScaleState::request_shrink() {
    TObjPlayer *player = get_player_by_client_id(get_actor_id());
    if (!player || !player->obj_isState2_324()) {
        if (local_client_id == get_actor_id())
            update_camera();
        PlayerShrinkPacket packet;
        packet.initialize();
        packet.header.client_id = get_actor_id();
        packet.scalar = scalar;
        packet.send();
    }
}

void PlayerScaleState::shrink(f32 scalar) {
    flags.set(1);
    this->scalar = scalar;
}

void handle_6x87_shrink_player(game_subcommand *subcommand) {
    const PlayerShrinkPacket *input = static_cast<const PlayerShrinkPacket *>(subcommand);
    PlayerShrinkPacket packet;
    packet.initialize();
    packet.copy_from(*input);
    packet.byte_swap();
    if (validate_6x87_shrink_player(&packet)) {
        TObjPlayer *player = get_player_by_client_id(packet.header.client_id);
        if (player && TObjPlayer::is_in_quest())
            player->scale_state.shrink(packet.scalar);
    }
}

void PlayerScaleState::request_size_restore() {
    TObjPlayer *player = get_player_by_client_id(get_actor_id());
    if (!player || !player->obj_isState2_324()) {
        PlayerRestoreSizePacket packet;
        packet.initialize();
        packet.header.client_id = get_actor_id();
        packet.send();
    }
}

void PlayerScaleState::clear_shrink_flag() {
    flags.clear(1);
}

void handle_6x88_restore_shrunken_player(game_subcommand *subcommand) {
    const PlayerRestoreSizePacket *input = static_cast<const PlayerRestoreSizePacket *>(subcommand);
    PlayerRestoreSizePacket packet;
    packet.initialize();
    packet.copy_from(*input);
    bswap_g_client_id_header(&packet.header);
    if (validate_6x88_restore_shrunken_player(&packet.header)) {
        TObjPlayer *player = get_player_by_client_id(packet.header.client_id);
        if (player && TObjPlayer::is_in_quest())
            player->scale_state.clear_shrink_flag();
    }
}

void PlayerScaleState::update_camera() {
    camera.position.set(0.0f, 0.6f * (25.43f * get_scalar()), 45.42f * get_scalar());
    camera.target.set(0.0f, 19.8f * get_scalar(), -5.0f);
    request_follow_camera_offsets(camera.target.get(), camera.position.get(), CAMERA_ALL_VIEWS);
}

void PlayerMoveSpeed::reset() {
    set_speed(1.0f);
    set_run_counter(0);
}

f32 PlayerMoveSpeed::calc_speed(TObjPlayer *player) {
    return calc_speed(player, 1.0f);
}

f32 PlayerMoveSpeed::calc_speed(TObjPlayer *player, f32 speed) {
    if (player->is_flag30_8_set()) {
        speed *= 0.5f;
    } else if (flags.test_flags_any(8)) {
        speed *= 0.75f;
    }
    set_unscaled_speed(speed);
    if (player->scale_state.is_scaled()) {
        speed *= player->scale_state.get_scalar();
    }
    return speed;
}

void PlayerMoveSpeed::update(TObjPlayer *player) {
    set_speed(calc_speed(player));
}

void PlayerMoveSpeed::update(TObjPlayer *player, f32 speed) {
    set_speed(calc_speed(player, speed));
}

TItem *TObjPlayer::get_slot_value(TItem **slots, int slot) {
    if (slot < 0 || slot >= EQUIP_SLOT_COUNT) {
        return 0;
    }
    return slots[slot];
}

TPlayerParticleOwner::TPlayerParticleOwner(TObject *parent) : TObject(parent) {
    player_id = NO_ENTITY_ID;
    particle = 0;
}

TPlayerParticleOwner::~TPlayerParticleOwner() {
    TParticleCtrl *value = get_particle();
    if (value != 0) {
        value->queue_destruction();
    }
}

TParticleCtrl *TPlayerParticleOwner::get_particle() {
    if (particle != 0 && !reinterpret_cast<TObject *>(particle)->check_value_equals(TParticleCtrl::class_name)) {
        particle = 0;
    }
    return particle;
}

TObjPlayer *TPlayerSoul::get_player() {
    return (TObjPlayer *)get_player_by_client_id(player_id);
}

void TObjPlayer::revive_or_spawn_marker() {
    if (check_quest_control_flag() || obj_isState3_324() || is_script_controlled()) {
        clear_quest_control_flag();
        return;
    }
    new TPlayerSoul(tl_06, get_entity_id());
}

TPlayerSoul::TPlayerSoul(TObject *parent, u16 id) : TPlayerParticleOwner(parent) {
    set_player_id(id);
    TObjPlayer *player = get_player();
    if (player != 0) {
        TParticleCtrl *value = create_particle_emitter(&player->body_center, 175);
        if (value != 0) {
            set_particle(value);
        } else {
            queue_destruction();
            return;
        }
    }
}

TPlayerSoul::~TPlayerSoul() {}

void TPlayerSoul::run_task() {
    TObjPlayer *player;
    TParticleCtrl *particle;
    Vec pos;
    player = get_player();
    if (player != NULL && player->test_action_mask(PLAYER_ACTION_MASK_DEATH) && is_current_area_item_enabled() &&
        player->is_on_current_floor()) {
        particle = get_particle();
        if (particle != 0) {
            player->get_anim_node_position(1, &pos);
            pos.y += 10.0f;
            particle->set_position(&pos);
        }
    } else {
        queue_destruction();
    }
}

void TObjPlayer::new_child_object(u16 player_id) {
    new TPlayerLevelFeedback(tl_07, player_id);
}

TPlayerLevelFeedback::TPlayerLevelFeedback(TObject *parent, u16 id) : TObject(parent) {
    TObjPlayer *player;
    TParticleCtrl *effect;
    player_id = id;
    timer = 10;
    player = get_player_by_client_id(player_id);
    if (player != NULL) {
        effect = spawn_particle_effect_with_flags(&player->body_center, 35, 0x10);
        if (effect != NULL)
            effect->set_owner_id(player_id);
    }
}

TPlayerLevelFeedback::~TPlayerLevelFeedback() {}

void TPlayerLevelFeedback::run_task() {
    s32 remaining;
    TObjPlayer *player;
    TParticleCtrl *emitter;
    remaining = timer - 1;
    timer = remaining;
    if (remaining < 0) {
        player = get_player_by_client_id(player_id);
        if (player != NULL) {
            emitter = spawn_particle_effect_with_flags(&player->body_center, 32, 0x10);
            if (emitter != NULL)
                emitter->set_owner_id(player_id);
        }
        queue_destruction();
    }
}

void TPlayerReadyCallback::run_task() {
    TObjPlayer *player = (TObjPlayer *)get_player_by_client_id(player_id);
    if (player != NULL && player->model_load_flags == 0) {
        void (*fn)(TObjPlayer *) = callback;
        if (fn != NULL) {
            fn(player);
        }
        queue_destruction();
    }
}

void *TPlyOnCreated::create(s32 client, int (*callback)(void *)) {
    return new TPlyOnCreated(client, callback);
}

TPlyOnCreated::TPlyOnCreated(s32 client, int (*callback)(void *)) : TObject(tl_06) {
    m_name = class_name;
    player_id = client;
    this->callback = callback;
}

void TPlyOnCreated::run_task() {
    TObjPlayer *player = get_player_by_client_id(player_id);
    if (player != NULL) {
        int (*fn)(void *) = callback;
        if (fn != NULL) {
            fn(player);
        }
        queue_destruction();
    }
}

void *TPlyOnCountOver::create(u16 player_id, s16 count, void (*callback)(TObjPlayer *)) {
    return new TPlyOnCountOver(player_id, count, callback);
}

TPlyOnCountOver::TPlyOnCountOver(u16 player_id, s16 count, void (*callback)(TObjPlayer *)) : TObject(tl_06) {
    m_name = class_name;
    this->player_id = player_id;
    this->count = count;
    this->callback = callback;
}

void TPlyOnCountOver::run_task() {
    TObjPlayer *player = get_player_by_client_id(player_id);
    if (player == NULL) {
        queue_destruction();
        return;
    }
    if (--count < 0) {
        void (*fn)(TObjPlayer *) = callback;
        if (fn != NULL) {
            fn(player);
        }
        queue_destruction();
    }
}

void clear_movement_history(MovementHistory *history) {
    s32 i;
    MovementHistoryEntry *entry;
    history->index = 0;
    entry = history->entries;
    for (i = 0; i < 16; i++) {
        entry->z = 0.0f;
        entry->x = 0.0f;
        entry++;
    }
}

void set_arrival_override_pos(u16 slot, s32 heading, const Vec *pos) {
    player_arrival_overrides[slot].active = 1;
    player_arrival_overrides[slot].heading = heading;
    VecCopy(&player_arrival_overrides[slot].pos, pos);
}

#pragma push
#pragma opt_common_subs off

void set_arrival_override_coords(u16 slot, s32 heading, f32 x, f32 y, f32 z) {
    s32 offset;
    ArrivalOverride *entry;
    offset = slot * sizeof(ArrivalOverride);
    ((ArrivalOverride *)((u8 *)player_arrival_overrides + offset))->active = 1;
    entry = (ArrivalOverride *)((u8 *)player_arrival_overrides + offset);
    entry->heading = heading;
    entry->pos.x = x;
    entry->pos.y = y;
    entry->pos.z = z;
}

#pragma pop

void PlayerRequirementStats::set(TObjPlayer *player, player_stats *base_stats, AttackParams *attack_stats,
                                 ActorParamBlock *resistance_stats) {
    s16 defense;

    atp = base_stats->stats.atp + attack_stats->get_atp_max();
    defense = base_stats->stats.dfp;
    dfp = defense + resistance_stats->value_1c;
    mst = base_stats->stats.mst;
    ata = 0.1f * (f32)(base_stats->stats.ata + attack_stats->get_ata());
    evp = base_stats->stats.evp + resistance_stats->values[0];
    lck = base_stats->stats.lck;
    resist[0] = resistance_stats->values[1];
    resist[1] = resistance_stats->values[2];
    resist[2] = resistance_stats->values[3];
    resist[3] = resistance_stats->values[4];
    resist[4] = resistance_stats->values[5];
}

void PlayerLevelStats::set(TObjPlayer *player, player_stats *base_stats, AttackParams *attack_stats,
                           ActorParamBlock *resistance_stats) {
    PlayerRequirementStats::set(player, base_stats, attack_stats, resistance_stats);
    hp_max = player->get_hpmax();
    tp_max = player->get_tpmax();
}

void PlayerLevelStats::calc_delta(PlayerLevelStats *after, PlayerLevelStats *delta) {
    delta->atp = after->atp - atp;
    delta->dfp = after->dfp - dfp;
    delta->mst = after->mst - mst;
    delta->ata = after->ata - ata;
    delta->evp = after->evp - evp;
    delta->lck = after->lck - lck;
    delta->hp_max = after->hp_max - hp_max;
    delta->tp_max = after->tp_max - tp_max;
}

void calc_marker_position(Vec *pos, TObjPlayer *player) {
    f32 proportions = player->get_stats()->proportions;
    pos->x = player->position.x;
    pos->y = __fmadds(1.2f, proportions, player->position.y);
    pos->z = player->position.z;
}

s32 TObjPlayer::decrement_clamp(s32 *value, s32 amount) {
    *value -= amount;
    if (*value < 0) {
        *value = 0;
        return 0;
    }
    return 1;
}

void BattleMusicState::update_music(TObjPlayer *player) {
    if (!is_quest_held()) {
        if (is_room_free_of_active_enemies(get_current_floor(), player->get_room())) {
            if (is_battle_music_requested()) {
                clear_battle_music_request();
                set_stop_timer(90);
                return;
            }
            if (tick_battle_music_timer() == 0) {
                stop_music();
            }
        } else if (!is_battle_music_requested()) {
            start_music();
        }
    }
}

s32 BattleMusicState::tick_battle_music_timer() {
    if (timer < 0) {
        return 1;
    }
    return --timer < 0 ? 0 : 1;
}

void BattleMusicState::start_music() {
    flags.set(1);
    set_target_id(MUSIC_MODE_BATTLE);
}

void BattleMusicState::stop_music() {
    flags.clear(1);
    set_stop_timer(-1);
    set_target_id(MUSIC_MODE_NORMAL);
}

void RenderMaterialState::reset_fade_color() {
    fade_color.a = 1.0f;
    fade_color.r = 1.0f;
    fade_color.g = 1.0f;
    fade_color.b = 1.0f;
}

void RenderMaterialState::save() {
    render_flags = model_render_flags;
    polygon_and_mask = chunk_polygon_flags_and_mask;
    polygon_or_mask = chunk_polygon_flags_or_mask;
    copy_argb(&color, &model_material_color);
}

void RenderMaterialState::restore() {
    set_model_render_flags(render_flags);
    set_chunk_material_override_pair(polygon_and_mask, polygon_or_mask);
    set_constant_material(&color);
}

void RenderMaterialState::reset_opacity() {
    fade_color.a = 1.0f;
}

void PlayerAppearFade::begin() {
    TObjPlayer *player;

    player = get_player_by_client_id(client_id);
    if ((player != NULL) && !is_fading()) {
        state = WAITING;
        player->deactivate_body_collision();
        delay = 4;
    }
}

#pragma push
#pragma opt_common_subs off

void PlayerAppearFade::update() {
    f32 alpha;
    TObjPlayer *player;
    player = get_player_by_client_id(client_id);
    if (player != NULL) {
        switch (state) {
        case SHOWN:
        default:
            break;
        case WAITING:
            if (player->is_inactive() && !player->is_invisible() && player->check_flag_400000() &&
                player->is_on_current_floor()) {
                if (--delay < 0) {
                    if (TCameraCtrl::get_mode() != 0) {
                        player->render_material_state.fade_color.a = 1.0f;
                        state = SHOWN;
                        return;
                    }
                    state = FADING_IN;
                    player->activate_body_collision();
                    if (!player->test_actor_flags(ACTOR_FLAG_DEAD)) {
                        TObjPlayer::spawn_appearance_effect((int)client_id);
                    }
                    player->render_material_state.fade_color.a = 0.0f;
                    player->refresh_equipment_slot();
                    return;
                }
            }
            break;
        case FADING_IN:
            alpha = player->render_material_state.fade_color.a;
            alpha += 0.1f;
            if (alpha >= 1.0f) {
                alpha = 1.0f;
                state = SHOWN;
                player->set_visible_flag();
                player->activate_body_collision();
            }
            player->render_material_state.fade_color.a = alpha;
            break;
        }
    }
}

#pragma pop

void PlayerDeathSink::update_offset() {
    offset = height * progress;
}

#pragma push
#pragma opt_common_subs off

void PlayerDeathSink::calc_height(TObjPlayer *player) {
    Vec node;
    player->get_anim_node_position(1, &node);
    height = (1.0f + player->position.y) - node.y;
    if (height > 3.0f) {
        height = 3.0f;
    }
    if (height < -4.0f) {
        height = -4.0f;
    }
}

#pragma pop

TForceOperate::TForceOperate(TObject *parent, u16 id) : TObject(parent) {
    m_name = class_name;
    player_ref.set_client_id(id);
}

void TForceOperate::run_task() {
    TObjPlayer *player;
    TObjCollidable *entity;

    if (player_ref.resolve() != 0) {
        player = player_ref.get_player();
        if (player->is_target_valid() && player->has_action_palette_entry()) {
            entity = find_entity_by_id(player->lock_on_cursor->selection.target.get_entity_id());
            if (entity != NULL) {
                entity->interact(player->get_entity_id());
                queue_destruction();
            }
        }
    }
}

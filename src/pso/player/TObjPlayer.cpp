#include "pso/player/PlayerClassStats.h"
#include "pso/map/Episode.h"
#include "pso/system/save/CardFileInfo.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/ui/city/TMedicalCenterMes.h"
#include "pso/object/TObjRoomId.h"
#include "pso/player/TPlyInventory.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/player/PlayerCharDataEntry.h"
#include "pso/player/InventoryItemList.h"
#include "pso/player/PlayerLevelTable.h"
#include "pso/player/PlayerState.h"
#include "pso/player/PlayerSyncRecord.h"
#include "pso/player/PlayerHoldPacket.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/EntityId.h"
#include "AngleUnits.h"
#include "pso/ui/window/TWindowReturnCity.h"
#include "pso/object/TActorLight.h"
#include "pso/player/LocalClientId.h"
#include "pso/player/TPlyOnCountOver.h"
#include <ginja/MatrixStack.h>
#include <ginja/ChunkMaterialState.h>

#include <ginja/ChunkModelDraw.h>
#include "pso/player/PlayerTaskEffects.h"
#include "types.h"
#include <stdlib.h>
#include "pso/system/data/FlagWord.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/system/PadRumble.h"
#include "pso/ui/hud/TLockOnCursor.h"
#include "pso/render/MaterialColorFade.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/render/render_util.h"
#include "pso/system/vector.h"
#include "pso/render/reflection.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/city/TShopJudgmentItemWindow.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowSubMag.h"
#include "pso/object/warp/TObjWarpBossMulti.h"
#include "pso/quest/challenge/TChallenge4PResult.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdRicoRing.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/effect/TEffGuard.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/player/TPlayerReadyCallback.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/system/scene/TScene.h"
#include "pso/object/container/TObjContainerBase.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/ActorFlags.h"

#include "pso/boss/barbaray/TBoss7Crawfish.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/ui/font/TFontSmallHelp.h"
#include "pso/player/PlayerActionPaletteState.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/task/TMainTask.h"
#include <stddef.h>
#include "pso/player/PlayerRequirementStats.h"
#include "pso/player/TPlyDispData.h"
#include "pso/item/TItemData.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/darkfalz/TBoss4Type3.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/effect/enemy/TObjEneHoldEffect.h"
#include "pso/item/TItem.h"
#include "pso/system/TDeathTintFade.h"
#include "pso/item/armor/TItemProShield.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/ui/charcreate/TCharaMaking.h"
#include "pso/ui/font/TFontSmallLobby.h"
#include "pso/ui/font/TFontPlayerStatusHelp.h"
#include "pso/network/TLobby.h"
#include "pso/ui/hud/TMainCursor.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/object/key/TOKeyMachine01.h"
#include "pso/object/trap/TOMineTrap.h"
#include "pso/technique/TTecLuker.h"
#include "pso/ui/window/TWindowActionPalette.h"
#include "pso/ui/window/TWindowCtrl.h"
#include <ginja/TextureState.h>
#include "pso/map/FloorArea.h"
#include "pso/map/CsnQuery.h"
#include "pso/object/base/CollisionBodySet.h"
#include "pso/object/trap/TOTrap.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/player/PhotonBlastGauge.h"
#include "pso/item/TItemList.h"
#include "pso/player/TPlyItem.h"
#include <ginja/AngleLookup.h>
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/object/warp/TObjAreaWarpQuest.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/player/TForceOperate.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerClassTechniques.h"
#include "pso/network/client_id.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/render/BlobShadow.h"
#include "pso/object/base/CollisionActorLookup.h"

#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixReflect.h>
#include "pso/render/model_render_state.h"
#include "pso/map/area/AreaScene.h"
#include "pso/math/ScratchVectors.h"
#include "pso/system/MainPhaseCheck.h"
#include "pso/system/MainPhaseState.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/player/TObjPlayerSet.h"
#include "pso/player/TPlayerBattleCtrl4P.h"
#include "pso/player/TPlyCharData.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/CameraCapture.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include <ginja/DebugFont.h>
#include "pso/player/TPlayerBattleCtrl.h"
#include "pso/player/TBattleMusicGainTask.h"
#include "pso/boss/dragon/TBoss1Dragon.h"
#include "pso/network/protocol/subcommand_validation.h"
#include "pso/network/protocol/subcommand_validation_player.h"
#include <ginja/MatrixVector.h>
#include "pso/player/PlayerTrapCounts.h"
#include "pso/npc/NpcPartnerControl.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/player/PlayerSubcommandHandlers.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/system/GameModeQueries.h"
#include "pso/player/Palettex.h"
#include "pso/player/TPlayerLobbyMarker.h"
#include "pso/player/MovementHistory.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/item/TItemTimerEvent.h"
#include "pso/player/LobbyPlayerActionProvider.h"
#include "pso/player/GamePlayerActionProvider.h"
#include "pso/player/TPlyPhotonChair.h"
#include "pso/player/TPlyDispConfig.h"
#include "pso/effect/particle/TPlyFollowParticleCtrl.h"
#include "pso/boss/olgaflow/Boss6PlayerSnapshots.h"
#include "pso/player/TObjEndingPlayer.h"
#include "pso/player/PhotonBlastRequests.h"
#include "pso/network/LobbyRuleSettings.h"
#include "pso/quest/BattleRules.h"
#include "pso/system/memory.h"
#include "pso/player/TPlayerFootStamp.h"
#include "pso/ui/window/TWindowSnapShot.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/player/TObjPlayerCreate.h"
#include "pso/object/TObjWaitEntryHairMoveSim.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/player/CountdownTimer.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "pso/item/Meseta.h"
#include "ArrayCount.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/ui/Language.h"
#include "pso/item/ItemType.h"
#include "pso/object/collision/TObjBgmColCtrl.h"
#include "pso/object/base/AttackKind.h"
#include "pso/object/base/ActorStatusFlags.h"

extern "C" {
TObjPlayerSet *find_player_arrival_set(TObjPlayer *player, s32 slot);
void init_from_sync_record_stub(TObjPlayer *player, PlayerSyncRecord *record);
}

PhotonBlastRegistry *TObjPlayer::shared_photon_blast_state;
s32 lobby_player_count;
int shared_count;
int shared_flag;
u32 town_npc_shared_resource;
s32 lbl_805D5D7C;
PlayerModelJointMatrices *TObjPlayer::shared_model_buffer;
PlayerJointMatrixSet *TObjPlayer::player_shared_buffer_base;
u32 shared_state_flags[2];
ArrivalOverride player_arrival_overrides[CLIENT_SLOT_COUNT];
TObjPlayer *player_slot_table[CLIENT_SLOT_COUNT];
LobbyRuleSettings lobby_rule_settings;
PlayerCharDataEntry TObjPlayer::char_data_array[CLIENT_SLOT_COUNT];

void init_player_shared() {
    TObjPlayer::alloc_shared_buffers();
    TLobby::set_player_count(0);
    TObjPlayer::set_shared_count(1);
    TObjPlayer::set_shared_flag(0);
    lbl_805D5D7C = 0;
    alloc_player_motion_directory();
    load_player_motion_data();
    copy_player_motion_directory();
    upload_player_motion_data();
    free_player_motion_archive();
    load_target_cursor_models();
    load_player_footstamp();
    reset_client_quest_slot_table();
    shared_state_flags[0] = 0;
}

void finalize_player_shared() {
    TLobby::set_player_count(0);
    TObjPlayer::set_shared_count(0);
    TObjPlayer::set_shared_flag(0);
    lbl_805D5D7C = 0;
    lobby_rule_settings.reset_settings_to_default();
    shared_state_flags[0] = 0;
    TLockOnCursor::free_cursor_resources();
    free_player_motion_directory();
    TPlayerFootStamp::free_instance();
    TObjPlayer::free_shared_data();
}

void TObjPlayer::alloc_shared_buffers() {
    if (shared_model_buffer == NULL) {
        shared_model_buffer = new PlayerModelJointMatrices[CLIENT_SLOT_COUNT];
    }
    if (player_shared_buffer_base == NULL) {
        player_shared_buffer_base = new PlayerJointMatrixSet[CLIENT_SLOT_COUNT];
    }
    if (shared_photon_blast_state == NULL) {
        shared_photon_blast_state = new PhotonBlastRegistry();
    }
}

void TObjPlayer::free_shared_data() {
    if (shared_photon_blast_state != NULL) {
        delete shared_photon_blast_state;
        shared_photon_blast_state = NULL;
    }
    if (player_shared_buffer_base != NULL) {
        delete[] player_shared_buffer_base;
        player_shared_buffer_base = NULL;
    }
    if (shared_model_buffer != NULL) {
        delete[] shared_model_buffer;
        shared_model_buffer = NULL;
    }
}

TObjPlayer *create_player_object(s32 slot, s32 role, TPlyCharData *record) {
    decode_created_player_inventory(record);
    return new TObjPlayer(tl_03, slot, role, record);
}

TObjPlayer *TObjPlayer::create_player_instance(s32 slot, PlayerCharDataEntry *player) {
    TObjPlayer *p;
    p = new TObjPlayer(tl_03, slot & 0xFFFF, player->get_role(), player->get_char_data());
    p->guild_card_tag.copy_from(player->get_lobby_header());
    p->reset_motion_fields();
    return p;
}

TObjPlayer *TObjPlayer::create(u32 slot, PlayerCharDataEntry *entry) {
    TObjPlayer *created;

    created = new TObjPlayer(tl_03, slot & 0xFFFF, entry->get_role(), entry->get_char_data());
    created->guild_card_tag.copy_from(entry->get_lobby_header());
    return created;
}

TObjPlayer *create_remote_player_object(PlayerSyncRecord *record) {
    decode_remote_player_inventory(record);
    return new TObjPlayer(tl_03, record);
}

void TObjPlayer::refresh_player_lobby_headers() {
    s32 client;
    TObjPlayer *player;
    PlayerCharDataEntry *entry;
    client = 0;
    entry = char_data_array;
    do {
        entry->clear();
        player = get_player_by_client_id(client);
        if (player != NULL) {
            if (player->is_locally_controlled()) {
                entry->copy_from_player(player);
            }
            delete player;
        }
        client++;
        entry++;
    } while (client < CLIENT_SLOT_COUNT);
}

void TObjPlayer::create_active_players() {
    s32 slot;
    PlayerCharDataEntry *entry;
    slot = 0;
    entry = char_data_array;
    do {
        if (entry->has_character()) {
            create(slot & 0xFFFF, entry);
        }
        slot++;
        entry++;
    } while (slot < CLIENT_SLOT_COUNT);
}

// C linkage: TObjPlayer_801BC194.cpp declares it unmangled.
extern "C" TObjPlayerSet *find_player_arrival_set(TObjPlayer *player, s32 slot) {
    TObjPlayerSet *set;
    s32 side;

    side = player->get_entrance_id();
    if (side != -1) {
        player->reset_entrance_id();
    } else {
        switch (select_area_entrance(&floor_transition_state)) {
        case 0:
            side = 1;
            break;
        case 1:
        case 2:
            side = 0;
            break;
        case 4:
        default:
            side = 1;
            break;
        }
    }
    for (set = (TObjPlayerSet *)tl_06->m_down; set != NULL; set = (TObjPlayerSet *)set->m_next) {
        if (set->check_value_equals(TObjPlayerSet::class_name) && slot == (s32)set->scale.x &&
            set->set_params[0] == side) {
            return set;
        }
    }
    return NULL;
}

TObjPlayer::TObjPlayer(TObject *parent, s32 slot, s32 role, TPlyCharData *record) : TObjChara(parent) {
    m_name = TObjPlayer_name;
    this->init_action_provider();
    this->entity_id = slot;
    this->setup_control_role(role);
    update_body_parts(&record->m_disp_part2);
    set_hp_bonus(record->m_inventory.m_hp_materials_used);
    set_tp_bonus(record->m_inventory.m_tp_materials_used);
    this->set_power_materials_used(record->get_power_materials_used());
    this->set_mind_materials_used(record->get_mind_materials_used());
    this->set_evade_materials_used(record->get_evade_materials_used());
    this->set_def_materials_used(record->get_def_materials_used());
    this->set_luck_materials_used(record->get_luck_materials_used());
    this->init_player_data(&record->m_stats);
    this->create_lockon_cursor();
    this->init_model_and_idle_pose();
    this->init_control_mode(role);
    init_saved_technique_caps(record);
    init_player_substructs(reinterpret_cast<u8 *>(&record->m_config));
    this->load_character_state(record);
    this->update_if_active();
    assign_owner_ids();
    this->setup_fresh_player_state(record);
    this->load_pending_actions(record);
    TObjPlayer::set_com_card_window(this->get_entity_id());
}

TObjPlayer::TObjPlayer(TObject *parent, PlayerSyncRecord *record) : TObjChara(parent) {
    this->m_name = TObjPlayer_name;
    this->init_from_data(record);
    this->setup_control_role(PLAYER_CONTROL_ROLE_REMOTE);
    init_body_parts(&record->visual);
    this->load_char_data(record);
    this->update_position(record);
    clear_lock_on_cursor(record);
    init_model_buffer_and_actions(record);
    init_remote_pad_binding(record);
    init_session_technique_caps(record);
    this->init_from_source(record);
    init_session_area_sync(record);
    init_battle(record);
    init_from_sync_record_stub(this, record);
    this->init_class_flags(record);
    load_pending_actions_from_sync_record((u8 *)record);
    this->hp = record->current_hp;
}

TObjPlayer::TObjPlayer(TObject *parent, EndingPlayerRecord *src) : TObjChara(parent) {
    this->m_name = TObjPlayer_name;
    this->init_action_provider();
    this->entity_id = 0;
    this->setup_control_role(PLAYER_CONTROL_ROLE_FIXED_POSE);
    this->update_body_parts(src);
    this->init_player_data(&src->stats);
    this->init_data_table_ptr();
}

TObjPlayer::~TObjPlayer() {
    release_child_object();
    free_chara_making();
    destroy_child();
    release_pad_binding();
    release_char_data();
    release_area_sync();
    release_technique_caps();
    destroy_owned_object();
    release_motion();
    release_area_placement();
    release_lock_on_cursor();
    release_action_palettes();
    release_pending_action();
    unregister();
}

void TObjPlayer::update_body_parts(void *visual) {
    copy_player_visual_record((disp_data_part2 *)&appearance, (disp_data_part2 *)visual);
    this->model_load_flags = 255;
    update_body_parts();
    create_hair_move_sim(this);
}

void TObjPlayer::free_chara_making() {
    restore_boss6_player_snapshot(this);
    free_loaded_buffers();
}

void TObjPlayer::reset_body_parts() {}

void TObjPlayer::init_body_parts(void *visual) {
    update_body_parts(visual);
}

void TObjPlayer::init_model_and_idle_pose() {
    joint_matrices = shared_model_buffer[get_entity_id()];
    select_class_action_provider();
    load_action_motions(get_entity_id());
    init_idle_animation();
    draw();
}

void TObjPlayer::release_motion() {}

void TObjPlayer::update_input_and_draw() {
    if (!is_current_area_item_enabled()) {
        set_action_provider_variant(default_action_provider_variant());
    }
    init_idle_animation();
    draw();
    update_action_animation();
}

void TObjPlayer::init_model_buffer_and_actions(void *data) {
    joint_matrices = shared_model_buffer[get_entity_id()];
    select_class_action_provider();
    action_provider->load_motions(get_entity_id());
    init_idle_animation();
    update_input_and_draw();
}

void TObjPlayer::init_idle_animation() {
    init_motion(
        const_cast<TObjMotionAction *>(action_provider->get_motion_actions(has_valid_handle(), get_handle_value())),
        action_provider->get_current_motion_list(), get_idle_animation());
}

void TObjPlayer::apply_motion_entry() {
    TObjMotionAction *a;
    set_action_table(
        const_cast<TObjMotionAction *>(action_provider->get_motion_actions(has_valid_handle(), get_handle_value())));
    set_action_motion(requested_action);
    a = get_anim_entry(requested_action);
    play_speed = a->speed;
    play_mode = a->mode;
    frame_count = current_motion->nbFrame;
    motion_flags &= ~MOTION_BLENDING;
    action_flags = a->flags;
    if (action_flags & ACTION_INTERPOLATE) {
        set_motion_interpolation_flag();
    }
    if (frame >= frame_count) {
        frame = player_zero;
    }
}

void TObjPlayer::update_action_animation() {
    if (!this->obj_isState2_324()) {
        this->send_current_position();
        return;
    }
    if (is_on_current_floor()) {
        this->clear_state_flags(4);
        if (this->test_actor_flags(ACTOR_FLAG_DEAD)) {
            run_action_state_phase(PLAYER_ACTION_DEATH, PLAYER_ACTION_PHASE_ENTER);
            if (death_flags.test_flags_any(1)) {
                this->requested_action = this->get_action_animation();
            } else {
                this->restart_death_pose();
            }
            death_sink.set_progress(player_one);
            this->revive_or_spawn_marker();
            return;
        }
        if (TFontSmallLobby::is_current_area_lobby() && is_mounted()) {
            run_action_state_phase(PLAYER_ACTION_LOBBY_CHAIR, PLAYER_ACTION_PHASE_ENTER);
            return;
        }
        run_action_state_phase(PLAYER_ACTION_IDLE, PLAYER_ACTION_PHASE_ENTER);
    }
}

void TObjPlayer::load_character_state(TPlyCharData *record) {
    u8 count;
    TPlyInventoryItem *records;

    count = record->m_inventory.m_num_items;
    records = record->m_inventory.get_items();
    create_inventory();
    set_action_provider_variant((s16)default_action_provider_variant());
    if (!obj_isState2_324() || !TFontSmallLobby::is_current_area_lobby()) {
        if (!(shared_state_flags[0] & 1)) {
            assign_inventory_item_ids(this, records, count);
        }
        bind_saved_inventory_equipment(this, records, count);
    }
    this->item_node_matrices = player_shared_buffer_base[get_entity_id()];
}

void TObjPlayer::destroy_child() {
    if (inventory_objects != NULL) {
        ((TObject *)inventory_objects)->queue_destruction();
    }
}

void TObjPlayer::update_recobox() {
    if (is_current_area_item_enabled()) {
        clear_flag_20000();
        return;
    }
    set_flag_20000();
}

void TObjPlayer::init_from_source(PlayerSyncRecord *record) {
    inventory_objects = NULL;
    create_inventory();
    set_action_provider_variant(default_action_provider_variant());
    bind_saved_inventory_equipment(this, record->inventory.items, record->inventory.count);
    item_node_matrices = player_shared_buffer_base[get_entity_id()];
}

void TObjPlayer::init_data_table_ptr() {
    create_inventory();
    set_action_provider_variant(default_action_provider_variant());
    item_node_matrices = player_shared_buffer_base[get_entity_id()];
}

void TObjPlayer::init_control_mode(s32 role) {
    if (this->is_locally_controlled()) {
        controller_port = role & 3;
        pad_binding.init(get_entity_id(), controller_port);
        return;
    }
    pad_binding.set_controller(NULL);
}

void TObjPlayer::release_pad_binding() {}

void TObjPlayer::reset_pad_binding() {}

void TObjPlayer::init_remote_pad_binding(PlayerSyncRecord *record) {
    pad_binding.set_controller(NULL);
}

void TObjPlayer::init_player_data(player_stats *src) {
    f32 proportions;
    f32 tp_factor;

    proportions = base_stats.proportions;
    base_stats = *src;
    base_stats.proportions = proportions;
    stat_block = &base_stats;
    apply_input_mode();
    set_move_mode_from_class_flags();
    init_trait_flags();
    attack_stats = *get_class_attack_template(this);
    resistance_stats = *get_class_defense_template(this);
    tp_factor = get_tp_class_factor();
    recalc_combat_stats(stat_block, &attack_stats, &resistance_stats, get_class_hp_factor(), tp_factor);
    bodies->offset.y = player_half * stat_block->proportions;
}

void TObjPlayer::release_char_data() {}

int TObjPlayer::can_cast_technique() {
    return check_technique_castable();
}

void TObjPlayer::load_char_data(PlayerSyncRecord *record) {
    set_hp_bonus(record->hp_material_bonus);
    set_tp_bonus(record->tp_material_bonus);
    set_power_materials_used(record->get_power_materials_used());
    set_mind_materials_used(record->get_mind_materials_used());
    set_evade_materials_used(record->get_evade_materials_used());
    set_def_materials_used(record->get_def_materials_used());
    set_luck_materials_used(record->get_luck_materials_used());
    init_player_data(&record->stats);
    hp = record->current_hp;
    resend_status_effects();
}

void TObjPlayer::update_if_active() {
    if (is_script_controlled()) {
        sync_current_area();
        sync_current_floor();
    }
}

void TObjPlayer::release_area_sync() {}

void TObjPlayer::update_state() {
    if (obj_isState2_324()) {
        clear_flag_400000();
    } else {
        sync_current_area();
        sync_current_floor();
    }
    if (TObjPlayer::is_online() && is_local_or_split_screen()) {
        apply_state_transform();
    }
}

void TObjPlayer::init_session_area_sync(void *record) {}

// A saved character's technique levels.
void TObjPlayer::init_saved_technique_caps(TPlyCharData *record) {
    s32 i;

    photon_blast_gauge.set_client_id(get_entity_id());
    init_class_technique_caps(&technique_state, get_class_index());
    technique_state.copy_all_technique_entries(29);
    i = 0;
    do {
        set_technique_level_clamped(this, record->get_technique_level(i) + record->get_record_byte_at(i), i);
        i += 1;
    } while (i < 19);
}

void TObjPlayer::release_technique_caps() {}

void TObjPlayer::reset_technique_caps() {}

// A remote player's technique levels (with their bonus) and status effects.
void TObjPlayer::init_session_technique_caps(PlayerSyncRecord *record) {
    s32 i;

    photon_blast_gauge.set_client_id(get_entity_id());
    init_class_technique_caps(&technique_state, get_class_index());
    technique_state.copy_all_technique_entries(29);
    for (i = 0; i < 19; i++) {
        set_technique_level_clamped(this, record->technique_levels[i] + record->inventory.items[i].m_present[2], i);
    }
    for (i = 0; i < ARRAY_COUNT(status_effects); i++) {
        status_effects[i] = record->status_effects[i];
    }
}

void TObjPlayer::assign_owner_ids() {
    appear_fade.set_client_id(get_entity_id());
    follow_particles.set_owner(this);
    chair_seat.set_owner_id(get_entity_id());
}

void TObjPlayer::destroy_owned_object() {
    if (death_fade != NULL) {
        death_fade->queue_destruction();
        death_fade = NULL;
    }
}

void TObjPlayer::reset_area_entry_state() {
    follow_particles.create_hand_particles(this);
    appear_fade.begin();
    if (this->is_locally_controlled()) {
        TObjPlayer::for_each_player_slot(update_photon_chair);
    }
}

void TObjPlayer::init_battle(void *record) {
    assign_owner_ids();
    ::set_flag_400000(this);
    appear_fade.begin();
}

void TObjPlayer::init_action_provider() {
    if (get_player_action_provider_selector() == 1) {
        action_provider = new GamePlayerActionProvider;
    } else if (get_player_action_provider_selector() == 0) {
        action_provider = new LobbyPlayerActionProvider;
    }
    pad_33b = 0;
    battle_mode = 0;
    class_flag_1 = 0;
    mag_level = 0;
    action_state = 0;
    return_city_window = NULL;
    regen_timer = 0;
    reset_entrance_id();
    unit_scale.reset();
    frame_timer = player_zero;
    state_flags = 0;
    set_input_mode(CLASS_TYPE_HUNTER);
    set_move_mode(RACE_HUMAN);
    lobby_animation = -1;
    lobby_animation_frame = player_zero;
    set_return_destination(PLAYER_RETURN_MEDICAL_CENTER);
    controller_input = NULL;
    inventory_objects = NULL;
    lock_on_cursor = NULL;
    joint_matrices = NULL;
    item_node_matrices = NULL;
    set_floor_index(15);
    set_floor(15);
    lobby_label = NULL;
    lobby_marker = NULL;
    record_flags_hi = 0;
    controller_port = 0;
    reset_state();
    ::set_flag_400000(this);
    if (TObjPlayer::get_player_count() == 1) {
        pk_state.enable();
    }
}

void TObjPlayer::release_child_object() {
    delete action_provider;
}

// The init_* / release_* steps the TObjPlayer constructors and destructor run
// for each part of the player.

void TObjPlayer::reset_state() {
    death_flags.clear(2);
    battle_music.reset();
    protection.reset_type();
    attack_state.reset();
    movement_hold.reset();
    render_material_state.reset_fade_color();
    death_fade = NULL;
    action_palette_state.init_tag();
    freeze_escape_step = 0;
    clear_state_flags(0x283);
    pad_3f4 = 0;
    target_heading = 0;
    pad_3ec = 0;
    move_target.z = player_zero;
    move_target.y = player_zero;
    move_target.x = player_zero;
    velocity.z = player_zero;
    velocity.y = player_zero;
    velocity.x = player_zero;
    death_sink.reset();
}

void TObjPlayer::init_from_data(PlayerSyncRecord *record) {
    init_action_provider();
    entity_id = record->client_id;
    alt_room = record->room_id;
    actorFlags = record->game_flags;
    copy_xyz(&rotation, record->angle);
    mode = record->phase;
    hp = record->current_hp;
    guild_card_tag.copy_from(&record->guild_card_tag);
    pk_state = record->pk_state;
    telepipe = record->telepipe;
    death_flags = record->death_flags;
    movement_hold = record->hold_state;
    set_floor_index(record->area);
    set_floor(record->floor);
    state_flags = record->player_flags;
    set_language(record->language);
}

void TObjPlayer::release_area_placement() {}

s32 TObjPlayer::has_active_camera_event() {
    if (get_episode() == EPISODE_1) {
        if (!TObjPlayer::is_in_quest() && (get_story_flag_in_bank(DIFFICULTY_NORMAL, 0xB) == 0) &&
            (get_story_flag_in_bank(DIFFICULTY_HARD, 0xB) == 0) &&
            (get_story_flag_in_bank(DIFFICULTY_VERY_HARD, 0xB) == 0) &&
            (get_story_flag_in_bank(DIFFICULTY_ULTIMATE, 0xB) == 0)) {
            return 0;
        }
    } else if ((get_episode() == EPISODE_2) && !TObjPlayer::is_in_quest() &&
               (get_story_flag_in_bank(DIFFICULTY_NORMAL, 0x5B) == 0) &&
               (get_story_flag_in_bank(DIFFICULTY_HARD, 0x5B) == 0) &&
               (get_story_flag_in_bank(DIFFICULTY_VERY_HARD, 0x5B) == 0) &&
               (get_story_flag_in_bank(DIFFICULTY_ULTIMATE, 0x5B) == 0)) {
        return 0;
    }
    return 1;
}

void TObjPlayer::place_on_area_entry() {
    const Vec *p;
    ArrivalOverride *e;
    TObjPlayerSet *other;

    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME && !TObjPlayer::is_multi_view() && this->is_locally_controlled() &&
        !this->has_active_camera_event() && !this->check_flag(0x100000) && TObjPlayer::is_in_city()) {
        this->set_state_flags(0x100000);
        this->set_position_from(this->get_offline_city_arrival_position());
        this->rotation.y = get_offline_city_arrival_yaw();
        send_impose_hold(this, 30);
        TObjPlayer::set_camera_mode(BGM_ZONE_SOUTOKU);
        new TForceOperate(tl_02, get_entity_id());
    } else if (!this->obj_isState2_324()) {
        p = consume_telepipe_arrival(get_entity_id(), &this->rotation.y);
        if (p != NULL) {
            this->set_position_from(p);
        } else {
            e = &player_arrival_overrides[get_entity_id()];
            if (!this->obj_isState2_324() && e->get_active() == 1) {
                e->set_active(0);
                this->rotation.y = e->get_heading();
                this->set_position_from(e->get_pos());
            } else {
                other = find_player_arrival_set(this, get_entity_id());
                if (other != NULL) {
                    this->set_position_from(&other->position);
                    this->rotation.y = other->rotation.y;
                } else {
                    this->set_position(player_zero, player_zero, player_zero);
                }
            }
        }
    }
    this->save_previous_position();
    this->calc_attach_pos();
    calc_marker_position(&this->marker_position, this);
    this->set_position_history_entry(0, this->position.x, this->position.z);
    clear_movement_history(&this->movement_history);
    if (TObjPlayer::is_multi_view()) {
        reset_cameras_to_actor(this, 0);
    } else if (this->is_local_or_split_screen()) {
        TObjPlayer *player;
        if (!this->is_locally_controlled() && (player = get_player_by_client_id(local_client_id)) != NULL) {
            reset_cameras_to_actor(player, 0);
        } else {
            reset_cameras_to_actor(this, 0);
        }
    }
}

extern "C" {
bool is_trap_stock_empty(TObjPlayer *player, s32 kind);
void calc_move_velocity(const Vec *direction, Vec *out, f32 speed);
void send_6x28_feed_mag(TObjChara *chara, s32 mag_id, s32 fed_item_id);
}

extern const f32 player_front_distance;
extern const char status_line_break[];
extern f32 player_angle_per_degree;
extern f32 player_degrees_per_turn;
extern f32 player_rand_unit;
extern const f32 player_stick_deadzone;
extern const f32 player_velocity_epsilon;
extern const f32 player_velocity_neg_epsilon;
extern const f32 player_body_radius;
extern const f32 player_wall_probe_margin;
extern const f32 player_wall_facing_limit;
extern const f32 player_lock_range_sq;
extern const f32 player_lock_release_range_sq;
extern const f32 player_shadow_lift;
extern const f32 player_view_detail_near;
extern const f32 player_view_detail_far;
extern const f32 player_shadow_range;
const char *TObjPlayer_name = "TObjPlayer";

s16 item_equip_attach_equip_flag_table[10] = { 0x3E, 0x3F, 0x18, 0x24, 0x32, 0x23, 0x30, 0x0A, 0x13, 0x00 };

// The level-up light colour and direction (spawn_level_change_feedback).
extern const f32 player_feedback_light_dir_y;
extern const f32 player_feedback_light_green;
extern const f32 player_feedback_light_blue;
extern const f32 player_feedback_light_step;

extern const f32 player_rand_pick_limit;

void TObjPlayer::update_position(PlayerSyncRecord *record) {
    set_position_from(&record->position);
    save_previous_position();
    calc_attach_pos();
    set_position_history_entry(0, position.x, position.z);
}

void TObjPlayer::send_selected_spawn_position(u16 id) {
    G_SetPosition_6x3F m;
    s32 found;
    TObjPlayerSet *o;
    found = 0;
    for (o = (TObjPlayerSet *)tl_06->m_down; o != NULL; o = (TObjPlayerSet *)o->m_next) {
        if (o->check_value_equals(TObjPlayerSet::class_name) && o->set_params[0] == 0 && (s32)o->scale.x == id) {
            found = 1;
            break;
        }
    }
    if (found != 0 && (this == NULL || !this->obj_isState2_324())) {
        m.init();
        m.header.client_id = get_entity_id();
        m.angle = o->rotation.y;
        VecCopy((Vec *)&m.pos, &o->position);
        m.send();
    }
}

RespawnCandidate::RespawnCandidate() {
    slot = 0xFFFF;
    set = NULL;
}

void TObjPlayer::send_respawn_position() {
    RespawnCandidate list[13];
    G_TeleportPlayer_6x24 cmd;
    Vec pos;
    s32 count;
    s32 i;
    s32 ok;
    TObjPlayerSet *obj;
    RespawnCandidate *c;
    s32 area;
    TObjPlayerSet *pick;

    c = list;
    count = 0;
    for (obj = (TObjPlayerSet *)tl_06->m_down; obj != NULL; obj = (TObjPlayerSet *)obj->m_next) {
        if (obj->check_value_equals(TObjPlayerSet::class_name) && obj->set_params[0] == 0) {
            f32 range = player_lock_range_sq;
            ok = 1;
            for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
                if (i != (u16)this->get_entity_id()) {
                    TObjPlayer *p = get_player_by_client_id(i);
                    if (p != NULL && horizontal_distance_squared(&obj->position, &p->position) < range) {
                        ok = 0;
                        break;
                    }
                }
            }
            if (ok != 0) {
                count++;
                c->slot = obj->scale.x;
                c->set = obj;
                c++;
            }
        }
        if (count > 4) {
            break;
        }
    }
    cmd.init();
    pick = list[(s32)((f32)count * (player_rand_pick_limit * (player_rand_unit * (f32)rand())))].set;
    if (pick == NULL || count == 0) {
        area = this->rotation.y;
        VecCopy(&pos, &this->position);
    } else {
        area = pick->rotation.y;
        VecCopy(&pos, &pick->position);
    }
    if (this == NULL || !((TObjChara *)this)->obj_isState2_324()) {
        cmd.header.client_id = this->get_entity_id();
        cmd.angle_y = area;
        VecCopy((Vec *)&cmd.pos, &pos);
        cmd.send();
    }
}

void TObjPlayer::init_collision_body() {
    this->collision_body.offset.x = player_zero;
    this->collision_body.offset.y = player_zero;
    this->collision_body.offset.z = player_zero;
    this->collision_body.radius = player_body_radius;
    this->collision_body.half_width = player_body_radius;
    this->collision_body.shape = COLLISION_SHAPE_SPHERE;
    switch (this->control_state) {
    case CONTROL_STATE_LOCAL:
    case CONTROL_STATE_REMOTE:
        if (!this->pk_state.is_enabled()) {
            this->collision_body.flags =
                COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_PLAYER;
        } else {
            this->collision_body.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_PLAYER;
        }
        break;
    case CONTROL_STATE_LOCAL_NPC:
        if (!this->pk_state.is_enabled()) {
            this->collision_body.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER |
                                         COLLISION_BODY_IGNORE_OBJECT | COLLISION_BODY_PLAYER | COLLISION_BODY_NPC;
        } else {
            this->collision_body.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_OBJECT |
                                         COLLISION_BODY_PLAYER | COLLISION_BODY_NPC;
        }
        break;
    case CONTROL_STATE_SCRIPT:
        this->collision_body.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_OBJECT |
                                     COLLISION_BODY_PLAYER | COLLISION_BODY_NPC | COLLISION_BODY_OBJECT;
        break;
    }
    this->collision_body.center.x = this->position.x;
    this->collision_body.center.y = this->position.y;
    this->collision_body.center.z = this->position.z;
    this->collision_body.defense = player_zero;
    this->set_collision_body(&this->collision_body);
}

void TObjPlayer::clear_links() {
    this->clear_collision_bodies();
}

void TObjPlayer::create_lockon_cursor() {
    if (is_multi_view()) {
        if (this->lock_on_cursor == NULL) {
            this->lock_on_cursor = new TLockOnCursor(this, this->get_entity_id());
        }
    } else if ((this->is_locally_controlled() || obj_isState3_324()) && (this->lock_on_cursor == NULL)) {
        this->lock_on_cursor = new TLockOnCursor(this, this->get_entity_id());
    }
}

void TObjPlayer::release_lock_on_cursor() {}

void TObjPlayer::update_lock_on_cursor() {
    TLockOnCursor *m = this->lock_on_cursor;
    if (m)
        m->reset_and_spawn_cursors();
}

void TObjPlayer::clear_lock_on_cursor(void *data) {
    this->lock_on_cursor = NULL;
}

void TObjPlayer::init_action_palette_defaults() {
    set_action_palette_entry(0, 0, ACTION_PALETTE_SLOT_TARGET, ACTION_PALETTE_MODE_INTERACT, 0);
    set_action_palette_entry(0, 1, ACTION_PALETTE_SLOT_TARGET, ACTION_PALETTE_MODE_INTERACT, 0);
}

void TObjPlayer::init_player_substructs(u8 *data) {
    action_palettes = *(TPlyDispConfig *)data;
    init_action_palette_defaults();
}

void TObjPlayer::release_action_palettes() {}

void TObjPlayer::reset_action_input() {
    enable_action_input();
}

extern "C" {

void init_from_sync_record_stub(TObjPlayer *player, PlayerSyncRecord *record) {}
}

void TObjPlayer::setup_fresh_player_state(TPlyCharData *char_data) {
    this->hp = (s16)this->hpmax;
    this->tp = (s16)this->tpmax;
    if (this->obj_isState2_324() && !TFontSmallLobby::is_current_area_lobby() && !TObjPlayer::is_in_quest()) {
        deactivate_body_collision();
    }
    if (this->is_android()) {
        this->set_flag_10000();
    }
    if (is_alive_and_ready()) {
        refill_traps();
    }
    this->set_language(char_data->m_inventory.m_language);
    scale_state.set_actor_id(this->get_entity_id());
    this->disable_drop_weapon_on_death();
    this->mag_level = char_data->get_class_flag_0();
    this->class_flag_1 = char_data->get_class_flag_1();
    this->battle_mode = char_data->get_class_flag_2();
}

void TObjPlayer::restore_state_on_area_entry() {
    TFontPlayerStatusHelp *lobby_font;
    TItem *equipped_weapon;
    if (is_current_area_item_enabled()) {
        equipped_weapon = get_equipped_weapon();
        if (equipped_weapon != 0) {
            this->set_action_provider_variant(equipped_weapon->get_motion_type());
        }
    }
    if (this->is_locally_controlled() && !TFontSmallLobby::is_current_area_lobby()) {
        if (!is_current_area_item_enabled()) {
            this->photon_blast_gauge.clear_charge();
        }
        this->photon_blast_gauge.reinit_photon_blast_gauge();
        this->photon_blast_gauge.update_if_ready();
        TObjPlayer::update_photon_blast_state();
    }
    if (TFontSmallLobby::is_current_area_lobby()) {
        lobby_font = this->lobby_label;
        if ((lobby_font != NULL) && lobby_font->check_value_equals(TFontSmallLobby_class_name)) {
            this->lobby_label->queue_destruction();
        }
        this->lobby_label = TFontSmallLobby::create(this->get_entity_id() & 0xFFFFu);
    }
    obj_clear_flag30_20000(this);
    if (this->is_locally_controlled()) {
        if (is_stealth_suit_active()) {
            send_disable_stealth_suit_effect();
        }
        if (scale_state.is_scaled()) {
            scale_state.request_size_restore();
        }
    }
    technique_state.enable_techniques();
    reset_client_quest_slot_table();
}

void TObjPlayer::init_class_flags(PlayerSyncRecord *record) {
    this->mag_level = record->get_class_flag_0();
    this->class_flag_1 = record->get_class_flag_1();
    this->battle_mode = record->get_class_flag_2();
}

void TObjPlayer::load_pending_actions(TPlyCharData *record) {
    s32 bits = record->unpack_u32_lo();
    pending_actions.set_bits(bits);
    record_flags_hi = record->unpack_u32_hi();
}

void TObjPlayer::release_pending_action() {}

void TObjPlayer::reset_pending_action() {}

void TObjPlayer::load_pending_actions_from_sync_record(u8 *record) {
    u32 state = record[0x143] | (record[0x15F] << 8);
    state |= (record[0x17B] << 16) & 0xFF0000;
    state |= record[0x197] << 24;
    pending_actions.set_bits(state);
}

void TObjPlayer::reset_motion_fields() {
    player_return_destination destination;
    TObjBase::reset_motion_fields();
    this->TObjCollidable::reset_motion_fields();
    this->TObjMotion::reset_motion_fields();
    this->TObjChara::reset_motion_fields();
    this->reset_state();
    reset_body_parts();
    this->place_on_area_entry();
    this->update_input_and_draw();
    reset_pad_binding();
    this->can_cast_technique();
    update_recobox();
    this->update_state();
    reset_technique_caps();
    this->reset_area_entry_state();
    this->update_lock_on_cursor();
    reset_action_input();
    this->restore_state_on_area_entry();
    reset_pending_action();
    if (this->is_locally_controlled() && TObjPlayer::is_in_city() && !this->check_flag(0x800) &&
        (this->test_actor_flags(ACTOR_FLAG_DEAD) || (this->get_actor_hp() <= 0))) {
        this->clear_actor_flags((u32)ACTOR_FLAG_DEAD);
        if (TObjPlayer::is_in_quest()) {
            send_use_medical_center();
        } else {
            if (!is_multi_view()) {
                this->set_meseta(0);
            }
            send_6x24_teleport_player(this->get_entity_id(), (const Vec *)this->get_hospital_position(),
                                      this->get_hospital_yaw());
            this->set_state_flags(0x800);
            this->set_return_destination(PLAYER_RETURN_MEDICAL_CENTER);
        }
    }
    if (this->is_locally_controlled() && this->check_flag(0x800)) {
        this->clear_state_flags(0x800);
        TWindowCtrl::enable_client_main_menu(this->get_entity_id());
        send_impose_hold(this, 15);
        this->send_current_position();
        send_use_medical_center();
        send_medical_center_revive_all_players();
        if (this->is_alive_and_ready()) {
            this->refill_traps();
        }
        destination = this->get_return_destination();
        switch (destination) {
        case 2:
            break;
        case PLAYER_RETURN_MEDICAL_CENTER:
            TObjPlayer::set_camera_mode(BGM_ZONE_MEDICAL);
            this->play_heal_effect();
            this->set_meseta(0);
            new TMedicalCenterMes(tl_05, this);
            break;
        case PLAYER_RETURN_HUNTERS_GUILD:
            TObjPlayer::set_camera_mode(BGM_ZONE_GUILD);
            break;
        }
        this->set_return_destination(PLAYER_RETURN_MEDICAL_CENTER);
    }
}

s32 TObjPlayer::setup_control_role(s32 role) {
    this->set_control_role(role);
    if (role < PLAYER_CONTROL_ROLE_REMOTE) {
        this->control_state = CONTROL_STATE_LOCAL;
    } else if (role == PLAYER_CONTROL_ROLE_REMOTE) {
        this->control_state = CONTROL_STATE_REMOTE;
    } else if (role == PLAYER_CONTROL_ROLE_LOCAL_NPC) {
        this->control_state = CONTROL_STATE_LOCAL_NPC;
    } else if (role == PLAYER_CONTROL_ROLE_SCRIPT) {
        this->control_state = CONTROL_STATE_SCRIPT;
    } else if (role == PLAYER_CONTROL_ROLE_FIXED_POSE) {
        this->control_state = CONTROL_STATE_FIXED_POSE;
    } else {
        return 0;
    }
    this->actorFlags |= ACTOR_FLAG_PLAYER;
    init_collision_body();
    return register_player_slot() != 1 ? 1 : 0;
}

void TObjPlayer::unregister() {
    clear_links();
    this->unregister_sub();
    player_slot_table[(u16)this->get_entity_id()] = NULL;
}

void TObjPlayer::run_task() {
    handle_state2_transitions();
    update_subsystems();
    update_position_history();
    update_status_effects();
    run_action_state_phase(mode, PLAYER_ACTION_PHASE_UPDATE);
    advance_animation();
    calc_attach_pos();
    copy_position();
    calc_marker_position(&marker_position, this);
    if (test_actor_flags(ACTOR_FLAG_DEAD)) {
        refresh_collision_body_centers();
    } else if (!pk_state.is_enabled()) {
        switch (control_state) {
        case CONTROL_STATE_LOCAL:
            refresh_collision_body_centers();
            check_enemy_body_collisions(this);
            update_enemy_collision_flags();
            break;
        case CONTROL_STATE_SCRIPT:
        case CONTROL_STATE_REMOTE:
            refresh_collision_body_centers();
            break;
        case CONTROL_STATE_LOCAL_NPC:
            refresh_collision_body_centers();
            check_enemy_body_collisions(this);
            update_enemy_collision_flags();
            break;
        }
    } else {
        switch (control_state) {
        case CONTROL_STATE_LOCAL_NPC:
        case CONTROL_STATE_LOCAL:
            check_object_collisions();
            check_enemy_body_collisions(this);
            update_enemy_collision_flags();
            break;
        case CONTROL_STATE_REMOTE:
            if (check_flag(4)) {
                refresh_collision_body_centers();
            } else {
                check_object_collisions();
            }
            break;
        case CONTROL_STATE_SCRIPT:
            refresh_collision_body_centers();
            break;
        }
    }
    update_movement_effects();
    update_facing_vector();
}

void TObjPlayer::render_shadows() {
    f32 f;

    if (is_in_shadow_range(&position, player_shadow_range)) {
        set_shadow_flag();
        begin_effect_render();
        if (!test_actor_flags(ACTOR_FLAG_HIDDEN) && is_inactive() &&
            (!check_flag_4() || (check_flag_4() && phase == 0))) {
            f = classify_actor_view_detail(player_view_detail_near, player_view_detail_far, player_front_distance);
            clear_actor_flags((u32)0x08000000);
            draw_body((s32)f);
            render_material_state.save();
            apply_material_color_override();
            draw_body_overlay();
            render_material_state.restore();
        }
        end_effect_render();
        clear_shadow_flag();
    }
}

void TObjPlayer::render_body_pass(f32 f) {
    clear_actor_flags((u32)0x08000000);
    end_effect_render();
    select_actor_lighting(this);
    if (is_stealth_suit_active() && obj_isState2_324()) {
        draw(get_frame());
    } else if (!(m_flags & RENDERING_SHADOWS)) {
        model_render_flags |= 1;
        draw_body((s32)f);
        model_render_flags &= ~1;
    }
    render_material_state.save();
    apply_material_color_override();
    set_draw_list_mask(1);
    draw_body_overlay();
    render_material_state.restore();
    restore_scene_lighting();
}

void TObjPlayer::render() {
    f32 detail;

    if (!test_actor_flags(ACTOR_FLAG_HIDDEN) && is_inactive() && (!check_flag_4() || (check_flag_4() && phase == 0))) {
        detail = classify_actor_view_detail(player_view_detail_near, player_view_detail_far, player_front_distance);
        if (player_zero != detail) {
            if (((s32)main_task.get_task_flags() & 0x20) && is_central_control_area()) {
                if (push_player_reflection_matrix(entity_id, 1) != 0) {
                    render_body_pass(detail);
                    restore_render_scissor(1);
                }
            } else {
                clear_actor_flags((u32)0x08000000);
                end_effect_render();
                select_actor_lighting(this);
                if (is_stealth_suit_active() && obj_isState2_324()) {
                    draw(get_frame());
                } else if (!(m_flags & RENDERING_SHADOWS)) {
                    model_render_flags |= 1;
                    draw_body((s32)detail);
                    model_render_flags &= ~1;
                }
                render_material_state.save();
                apply_material_color_override();
                set_draw_list_mask(1);
                draw_body_overlay();
                render_material_state.restore();
                restore_scene_lighting();
            }
        } else {
            set_actor_flags(0x08000000);
            set_motion_packed_rotation();
            draw(get_frame());
            clear_motion_packed_rotation();
            render_material_state.save();
            apply_material_color_override();
            draw_body_overlay();
            render_material_state.restore();
        }
    } else {
        set_motion_packed_rotation();
        draw(get_frame());
        clear_motion_packed_rotation();
        render_material_state.save();
        apply_material_color_override();
        draw_body_overlay();
        render_material_state.restore();
    }
}

void TObjPlayer::draw_body(s32 detail) {
    Vec pos;
    Vec *scale;
    push_matrix();
    VecCopy(&pos, &position);
    pos.y += death_sink.offset;
    translate_matrix_vec3((u8 *)(0), (u8 *)&pos);
    rotate_matrix_y(0, rotation.y);
    if (scale_state.is_scaled()) {
        scale = scale_state.get_scale();
        scale_matrix(0, scale->x, scale->y, scale->z);
    }
    render_material_state.save();
    set_model_render_flags(8);
    apply_material_color_override();
    if (m_flags & RENDERING_SHADOWS) {
        model_render_flags |= 0x810;
        set_chunk_material_override_pair(-1, NJD_FST_UA);
        set_shadow_material_state();
    }
    set_texture_list(&body_textures.list);
    set_motion_packed_rotation();
    if (detail == 2) {
        motion_flags |= MOTION_DRAW_UNBLENDED;
        draw_saving_joints();
    } else {
        motion_flags &= ~MOTION_DRAW_UNBLENDED;
        draw_saving_joints_checked();
    }
    clear_motion_packed_rotation();
    draw_head_attachments();
    render_material_state.restore();
    pop_matrix();
    if (scale_state.is_scaled()) {
        draw_projected_shadow(scale_state.get_scale(), 0);
        return;
    }
    draw_projected_shadow(NULL, 0);
}

void TObjPlayer::draw_head_attachments() {
    s32 special_color;
    if (this->attachment_model != NULL) {
        push_matrix_from(this->get_joint_matrix(58));
        set_texture_list(&this->attachment_textures.list);
        if (this->m_flags & RENDERING_SHADOWS) {
            set_shadow_material_state();
        }
        TObjPlayer::draw_part_model(this->attachment_model);
        set_default_alpha_blend();
        pop_matrix();
    }
    if (this->head_model != NULL) {
        push_matrix_from(this->get_joint_matrix(59));
        set_texture_list(&this->head_textures.list);
        if (this->m_flags & RENDERING_SHADOWS) {
            set_shadow_material_state();
        }
        TCharaMaking::enable_making();
        draw_chunk_object(this->head_model);
        TCharaMaking::clear_flag_bit0();
        set_default_alpha_blend();
        pop_matrix();
    }
    if (this->hair_model != NULL) {
        push_matrix_from(this->get_joint_matrix(59));
        set_texture_list(&this->head_textures.list);
        special_color = 0;
        if (this->m_flags & RENDERING_SHADOWS) {
            special_color = 1;
        }
        TCharaMaking::enable_making();
        f32 alpha = this->render_material_state.get_alpha();
        draw_colored_hair(alpha, this->hair_model, &this->appearance, special_color);
        TCharaMaking::clear_flag_bit0();
        set_default_alpha_blend();
        pop_matrix();
    }
}

void TObjPlayer::draw_body_overlay() {}

void TObjPlayer::draw_projected_shadow(Vec *scale, s32 force_draw) {
    Vec v;
    s32 a;
    s32 b;
    get_anim_node_position(1, &v);
    push_matrix();
    direction_to_rotation_xz((u8 *)&this->TObjChara::ground_normal, &a, &b);
    translate_matrix(0, v.x, player_shadow_lift + position.y, v.z);
    rotate_matrix_z(0, b);
    rotate_matrix_x(0, a);
    rotate_matrix_y(0, rotation.y);
    rotate_matrix_x(0, -ANGLE_DEGREES(90));
    if (scale != NULL) {
        scale_matrix(0, scale->x, scale->z, player_one);
    }
    draw_blob_shadow(force_draw);
    pop_matrix();
}

void send_6x21_inter_level_warp(TObjPlayer *player, s32 floor) {
    if (player == 0 || !player->obj_isState2_324()) {
        G_InterLevelWarp_6x21 m;
        m.init();
        m.header.client_id = player->get_entity_id();
        m.floor = floor;
        m.send();
    }
}

void handle_6x21_inter_level_warp(game_subcommand *subcommand) {
    G_InterLevelWarp_6x21 *command = static_cast<G_InterLevelWarp_6x21 *>(subcommand);
    G_InterLevelWarp_6x21 m;
    TObjPlayer *p;

    m.init();
    m = *command;
    m.bswap();
    if (validate_6x21_inter_level_warp(&m)) {
        p = get_player_by_client_id(m.header.client_id);
        if (p != NULL) {
            if (p->obj_isState2_324() && (m.floor != p->get_floor())) {
                p->set_state_flags(0x40000);
            }
            p->set_floor_index(get_floor_area(m.floor));
            p->set_floor(m.floor);
        }
    }
}

void TObjPlayer::apply_state_transform() {
    G_SetPlayerFloor_6x1F pkt;

    ::set_flag_400000(this);
    if ((this == NULL) || !this->obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = get_entity_id();
        pkt.floor = this->get_floor();
        pkt.send();
    }
}

void handle_6x1F_set_player_floor(game_subcommand *subcommand) {
    G_SetPlayerFloor_6x1F *command = static_cast<G_SetPlayerFloor_6x1F *>(subcommand);
    G_SetPlayerFloor_6x1F m;
    G_SetAnimationState_6xAE anim;
    G_SetPosition_6x20 position;
    TObjPlayer *p;
    TObjPlayer *local;
    m.init();
    m = *command;
    m.bswap();
    if (validate_6x1F_set_player_floor(&m)) {
        p = get_player_by_client_id(m.header.client_id);
        if (p != NULL) {
            p->set_floor_index(get_floor_area(m.floor));
            p->set_floor(m.floor);
        }
        local = get_local_player();
        if (local != NULL && (local == NULL || !local->obj_isState2_324())) {
            position.init();
            position.header.client_id = local->get_entity_id();
            position.floor = local->get_floor();
            VecCopy(&position.pos, &local->position);
            position.angle_y = local->rotation.y;
            position.send();
            if (TFontSmallLobby::is_current_area_lobby()) {
                anim.init();
                anim.header.client_id = local->get_entity_id();
                anim.player_flags = local->get_state_flags();
                anim.animation_number = local->get_requested_action();
                anim.animation_timer = local->get_frame();
                anim.send_to(m.header.client_id);
            }
        }
    }
}

void handle_6x20_set_position(game_subcommand *subcommand) {
    G_SetPosition_6x20 *command = static_cast<G_SetPosition_6x20 *>(subcommand);
    G_SetPosition_6x20 m;
    TObjPlayer *p;
    m.init();
    m = *command;
    m.bswap();
    if (validate_6x20_set_position(&m)) {
        p = get_player_by_client_id(m.header.client_id);
        if (p != NULL) {
            p->set_position_from(&m.pos);
            p->set_floor_index(get_floor_area(m.floor));
            p->set_floor(m.floor);
            p->rotation.y = m.angle_y;
            ::set_flag_400000(p);
        }
    }
}

void handle_6xAE_set_animation_state(game_subcommand *subcommand) {
    G_SetAnimationState_6xAE *command = static_cast<G_SetAnimationState_6xAE *>(subcommand);
    G_SetAnimationState_6xAE m;
    TObjPlayer *p;
    m.init();
    m = *command;
    m.bswap();
    if (validate_6xAE_set_animation_state(&m)) {
        p = get_player_by_client_id(m.header.client_id);
        if (p != NULL && TFontSmallLobby::is_current_area_lobby() &&
            !p->test_action_mask(PLAYER_ACTION_MASK_LOBBY_CHAIR) && (m.player_flags & 0x04000000)) {
            p->set_state_flags(m.player_flags & 0x1C000000);
            p->run_action_state_phase(PLAYER_ACTION_LOBBY_CHAIR, PLAYER_ACTION_PHASE_ENTER);
        }
    }
}

TObjPlayer *get_player_by_client_id(s32 client) {
    if (client == NO_ENTITY_ID) {
        return 0;
    }
    if (client < 0 || client >= CLIENT_SLOT_COUNT) {
        return 0;
    }
    return player_slot_table[client];
}

s32 TObjPlayer::register_player_slot() {
    TObjPlayer *previous = get_player_by_client_id((u16)this->get_entity_id());
    if (previous != 0) {
        delete previous;
    }
    player_slot_table[(u16)this->get_entity_id()] = this;
    return register_entity_by_id(this) == (u16)NO_ENTITY_ID ? 1 : 0;
}

void TObjPlayer::set_action_state(s16 state, s16 animation_number) {
    prev_mode = this->mode;
    this->mode = state;
    if (!is_action_id_none(animation_number)) {
        this->requested_action = animation_number;
    }
    mode_mask = 1 << state;
    this->set_state_flags(0x10);
}

s32 TObjPlayer::start_freeze() {
    if (mode_mask & (PLAYER_ACTION_MASK_HURT | PLAYER_ACTION_MASK_KNOCKED_DOWN | PLAYER_ACTION_MASK_DEATH |
                     PLAYER_ACTION_MASK_SERVICE_HOLD)) {
        return 0;
    }
    this->actorFlags = (s32)(this->actorFlags | 0x10000);
    anim_state.set_action_id(PLAYER_ACTION_SERVICE_HOLD);
    anim_state.set_animation(this->get_idle_animation());
    anim_state.set_state(0);
    anim_state.set_angle(this->rotation.y);
    return 1;
}

s32 TObjPlayer::init_photon_blast(s16 anim) {
    if (mode_mask & (PLAYER_ACTION_MASK_HURT | PLAYER_ACTION_MASK_KNOCKED_DOWN | PLAYER_ACTION_MASK_DEATH |
                     PLAYER_ACTION_MASK_SERVICE_HOLD)) {
        return 0;
    }
    this->actorFlags = (s32)(this->actorFlags | 0x10000);
    anim_state.set_action_id(PLAYER_ACTION_SERVICE_HOLD);
    anim_state.set_animation(anim);
    anim_state.set_state(0);
    anim_state.set_angle(this->rotation.y);
    return 1;
}

s32 TObjPlayer::start_camera_pan(s16 action, s32 angle) {
    if (mode_mask & (PLAYER_ACTION_MASK_HURT | PLAYER_ACTION_MASK_KNOCKED_DOWN | PLAYER_ACTION_MASK_DEATH |
                     PLAYER_ACTION_MASK_SERVICE_HOLD)) {
        return 0;
    }
    if ((s16)this->mode == action) {
        return 0;
    }
    this->actorFlags = (s32)(this->actorFlags | 0x10000);
    anim_state.set_action_id(action);
    anim_state.set_animation(this->requested_action);
    anim_state.set_state(0);
    anim_state.set_angle(this->rotation.y);
    return 1;
}

void TObjPlayer::freeze_all_players() {
    foreach_player(start_freeze_self);
}

s32 TObjPlayer::end_camera_pan() {
    if (TLobby::connection_lost != 0) {
        return 0;
    }
    if (!(mode_mask & PLAYER_ACTION_MASK_SERVICE_HOLD)) {
        return 0;
    }
    this->actorFlags = (s32)(this->actorFlags & 0xFFFEFFFF);
    return 1;
}

void release_players_from_cutscene(void) {
    TObjPlayer::foreach_player(end_player_camera_pan);
    release_all_players_control_lock();
}

s32 TObjPlayer::try_status_action() {
    if (check_flag30_bit20()) {
        run_action_state_phase(PLAYER_ACTION_FREEZE, PLAYER_ACTION_PHASE_REQUEST);
        return 1;
    }
    if (is_status_flag_200()) {
        if (test_actor_flags(ACTOR_FLAG_HEAVY_DAMAGE)) {
            run_action_state_phase(PLAYER_ACTION_KNOCKED_DOWN, PLAYER_ACTION_PHASE_REQUEST);
        } else {
            run_action_state_phase(PLAYER_ACTION_HURT, PLAYER_ACTION_PHASE_REQUEST);
        }
        return 1;
    }
    if (can_guard()) {
        run_action_state_phase(PLAYER_ACTION_GUARD, PLAYER_ACTION_PHASE_REQUEST);
        return 1;
    }
    if (is_status_locked()) {
        if (anim_state.get_action_id() == PLAYER_ACTION_SERVICE_HOLD) {
            run_action_state_phase(PLAYER_ACTION_SERVICE_HOLD, PLAYER_ACTION_PHASE_REQUEST);
        } else {
            clear_actor_flags((u32)0x10000);
            run_action_state_phase(anim_state.get_action_id(), PLAYER_ACTION_PHASE_REQUEST);
            anim_state.set_action_id(0);
        }
        return 1;
    }
    return 0;
}

void TObjPlayer::handle_state2_transitions() {
    s16 control_state;

    this->clear_state_flags(0x10);
    control_state = this->control_state;
    switch (control_state) {
    case CONTROL_STATE_LOCAL:
        if ((get_main_phase() != MAIN_PHASE_OFFLINE_GAME) && (TLobby::connection_lost != 0)) {
            goto call3;
        }
        this->select_contextual_pickup_action();
        run_action_state_phase(this->mode, PLAYER_ACTION_PHASE_STATUS_ACTION);
        if (this->check_flag_48()) {
            break;
        }
        run_action_state_phase(this->mode, PLAYER_ACTION_PHASE_INPUT);
        if (this->check_flag_48()) {
            break;
        }
    call3:
        run_action_state_phase(this->mode, 3);
        break;
    case CONTROL_STATE_REMOTE:
        if (!is_on_current_floor() && !this->check_flag_4()) {
            run_action_state_phase(PLAYER_ACTION_OFF_FLOOR, PLAYER_ACTION_PHASE_ENTER);
            return;
        }
        if (this->appear_fade.is_shown() && this->is_body_collision_inactive() &&
            this->test_action_mask(PLAYER_ACTION_MASK_WALK)) {
            ::set_flag_400000(this);
            appear_fade.begin();
        }
        run_action_state_phase(this->mode, 8);
        return;
    case CONTROL_STATE_LOCAL_NPC:
    case CONTROL_STATE_SCRIPT:
        run_action_state_phase(this->mode, PLAYER_ACTION_PHASE_STATUS_ACTION);
        if (!this->check_flag_48()) {
            run_action_state_phase(this->mode, 3);
        }
        break;
    }
}

void send_6x25_equip_item(TObjPlayer *player, s32 item_id, s32 slot) {
    G_EquipItem_6x25 packet;
    if (player->check_switch_available(item_id) != 0 && (player == NULL || !player->obj_isState2_324())) {
        packet.init();
        packet.header.client_id = player->get_entity_id();
        packet.item_id = item_id;
        packet.equip_slot = slot;
        packet.send();
    }
}

void handle_6x25_equip_item(game_subcommand *subcommand) {
    G_EquipItem_6x25 *command = static_cast<G_EquipItem_6x25 *>(subcommand);
    G_EquipItem_6x25 m;
    TObjPlayer *player;
    TItem *item;
    TItemList *slot;
    m.init();
    m = *command;
    m.bswap();
    if (validate_6x25_equip_item(&m)) {
        player = get_player_by_client_id(m.header.client_id);
        if (player != NULL &&
            (slot = static_cast<TItemList *>(player->inventory_objects->start_inventory_update(m.item_id))) != NULL &&
            (item = slot->get_owner_if_alive()) != NULL) {
            player->equip_item_to_slot(item, m.equip_slot);
        }
    }
}

void TObjPlayer::equip_item_to_slot(TItem *item, s32 slot) {
    if (item->is_unit()) {
        if (slot < EQUIP_SLOT_UNIT_1 || slot > EQUIP_SLOT_UNIT_4) {
            slot = EQUIP_SLOT_UNIT_1;
        }
        s32 attach_slot = (s8)slot;
        item->set_attach_slot(attach_slot);
    } else {
        slot = item->get_attach_slot();
    }
    TItem *current = get_slot_value(equipped_items.items, slot);
    if (current == NULL) {
        set_equip_slot_entry(equipped_items.items, slot, item);
        item->equip();
    } else if (current != item) {
        unequip_item(current);
        set_equip_slot_entry(equipped_items.items, slot, item);
        item->equip();
    }
    if (test_action_mask(PLAYER_ACTION_MASK_IDLE)) {
        set_animation(this->get_current_mode_animation());
    }
}

void TObjPlayer::send_6x26_unequip_item(u32 item_id) {
    if (this == NULL || !obj_isState2_324()) {
        G_UnequipItem_6x26 packet;
        packet.init();
        packet.header.client_id = this->get_entity_id();
        packet.item_id = item_id;
        packet.send();
        this->send_unequip_held_item();
    }
}

G_UnequipItem_6x26 &G_UnequipItem_6x26::operator=(G_UnequipItem_6x26 &src) {
    copy_subcommand_header(this, &src);
    item_id = src.item_id;
    equip_slot = src.equip_slot;
    return *this;
}

void handle_6x26_unequip_item(game_subcommand *subcommand) {
    G_UnequipItem_6x26 *command = static_cast<G_UnequipItem_6x26 *>(subcommand);
    G_UnequipItem_6x26 m;
    TObjPlayer *player;
    TItem *item;
    TItemList *slot;
    m.init();
    m = *command;
    m.bswap();
    if (validate_6x26_unequip_item(&m)) {
        player = get_player_by_client_id(m.header.client_id);
        if (player != NULL &&
            (slot = static_cast<TItemList *>(player->inventory_objects->start_inventory_update(m.item_id))) != NULL &&
            (item = slot->get_owner_if_alive()) != NULL) {
            player->unequip_item(item);
        }
    }
}

void TObjPlayer::unequip_item(TItem *item) {
    set_equip_slot_entry(equipped_items.items, item->get_attach_slot(), 0);
    item->unequip();
    if (item->get_item_type() == ITEM_TYPE_ARMOR && item->get_item_group() == ARMOR_GROUP_FRAME) {
        unequip_all_units();
    }
    if (test_action_mask(PLAYER_ACTION_MASK_IDLE)) {
        set_animation(this->get_current_mode_animation());
    }
}

void TObjPlayer::unequip_all_units() {
    s32 i;
    TItem *slot_value;

    i = EQUIP_SLOT_UNIT_1;
    do {
        slot_value = TObjPlayer::get_slot_value(this->equipped_items.items, i);
        if (slot_value != NULL) {
            set_equip_slot_entry(this->equipped_items.items, i, 0);
            slot_value->unequip();
        }
        i += 1;
    } while (i <= EQUIP_SLOT_UNIT_4);
}

s32 TObjPlayer::preview_equip_stats(PlayerRequirementStats *out, u8 *incoming) {
    player_stats b;
    AttackParams a;
    ActorParamBlock d;
    TItem *prev;
    s32 slot;
    s32 atp;
    f32 rate;
    if (incoming != NULL && out != NULL) {
        prev = NULL;
        b = *this->stat_block;
        a = *this->attack_params;
        d = *this->param_block;
        switch (incoming[0]) {
        case ITEM_TYPE_WEAPON:
            prev = get_equipped_weapon();
            break;
        case ITEM_TYPE_ARMOR:
            if (incoming[1] == ARMOR_GROUP_FRAME) {
                prev = this->get_equipped_armor();
            } else if (incoming[1] == ARMOR_GROUP_SHIELD) {
                prev = this->get_equipped_shield();
            }
            break;
        case ITEM_TYPE_MAG:
            prev = this->get_equipped_mag();
            break;
        }
        if (prev != NULL) {
            prev->subtract_equip_stats(&a, &d, &b);
            if (prev->get_item_type() == ITEM_TYPE_ARMOR && prev->get_item_group() == ARMOR_GROUP_FRAME) {
                for (slot = EQUIP_SLOT_UNIT_1; slot <= EQUIP_SLOT_UNIT_4; slot++) {
                    TItem *unit = TObjPlayer::get_slot_value(this->equipped_items.items, slot);
                    if (unit != NULL) {
                        unit->subtract_equip_stats(&a, &d, &b);
                    }
                }
            }
        }
        ((TItemData *)incoming)->apply_equip_effects(this, &a, &d, (EquipStatBonus *)&b, NULL);
        b.stats.atp = clamp_s32(b.stats.atp, 0, ((s16 *)get_class_stat_entry())[0]);
        b.stats.mst = clamp_s32(b.stats.mst, 0, ((s16 *)get_class_stat_entry())[1]);
        b.stats.evp = clamp_s32(b.stats.evp, 0, ((s16 *)get_class_stat_entry())[2]);
        b.stats.dfp = clamp_s32(b.stats.dfp, 0, ((s16 *)get_class_stat_entry())[4]);
        b.stats.ata = clamp_s32(b.stats.ata, 0, ((s16 *)get_class_stat_entry())[5]);
        b.stats.lck = clamp_s32(b.stats.lck, 0, ((s16 *)get_class_stat_entry())[6]);
        out->set(this, &b, &a, &d);
        rate = this->get_status_effect_amount(STATUS_SLOT_ATTACK);
        {
            s16 range;
            slot = b.stats.atp;
            {
                s16 sl = slot;
                atp = (s32)__fmadds((f32)sl, rate, (f32)(sl + a.get_atp_min()));
            }
            range = a.get_atp_max() - a.get_atp_min();
            out->atp = atp + (s32)__fmadds((f32)range, rate, (f32)range);
        }
        rate = this->get_status_effect_amount(STATUS_SLOT_DEFENSE);
        out->dfp = (s32)__fmadds((f32)out->dfp, rate, (f32)out->dfp);
        return 1;
    }
    return 0;
}

s32 TObjPlayer::preview_unequip_stats(PlayerRequirementStats *out, s32 key) {
    AttackParams a;
    player_stats c;
    ActorParamBlock b;
    TItem *owner;
    s32 i;
    s32 base;
    f32 k;
    s16 d;
    TItemList *list = this->inventory_objects->start_inventory_update(key);
    if (list == NULL) {
        return 0;
    }
    owner = list->get_owner_if_alive();
    if (owner == NULL) {
        return 0;
    }
    if (!owner->is_equipped() && this->get_equipped_item(owner->get_attach_slot()) == NULL) {
        return 1;
    }
    a = *this->attack_params;
    b = *this->param_block;
    c = *this->stat_block;
    owner->subtract_equip_stats(&a, &b, &c);
    if (owner->get_item_type() == ITEM_TYPE_ARMOR && owner->get_item_group() == ARMOR_GROUP_FRAME) {
        for (i = EQUIP_SLOT_UNIT_1; i <= EQUIP_SLOT_UNIT_4; i++) {
            TItem *s = TObjPlayer::get_slot_value(this->equipped_items.items, i);
            if (s != NULL) {
                s->subtract_equip_stats(&a, &b, &c);
            }
        }
    }
    out->set(this, &c, &a, &b);
    k = this->get_status_effect_amount(STATUS_SLOT_ATTACK);
    i = c.stats.atp;
    {
        s16 sl = i;
        base = (s32)__fmadds((f32)sl, k, (f32)(sl + a.get_atp_min()));
    }
    d = a.get_atp_max() - a.get_atp_min();
    out->atp = base + (s32)__fmadds((f32)d, k, (f32)d);
    {
        f32 k2 = this->get_status_effect_amount(STATUS_SLOT_DEFENSE);
        out->dfp = __fmadds((f32)out->dfp, k2, (f32)out->dfp);
    }
    return 2;
}

void TObjPlayer::send_unequip_held_item() {
    G_UnequipItem_6x26 cmd;
    TItem *item;
    item = get_equipped_weapon();
    if ((item != NULL) && (item->check_equip_requirements(this, (s16 *)0) == 0) &&
        ((this == NULL) || !this->obj_isState2_324())) {
        cmd.init();
        cmd.header.client_id = get_entity_id();
        cmd.item_id = item->get_item_id();
        cmd.send();
    }
}

void TObjPlayer::perform_guard() {
    Vec position;
    TItem *item;

    item = this->get_equipped_shield();
    if (item != NULL) {
        item->perform_action();
        return;
    }
    this->get_anim_node_position(36, &position);
    TEffGuard::create(&position);
}

void TObjPlayer::get_anim_node_position(s32 joint, Vec *out_pos) {
    Vec stack;
    stack.z = player_zero;
    stack.y = player_zero;
    stack.x = player_zero;
    push_matrix_from(0);
    copy_matrix(NULL, get_joint_matrix(joint));
    premultiply_matrix(NULL, TCameraCtrl::get_view_matrix());
    matrix_mult_vec(NULL, &stack, out_pos);
    pop_matrix();
}

s32 TObjPlayer::update_target_lock() {
    f32 lock_target_distance_sq;
    TLockOnCursor *cursor;
    u16 lock_target_id;
    TObjPlayer *target;

    cursor = this->lock_on_cursor;
    if (cursor == NULL) {
        return 0;
    }
    lock_target_id = cursor->nearest_target.get_published_target_id();
    lock_target_distance_sq = this->lock_on_cursor->nearest_target.get_published_target_dist();
    this->lock_on_cursor->nearest_target.get_candidate_part_index();
    if (!(this->actorFlags & ACTOR_FLAG_TARGET_NEAR)) {
        if (lock_target_id == NO_ENTITY_ID) {
            return 0;
        }
        if ((target = (TObjPlayer *)find_entity_by_id(lock_target_id)) == NULL) {
            return 0;
        }
        if (lock_target_distance_sq < player_lock_range_sq && is_target_in_facing_cone(target->get_position_ptr())) {
            this->actorFlags = (s32)(this->actorFlags | ACTOR_FLAG_TARGET_NEAR);
            return 1;
        }
    } else {
        if (lock_target_id == NO_ENTITY_ID) {
            this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_TARGET_NEAR);
            return 0;
        }
        if ((target = (TObjPlayer *)find_entity_by_id(lock_target_id)) == NULL) {
            return 0;
        }
        if (lock_target_distance_sq > player_lock_release_range_sq ||
            !is_target_in_facing_cone(target->get_position_ptr())) {
            this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_TARGET_NEAR);
            return 0;
        }
    }
    return 0;
}

s32 TObjPlayer::is_target_in_facing_cone(Vec *target) {
    Vec to;
    Vec fwd = { 0.0f, 0.0f, 1.0f };
    f32 x;
    f32 z;
    f32 dot;
    fwd.x = sin_table_lookup(rotation.y);
    fwd.y = player_zero;
    fwd.z = cos_table_lookup(rotation.y);
    x = __fmadds(player_front_distance, sin_table_lookup(rotation.y + ANGLE_DEGREES(180)), position.x);
    z = __fmadds(player_front_distance, cos_table_lookup(rotation.y + ANGLE_DEGREES(180)), position.z);
    to.x = target->x - x;
    to.y = player_zero;
    to.z = target->z - z;
    normalize_vector_safe(&to);
    dot = vec3_dot(&fwd, &to);
    if (dot < cos_table_lookup(ANGLE_DEGREES(30))) {
        return 0;
    }
    return 1;
}

s32 TObjPlayer::can_inventory_accept_item(TItemData *item) {
    s32 max;
    s32 n;
    TItem *owner;
    if (item->lookup_item_def() != 0) {
        if (item->data1.data_u8[0] == ITEM_TYPE_MESETA) {
            return 1;
        }
        TItemList *list = this->inventory_objects->set_mode_and_refresh_object(item);
        if (list == NULL) {
            if (this->inventory_objects->item_count >= 30) {
                return 0;
            }
            return item->get_max_stack_size();
        }
        owner = list->get_owner_if_alive();
        if (owner == NULL) {
            return 0;
        }
        n = owner->get_max_stack_size();
        n -= owner->get_amount();
        max = item->get_stack_count();
        return (n < max) ? 0 : n;
    }
    return this->inventory_objects->item_count < 30;
}

s32 TObjPlayer::can_pickup_item_by_id(TItem *item) {
    TItemData item_data;

    item->copy_to_item_data(&item_data);
    return this->can_pickup_item(&item_data);
}

s32 TObjPlayer::can_pickup_item(TItemData *item_data) {
    s32 room;
    s32 max_stack_size;
    TItem *held;

    if (item_data->lookup_item_def() != 0) {
        if ((u8) * (u8 *)item_data == 4) {
            return get_actor_meseta() < MESETA_MAX;
        }
        TItemList *list = this->inventory_objects->set_mode_and_refresh_object(item_data);
        if (list != NULL) {
            held = list->get_owner_if_alive();
            if (held == NULL) {
                return 0;
            }
            max_stack_size = held->get_max_stack_size();
            room = max_stack_size - held->get_amount();
            return (item_data->get_stack_count() <= room) ? 1 : 0;
        }
    }
    if (this->inventory_objects->item_count >= 30) {
        return 0;
    }
    return 1;
}

TItemList *TObjPlayer::pickup_item(TItem *item) {
    u32 item_data[5];
    TItemList *id;
    TItemList *list;
    s32 n;
    TItem *owner;
    s16 idx;
    if (item == NULL) {
        return NULL;
    }
    if (item->get_item_type() == ITEM_TYPE_MESETA) {
        this->add_meseta(item->calc_price());
        record_meseta_pickup(item->calc_price());
        item->destroy();
        this->play_sound_if_on_floor(0x52802);
        return NULL;
    }
    if (this->can_pickup_item_by_id(item) == 0) {
        return NULL;
    }
    ((void (*)(void *))on_inventory_item_added)(item);
    list = 0;
    switch (item->get_item_type()) {
    case ITEM_TYPE_WEAPON:
    case ITEM_TYPE_ARMOR:
    case ITEM_TYPE_MAG:
        list = new TItemList(this->inventory_objects->item_list);
        break;
    case ITEM_TYPE_TOOL:
        if (item->is_stackable()) {
            item->copy_to_item_data((TItemData *)&item_data);
            id = this->inventory_objects->set_mode_and_refresh_object(&item_data);
            if (id == 0) {
                list = new TItemList(this->inventory_objects->item_list);
                break;
            }
            n = item->get_amount();
            if (n == 0) {
                n = 1;
            }
            owner = (TItem *)id->get_owner_if_alive();
            if (owner != NULL) {
                owner->add_amount(n);
            }
            item->destroy();
            return NULL;
        }
        list = new TItemList(this->inventory_objects->item_list);
        break;
    }
    if (list != NULL) {
        list->set_owner(item);
        on_inventory_item_added(item, this->inventory_objects->item_count++);
        item->set_mode(ITEM_MODE_OWNED);
        ((TObject *)item)->set_parent(this->inventory_objects->item_root);
        item->set_owner_client(this->get_entity_id());
        return list;
    }
    return NULL;
}

void TObjPlayer::send_6x29_delete_item(TObjPlayer *player, s32 item_id, s32 count) {
    G_DeleteInventoryItem_6x29 cmd;
    if (player->is_in_lobby()) {
        return;
    }
    if (player != NULL && player->obj_isState2_324()) {
        return;
    }
    cmd.init();
    cmd.header.client_id = player->get_entity_id();
    cmd.item_id = item_id;
    cmd.amount = count;
    cmd.send();
    player->send_unequip_held_item();
}

void handle_6x29_delete_inventory_item(game_subcommand *subcommand) {
    G_DeleteInventoryItem_6x29 *command = static_cast<G_DeleteInventoryItem_6x29 *>(subcommand);
    G_DeleteInventoryItem_6x29 cmd;
    cmd.init();
    cmd = *command;
    cmd.bswap();
    if (validate_6x29_delete_inventory_item(&cmd.header)) {
        TObjPlayer *p = get_player_by_client_id(cmd.header.client_id);
        if (p != NULL && !p->is_in_lobby()) {
            p->dispatch_action(cmd.item_id, cmd.amount);
        }
    }
}

void TObjPlayer::dispatch_action(s32 key, s32 amount) {
    inventory_objects->use_item(this, key, amount);
}

void handle_6xAC(game_subcommand *subcommand) {
    G_DeleteMultipleInventoryItems_6xAC *command = static_cast<G_DeleteMultipleInventoryItems_6xAC *>(subcommand);
    G_DeleteMultipleInventoryItems_6xAC cmd;
    cmd.init();
    cmd = *command;
    cmd.bswap();
    if (validate_6xAC(&cmd)) {
        TObjPlayer *p = get_player_by_client_id(cmd.header.client_id);
        if (p != NULL && !TFontSmallLobby::is_current_area_lobby()) {
            p->delete_multiple_inventory_items(reinterpret_cast<s32 *>(cmd.item_ids.id), cmd.num_items);
        }
    }
}

void TObjPlayer::delete_multiple_inventory_items(s32 *item_ids, s32 count) {
    this->inventory_objects->remove_items(this, item_ids, count);
}

s32 TObjPlayer::count_items_of_type(u8 kind, u8 group, u8 subgroup) {
    TItemData item_data;
    if (this->inventory_objects == NULL) {
        return 0;
    }
    item_data.init();
    item_data.data1.data_u8[0] = kind;
    item_data.data1.data_u8[1] = group;
    item_data.data1.data_u8[2] = subgroup;
    return this->inventory_objects->count_items_by_id(&item_data);
}

void TObjPlayer::request_item_drop(s32 key, s32 count) {
    TItemData item;
    TItem *owner;
    s32 id;
    if (check_player_action_allowed() != 0 &&
        (poll_memcard_result((s8)TAdSinglePlyChrSelectGC::get_chr_select_state()) != 0 ||
         TAdPlayerLoadGC::probe_card_slot((s8)TAdSinglePlyChrSelectGC::get_chr_select_state()) != 1)) {
        play_sound_effect(0x53F06, NULL, 0, 0);
        return;
    }
    TItemList *list = this->inventory_objects->start_inventory_update(key);
    if (list == NULL) {
        return;
    }
    owner = list->get_owner_if_alive();
    if (owner == NULL) {
        return;
    }
    send_impose_hold(this, 900);
    set_action_flag_2();
    owner->copy_to_item_data(&item);
    item.set_stack_count(count);
    id = item.id;
    if (owner->get_amount() - count > 0) {
        item.id = -1;
    }
    inventory_objects->list.add_drop(get_marker_position(&marker_position), this, &item, id);
}

void TObjPlayer::request_meseta_drop(s32 amount) {
    TItemData meseta;
    if (amount > 0) {
        send_impose_hold(this, 900);
        set_action_flag_2();
        meseta.init_meseta(amount);
        meseta.id = -1;
        inventory_objects->list.add_drop(get_marker_position(&marker_position), this, &meseta, -1);
    }
}

s32 TObjPlayer::send_trap_packet(int kind) {
    s32 trap = kind;
    G_PlaceTrap_6x83 pkt;

    if ((u8 *)this != NULL && this->obj_isState2_324()) {
        return 0;
    }
    if (!TWindowCtrl::is_client_countdown_done((u16)((TObjBase *)this)->get_entity_id())) {
        return 0;
    }
    if (!is_action_available()) {
        return 0;
    }
    if (trap_counts.get_count(trap) <= 0) {
        return 0;
    }
    pkt.init();
    pkt.header.client_id = get_entity_id();
    pkt.trap_type = trap;
    pkt.trap_index = trap_counts.get_count(trap);
    pkt.send();
    return 1;
}

void handle_6x83_place_trap(game_subcommand *subcommand) {
    G_PlaceTrap_6x83 *command = static_cast<G_PlaceTrap_6x83 *>(subcommand);
    G_PlaceTrap_6x83 pkt;
    pkt.init();
    pkt = *command;
    pkt.bswap();
    if (validate_6x83_place_trap(&pkt)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL && TOMineTrap::create_placed_trap(p, pkt.trap_type, pkt.trap_index) != NULL) {
            p->trap_counts.consume(1, pkt.trap_type);
            if (p->is_locally_controlled()) {
                TWindowCtrl::start_client_countdown((u16)p->get_entity_id());
            }
        }
    }
}

void TObjPlayer::send_6x2A_drop_item(TObjPlayer *player, s32 item_id, Vec *pos, s32 amount) {
    G_DropItem_6x2A cmd;
    if (!player->is_in_lobby() && (player == NULL || !player->obj_isState2_324())) {
        cmd.init();
        cmd.header.client_id = player->get_entity_id();
        cmd.item_id = item_id;
        cmd.amount = amount;
        cmd.floor = get_current_floor();
        VecCopy(&cmd.pos, pos);
        cmd.send();
        player->send_unequip_held_item();
    }
}

void handle_6x2A_drop_item(game_subcommand *subcommand) {
    G_DropItem_6x2A *command = static_cast<G_DropItem_6x2A *>(subcommand);
    G_DropItem_6x2A m;
    TObjPlayer *p;
    m.init();
    m = *command;
    m.bswap();
    if (validate_6x2A_drop_item(&m)) {
        p = (TObjPlayer *)get_player_by_client_id((u16)m.header.client_id);
        if ((p != NULL) && !p->is_in_lobby()) {
            p->inventory_objects->update_inventory_item(p, m.item_id, &m.pos.x, m.amount, m.floor);
        }
    }
}

void TObjPlayer::drop_items_on_death() {
    PendingItemDrop *record;
    s32 count;
    TItemData *item;
    TItem *equipped;
    if (this->inventory_objects == NULL || this->obj_isState3_324() || is_script_controlled()) {
        return;
    }
    PendingItemDrop records[9];
    count = 0;
    if (is_technique_ready()) {
        if (!this->is_drop_weapon_on_death_disabled()) {
            count = this->inventory_objects->set_globals_and_notify(this, records);
        }
        if (get_actor_meseta() != 0) {
            record = &records[count];
            record->set_source_id(-1);
            item = reinterpret_cast<TPlyInventoryItem *>(record)->get_data();
            item->init_meseta(get_actor_meseta());
            count += 1;
            item->id = -1;
        }
    } else if (!this->is_drop_weapon_on_death_disabled()) {
        count = this->inventory_objects->set_globals_and_notify(this, records);
    } else {
        equipped = get_equipped_weapon();
        if (equipped != NULL) {
            this->send_6x26_unequip_item(equipped->get_item_id());
        }
    }
    if (count > 0) {
        scratch_vec5.x = this->position.x;
        scratch_vec5.y = player_front_distance + this->position.y;
        scratch_vec5.z = this->position.z;
        this->inventory_objects->list.add_drops(&scratch_vec5, this, records, count);
        set_action_flag_2();
    }
}

s32 try_buy_item(TObjPlayer *player, TItemData *item) {
    if (player->can_pickup_item(item) == 0) {
        return 1;
    }
    if (player->try_spend_actor_meseta(item->data2.price * item->get_stack_count()) != 0) {
        buy_item_for_client(item, player->get_entity_id());
        return 0;
    }
    return 2;
}

#pragma push
#pragma opt_propagation off

s32 TObjPlayer::try_add_sale_meseta(s32 item_id, s32 amount, s32 count) {
    s32 max = MESETA_MAX;
    if (max < this->stat_block->meseta + amount) {
        return 0;
    }
    this->add_meseta(amount);
    send_6x29_delete_item(this, item_id, count);
    return 1;
}

#pragma pop

void delete_item(TObjPlayer *player, s32 id, s32 count) {
    TObjPlayer::send_6x29_delete_item(player, id, count);
}

void TObjPlayer::request_inventory_item(TItemData *item) {
    TObjPlayer *player = this;
    G_CreateInventoryItem_PC_V3_BB_6x2B packet;
    if (!is_in_lobby()) {
        if ((s32)item->id == -1) {
            item->id = advance_item_id_counter((u16)local_client_id);
        }
        if (player == 0 || !((TObjChara *)player)->obj_isState2_324()) {
            packet.init();
            packet.header.client_id = player->get_entity_id();
            packet.item_data.copy_from(item);
            packet.item_data.encode_for_network();
            packet.send();
        }
    }
}

void handle_6x2B_create_inventory_item(game_subcommand *subcommand) {
    G_CreateInventoryItem_PC_V3_BB_6x2B *command = static_cast<G_CreateInventoryItem_PC_V3_BB_6x2B *>(subcommand);
    G_CreateInventoryItem_PC_V3_BB_6x2B pkt;
    TObjPlayer *player;
    s32 kind;
    TItem *item;
    pkt.init();
    pkt = *command;
    pkt.bswap();
    if (validate_6x2B_create_inventory_item(&pkt.header)) {
        player = get_player_by_client_id(pkt.header.client_id);
        if ((player != NULL) && !player->is_in_lobby()) {
            if ((u32)(pkt.header.size * 4) == sizeof(G_CreateInventoryItem_DC_6x2B)) {
                kind = 0;
                pkt.item_data.convert_from_version(0);
            } else {
                kind = 2;
                pkt.item_data.convert_from_version(2);
            }
            pkt.item_data.decode_from_network();
            item = create_item(&pkt.item_data);
            if ((item != NULL) && (player->pickup_item(item) != NULL) && (kind == 2) && (pkt.equip_item != 0) &&
                (TObjPlayer::get_slot_value(player->equipped_items.items, item->get_attach_slot()) == 0U)) {
                set_equip_slot_entry(player->equipped_items.items, item->get_attach_slot(), item);
                player->set_flag_20000();
                item->equip();
                player->clear_flag_20000();
            }
        }
    }
}

s32 TObjPlayer::query_state_if_present(void *out) {
    TPlyItem *inventory = this->inventory_objects;
    u8 *raw = (u8 *)out;
    if (inventory == NULL) {
        return 0;
    }
    return inventory->run_state_query((TPlyInventoryItem *)raw);
}

void TObjPlayer::create_inventory() {
    if ((void *)this->inventory_objects == NULL) {
        this->inventory_objects = new TPlyItem(this);
    }
    this->inventory_objects->item_list = new TItemList((TObject *)this->inventory_objects);
    this->inventory_objects->item_root = new TObject(this);
    equipped_items.clear();
}

void TObjPlayer::bind_saved_inventory_equipment(TObjPlayer *player, TPlyInventoryItem *records, int count) {
    if (records != NULL) {
        player->set_action_provider_variant((s16)TObjPlayer::default_action_provider_variant());
        for (s32 i = 0; i < count; i++) {
            equip_saved_item_if_slot_empty(player, records);
            ++records;
        }
        if (!is_current_area_item_enabled()) {
            player->set_action_provider_variant((s16)TObjPlayer::default_action_provider_variant());
        }
    }
}

#pragma push
#pragma opt_common_subs off

void TObjPlayer::equip_saved_item_if_slot_empty(TObjPlayer *player, TPlyInventoryItem *record) {
    TItem *item = create_item(&record->m_data);
    if (item != NULL && player->pickup_item(item) != NULL && (record->m_flags & ITEM_FLAG_EQUIPPED) &&
        TObjPlayer::get_slot_value(player->equipped_items.items, item->get_attach_slot()) == 0U) {
        set_equip_slot_entry(player->equipped_items.items, item->get_attach_slot(), item);
        player->set_flag_20000();
        item->equip();
        player->clear_flag_20000();
    }
}

#pragma pop

void assign_inventory_item_ids(TObjPlayer *player, TPlyInventoryItem *records, s32 count) {
    s32 i;
    u16 client;
    if (records != NULL) {
        client = ((TObjBase *)(player))->get_entity_id();
        for (i = 0; i < count; i++) {
            records->m_data.id = advance_item_id_counter(client);
            ++records;
        }
    }
}

void rebuild_player_inventory(TObjPlayer *player) {
    if (player->inventory_objects != NULL) {
        InventoryItemList buffer;
        buffer.count = player->query_state_if_present(buffer.items);
        player->inventory_objects->destroy_subobjects(player);
        player->inventory_objects->queue_destruction();
        player->inventory_objects = NULL;
        player->create_inventory();
        assign_inventory_item_ids(player, buffer.items, buffer.count);
        TObjPlayer::bind_saved_inventory_equipment(player, buffer.items, buffer.count);
    }
}

s32 try_send_6x27_use_item(TObjPlayer *player, s32 key) {
    G_UseItem_6x27 cmd;
    TItem *temp;
    if (TFontSmallLobby::is_current_area_lobby()) {
        return 0;
    }
    TItemList *list = player->inventory_objects->start_inventory_update(key);
    if (list == NULL) {
        return 0;
    }
    temp = list->get_owner_if_alive();
    if (temp == NULL) {
        return 0;
    }
    if (!player->can_use_item(temp)) {
        play_sound_effect(0x3816, 0, 0, 0);
        return 0;
    }
    if ((player != NULL) && player->obj_isState2_324()) {
        return 0;
    }
    cmd.init();
    cmd.header.client_id = player->get_entity_id();
    cmd.item_id = key;
    cmd.send();
    return 1;
}

void handle_6x27_use_item(game_subcommand *subcommand) {
    G_UseItem_6x27 *command = static_cast<G_UseItem_6x27 *>(subcommand);
    G_UseItem_6x27 pkt;
    TObjPlayer *player;
    TItem *owner_if_alive;
    TItemList *node;
    pkt.init();
    pkt = *command;
    pkt.bswap();
    if (validate_6x27_use_item(&pkt.header)) {
        player = get_player_by_client_id((u16)pkt.header.client_id);
        if ((player != NULL) && ((node = player->inventory_objects->start_inventory_update(pkt.item_id)) != 0U)) {
            owner_if_alive = node->get_owner_if_alive();
            if (owner_if_alive != NULL) {
                owner_if_alive->use();
            }
        }
    }
}

void TWindowSubMag::feed_mag(TObjPlayer *player, s32 mag_id, s32 fed_item_id) {
    send_6x28_feed_mag(player, mag_id, fed_item_id);
    TObjPlayer::send_6x29_delete_item(player, fed_item_id, 1);
}

void send_6x28_feed_mag(TObjChara *chara, s32 mag_id, s32 fed_item_id) {
    G_FeedMag_6x28 cmd;
    if (chara == 0 || !chara->obj_isState2_324()) {
        cmd.init();
        cmd.header.client_id = chara->get_entity_id();
        cmd.mag_item_id = mag_id;
        cmd.fed_item_id = fed_item_id;
        cmd.send();
    }
}

void handle_6x28_feed_mag(game_subcommand *subcommand) {
    G_FeedMag_6x28 *command = static_cast<G_FeedMag_6x28 *>(subcommand);
    G_FeedMag_6x28 cmd;
    TObjPlayer *p;
    TItem *a;
    TItem *b;
    TItemList *node;
    cmd.init();
    cmd = *command;
    cmd.bswap();
    if (validate_6x28_feed_mag(&cmd.header)) {
        p = get_player_by_client_id(cmd.header.client_id);
        if (p != NULL && (node = p->inventory_objects->start_inventory_update(cmd.mag_item_id)) != 0U) {
            a = node->get_owner_if_alive();
            if (a != 0 && (node = p->inventory_objects->start_inventory_update(cmd.fed_item_id)) != 0U) {
                b = node->get_owner_if_alive();
                if (b != 0) {
                    feed_item_to_mag(a, b);
                }
            }
        }
    }
}

s32 find_inventory_item_id_by_code(TObjPlayer *player, u8 kind, u8 group, u8 index) {
    TItemData item;
    item.init();
    item.data1.data_u8[0] = kind;
    item.data1.data_u8[1] = group;
    item.data1.data_u8[2] = index;
    TItemList *node_4144 = player->inventory_objects->set_mode_and_refresh_object(&item);
    if (node_4144 == 0U) {
        return -1;
    }
    TItem *owner = (TItem *)node_4144->get_owner_if_alive();
    if (owner == NULL) {
        return -1;
    }
    return owner->get_item_id();
}

s32 TObjPlayer::find_inventory_item_id(s8 kind, s8 group) {
    TItemData item;
    item.init();
    item.data1.data_u8[0] = kind;
    item.data1.data_u8[1] = group;
    TItemList *node = inventory_objects->find_first_inventory_entry(&item);
    if (node == 0U) {
        return -1;
    }
    TItem *owner = (TItem *)(node)->get_owner_if_alive();
    if (owner == NULL) {
        return -1;
    }
    return owner->get_item_id();
}

s32 TWindowSubItem::is_usable(TObjPlayer *player) {
    if ((player->is_action_active() != 0U) || !player->test_action_mask(0x43001E) ||
        player->test_actor_flags(ACTOR_STATUS_FREEZE) || player->check_player_flag1()) {
        return 0;
    }
    return 1;
}

s32 can_destroy_with_parents(TObject *obj) {
    if ((obj != NULL) && obj->all_parents_unqueued_for_destruction()) {
        return 1;
    }
    return 0;
}

void TObjPlayer::swap_inventory_items(s32 first_id, s32 second_id) {
    if (!this->is_locally_controlled()) {
        return;
    }
    if (first_id == -1 || second_id == -1) {
        return;
    }
    if (this->inventory_objects != NULL) {
        this->inventory_objects->swap_items(first_id, second_id);
    }
}

void handle_6x98(game_subcommand *) {}

void TObjPlayer::close_sub_window() {
    TPlyItem *p;
    if (this->is_locally_controlled()) {
        p = this->inventory_objects;
        if (p != 0) {
            p->sort_items();
        }
    }
}

void handle_6x99(game_subcommand *) {}

CsnHit *TObjPlayer::update_actor_ground_y() {
    return update_actor_ground_y_at(get_position_ptr());
}

CsnHit *TObjPlayer::update_actor_ground_y_at(Vec *pos) {
    Vec stack;
    f32 y;
    s32 mask;
    CsnHit *hit;
    stack.x = pos->x;
    y = pos->y;
    stack.y = y + stat_block->proportions;
    stack.z = pos->z;
    hit = csnVectorUnder(&stack, ground_candidates.groups, 0x5F);
    if (hit == NULL) {
        return NULL;
    }
    contact_surface.clear_surface();
    mask = hit->hit_mask;
    if (mask & 0x10) {
        contact_surface.set_grass();
        follow_particles.set_grass_contact_point(&hit->contact[1].point);
    }
    if ((mask & 4) && (player_auxiliary_surfaces_enabled() != 0)) {
        contact_surface.set_water();
        follow_particles.set_surface_contact_point(&hit->contact[2].point);
    }
    if ((mask & 2) && (player_auxiliary_surfaces_enabled() != 0)) {
        contact_surface.set_sand();
        follow_particles.set_surface_contact_point(&hit->contact[3].point);
    }
    if (mask & 8) {
        this->contact_surface.set_foot_stamp();
    }
    if (!(mask & 1)) {
        return NULL;
    }
    position.y = hit->contact[0].point.y;
    VecCopy(&ground_normal, &hit->contact[0].normal);
    return hit;
}

#pragma push
#pragma scheduling off

void calc_wall_slide_point(const Vec *movement, const Vec *normal, Vec *out) {
    f32 component = -vec3_dot(movement, normal);
    out->x = __fmadds(component, normal->x, movement->x);
    out->y = __fmadds(component, normal->y, movement->y);
    out->z = __fmadds(component, normal->z, movement->z);
}

#pragma pop

void calc_move_velocity(const Vec *direction, Vec *out, f32 speed) {
    s32 angle = (s32)(RADIANS_TO_ANGLE * atan2_float(direction->x, direction->z));
    out->x = speed * sin_table_lookup(angle);
    out->y = player_zero;
    out->z = speed * cos_table_lookup(angle);
}

void calc_move(const Vec *movement, const Vec *direction, Vec *out) {
    calc_move_velocity(direction, out, vector_length(movement));
}

// Pushes the move in velocity off the walls it runs into: slides it along a
// wall it meets at a shallow angle, steps around a corner. Returns the wall
// contact that stops it, NULL when the move may go on.
CsnHit *TObjPlayer::apply_wall_response() {
    if (is_multi_view()) {
        s32 angle;
        f32 dx;
        f32 dz;
        f32 reach;
        f32 speed;
        Vec from;
        Vec to;
        angle = (s32)(RADIANS_TO_ANGLE * atan2_float(velocity.x, velocity.z));
        speed = vector_length(&velocity);
        reach = speed + get_body_radius(0);
        dx = reach * sin_table_lookup(angle);
        dz = reach * cos_table_lookup(angle);
        from.x = position.x;
        from.y = player_body_radius + position.y;
        from.z = position.z;
        to.x = from.x + dx;
        to.y = from.y;
        to.z = from.z + dz;
        return csnVector(&from, &to, 0x28A0);
    }

    s32 ray;
    s32 angle;
    Vec *normal;
    WallRayResult *blocked;
    Vec *offset;
    s32 i;
    f32 radius = get_body_radius(0);
    Vec move;
    WallRayQuery query;
    Vec rays[8];
    VecCopy(&move, &velocity);
    move.y = player_zero;
    Vec *origin = &query.origin;
    f32 reach = radius + vector_length(&move);
    query.count = 1;
    query.mask = 0x28A0;
    origin->x = position.x;
    origin->y = player_body_radius + position.y;
    origin->z = position.z;
    query.rays = rays;
    angle = (s32)(RADIANS_TO_ANGLE * atan2_float(move.x, move.z));
    rays[0].x = reach * sin_table_lookup(angle);
    rays[0].y = player_zero;
    rays[0].z = reach * cos_table_lookup(angle);
    query.radius = player_wall_probe_margin + reach;
    blocked = query_wall_radial(&query);
    Vec dir;
    if (blocked != NULL) {
        ray = blocked->index;
        normal = &blocked->header.contact[ray].normal;
        VecCopy(&dir, &move);
        normalize_vector_safe(&dir);
        if (vec3_dot(&dir, normal) > player_wall_facing_limit) {
            Vec end;
            Vec slide;
            Vec step;
            Vec *hit_ray = &query.rays[ray];
            end.x = origin->x + hit_ray->x;
            end.y = origin->y + hit_ray->y;
            end.z = origin->z + hit_ray->z;
            vsub(&blocked->header.contact->point, &end, &dir);
            calc_wall_slide_point(&dir, normal, &slide);
            vsub(origin, &move_target, &dir);
            dir.y = player_zero;
            calc_move(&dir, &slide, &step);
            move_target.x = position.x + step.x;
            move_target.z = position.z + step.z;
            calc_move(&velocity, &slide, &step);
            VecCopy(&velocity, &step);
            blocked = NULL;
        }
    }

    VecCopy(&move, &velocity);
    query.radius = radius;
    query.count = ARRAY_COUNT(rays);
    origin->x = position.x + move.x;
    origin->z = position.z + move.z;
    offset = rays;
    for (i = 0; i < ARRAY_COUNT(rays); i++) {
        offset->x = radius * sin_table_lookup(angle);
        offset->y = player_zero;
        offset->z = radius * cos_table_lookup(angle);
        angle += ANGLE_DEGREES(45);
        offset++;
    }
    WallRayResult *wall = query_prepared_wall_polygons(&query);
    if (wall != NULL) {
        ray = wall->index;
        normal = &wall->header.contact[ray].normal;
        VecCopy(&dir, &move);
        normalize_vector_safe(&dir);
        f32 facing = vec3_dot(&dir, normal);
        if (facing <= player_wall_facing_limit) {
            blocked = wall;
        } else if (facing > player_zero) {
            blocked = NULL;
        } else {
            f32 push = player_velocity_epsilon + wall->depth;
            Vec *wall_normal = &wall->header.contact[ray].normal;
            f32 px = wall_normal->x * push;
            f32 pz = wall_normal->z * push;
            Vec corner;
            corner.x = origin->x + px;
            corner.y = origin->y;
            corner.z = origin->z + pz;
            s32 target = calc_angle_to(&corner, &move_target);
            angle = lerp_angle_half(approach_angle_adaptive(rotation.y, target), target);
            move.x = move_speed.get_speed() * sin_table_lookup(angle);
            move.y = player_zero;
            move.z = move_speed.get_speed() * cos_table_lookup(angle);
            origin->x = corner.x + move.x;
            origin->z = corner.z + move.z;
            Vec first_ray;
            VecCopy(&first_ray, &query.rays[ray]);
            angle = (s32)(RADIANS_TO_ANGLE * atan2_float(move.x, move.z));
            offset = rays;
            for (i = 0; i < ARRAY_COUNT(rays); i++) {
                offset->x = radius * sin_table_lookup(angle);
                offset->y = player_zero;
                offset->z = radius * cos_table_lookup(angle);
                angle += ANGLE_DEGREES(45);
                offset++;
            }
            WallRayResult *next = query_prepared_wall_polygons(&query);
            if (next == NULL) {
                blocked = NULL;
                position.x += px;
                position.z += pz;
            } else {
                Vec next_ray;
                VecCopy(&next_ray, &query.rays[next->index]);
                move.x = -velocity.z;
                move.z = velocity.x;
                f32 side = vec3_dot(&move, &first_ray);
                if (side * vec3_dot(&move, &next_ray) >= player_zero) {
                    blocked = NULL;
                    position.x += px;
                    position.z += pz;
                } else {
                    blocked = wall;
                }
            }
        }
    }
    return reinterpret_cast<CsnHit *>(blocked);
}

void TObjPlayer::get_hand_joint_position(Vec *out_pos) {
    this->get_anim_node_position(get_cast_motion_record()->hand_joint, out_pos);
}

void TObjPlayer::init_effect_5f0() {
    this->actorFlags = (s32)(this->actorFlags | 0x10000);
    anim_state.set_action_id(PLAYER_ACTION_SERVICE_HOLD);
    anim_state.set_animation(this->get_idle_animation());
    anim_state.set_state(0);
    anim_state.set_angle(this->rotation.y);
}

void TObjPlayer::clear_lobby_flag() {
    if (TLobby::connection_lost == 0) {
        clear_actor_flags((u32)0x10000);
    }
}

void TObjPlayer::update_position_history() {
    s32 index;

    if ((this->prev_position.x != this->position.x) || (this->prev_position.z != this->position.z)) {
        index = this->movement_history.index + 1;
        this->movement_history.index = index;
        if (index >= 16) {
            this->movement_history.index = 0;
        }
        this->set_position_history_entry(this->movement_history.index, this->position.x, this->position.z);
    }
    VecCopy(&this->prev_position, &this->position);
    this->contact_surface.save_prev_flags();
}

void TObjPlayer::update_status_effects() {
    appear_fade.update();
    update_target_lock();
    if (this->is_actor_cadence_frame(3)) {
        if (!this->check_flag_02000000()) {
            get_current_floor_area();
            this->room = TScene::find_player_section(this->get_entity_id());
        }
    }
    this->clear_flag_2000000();
    (this->update_evp_status());
    (this->update_poison_status());
    (this->update_action_hold_status());
    (this->update_slow_status());
    (this->update_flag30_timer());
    (this->update_movement_status());
    (this->update_shock_clock());
    (this->update_attack_stat_status());
    (this->update_defense_stat_status());
    if (this->protection.get_frames() <= 0) {
        this->clear_actor_flags((u32)(ACTOR_FLAG_ATTACK_MISSED | ACTOR_FLAG_INVULNERABLE));
    } else {
        TObjPlayer::decrement_clamp(&this->protection.frames, 1);
        set_actor_flags(ACTOR_FLAG_INVULNERABLE);
    }
    if ((this->hp) <= 0) {
        set_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD);
    }
    this->contact_surface.update_timer();
}

void TObjPlayer::check_level_up() {
    s32 i;
    TItem *removed_item;
    s32 j;
    s32 lvl;
    TItem *added_item;
    if (this->is_locally_controlled() && is_current_area_item_enabled()) {
        lvl = this->clamp_nested_index() + 1;
        if (lvl <= TObjPlayer::get_max_level()) {
            if (TObjPlayer::get_current_state_field(get_class_index(), lvl) <= (s32)this->stat_block->exp) {
                PlayerLevelStats before;
                PlayerLevelStats after;
                PlayerLevelStats gain;
                j = 0;
                do {
                    removed_item = TObjPlayer::get_slot_value(this->equipped_items.items, j);
                    if (can_destroy_with_parents((TObject *)removed_item) && removed_item->is_equipped()) {
                        removed_item->remove_equip_stats(1);
                    }
                    j += 1;
                } while (j < EQUIP_SLOT_COUNT);
                before.set(this, this->stat_block, this->attack_params, param_block);
                this->apply_exp_level_growth();
                after.set(this, this->stat_block, this->attack_params, param_block);
                i = 0;
                do {
                    added_item = TObjPlayer::get_slot_value(this->equipped_items.items, i);
                    if (can_destroy_with_parents((TObject *)added_item) && added_item->is_equipped()) {
                        added_item->add_equip_stats(1);
                    }
                    i += 1;
                } while (i < EQUIP_SLOT_COUNT);
                before.calc_delta(&after, &gain);
                TWindowCtrl::create_level_up_window(&gain, ((TObjBase *)this)->get_entity_id());
                this->send_6x30_change_player_level();
            }
        }
    }
}

s32 TObjPlayer::apply_exp_level_growth() {
    s32 i;
    s32 lvl;
    s32 cls;
    PlayerLevelTableRow *e;
    cls = this->get_class_index();
    lvl = clamp_nested_index() + 1;
    for (i = 0; i < TObjPlayer::get_max_level(); i++) {
        if (lvl > TObjPlayer::get_max_level()) {
            break;
        }
        e = get_ply_level_table_row(cls, lvl);
        if (e == NULL) {
            break;
        }
        if (e->get_exp_threshold() > stat_block->exp) {
            break;
        }
        add_stat(e->get_atp_growth());
        add_mst(e->get_mst_growth());
        add_evp(e->get_evp_growth());
        add_hp(e->get_hp_growth());
        add_dfp(e->get_dfp_growth());
        add_ata(e->get_ata_growth());
        stat_block->level = lvl;
        lvl++;
    }
    return 1;
}

void TObjPlayer::send_6x30_change_player_level() {
    G_ChangePlayerLevel_6x30 m;
    player_stats *stats;
    if (this->is_item_area_enabled_here() && ((this == NULL) || !this->obj_isState2_324())) {
        m.init();
        m.header.client_id = this->get_entity_id();
        stats = this->stat_block;
        m.atp = stats->stats.atp;
        m.mst = stats->stats.mst;
        m.evp = stats->stats.evp;
        m.hp = stats->stats.hp;
        m.dfp = stats->stats.dfp;
        m.ata = stats->stats.ata;
        m.level = this->clamp_nested_index();
        m.is_level_down = 0;
        m.send();
    }
}

G_ChangePlayerLevel_6x30 &G_ChangePlayerLevel_6x30::operator=(G_ChangePlayerLevel_6x30 &src) {
    copy_subcommand_header(this, &src);
    atp = src.atp;
    mst = src.mst;
    evp = src.evp;
    hp = src.hp;
    dfp = src.dfp;
    ata = src.ata;
    level = src.level;
    is_level_down = src.is_level_down;
    return *this;
}

void handle_6x30_change_player_level(game_subcommand *subcommand) {
    G_ChangePlayerLevel_6x30 *command = static_cast<G_ChangePlayerLevel_6x30 *>(subcommand);
    G_ChangePlayerLevel_6x30 pkt;
    TObjPlayer *pl;
    f32 f;
    pkt.init();
    pkt = *command;
    pkt.bswap();
    if (!validate_6x30_change_player_level(&pkt)) {
        return;
    }
    pl = (TObjPlayer *)get_player_by_client_id((u16)pkt.header.client_id);
    if (pl == NULL) {
        return;
    }
    if (!pl->is_item_area_enabled_here()) {
        return;
    }
    pl->stat_block->stats.atp = pkt.atp;
    pl->stat_block->stats.mst = pkt.mst;
    pl->stat_block->stats.evp = pkt.evp;
    pl->stat_block->stats.hp = pkt.hp;
    pl->stat_block->stats.dfp = pkt.dfp;
    pl->stat_block->stats.ata = pkt.ata;
    pl->stat_block->level = pkt.level;
    f = pl->get_tp_class_factor();
    pl->recalc_combat_stats(pl->stat_block, NULL, NULL, (f32)(pl->get_class_hp_factor()), f);
    pl->hp = pl->hpmax;
    pl->tp = pl->tpmax;
    if (pl->is_alive_and_ready()) {
        pl->refill_traps();
    }
    if (!pl->check_flag_4()) {
        if (pkt.is_level_down == 1) {
            pl->spawn_level_change_feedback("Level Down");
        } else {
            pl->spawn_level_change_feedback("Level Up");
        }
    }
}

void TObjPlayer::spawn_level_change_feedback(const char *message) {
    notify_volopt_if_ready();
    new TFontSmallHelp(get_entity_id(), -1, 60, message);
    new_child_object(get_entity_id());
    scratch_vec.x = player_zero;
    scratch_vec.y = player_feedback_light_dir_y;
    scratch_vec.z = player_zero;
    player_feedback_light_color.r = player_feedback_light_color.a = player_one;
    player_feedback_light_color.g = player_feedback_light_green;
    player_feedback_light_color.b = player_feedback_light_blue;
    new TActorLight(player_feedback_light_step, &player_feedback_light_color, &scratch_vec, 10, this, tl_07);
    publish_actor_light_scalars(get_entity_id(), player_one, player_half);
}

void TObjPlayer::notify_volopt_if_ready() {
    if (is_locally_controlled()) {
        play_sound_effect(0x51F1E, 0, 0, 0);
    }
}

#pragma push
#pragma scheduling off

void copy_stats(stats *out, const stats *source) {
    out->atp = source->atp;
    out->mst = source->mst;
    out->evp = source->evp;
    out->hp = source->hp;
    out->dfp = source->dfp;
    out->ata = source->ata;
    out->lck = source->lck;
}

#pragma pop

// Base stats of the class plus the growth of every level row up to `level`, each clamped to the class caps.
void apply_class_level_growth(s8 cls, s32 level, stats *st) {
    s32 n;
    s32 i;
    PlayerLevelTableRow *row;
    const player_stats *caps;

    n = TObjPlayer::clamp_index_to_max(level);
    copy_stats(st, get_class_base_stats(cls));
    row = get_ply_level_table_row(cls, 0);
    if (row != NULL) {
        caps = get_class_stat_caps(cls);
        for (i = 0; i < n; i++) {
            ++row;
            TObjPlayer::add_stat_clamped(row->get_atp_growth(), &st->atp, caps->stats.atp);
            TObjPlayer::add_stat_clamped(row->get_mst_growth(), &st->mst, caps->stats.mst);
            TObjPlayer::add_stat_clamped(row->get_evp_growth(), &st->evp, caps->stats.evp);
            TObjPlayer::add_stat_clamped(row->get_hp_growth(), &st->hp, caps->stats.hp);
            TObjPlayer::add_stat_clamped(row->get_dfp_growth(), &st->dfp, caps->stats.dfp);
            TObjPlayer::add_stat_clamped(row->get_ata_growth(), &st->ata, caps->stats.ata);
        }
    }
}

inline EquippedItemSlot::EquippedItemSlot() {
    slot = 0;
    item = NULL;
}

// Battle rule "level": rebuilds the stats as the class base plus the growth of every level row up to
// `level`, then puts back the equipment the new stats still allow (units last, and only over an armor).
void TObjPlayer::apply_battle_level_reset(s32 level) {
    level = clamp_index_to_max(level);

    EquippedItemSlot saved[9];
    s16 result;
    s32 i;

    EquippedItemSlot *e = saved;
    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        TItem *item = get_equipped_item(i);
        if (item != NULL) {
            e->slot = item->get_attach_slot();
            e->item = item;
            e++;
        }
    }
    inventory_objects->set_flag_and_update(this);
    s8 cls = get_class_index();
    stats *base = get_class_base_stats(cls);
    stat_block->stats.atp = base->atp;
    stat_block->stats.mst = base->mst;
    stat_block->stats.evp = base->evp;
    stat_block->stats.hp = base->hp;
    stat_block->stats.dfp = base->dfp;
    stat_block->stats.ata = base->ata;
    stat_block->stats.lck = base->lck;
    PlayerLevelTableRow *row = get_ply_level_table_row(cls, 0);
    if (row != 0) {
        const player_stats *caps = get_class_stat_caps(cls);
        for (i = 0; i < level; i++) {
            ++row;
            add_stat_clamped(row->get_atp_growth(), &stat_block->stats.atp, caps->stats.atp);
            add_stat_clamped(row->get_mst_growth(), &stat_block->stats.mst, caps->stats.mst);
            add_stat_clamped(row->get_evp_growth(), &stat_block->stats.evp, caps->stats.evp);
            add_stat_clamped(row->get_hp_growth(), &stat_block->stats.hp, caps->stats.hp);
            add_stat_clamped(row->get_dfp_growth(), &stat_block->stats.dfp, caps->stats.dfp);
            add_stat_clamped(row->get_ata_growth(), &stat_block->stats.ata, caps->stats.ata);
        }
    }
    stat_block->level = level;
    stat_block->esp = 40;
    stat_block->exp = get_current_state_field(cls, level);
    stat_block->meseta = 300;
    f32 tp_factor = get_tp_class_factor();
    recalc_combat_stats(NULL, NULL, NULL, get_class_hp_factor(), tp_factor);
    hp = hpmax;
    tp = tpmax;
    set_flag_20000();
    EquippedItemSlot *p = saved;
    for (s32 i = 0; i < ARRAY_COUNT(saved); i++, p++) {
        TItem *item = p->item;
        if (item == NULL) {
            break;
        }
        if (!item->is_unit() && item->check_equip_requirements(this, &result)) {
            equip_item_to_slot(item, p->slot);
        }
    }
    EquippedItemSlot *q = saved;
    for (s32 i = 0; i < ARRAY_COUNT(saved); i++, q++) {
        TItem *item = q->item;
        if (item == NULL) {
            break;
        }
        if (item->is_unit() && item->check_equip_requirements(this, &result) && this->get_equipped_armor() != NULL) {
            equip_item_to_slot(item, q->slot);
        }
    }
    clear_flag_20000();
}

void TObjPlayer::update_aim_angle(s32 aim) {
    s32 class_state_field;

    class_state_field = this->get_class_state_field(TObjPlayer::clamp_index_to_max(aim + get_actor_level_index()));
    add_actor_exp(class_state_field - this->obj_getPtr2B0_1C());
}

void TObjPlayer::recalc_stats() {
    f32 tp_class_factor;
    f32 xscale;

    tp_class_factor = this->get_tp_class_factor();
    xscale = this->get_class_hp_factor();
    this->recalc_combat_stats(NULL, NULL, NULL, xscale, tp_class_factor);
    this->clamp_hp();
    this->clamp_tp();
}

s16 TObjPlayer::add_stat(s32 amount) {
    return add_stat_clamped(amount, &this->stat_block->stats.atp, get_class_stat_entry()->stats.atp);
}

s16 TObjPlayer::add_dfp(s32 amount) {
    return add_stat_clamped(amount, &this->stat_block->stats.dfp, get_class_stat_entry()->stats.dfp);
}

s16 TObjPlayer::add_hp(s32 amount) {
    return add_stat_clamped(amount, &this->stat_block->stats.hp, get_class_stat_entry()->stats.hp);
}

s16 TObjPlayer::add_mst(s32 amount) {
    return add_stat_clamped(amount, &this->stat_block->stats.mst, get_class_stat_entry()->stats.mst);
}

s16 TObjPlayer::add_ata(s32 amount) {
    return add_stat_clamped(amount, &this->stat_block->stats.ata, get_class_stat_entry()->stats.ata);
}

s16 TObjPlayer::add_evp(s32 amount) {
    return add_stat_clamped(amount, &this->stat_block->stats.evp, get_class_stat_entry()->stats.evp);
}

s16 TObjPlayer::add_lck(s32 amount) {
    return add_stat_clamped(amount, &this->stat_block->stats.lck, get_class_stat_entry()->stats.lck);
}

s16 TObjPlayer::add_stat_clamped(s32 amount, s16 *stat, s16 max) {
    s16 value;
    s16 excess;

    excess = 0;
    *stat += amount;
    value = *stat;
    if (value < 0) {
        *stat = 0;
    } else {
        excess = value - max;
        if (excess > 0) {
            *stat = max;
        }
    }
    return excess;
}

void handle_6x2E_set_or_clear_player_flags(game_subcommand *subcommand) {
    G_SetOrClearPlayerFlags_6x2E *command = static_cast<G_SetOrClearPlayerFlags_6x2E *>(subcommand);
    G_SetOrClearPlayerFlags_6x2E m;
    TObjPlayer *p;
    m.init();
    m = *command;
    m.bswap();
    if (validate_6x2E_set_or_clear_player_flags(&m.header)) {
        p = (TObjPlayer *)get_player_by_client_id(m.header.client_id);
        if (p != NULL) {
            p->actorFlags = p->actorFlags & m.and_mask;
            p->actorFlags = p->actorFlags | m.or_mask;
        }
    }
}

s32 TObjPlayer::is_matching_id(s16 action) {
    if (this->test_motion_blending() && (action == (s16)this->previous_action)) {
        return 1;
    }
    return 0;
}

void TObjPlayer::rewind_position_history() {
    Vec pos;
    s32 index;
    CsnHit *hit;
    index = this->movement_history.index - 1;
    this->movement_history.index = index;
    if (index < 0) {
        this->movement_history.index = 15;
    }
    get_position_history_entry(this->movement_history.index, &pos.x, &pos.z);
    pos.y = this->position.y;
    hit = csnVectorUnder(&pos, this->ground_candidates.groups, 0x41);
    if (hit != NULL) {
        this->position.x = hit->contact->point.x;
        this->position.y = hit->contact->point.y;
        this->position.z = hit->contact->point.z;
    }
}

void TObjPlayer::damp_planar_velocity() {
    if (this->velocity.x<player_velocity_epsilon &&this->velocity.x> player_velocity_neg_epsilon) {
        this->velocity.x = player_zero;
    } else {
        this->velocity.x *= player_half;
    }
    if (this->velocity.z<player_velocity_epsilon &&this->velocity.z> player_velocity_neg_epsilon) {
        this->velocity.z = player_zero;
    } else {
        this->velocity.z *= player_half;
    }
}

u32 TObjPlayer::resolve_move_collision() {
    Vec p;
    p.x = position.x + velocity.x;
    p.y = position.y + velocity.y;
    p.z = position.z + velocity.z;
    if (this->update_actor_ground_y_at(&p) == 0U) {
        clear_velocity();
        return 1;
    }
    if (apply_wall_response() != 0U) {
        clear_velocity();
        return 2;
    }
    if (has_body_flags(this, 0,
                       COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT) &&
        has_body_flags(this, 0,
                       COLLISION_BODY_BLOCKED_BY_PLAYER | COLLISION_BODY_BLOCKED_BY_ENEMY |
                           COLLISION_BODY_BLOCKED_BY_OBJECT)) {
        clear_velocity();
        return 4;
    }
    if (is_outside_movement_hold(&p.x)) {
        clear_velocity();
        return 3;
    }
    return 0;
}

s32 TObjPlayer::check_actor_blocking_move() {
    Vec pos;
    Vec diff;
    CollisionBody hit;
    pos.x = position.x + velocity.x;
    pos.y = player_zero;
    pos.z = position.z + velocity.z;
    if (test_player_overlap_with_players(this, this, &pos, &hit) != 0) {
        if (hit.flags & COLLISION_BODY_NO_RESPONSE_PLAYER) {
            return 0;
        }
        diff.x = pos.x - hit.center.x;
        diff.y = player_zero;
        diff.z = pos.z - hit.center.z;
        if (vec3_dot(&diff, &velocity) < player_zero) {
            return 1;
        }
    }
    return 0;
}

void TObjPlayer::update_ground_contact() {
    if (this->is_locally_controlled()) {
        if (pad_binding.is_button_held(get_control_button_mask(this->get_entity_id()))) {
            action_palettes.set_primary_bank();
            if (this->photon_blast_gauge.has_ready_flag()) {
                action_palettes.set_secondary_bank();
            }
        } else {
            action_palettes.clear_primary_bank();
            if (this->photon_blast_gauge.has_ready_flag()) {
                action_palettes.clear_secondary_bank();
            }
        }
        refresh_party_cursors();
    }
}

void TObjPlayer::select_contextual_pickup_action() {
    s32 type;
    CursorTarget *cursor;
    TObjCollidable *ent;
    TLockOnCursor *obj;
    obj = this->lock_on_cursor;
    if (obj != NULL) {
        cursor = &obj->selection.target;
        type = CURSOR_ACTION_NONE;
        if (cursor->get_entity_id() != NO_ENTITY_ID) {
            ent = find_entity_by_id(cursor->get_entity_id());
            if (ent != 0) {
                type = ent->get_cursor_action();
                if (type != CURSOR_ACTION_NONE) {
                    switch (type) {
                    case CURSOR_ACTION_PICK_UP:
                        if (test_action_mask(PLAYER_ACTION_MASK_ATTACK)) {
                            type = CURSOR_ACTION_NONE;
                        } else {
                            TItem *item = (TItem *)find_entity_by_id(cursor->get_entity_id());
                            if (this->can_pickup_item_by_id(item) != 0) {
                                if (is_action_input_disabled()) {
                                    enable_palette_slot(ACTION_PALETTE_SLOT_A);
                                }
                            } else {
                                type = CURSOR_ACTION_NONE;
                                if (!is_controls_locked() && pad_binding.is_button_pressed(BUTTON_A)) {
                                    play_sound_effect(0x3816, ent->get_position_ptr(), 0, 1);
                                }
                            }
                        }
                        break;
                    }
                }
            }
        }
        if (type == CURSOR_ACTION_NONE && is_action_input_disabled()) {
            type = 2;
        }
        set_selected_palette_tag_slot(this, 0, 0, ACTION_PALETTE_SLOT_TARGET, type);
        set_selected_palette_tag_slot(this, 0, 1, ACTION_PALETTE_SLOT_TARGET, type);
    }
}

TPlyDispConfigSmth *TObjPlayer::refresh_effect() {
    if (this->photon_blast_gauge.has_ready_flag()) {
        if (action_palettes.test_photon_blast_modifier()) {
            return action_palettes.ref_primary_palette();
        }
        return action_palettes.ref_secondary_palette();
    }
    return action_palettes.ref_primary_palette();
}

TPlyDispConfigSmth *TObjPlayer::select_action_palette(int secondary) {
    if (secondary == 1) {
        return action_palettes.ref_secondary_palette();
    }
    return action_palettes.ref_primary_palette();
}

u16 get_action_palette_mode(TObjPlayer *player, s32 index) {
    return player->refresh_effect()->get_current_tag_mode(index);
}

u16 TObjPlayer::get_action_palette_entry(s32 index) {
    return this->refresh_effect()->get_current_tag_slot(index);
}

#pragma push
#pragma scheduling off

u16 TObjPlayer::select_action_palette_and_apply(s32 secondary, s32 row, s32 index) {
    return this->select_action_palette(secondary)->get_tag_slot(row, index);
}

#pragma pop

#pragma push
#pragma scheduling off

void set_selected_palette_tag_slot(TObjPlayer *player, s32 secondary, s32 row, s32 index, u16 slot) {
    player->select_action_palette(secondary)->set_tag_slot(row, index, slot);
}

#pragma pop

#pragma push
#pragma scheduling off

void TObjPlayer::set_action_palette_entry(s32 secondary, s32 valid, s32 idx, action_palette_mode mode, u16 slot) {
    this->select_action_palette(secondary)->set_tag(valid, idx, mode, slot);
}

#pragma pop

void TObjPlayer::refresh_party_cursors() {
    TObjPlayer::update_party_cursors(refresh_effect(), this);
}

s32 TObjPlayer::is_effect_channel_active(TObjPlayer *player, s32 index) {
    return player->refresh_effect()->is_channel_active(index);
}

s32 TObjPlayer::is_action_channel_available(s32 channel) {
    if (channel == ACTION_PALETTE_SLOT_A) {
        if (is_action_input_disabled()) {
            return 1;
        }
        if (this->has_action_palette_entry()) {
            return 1;
        }
    }
    return this->refresh_effect()->is_channel_active(channel);
}

s32 TObjPlayer::has_action_palette_entry() {
    if ((this->lock_on_cursor != NULL) && (((u16)get_action_palette_entry(ACTION_PALETTE_SLOT_TARGET)) != 0)) {
        return 1;
    }
    return 0;
}

s32 TObjPlayer::is_quest_interaction_blocked() {
    if (this->lock_on_cursor == NULL) {
        return 0;
    }
    switch ((u16)get_action_palette_entry(ACTION_PALETTE_SLOT_TARGET)) {
    case 0:
    case 2:
        return 0;
    case 1:
    default:
        return 0;
    }
}

LockOnActionSlot *TObjPlayer::find_palette_lockon_slot() {
    s32 i;
    LockOnActionSlot *cursor;
    if (lock_on_cursor == NULL) {
        return NULL;
    }
    cursor = lock_on_cursor->action_slots;
    for (i = 0; i < ARRAY_COUNT(lock_on_cursor->action_slots); i++) {
        if (is_active_channel_matching(cursor, action_palette_state.get_mode(), action_palette_state.get_slot())) {
            return cursor;
        }
        cursor++;
    }
    return NULL;
}

void TObjPlayer::action_enable_if_present() {
    TLockOnCursor *m = this->lock_on_cursor;
    if (m)
        m->clear_flag_1_at_1c();
}

void TObjPlayer::release_attached_resource() {
    TLockOnCursor *m = this->lock_on_cursor;
    if (m)
        m->set_flags_bit1();
}

s32 TObjPlayer::get_camera_field() {
    TLockOnCursor *p = this->lock_on_cursor;
    if (p != 0) {
        return p->is_cursor_clear();
    }
    return 0;
}

void TObjPlayer::reset_equip_slots() {
    pad_binding.disable_buttons(0x406);
    disable_palette_slot(ACTION_PALETTE_SLOT_TARGET);
    disable_palette_slot(ACTION_PALETTE_SLOT_A);
    disable_palette_slot(ACTION_PALETTE_SLOT_X);
    disable_palette_slot(ACTION_PALETTE_SLOT_B);
    this->set_state_flags(0x100);
}

void TObjPlayer::init_parts() {
    pad_binding.enable_buttons(0x406);
    enable_all_palette_slots();
    this->clear_state_flags(0x100);
}

s32 TObjPlayer::is_controls_locked() {
    return check_flag(0x100);
}

int TObjPlayer::has_valid_handle() {
    return action_provider->get_body_type();
}

void TObjPlayer::select_class_action_provider() {
    s8 class_index;
    class_index = this->get_class_index();
    {
        switch (class_index) {
        case CHAR_CLASS_HUMAR:
        case CHAR_CLASS_HUCAST:
        case CHAR_CLASS_RAMAR:
        case CHAR_CLASS_RACAST:
        case CHAR_CLASS_FONEWM:
            action_provider->set_body_type(BODY_TYPE_MALE);
            return;
        case CHAR_CLASS_HUNEWEARL:
        case CHAR_CLASS_RACASEAL:
        case CHAR_CLASS_FONEWEARL:
            action_provider->set_body_type(BODY_TYPE_FEMALE);
            return;
        case CHAR_CLASS_FOMARL:
            action_provider->set_body_type(BODY_TYPE_FOMARL);
            return;
        case CHAR_CLASS_HUCASEAL:
            action_provider->set_body_type(BODY_TYPE_HUCASEAL);
            return;
        case CHAR_CLASS_FOMAR:
            action_provider->set_body_type(BODY_TYPE_FOMAR);
            return;
        case CHAR_CLASS_RAMARL:
            action_provider->set_body_type(BODY_TYPE_RAMARL);
            break;
        }
    }
}

void TObjPlayer::apply_input_mode() {
    s32 class_flags;

    class_flags = get_class_flags();
    if (class_flags & CLASS_FLAG_HUNTER) {
        this->set_input_mode(CLASS_TYPE_HUNTER);
        return;
    }
    if (class_flags & CLASS_FLAG_RANGER) {
        this->set_input_mode(CLASS_TYPE_RANGER);
        return;
    }
    this->set_input_mode(CLASS_TYPE_FORCE);
}

void TObjPlayer::set_move_mode_from_class_flags() {
    s32 class_flags;

    class_flags = this->get_class_flags();
    if (class_flags & CLASS_FLAG_ANDROID) {
        this->set_move_mode(RACE_ANDROID);
        return;
    }
    if (class_flags & CLASS_FLAG_NEWMAN) {
        this->set_move_mode(RACE_NEWMAN);
        return;
    }
    this->set_move_mode(RACE_HUMAN);
}

s32 TObjPlayer::get_clamped_index() {
    s32 index;

    index = this->input_mode;
    if ((index < 0) || (index >= CLASS_TYPE_NONE)) {
        return 0;
    }
    return index;
}

void TObjPlayer::init_trait_flags() {
    this->target_attribute_mask = 0;
    if (get_class_flags() & CLASS_FLAG_ANDROID) {
        this->add_target_attributes(TARGET_ATTRIBUTE_MACHINE);
    } else {
        this->add_target_attributes(TARGET_ATTRIBUTE_NATIVE);
    }
    if (get_class_flags() & CLASS_FLAG_RANGER) {
        this->add_target_attributes(0x20);
    }
}

void send_impose_hold(TObjPlayer *player, int frames) {
    send_6x2C_impose_hold(player_zero, player, player->get_position_ptr(), frames, 0);
}

void TObjPlayer::play_effect(TObjPlayer *player, s32 effect_id, s32 mode) {
    send_6x2C_impose_hold(player_zero, player, player->get_position_ptr(), effect_id, mode);
}

void send_6x2C_impose_hold(f32 radius, TObjPlayer *player, Vec *pos, s32 frames, s32 mode) {
    G_ImposeHold_6x2C pkt;
    if (player == NULL || !player->obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = player->get_entity_id();
        pkt.effect_type = mode;
        pkt.frames = frames;
        pkt.pos.x = pos->x;
        pkt.pos.z = pos->z;
        pkt.trigger_radius2 = radius * radius;
        pkt.send();
    }
}

void handle_6x2C_impose_hold(game_subcommand *subcommand) {
    G_ImposeHold_6x2C *command = static_cast<G_ImposeHold_6x2C *>(subcommand);
    G_ImposeHold_6x2C pkt;
    TObjPlayer *player;
    pkt.init();
    pkt = *command;
    pkt.bswap();
    if (!validate_6x2C_impose_hold(&pkt)) {
        return;
    }
    player = get_player_by_client_id(pkt.header.client_id);
    if (player == 0) {
        return;
    }
    player->movement_hold.set_effect_type(pkt.effect_type);
    player->movement_hold.set_frames(pkt.frames);
    player->movement_hold.set_center(pkt.pos.x, pkt.pos.z);
    player->movement_hold.set_radius_sq(pkt.trigger_radius2);
    player->set_state_flags(1);
    if (!player->check_flag_4() && player->is_on_current_floor()) {
        TObjEneHoldEffect::create(player, pkt.effect_type, pkt.frames);
    }
}

void send_release_hold(TObjPlayer *player) {
    G_ReleaseHold_6x2D pkt;

    if ((player == NULL) || !player->obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = player->get_entity_id();
        pkt.send();
    }
}

G_ReleaseHold_6x2D &G_ReleaseHold_6x2D::operator=(G_ReleaseHold_6x2D &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x2D_release_hold(game_subcommand *subcommand) {
    G_ReleaseHold_6x2D *command = static_cast<G_ReleaseHold_6x2D *>(subcommand);
    G_ReleaseHold_6x2D pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x2D_release_hold(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->clear_state_flags(1);
        }
    }
}

s32 TObjPlayer::is_outside_movement_hold(f32 *pos) {
    f32 *center;
    f32 x, y, z;
    f32 dx, dz;
    if (!check_player_flag1()) {
        return 0;
    }
    center = movement_hold.get_center();
    x = center[0];
    y = pos[0];
    z = center[1];
    dx = x - y;
    dz = z - pos[2];
    return (u32)__cntlzw(movement_hold.get_radius_sq() > __fmadds(dx, dx, dz * dz)) >> 5;
}

PlayerSyncRecord::PlayerSyncRecord() {
    s32 i;
    client_id = NO_ENTITY_ID;
    room_id = 0;
    game_flags = 0;
    position.x = position.y = position.z = player_zero;
    angle[0] = angle[1] = angle[2] = 0;
    phase = 0;
    current_hp = 0;
    hp_material_bonus = 0;
    tp_material_bonus = 0;
    language = 0;
    area = 0;
    floor = 0;
    player_flags = 0;
    for (i = 0; i < 19; i++) {
        technique_levels[i] = get_item_count_max();
    }
}

void TObjPlayer::fill_player_record(PlayerSyncRecord *record) {
    s32 j;
    s32 i;
    s16 saved_hp;
    s16 saved_tp;
    u32 flags;
    record->client_id = get_entity_id();
    record->room_id = alt_room;
    record->game_flags = actorFlags & ~ACTOR_FLAG_HIDDEN;
    VecCopy(&record->position, &position);
    copy_xyz(record->angle, &rotation);
    record->phase = mode;
    record->current_hp = hp;
    for (i = 0; i < ARRAY_COUNT(record->status_effects); i++) {
        record->status_effects[i] = status_effects[i];
    }
    record->guild_card_tag.copy_from(&guild_card_tag);
    record->pk_state = pk_state;
    record->telepipe = telepipe;
    record->death_flags = death_flags;
    record->hold_state = movement_hold;
    record->area = get_area();
    record->floor = get_floor();
    record->player_flags = state_flags;
    record->language = get_language();
    copy_player_visual_record(&record->visual, (disp_data_part2 *)&appearance);
    record->inventory.count = inventory_objects->run_state_query(record->inventory.items);
    saved_hp = get_actor_hp();
    saved_tp = get_actor_tp();
    for (i = 0; i != EQUIP_SLOT_COUNT; i++) {
        TItem *item = get_equipped_item(i);
        if (item != NULL) {
            item->remove_equip_stats(1);
        }
    }
    record->stats = *stat_block;
    record->hp_material_bonus = get_hp_bonus();
    record->tp_material_bonus = get_tp_bonus();
    record->set_power_materials_used(get_power_materials_used());
    record->set_mind_materials_used(get_mind_materials_used());
    record->set_evade_materials_used(get_evade_materials_used());
    record->set_def_materials_used(get_def_materials_used());
    record->set_luck_materials_used(get_luck_materials_used());
    for (i = 0; i < 19; i++) {
        TObjPlayer::split_capped_value(technique_state.get_learned_level(i), &record->technique_levels[i],
                                       (u8 *)&record->inventory.items[i].m_present[2]);
    }
    for (j = 0; j != EQUIP_SLOT_COUNT; j++) {
        TItem *item = get_equipped_item(j);
        if (item != NULL) {
            item->add_equip_stats(1);
        }
    }
    set_hp_clamped(saved_hp);
    set_tp(saved_tp);
    encode_player_record_inventory(record);
    flags = pending_actions.get_bits();
    record->inventory.items[0].m_present[3] = flags;
    record->inventory.items[1].m_present[3] = (u8)(flags >> 8);
    record->inventory.items[2].m_present[3] = (u8)(flags >> 16);
    record->inventory.items[3].m_present[3] = (u8)(flags >> 24);
    record->set_class_flag_0(get_mag_level());
    record->set_class_flag_1(get_class_flag_1());
    record->set_class_flag_2(get_battle_mode());
    TLobby::bswap_player_data(record);
}

TObjPlayer *TObjPlayer::get_battle_ctrl_flag(u16 id) {
    TObjPlayer *player;

    player = get_player_by_client_id(id);
    if ((player != NULL) && player->is_on_current_floor()) {
        return player;
    }
    return NULL;
}

void TObjPlayer::apply_material_color_override() {
    if (!(this->render_material_state.get_alpha() >= player_one)) {
        set_default_alpha_blend();
        model_render_flags |= 0x810;
        set_chunk_material_override_pair(-1, NJD_FST_UA);
        set_constant_material(&this->render_material_state.fade_color);
    }
}

void TObjPlayer::clear_action_flag() {
    if (!is_count_positive(&this->inventory_objects->list.count) && (this->is_action_active() != 0U)) {
        this->clear_action_active_flag();
        send_release_hold(this);
    }
}

void TObjPlayer::update_facing_vector() {
    facing.x = sin_table_lookup(rotation.y);
    facing.y = player_zero;
    facing.z = cos_table_lookup(rotation.y);
    update_ground_contact();
    if (this->lock_on_cursor != NULL) {
        this->lock_on_cursor->reset_slots();
    }
    this->contact_surface.check_surface_exit();
}

void submit_target_to_player_cursor(TObjCollidable *target, s32 id) {
    s32 i;
    TObjPlayer *player;
    LockOnActionSlot *entry;
    if (target == NULL || (u16)id == NO_ENTITY_ID || (u16)id >= FIRST_ENEMY_ID) {
        return;
    }
    player = (TObjPlayer *)get_player_by_client_id((u16)id);
    if (player != NULL && player->lock_on_cursor != NULL) {
        for (i = 0; i < ARRAY_COUNT(player->lock_on_cursor->action_slots); i++) {
            entry = &player->lock_on_cursor->action_slots[i];
            if (entry->get_selected_entry() != 0) {
                TMainCursor::try_add_target_candidate(entry, target, player, &player->lock_on_cursor->nearest_target);
            }
        }
    }
}

void submit_cursor_candidate(TObjCollidable *target, s32) {
    s32 j;
    s32 i;
    TObjPlayer *o;
    TObjPlayer **pp;
    if (target != 0) {
        pp = player_slot_table;
        for (i = 0; i < 4; i++) {
            o = *pp++;
            if (o != 0 && o->lock_on_cursor != 0) {
                for (j = 0; j < ARRAY_COUNT(o->lock_on_cursor->action_slots); j++) {
                    LockOnActionSlot *c = &o->lock_on_cursor->action_slots[j];
                    if (c->get_selected_entry() != 0) {
                        TMainCursor::try_add_target_candidate(c, target, o, &o->lock_on_cursor->nearest_target);
                    }
                }
            }
        }
    }
}

u16 TObjPlayer::get_battle_ctrl_id(u16 client) {
    TLockOnCursor *cursor;
    TObjPlayer *player;

    player = (TObjPlayer *)get_player_by_client_id(client);
    if (player == NULL) {
        return NO_ENTITY_ID;
    }
    cursor = player->lock_on_cursor;
    if (cursor == NULL) {
        return NO_ENTITY_ID;
    }
    return cursor->selection.target.get_entity_id();
}

void TObjPlayer::update_subsystems() {
    if (this->is_locally_controlled()) {
        this->check_level_up();
        sync_status_effect_flags();
        clear_action_flag();
        this->update_target();
        if (this->check_player_flag1() && (this->movement_hold.get_frames() >= 0) &&
            (this->movement_hold.count_down() == 0)) {
            send_release_hold(this);
        }
        this->battle_music.update_music(this);
        if (scale_state.is_scaled()) {
            scale_state.update_camera();
        }
    }
}

s32 TObjPlayer::is_target_valid() {
    if (this->lock_on_cursor == NULL) {
        return 0;
    }
    if (((u16)this->interactor != NO_ENTITY_ID) || is_controls_locked() || !this->lock_on_cursor->is_cursor_clear() ||
        this->is_hold_flag_set() || !test_action_mask(0x1E)) {
        return 0;
    }
    return 1;
}

void TObjPlayer::update_target() {
    u16 current_target_id;

    current_target_id = TObjPlayer::get_current_target_id();
    if ((current_target_id == NO_ENTITY_ID) || (current_target_id == this->get_entity_id())) {
        this->photon_blast_gauge.reset_targets();
        return;
    }
    this->photon_blast_gauge.decrement_donation_state();
    if (this->can_use_action()) {
        this->photon_blast_gauge.donate_to_photon_blast(this, current_target_id);
    }
}

void TObjPlayer::play_photon_blast_feedback() {
    this->follow_particles.emit_photon_blast_feedback();
    this->play_sound_if_on_floor(0x22D21);
}

s32 TObjPlayer::can_use_action() {
    if (!pad_binding.is_button_pressed(BUTTON_Y)) {
        return 0;
    }
    if (is_controls_locked()) {
        return 0;
    }
    if (this->test_action_mask(PLAYER_ACTION_MASK_PHOTON_BLAST)) {
        return 0;
    }
    return this->photon_blast_gauge.is_ready() ? 1 : 0;
}

s32 TObjPlayer::get_recovery_need_flags() {
    s32 flags;
    flags = 0;
    if ((s16)this->hp < (s16)this->hpmax) {
        flags |= 1;
    }
    if (this->tp < this->tpmax) {
        flags |= 2;
    }
    if (test_actor_flags(ACTOR_STATUS_AILMENT_MASK)) {
        flags |= 4;
    }
    switch (this->get_status_effect_type(STATUS_SLOT_ATTACK)) {
    case ATTACK_KIND_JELLEN:
        flags |= 4;
        break;
    }
    switch (this->get_status_effect_type(STATUS_SLOT_DEFENSE)) {
    case ATTACK_KIND_ZALURE:
        flags |= 4;
        break;
    }
    return flags;
}

void TObjPlayer::send_use_medical_center() {
    G_UseMedicalCenter_6x31 pkt;

    if (this == NULL || !obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = get_entity_id();
        pkt.send();
    }
}

G_UseMedicalCenter_6x31 &G_UseMedicalCenter_6x31::operator=(G_UseMedicalCenter_6x31 &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x31_use_medical_center(game_subcommand *subcommand) {
    G_UseMedicalCenter_6x31 *command = static_cast<G_UseMedicalCenter_6x31 *>(subcommand);
    G_UseMedicalCenter_6x31 pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x31_use_medical_center(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->recover_full();
        }
    }
}

void TObjPlayer::recover_full() {
    this->restore_hp_and_tp();
    this->clear_all_status_effects();
    this->clear_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE | ACTOR_FLAG_DEAD);
    this->clear_state_flags(1);
}

void TObjPlayer::send_medical_center_revive_all_players() {
    G_MedicalCenterReviveAllPlayers_6x32 pkt;

    if (this == NULL || !obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = get_entity_id();
        pkt.send();
    }
}

void handle_6x32_medical_center_revive_all_players(game_subcommand *) {
    s32 i;
    TObjPlayer *p;
    TObjPlayer **pp = player_slot_table;
    for (i = 0; i < 4; i++, pp++) {
        p = *pp;
        if (p != NULL && p->obj_isState3_324()) {
            p->recover_full();
        }
    }
}

void TObjPlayer::send_6xA1_player_id() {
    G_RevivePlayer_V3_BB_6xA1 pkt;

    if ((this == NULL) || !this->obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = get_entity_id();
        pkt.send();
    }
}

G_RevivePlayer_V3_BB_6xA1 &G_RevivePlayer_V3_BB_6xA1::operator=(G_RevivePlayer_V3_BB_6xA1 &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6xA1_revive_player_v3(game_subcommand *subcommand) {
    G_RevivePlayer_V3_BB_6xA1 *command = static_cast<G_RevivePlayer_V3_BB_6xA1 *>(subcommand);
    G_RevivePlayer_V3_BB_6xA1 pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6xA1_revive_player_v3(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->revive();
        }
    }
}

void TObjPlayer::revive() {
    restore_hp_tp();
    clear_all_status_effects();
    clear_actor_flags((u32)(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE | ACTOR_FLAG_DEAD));
    clear_state_flags(1);
}

void TObjPlayer::restore_hp_tp() {
    if (!TObjPlayer::is_in_quest() && this->is_item_area_enabled_here() && !is_technique_ready() &&
        !obj_isState3_324()) {
        set_hp_clamped((s16)((s16)this->hpmax / 2));
        return;
    }
    set_hp_clamped(this->hpmax);
    set_tp(this->tpmax);
}

void TObjPlayer::play_footstep_sound(f32 first_frame, f32 second_frame) {
    if (test_ordered_anim_markers(first_frame, second_frame) != 0) {
        this->play_sound_if_on_floor(this->get_footstep_floor_index());
    }
}

void TObjPlayer::emit_footstep_effect(f32 first_frame, f32 second_frame) {
    s32 marker;
    s32 contact_surface_type;
    if (!this->is_body_collision_inactive() &&
        (marker = ((s32)test_ordered_anim_markers(first_frame, second_frame)), ((marker == 0) == 0))) {
        contact_surface_type = this->contact_surface.get_contact_surface_type();
        switch (contact_surface_type) {
        case CONTACT_SURFACE_TYPE_GRASS:
            emit_grass_footstep_effect(&this->follow_particles);
            return;
        case CONTACT_SURFACE_TYPE_WATER:
            emit_water_footstep_effect(&this->follow_particles);
            return;
        case CONTACT_SURFACE_TYPE_SAND:
            emit_sand_footstep_effect(&this->follow_particles);
            return;
        case CONTACT_SURFACE_TYPE_FOOT_STAMP:
            this->update_foot_stamp(marker);
            return;
        case CONTACT_SURFACE_TYPE_NONE:
            if (this->contact_surface.is_timer_running()) {
                this->update_foot_stamp(marker);
            }
            break;
        }
    }
}

// 1 when the motion passes first_frame, 2 when it passes second_frame.
s32 TObjPlayer::test_ordered_anim_markers(f32 first_frame, f32 second_frame) {
    if (is_passing_frame(first_frame)) {
        return 1;
    }
    return is_passing_frame(second_frame) ? 2 : 0;
}

void TObjPlayer::update_foot_stamp(int marker) {
    if (marker == 1) {
        TObjPlayer::clear_foot_stamp(&this->follow_particles, this);
    } else if (marker == 2) {
        TObjPlayer::enable_foot_stamp(&this->follow_particles, this);
    }
}

s32 TObjPlayer::classify_action_state() {
    s8 class_index;

    class_index = this->get_class_index();
    switch (class_index) {
    case CHAR_CLASS_RACASEAL:
    case CHAR_CLASS_HUCASEAL:
    case CHAR_CLASS_HUCAST:
        return 1;
    case CHAR_CLASS_RACAST:
        return 2;
    default:
        return 0;
    }
}

void TObjPlayer::hold_battle_music() {
    battle_music.set_quest_held();
}

void TObjPlayer::release_battle_music() {
    battle_music.clear_quest_held();
}

void TObjPlayer::start_battle_music() {
    battle_music.start_music();
}

void TObjPlayer::stop_battle_music() {
    battle_music.stop_music();
}

s32 TObjPlayer::execute_palette_action(s32 slot, TObjCollidable *target) {
    s16 kind;
    s16 act;
    kind = get_action_palette_mode(this, slot);
    act = get_action_palette_entry(slot);
    action_palette_state.set_mode(kind);
    action_palette_state.set_slot(act);
    switch (kind) {
    case ACTION_PALETTE_MODE_NONE:
        return 0;
    case ACTION_PALETTE_MODE_INTERACT:
        if (target == NULL) {
            return 0;
        }
        if (is_target_valid()) {
            target->interact(this->get_entity_id());
            return 1;
        }
        break;
    case ACTION_PALETTE_MODE_ATTACK:
        this->attack_state.set_attack_kind(act);
        if (this->check_mode_action(act)) {
            if (pad_binding.get_stick_magnitude() >= player_stick_deadzone) {
                this->rotation.y = calc_scaled_value(pad_binding.get_stick_angle());
            }
            run_action_state_phase(PLAYER_ACTION_ATTACK1, PLAYER_ACTION_PHASE_REQUEST);
            return 1;
        }
        break;
    case ACTION_PALETTE_MODE_TECHNIQUE:
        if (this->try_camera_action((s32)act) != 0) {
            technique_state.set_technique_id(act);
            run_action_state_phase(PLAYER_ACTION_TECHNIQUE, PLAYER_ACTION_PHASE_REQUEST);
            return 1;
        }
        break;
    case ACTION_PALETTE_MODE_ITEM:
        if (can_use_camera_field() && dispatch_palette_action(act) != 0) {
            return 1;
        }
        break;
    case ACTION_PALETTE_MODE_PHOTON_BLAST:
        if (check_conditions(act)) {
            this->photon_blast_gauge.set_blast(act);
            run_action_state_phase(PLAYER_ACTION_PHOTON_BLAST, PLAYER_ACTION_PHASE_REQUEST);
            return 1;
        }
        break;
    case ACTION_PALETTE_MODE_PALETTEX:
        if (TObjPlayer::is_player_valid_target(this->get_entity_id())) {
            run_palettex_callback(this->get_entity_id());
        }
        break;
    default:
        return 0;
    }
    return 0;
}

s32 TObjPlayer::handle_palette_button_input() {
    if (pad_binding.is_button_pressed(BUTTON_A) && is_palette_slot_enabled(ACTION_PALETTE_SLOT_A)) {
        s32 slot;
        TObjCollidable *target;
        if (has_action_palette_entry()) {
            target = find_entity_by_id(this->lock_on_cursor->selection.target.get_entity_id());
            slot = ACTION_PALETTE_SLOT_TARGET;
        } else {
            target = 0;
            slot = ACTION_PALETTE_SLOT_A;
        }
        if (execute_palette_action(slot, target) != 0) {
            TWindowCtrl::dispatch_to_child(this->get_entity_id(), ACTION_PALETTE_SLOT_A);
            return 1;
        }
    } else if (pad_binding.is_button_pressed(BUTTON_X) && is_palette_slot_enabled(ACTION_PALETTE_SLOT_X)) {
        if (is_palettex_activated(this->get_entity_id()) && this->action_palettes.is_primary_first_bank()) {
            if (TObjPlayer::is_player_valid_target(this->get_entity_id())) {
                run_palettex_callback(this->get_entity_id());
            }
        } else if (this->execute_palette_action(ACTION_PALETTE_SLOT_X, 0) != 0) {
            TWindowCtrl::dispatch_to_child(this->get_entity_id(), ACTION_PALETTE_SLOT_X);
            return 1;
        }
    } else if (pad_binding.is_button_pressed(BUTTON_B) && is_palette_slot_enabled(ACTION_PALETTE_SLOT_B) &&
               this->execute_palette_action(ACTION_PALETTE_SLOT_B, 0) != 0) {
        TWindowCtrl::dispatch_to_child(this->get_entity_id(), ACTION_PALETTE_SLOT_B);
        return 1;
    }
    return 0;
}

void TObjPlayer::disable_palette_slot(s32 slot) {
    action_palette_state.disable_slot(slot);
}

void TObjPlayer::enable_palette_slot(s32 slot) {
    action_palette_state.enable_slot(slot);
}

void TObjPlayer::enable_all_palette_slots() {
    action_palette_state.enable_all_slots();
}

s32 TObjPlayer::is_palette_slot_enabled(s32 slot) {
    return action_palette_state.is_slot_enabled(slot);
}

s32 TObjPlayer::dispatch_palette_action(u32 act) {
    switch (act) {
    case ACTION_PALETTE_ITEM_MONOMATE:
        return ((s32)try_use_item_by_type(ITEM_TYPE_TOOL, TOOL_GROUP_MATE, 0));
    case ACTION_PALETTE_ITEM_DIMATE:
        return ((s32)try_use_item_by_type(ITEM_TYPE_TOOL, TOOL_GROUP_MATE, 1));
    case ACTION_PALETTE_ITEM_TRIMATE:
        return ((s32)try_use_item_by_type(ITEM_TYPE_TOOL, TOOL_GROUP_MATE, 2));
    case ACTION_PALETTE_ITEM_MONOFLUID:
        return ((s32)try_use_item_by_type(ITEM_TYPE_TOOL, TOOL_GROUP_FLUID, 0));
    case ACTION_PALETTE_ITEM_DIFLUID:
        return ((s32)try_use_item_by_type(ITEM_TYPE_TOOL, TOOL_GROUP_FLUID, 1));
    case ACTION_PALETTE_ITEM_TRIFLUID:
        return ((s32)try_use_item_by_type(ITEM_TYPE_TOOL, TOOL_GROUP_FLUID, 2));
    case ACTION_PALETTE_ITEM_ANTIDOTE:
        return ((s32)try_use_item_by_type(ITEM_TYPE_TOOL, TOOL_GROUP_STATUS_CURE, 0));
    case ACTION_PALETTE_ITEM_ANTIPARALYSIS:
        return ((s32)try_use_item_by_type(ITEM_TYPE_TOOL, TOOL_GROUP_STATUS_CURE, 1));
    case ACTION_PALETTE_ITEM_SOL_ATOMIZER:
        return check_can_add_item((s8)ITEM_TYPE_TOOL, (s8)TOOL_GROUP_SOL_ATOMIZER);
    case ACTION_PALETTE_ITEM_MOON_ATOMIZER:
        return check_can_add_item((s8)ITEM_TYPE_TOOL, (s8)TOOL_GROUP_MOON_ATOMIZER);
    case ACTION_PALETTE_ITEM_STAR_ATOMIZER:
        technique_state.reset_slots();
        return check_can_add_item((s8)ITEM_TYPE_TOOL, (s8)TOOL_GROUP_STAR_ATOMIZER);
    case ACTION_PALETTE_ITEM_TELEPIPE:
        return check_can_add_item((s8)ITEM_TYPE_TOOL, (s8)TOOL_GROUP_TELEPIPE);
    case ACTION_PALETTE_ITEM_TRAP_VISION:
        return check_can_add_item((s8)ITEM_TYPE_TOOL, (s8)TOOL_GROUP_TRAP_VISION);
    case ACTION_PALETTE_ITEM_FIRE_TRAP:
        return send_trap_packet(TRAP_KIND_FIRE);
    case ACTION_PALETTE_ITEM_FREEZE_TRAP:
        return send_trap_packet(TRAP_KIND_FREEZE);
    case ACTION_PALETTE_ITEM_SLOW_TRAP:
        return send_trap_packet(TRAP_KIND_SLOW);
    case ACTION_PALETTE_ITEM_CONFUSE_TRAP:
        return send_trap_packet(TRAP_KIND_CONFUSE);
    default:
        return 0;
    }
}

s32 TObjPlayer::can_use_camera_field() {
    if (is_controls_locked() || (this->get_camera_field() == 0) || !is_current_area_item_enabled()) {
        return 0;
    }
    return 1;
}

s32 TObjPlayer::can_use_item(TItem *item) {
    LockOnActionSlot *slot;
    if (is_technique_ready() && lobby_rule_settings.get_tool_mode() == TOOL_MODE_FORBID_ALL) {
        return 0;
    }
    switch (item->get_item_type()) {
    case ITEM_TYPE_TOOL:
        switch (item->get_item_group()) {
        case TOOL_GROUP_MATE:
            if (this->hp >= this->hpmax) {
                return 0;
            }
            break;
        case TOOL_GROUP_FLUID:
            if (this->tp >= this->tpmax) {
                return 0;
            }
            break;
        case TOOL_GROUP_STATUS_CURE:
            switch (item->get_item_index()) {
            case 0:
                if (!test_actor_flags(ACTOR_STATUS_POISON)) {
                    return 0;
                }
                break;
            case 1:
                if (!test_actor_flags(ACTOR_STATUS_PARALYSIS)) {
                    return 0;
                }
                break;
            }
            break;
        case TOOL_GROUP_SOL_ATOMIZER:
            if (!(get_recovery_need_flags() & 4)) {
                return 0;
            }
            break;
        case TOOL_GROUP_MOON_ATOMIZER:
            if (this->lock_on_cursor != NULL) {
                slot = this->lock_on_cursor->find_by_pos(ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_MOON_ATOMIZER);
                if (slot == NULL) {
                    return 0;
                }
                if (slot->target_records.get_record(0)->get_entity_id() == NO_ENTITY_ID) {
                    return 0;
                }
            }
            break;
        case TOOL_GROUP_TELEPIPE:
            if (!is_warp_enabled()) {
                return 0;
            }
            break;
        }
        break;
    }
    return 1;
}

s32 TObjPlayer::check_can_add_item(s8 kind, s8 group) {
    TItemData item_data;

    item_data.init();
    item_data.data1.data_u8[0] = kind;
    item_data.data1.data_u8[1] = group;
    TItemList *node_5996 = this->inventory_objects->set_mode_and_refresh_object(&item_data);
    if (node_5996 == 0U) {
        return 0;
    }
    TItem *owner = (TItem *)node_5996->get_owner_if_alive();
    if (owner == NULL) {
        return 0;
    }
    if (try_send_6x27_use_item(this, owner->get_item_id()) == 0) {
        return 0;
    }
    TItemList *node_6006 = this->inventory_objects->set_mode_and_refresh_object(&item_data);
    if (node_6006 == 0U) {
        return 0;
    }
    TObject *obj = (TObject *)node_6006->get_owner_if_alive();
    if (obj == NULL) {
        return 0;
    }
    return obj->all_parents_unqueued_for_destruction() ? 1 : 0;
}

int TObjPlayer::try_use_item_by_type(int kind, int group, int subgroup) {
    TItemData item_data;
    item_data.init();
    item_data.data1.data_u8[0] = kind;
    item_data.data1.data_u8[1] = group;
    item_data.data1.data_u8[2] = subgroup;
    TItemList *node_6022 = this->inventory_objects->set_mode_and_refresh_object(&item_data);
    if (node_6022 == 0U) {
        return 0;
    }
    TItem *owner = (TItem *)node_6022->get_owner_if_alive();
    if (owner == NULL) {
        return 0;
    }
    if (try_send_6x27_use_item(this, owner->get_item_id()) == 0) {
        return 0;
    }
    TItemList *node_6032 = this->inventory_objects->set_mode_and_refresh_object(&item_data);
    if (node_6032 == 0U) {
        return 0;
    }
    TObject *obj = (TObject *)node_6032->get_owner_if_alive();
    if (obj == NULL) {
        return 0;
    }
    return obj->all_parents_unqueued_for_destruction() ? 1 : 0;
}

void TObjPlayer::disable_action_input() {
    this->set_state_flags(0x400);
    disable_palette_slot(ACTION_PALETTE_SLOT_A);
    disable_palette_slot(ACTION_PALETTE_SLOT_X);
    disable_palette_slot(ACTION_PALETTE_SLOT_B);
}

void TObjPlayer::disable_primary_action_input() {
    this->set_state_flags(0x400);
    disable_palette_slot(ACTION_PALETTE_SLOT_A);
}

void TObjPlayer::enable_action_input() {
    clear_state_flags(0x400);
    enable_all_palette_slots();
}

s32 TObjPlayer::is_action_input_disabled() {
    return check_flag(0x400);
}

void TObjPlayer::disable_warp() {
    this->set_state_flags(4096);
}

void TObjPlayer::enable_warp() {
    this->clear_state_flags(4096);
}

int TObjPlayer::is_warp_enabled() {
    return check_flag(4096) == 0;
}

s32 TObjPlayer::create_return_city_window() {
    if (this->is_locally_controlled() && (this->return_city_window == NULL) && (this->death_fade != NULL)) {
        this->return_city_window = new TWindowReturnCity(tl_07, (u16)this->get_entity_id());
        return 1;
    }
    return 0;
}

void TObjPlayer::stop_battle() {
    this->set_return_destination(PLAYER_RETURN_MEDICAL_CENTER);
}

void complete_deferred_player_death(TDeathTintFade *fade) {
    u8 lvl;
    s16 aim;
    u16 attacker_kind;
    TObjPlayer *p;
    p = get_player_by_client_id(fade->get_viewport_index());
    if (p == NULL) {
        return;
    }
    p->death_flags.clear(2);
    if (p->try_pickup_item() != 0) {
        return;
    }
    if (is_technique_ready()) {
        if (lobby_rule_settings.get_respawn_mode() == RESPAWN_MODE_FORBID) {
            p->send_6x4E_player_revivable();
            return;
        }
        if (lobby_rule_settings.get_respawn_mode() == RESPAWN_MODE_LIMIT_LIVES &&
            decrement_timer(&p->battle_score.timer) == 0) {
            p->send_6x4E_player_revivable();
            return;
        }
        p->send_respawn_position();
        aim = lobby_rule_settings.get_death_level_up();
        attacker_kind = get_entity_id_kind(p->get_attacker_id());
        if (aim != 0 && (attacker_kind == FIRST_PLAYER_ID || attacker_kind == FIRST_ENEMY_ID)) {
            p->update_aim_angle(aim);
        }
        if ((lvl = (u8)lobby_rule_settings.get_death_tech_level_up()) != 0 &&
            (attacker_kind == FIRST_PLAYER_ID || attacker_kind == FIRST_ENEMY_ID)) {
            p->send_level_up_all_techniques(lvl);
        }
        p->resurrect();
        return;
    }
    if (TObjPlayer::is_camera_mode_active()) {
        p->send_6x4E_player_revivable();
        return;
    }
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        if (TObjPlayer::is_in_quest()) {
            if (p->get_return_destination() == PLAYER_RETURN_HUNTERS_GUILD) {
                p->prepare_guild_return(0);
                return;
            }
            p->prepare_hospital_return();
            floor_transition_state.set_next_floor(0, get_floor_map_terrain(0));
            mark_area_change_pending();
            send_inter_level_warp_all(floor_transition_state.get_next_floor());
            return;
        }
        p->create_return_city_window();
        p->send_6x4E_player_revivable();
        return;
    }
    p->create_return_city_window();
    p->send_6x4E_player_revivable();
}

void TObjPlayer::prepare_hospital_return() {
    send_6x21_inter_level_warp(this, 0);
    set_arrival_override_pos(this->get_entity_id(), get_hospital_yaw(), (const Vec *)this->get_hospital_position());
    this->set_state_flags(0x800);
    this->set_return_destination(PLAYER_RETURN_MEDICAL_CENTER);
    apply_to_players((s32)(floor_transition_state.get_next_floor()), get_npc_hospital_return_position(),
                     get_npc_hospital_return_yaw());
}

void handle_6x34(game_subcommand *) {}

int TObjPlayer::check_player_state_flag_2() {
    return death_flags.test_flags_any(2);
}

void TObjPlayer::set_return_hunter() {
    set_return_destination(PLAYER_RETURN_HUNTERS_GUILD);
}

#pragma push
#pragma scheduling off
#pragma scheduling on
#pragma scheduling off
#pragma scheduling on

void TObjPlayer::prepare_guild_return(s32) {
    floor_transition_state.set_next_floor(0, get_floor_map_terrain(0));
    mark_area_change_pending();
    set_arrival_override_pos(get_entity_id(), get_guild_return_yaw(), get_guild_return_position());
    set_state_flags(0x800);
    set_return_destination(PLAYER_RETURN_HUNTERS_GUILD);
    send_6x21_inter_level_warp(this, floor_transition_state.get_next_floor());
    apply_to_players((s32)(floor_transition_state.get_next_floor()), get_npc_guild_return_position(),
                     get_npc_guild_return_yaw());
}

#pragma pop

#pragma push
#pragma scheduling off
#pragma scheduling on
#pragma scheduling off

void TObjPlayer::recover_player_full(TObjPlayer *player) {
    player->recover_full();
}

#pragma pop

#pragma push
#pragma scheduling off
#pragma scheduling on

s32 TObjPlayer::build_player_equipment_requirement_stats(PlayerRequirementStats *player_requirement_stats) {
    player_requirement_stats->set(this, this->get_stats(), get_class_attack_template(this),
                                  get_class_defense_template(this));
    return 1;
}

#pragma pop

#pragma push
#pragma scheduling off

s32 build_player_class_stat_template(TObjPlayer *player, PlayerRequirementStats *out) {
    ActorParamBlock *defense;

    if (player == 0) {
        return 0;
    }
    defense = get_class_defense_template(player);
    out->set(player, player->get_class_stat_entry(), get_class_attack_template(player), defense);
    return 1;
}

#pragma pop

void TObjPlayer::apply_speed_scale(f32 speed) {
    f32 scale;

    if (is_flag30_8_set()) {
        scale = player_half * speed;
    } else {
        scale = speed;
    }
    set_override_speed(scale);
}

s32 TObjPlayer::calc_scaled_value(s32 value) {
    if (is_flag30_10_set()) {
        return (s32)(player_angle_per_degree * (player_degrees_per_turn * (player_rand_unit * (f32)rand())));
    }
    return value;
}

s32 TObjPlayer::get_next_level_exp() {
    s32 actor_level_index;
    s32 max_level;
    max_level = TObjPlayer::get_max_level();
    if (this->get_actor_level_index() >= max_level) {
        return 0;
    }
    actor_level_index = this->get_actor_level_index();
    return TObjPlayer::get_current_state_field(get_class_index(), actor_level_index + 1);
}

void TObjPlayer::send_status_effect_add(StatStatusReceipt effect) {
    G_AddStatusEffect_6x0C pkt;

    if ((this == 0) || !obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = this->get_entity_id();
        obj_copyVec2_0(&pkt.effect, &effect);
        pkt.send();
    }
}

void handle_6x0C_add_or_remove_status_effect(game_subcommand *subcommand) {
    G_AddOrRemoveStatusEffect_6x0C_6x0D *command = static_cast<G_AddOrRemoveStatusEffect_6x0C_6x0D *>(subcommand);
    G_AddStatusEffect_6x0C pkt;
    pkt.init();
    pkt = *(G_AddStatusEffect_6x0C *)command;
    pkt.bswap();
    if (validate_6x0C_add_status_effect(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != 0) {
            p->dispatch_status_effect_msg(pkt.effect);
        }
    }
}

G_ClearNegativeStatusEffects_6x0E &
G_ClearNegativeStatusEffects_6x0E::operator=(G_ClearNegativeStatusEffects_6x0E &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x0E_clear_negative_status_effects(game_subcommand *subcommand) {
    G_ClearNegativeStatusEffects_6x0E *command = static_cast<G_ClearNegativeStatusEffects_6x0E *>(subcommand);
    G_ClearNegativeStatusEffects_6x0E pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x0E_clear_negative_status_effects(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != 0) {
            p->clear_harmful_statuses();
        }
    }
}

void TObjPlayer::send_status_effect_remove(StatStatusReceipt effect) {
    G_RemoveStatusEffect_6x0D pkt;

    if ((this == 0) || !obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = this->get_entity_id();
        obj_copyVec2_0(&pkt.effect, &effect);
        pkt.send();
    }
}

void handle_6x0D_remove_status_effect(game_subcommand *subcommand) {
    G_AddOrRemoveStatusEffect_6x0C_6x0D *command = static_cast<G_AddOrRemoveStatusEffect_6x0C_6x0D *>(subcommand);
    G_RemoveStatusEffect_6x0D pkt;
    pkt.init();
    pkt = *(G_RemoveStatusEffect_6x0D *)command;
    pkt.bswap();
    if (validate_6x0D_remove_status_effect(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != 0) {
            p->remove_status_effect(pkt.effect);
        }
    }
}

void TObjPlayer::dispatch_status_effect_msg(StatStatusReceipt effect) {
    switch (effect.kind) {
    case ATTACK_KIND_POISON:
        this->apply_poison_status();
        break;
    case ATTACK_KIND_PARALYSIS:
        this->apply_paralysis();
        break;
    case ATTACK_KIND_SLOW:
        this->apply_slow_status();
        break;
    case ATTACK_KIND_CONFUSE:
        this->apply_confusion_status();
        break;
    case ATTACK_KIND_THUNDER:
        this->apply_shock_status();
        break;
    case ATTACK_KIND_ICE:
        this->apply_movement_ailment(0);
        break;
    case ATTACK_KIND_ANTI:
        this->clear_harmful_statuses();
        break;
    case ATTACK_KIND_SHIFTA:
    case ATTACK_KIND_JELLEN: {
        StatStatusReceipt tmp = effect;
        this->apply_attack_stat_status(&tmp);
    } break;
    case ATTACK_KIND_DEBAND:
    case ATTACK_KIND_ZALURE: {
        StatStatusReceipt tmp2 = effect;
        this->apply_defense_stat_status(&tmp2);
    } break;
    }
}

void TObjPlayer::remove_status_effect(StatStatusReceipt effect) {
    TObjChara *chara = this;
    f32 amount;
    f32 base;

    switch (effect.kind) {
    case STATUS_SLOT_AILMENT_A:
        chara->actorFlags = (s32)(chara->actorFlags & ~ACTOR_STATUS_SLOT0_MASK);
        amount = -chara->get_status_effect_amount(STATUS_SLOT_AILMENT_A);
        base = chara->get_base_evp();
        base *= amount;
        chara->adjust_evp((s32)base);
        chara->status_effects[STATUS_SLOT_AILMENT_A].clear();
        return;
    case STATUS_SLOT_AILMENT_B:
        chara->actorFlags = (s32)(chara->actorFlags & ~ACTOR_STATUS_SLOT1_MASK);
        amount = -chara->get_status_effect_amount(STATUS_SLOT_AILMENT_B);
        base = chara->get_base_evp();
        base *= amount;
        chara->adjust_evp((s32)base);
        chara->status_effects[STATUS_SLOT_AILMENT_B].clear();
        return;
    case STATUS_SLOT_ATTACK:
        amount = -chara->get_status_effect_amount(STATUS_SLOT_ATTACK);
        base = chara->get_base_atp();
        base *= amount;
        chara->adjust_atp((s32)base);
        amount = -chara->get_status_effect_amount(STATUS_SLOT_ATTACK);
        base = chara->get_base_atp_range();
        base *= amount;
        chara->adjust_atp_range((s32)base);
        chara->status_effects[STATUS_SLOT_ATTACK].clear();
        return;
    case STATUS_SLOT_DEFENSE:
        amount = -chara->get_status_effect_amount(STATUS_SLOT_DEFENSE);
        base = chara->get_base_dfp();
        base *= amount;
        chara->adjust_dfp((s32)base);
        chara->status_effects[STATUS_SLOT_DEFENSE].clear();
        return;
    }
}

void TObjPlayer::cancel_status_effects() {
    f32 amount;
    f32 base;
    this->actorFlags = (s32)(this->actorFlags & ~ACTOR_STATUS_SLOT0_MASK);
    amount = -this->get_status_effect_amount(STATUS_SLOT_AILMENT_A);
    base = this->get_base_evp();
    this->adjust_evp((s32)(base * amount));
    this->status_effects[STATUS_SLOT_AILMENT_A].clear();
    this->actorFlags = (s32)(this->actorFlags & ~ACTOR_STATUS_SLOT1_MASK);
    amount = -this->get_status_effect_amount(STATUS_SLOT_AILMENT_B);
    base = this->get_base_evp();
    this->adjust_evp((s32)(base * amount));
    this->status_effects[STATUS_SLOT_AILMENT_B].clear();
    amount = -this->get_status_effect_amount(STATUS_SLOT_ATTACK);
    base = this->get_base_atp();
    this->adjust_atp((s32)(base * amount));
    amount = -this->get_status_effect_amount(STATUS_SLOT_ATTACK);
    base = this->get_base_atp_range();
    this->adjust_atp_range((s32)(base * amount));
    this->status_effects[STATUS_SLOT_ATTACK].clear();
    amount = -this->get_status_effect_amount(STATUS_SLOT_DEFENSE);
    base = this->get_base_dfp();
    this->adjust_dfp((s32)(base * amount));
    this->status_effects[STATUS_SLOT_DEFENSE].clear();
}

s32 TObjPlayer::is_flag30_8_set() {
    if (this->is_item_area_enabled_here()) {
        return this->test_actor_flags(ACTOR_STATUS_SLOW);
    }
    return 0;
}

s32 TObjPlayer::is_flag30_10_set() {
    if (this->is_item_area_enabled_here()) {
        return this->test_actor_flags(ACTOR_STATUS_CONFUSE);
    }
    return 0;
}

s32 TObjPlayer::check_flag30_bit20() {
    if (this->is_item_area_enabled_here()) {
        return test_actor_flags(ACTOR_STATUS_FREEZE);
    }
    return 0;
}

s32 TObjPlayer::update_poison_status() {
    if (!this->is_item_area_enabled_here() || is_body_collision_inactive()) {
        return 0;
    }
    return TObjChara::update_poison_status();
}

s32 TObjPlayer::update_action_hold_status() {
    if (!this->is_item_area_enabled_here() || is_body_collision_inactive()) {
        return 0;
    }
    return TObjChara::update_action_hold_status();
}

s32 TObjPlayer::update_slow_status() {
    if (!this->is_item_area_enabled_here() || is_body_collision_inactive()) {
        return 0;
    }
    return TObjChara::update_slow_status();
}

s32 TObjPlayer::update_flag30_timer() {
    if (!this->is_item_area_enabled_here() || is_body_collision_inactive()) {
        return 0;
    }
    return TObjChara::update_flag30_timer();
}

s32 TObjPlayer::update_movement_status() {
    if (!this->is_item_area_enabled_here() || is_body_collision_inactive()) {
        return 0;
    }
    return TObjChara::update_movement_status();
}

s32 TObjPlayer::update_shock_clock() {
    if (!this->is_item_area_enabled_here() || is_body_collision_inactive()) {
        return 0;
    }
    return TObjChara::update_shock_clock();
}

s32 TObjPlayer::update_attack_stat_status() {
    if (this->is_item_area_enabled_here()) {
        return TObjChara::update_attack_stat_status();
    }
    return 0;
}

s32 TObjPlayer::update_defense_stat_status() {
    if (this->is_item_area_enabled_here()) {
        return TObjChara::update_defense_stat_status();
    }
    return 0;
}

void TObjPlayer::sync_status_effect_flags() {
    StatStatusReceipt item;
    u32 diff;
    item.power = player_zero;
    diff = (this->sent_status_flags ^ this->actorFlags) & ACTOR_STATUS_AILMENT_MASK;
    if (diff != 0) {
        if (diff & ACTOR_STATUS_SLOT0_MASK) {
            if (this->actorFlags & ACTOR_STATUS_SLOT0_MASK) {
                if (this->actorFlags & ACTOR_STATUS_POISON) {
                    item.kind = ATTACK_KIND_POISON;
                }
                if (this->actorFlags & ACTOR_STATUS_PARALYSIS) {
                    item.kind = ATTACK_KIND_PARALYSIS;
                }
                this->send_status_effect_add(item);
            } else {
                item.kind = STATUS_SLOT_AILMENT_A;
                this->send_status_effect_remove(item);
            }
        }
        if (diff & ACTOR_STATUS_SLOT1_MASK) {
            if (this->actorFlags & ACTOR_STATUS_SLOT1_MASK) {
                if (this->actorFlags & ACTOR_STATUS_SLOW) {
                    item.kind = ATTACK_KIND_SLOW;
                }
                if (this->actorFlags & ACTOR_STATUS_CONFUSE) {
                    item.kind = ATTACK_KIND_CONFUSE;
                }
                if (this->actorFlags & ACTOR_STATUS_FREEZE) {
                    item.kind = ATTACK_KIND_ICE;
                }
                if (this->actorFlags & ACTOR_STATUS_SHOCK) {
                    item.kind = ATTACK_KIND_THUNDER;
                }
                this->send_status_effect_add(item);
            } else {
                item.kind = STATUS_SLOT_AILMENT_B;
                this->send_status_effect_remove(item);
            }
        }
        if (diff & ACTOR_FLAG_STATUS_CLEANSE) {
            item.kind = ATTACK_KIND_ANTI;
            this->send_status_effect_add(item);
        }
        this->sent_status_flags = this->actorFlags;
    }
}

void TObjPlayer::resend_status_effects() {
    StatStatusReceipt item;
    item.power = player_zero;
    if (this->test_actor_flags(ACTOR_STATUS_POISON)) {
        item.kind = ATTACK_KIND_POISON;
        this->dispatch_status_effect_msg(item);
    }
    if (this->test_actor_flags(ACTOR_STATUS_PARALYSIS)) {
        item.kind = ATTACK_KIND_PARALYSIS;
        this->dispatch_status_effect_msg(item);
    }
    if (this->test_actor_flags(ACTOR_FLAG_STATUS_CLEANSE)) {
        item.kind = ATTACK_KIND_ANTI;
        this->dispatch_status_effect_msg(item);
    }
    if (this->test_actor_flags(ACTOR_STATUS_SLOW)) {
        item.kind = ATTACK_KIND_SLOW;
        this->dispatch_status_effect_msg(item);
    }
    if (this->test_actor_flags(ACTOR_STATUS_CONFUSE)) {
        item.kind = ATTACK_KIND_CONFUSE;
        this->dispatch_status_effect_msg(item);
    }
    if (this->test_actor_flags(ACTOR_STATUS_FREEZE)) {
        item.kind = ATTACK_KIND_ICE;
        this->dispatch_status_effect_msg(item);
    }
    if (this->test_actor_flags(ACTOR_STATUS_SHOCK)) {
        item.kind = ATTACK_KIND_THUNDER;
        this->dispatch_status_effect_msg(item);
    }
}

void send_6x24_teleport_player(u16 slot, const Vec *pos, s32 heading) {
    G_TeleportPlayer_6x24 pkt;
    pkt.init();
    TObjChara *chara = (TObjChara *)get_player_by_client_id(slot);
    if (chara != NULL && !chara->obj_isState2_324()) {
        pkt.header.client_id = slot;
        pkt.angle_y = heading;
        VecCopy(&pkt.pos, pos);
        pkt.send();
    }
}

void handle_6x24_teleport_player(game_subcommand *subcommand) {
    G_TeleportPlayer_6x24 *command = static_cast<G_TeleportPlayer_6x24 *>(subcommand);
    G_TeleportPlayer_6x24 pkt;
    TObjPlayer *player;
    pkt.init();
    pkt = *command;
    pkt.bswap();
    if (!validate_6x24_teleport_player(&pkt)) {
        return;
    }
    player = get_player_by_client_id(pkt.header.client_id);
    if (player == NULL) {
        return;
    }
    player->set_position_from(&pkt.pos);
    player->rotation.y = player->target_heading = pkt.angle_y;
    player->calc_attach_pos();
    player->set_flag_4000();
    player->refresh_equipment_slot();
    TPlyOnCountOver::create(player->get_entity_id(), 2, clear_flag_4000_callback);
    if (player->is_locally_controlled()) {
        reset_cameras_to_actor(player, 0);
    }
}

void send_6x2F_change_player_hp(u16 sender, u16 client, s16 hp) {
    G_ChangePlayerHP_6x2F m;

    TObjChara *chara = (TObjChara *)get_player_by_client_id(sender);
    TObjPlayer *target;
    if (((chara == NULL) || !chara->obj_isState2_324()) &&
        (((target = get_player_by_client_id(client)) == NULL) || target->is_locally_controlled())) {
        m.init();
        m.header.client_id = sender;
        m.type = 0;
        m.amount = hp;
        m.client_id = client;
        m.send();
    }
}

void handle_6x2F_change_player_hp(game_subcommand *subcommand) {
    G_ChangePlayerHP_6x2F *command = static_cast<G_ChangePlayerHP_6x2F *>(subcommand);
    G_ChangePlayerHP_6x2F pkt;
    TObjPlayer *player;
    pkt.init();
    pkt = *command;
    pkt.bswap();
    if (!validate_6x2F_change_player_hp(&pkt)) {
        return;
    }
    player = get_player_by_client_id(pkt.client_id);
    if (player == 0) {
        return;
    }
    if (player->test_actor_flags(ACTOR_FLAG_DEAD)) {
        return;
    }
    switch (pkt.type) {
    case 0:
        player->set_hp_clamped(pkt.amount);
        break;
    case 1:
        add_actor_hp(player, pkt.amount);
        break;
    case 2:
        add_actor_hp(player, player->hpmax);
        break;
    }
}

s32 TObjPlayer::is_in_tl03_state() {
    int result;

    result = 0;
    if (!check_flag_4() && (m_up == tl_03)) {
        result = 1;
    }
    return (u8)((u8)result);
}

void TObjPlayer::play_sound_if_on_floor(s32 sound_id) {
    if (is_on_current_floor()) {
        play_sound_effect(sound_id, get_position_ptr(), 0, 0);
    }
}

void TObjPlayer::send_local_player_invisible() {
    G_SetPlayerInvisible_6x22 cmd;
    TObjPlayer *p;
    cmd.init();
    p = get_local_player();
    if (p != NULL && (p == NULL || !p->obj_isState2_324())) {
        cmd.header.client_id = p->get_entity_id();
        cmd.send();
    }
}

void handle_6x22_set_player_invisible(game_subcommand *subcommand) {
    G_SetPlayerInvisible_6x22 *command = static_cast<G_SetPlayerInvisible_6x22 *>(subcommand);
    G_SetPlayerInvisible_6x22 pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x22_set_player_invisible(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL && !p->check_flag_4()) {
            p->set_state_flags(0x40000);
            p->deactivate_body_collision();
            p->clear_flag_200000();
        }
    }
}

void TObjPlayer::send_local_player_visible() {
    G_SetPlayerVisible_6x23 cmd;
    TObjPlayer *p;
    cmd.init();
    p = get_local_player();
    if (p != NULL && (p == NULL || !p->obj_isState2_324())) {
        cmd.header.client_id = p->get_entity_id();
        cmd.send();
    }
}

inline G_SetPlayerVisible_6x23 &G_SetPlayerVisible_6x23::operator=(const G_SetPlayerVisible_6x23 &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x23_set_player_visible(game_subcommand *subcommand) {
    G_SetPlayerVisible_6x23 *command = static_cast<G_SetPlayerVisible_6x23 *>(subcommand);
    G_SetPlayerVisible_6x23 pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x23_set_player_visible(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->clear_state_flags(0x40000);
        }
    }
}

int TObjPlayer::is_invisible() {
    return check_flag(0x40000);
}

void TObjPlayer::for_each_player_slot(void (*callback)(TObjPlayer *)) {
    s32 i;
    TObjPlayer **p;
    p = player_slot_table;
    for (i = 0; i < CLIENT_SLOT_COUNT; i++, p++) {
        if (*p != NULL) {
            callback(*p);
        }
    }
}

void TObjPlayer::foreach_player(void (*callback)(TObjPlayer *)) {
    void (*fn)(TObjPlayer *);
    s32 i;
    TObjPlayer **slots;
    s32 slot;
    TObjPlayer *player;

    fn = callback;
    i = 0;
    slots = player_slot_table;
    slot = 0;
    do {
        player = slots[slot];
        if ((player != NULL) && player->is_locally_controlled()) {
            fn(player);
        }
        i += 1;
        slot += 1;
    } while (i < CLIENT_SLOT_COUNT);
}

s32 TObjPlayer::is_item_area_enabled_here() {
    return is_item_area_enabled(this->get_area());
}

void TObjPlayer::draw_part_model(NJS_OBJECT *model) {
    if (((get_main_phase() == MAIN_PHASE_OFFLINE_GAME) || (get_main_phase() == MAIN_PHASE_ONLINE)) &&
        TFontSmallLobby::is_current_area_lobby()) {
        draw_chunk_object(model);
        return;
    }
    draw_chunk_object(model);
}

s16 TObjPlayer::get_current_mode_animation() {
    return this->get_mode_animation(this->mode);
}

s16 TObjPlayer::get_mode_animation(u32 mode) {
    switch (mode) {
    default:
        return this->get_idle_animation();
    case PLAYER_ACTION_WALK:
    case 3:
        return get_walk_action();
    case PLAYER_ACTION_RUN:
        return this->get_run_action();
    case PLAYER_ACTION_ATTACK1:
        return this->get_attack1_action();
    case PLAYER_ACTION_ATTACK2:
        return this->get_state();
    case PLAYER_ACTION_ATTACK3:
        return this->get_model_state();
    case PLAYER_ACTION_TECHNIQUE:
        return this->get_status();
    case PLAYER_ACTION_PHOTON_BLAST:
        return this->query_equip();
    case PLAYER_ACTION_GUARD:
        return this->query_child_state();
    case 11:
        return this->call_obj_vt26();
    case PLAYER_ACTION_SWITCH_INTERACTION:
        return this->get_weapon_stat_c();
    case PLAYER_ACTION_HURT:
        return this->call_model_m24();
    case PLAYER_ACTION_KNOCKED_DOWN:
        return this->get_action_animation();
    case PLAYER_ACTION_DEATH:
        return this->get_model_field_m25();
    }
}

int TObjPlayer::is_pk_enabled() {
    return this->pk_state.is_enabled();
}

void TObjPlayer::send_enable_pk_mode(TObjPlayer *player) {
    G_EnablePKModeForPlayer_6x1B pkt;

    if ((player == NULL) || !player->obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = player->get_entity_id();
        pkt.send();
    }
}

G_EnablePKModeForPlayer_6x1B &G_EnablePKModeForPlayer_6x1B::operator=(G_EnablePKModeForPlayer_6x1B &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x1B_enable_pk_mode_for_player(game_subcommand *subcommand) {
    G_EnablePKModeForPlayer_6x1B *command = static_cast<G_EnablePKModeForPlayer_6x1B *>(subcommand);
    G_EnablePKModeForPlayer_6x1B pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x1B_enable_pk_mode_for_player(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->set_state_flag_6043();
        }
    }
}

void TObjPlayer::set_state_flag_6043() {
    if (this->obj_isState3_324()) {
        this->collision_body.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_OBJECT |
                                     COLLISION_BODY_PLAYER | COLLISION_BODY_NPC;
    } else {
        this->collision_body.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_PLAYER;
    }
    this->pk_state.enable();
}

void TObjPlayer::send_disable_pk_mode(TObjPlayer *player) {
    G_DisablePKModeForPlayer_6x1C pkt;

    if ((player == NULL) || !player->obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = player->get_entity_id();
        pkt.send();
    }
}

G_DisablePKModeForPlayer_6x1C &G_DisablePKModeForPlayer_6x1C::operator=(G_DisablePKModeForPlayer_6x1C &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x1C_disable_pk_mode_for_player(game_subcommand *subcommand) {
    G_DisablePKModeForPlayer_6x1C *command = static_cast<G_DisablePKModeForPlayer_6x1C *>(subcommand);
    G_DisablePKModeForPlayer_6x1C pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x1C_disable_pk_mode_for_player(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->set_state_flag_604B();
        }
    }
}

void TObjPlayer::set_state_flag_604B() {
    if (this->obj_isState3_324()) {
        this->collision_body.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER |
                                     COLLISION_BODY_IGNORE_OBJECT | COLLISION_BODY_PLAYER | COLLISION_BODY_NPC;
    } else {
        this->collision_body.flags =
            COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_PLAYER;
    }
    this->pk_state.disable();
}

TItemList *TObjPlayer::find_revival_item() {
    TItemData item;
    item.init();
    item.data1.data_u8[0] = ITEM_TYPE_ARMOR;
    item.data1.data_u8[1] = ARMOR_GROUP_SHIELD;
    item.data1.data_u8[2] = 0x52;
    TItemList *found = inventory_objects->set_mode_and_refresh_object(&item);
    if (found == NULL) {
        item.init();
        item.data1.data_u8[0] = ITEM_TYPE_TOOL;
        item.data1.data_u8[1] = TOOL_GROUP_SCAPE_DOLL;
        found = inventory_objects->set_mode_and_refresh_object(&item);
    }
    return found;
}

s32 TObjPlayer::try_pickup_item() {
    TItem *owner_if_alive;

    if (this->obj_isState2_324()) {
        return 0;
    }
    TItemList *node;
    if ((node = this->find_revival_item()) != NULL) {
        owner_if_alive = node->get_owner_if_alive();
        if (owner_if_alive == 0) {
            return 0;
        }
        recover_full();
        death_flags.set(4);
        send_6x29_delete_item(this, owner_if_alive->get_item_id(), 1);
        return 1;
    }
    return 0;
}

void TObjPlayer::draw() {
    push_matrix();
    translate_matrix_vec3((u8 *)(0), (u8 *)(this->get_position_ptr()));
    rotate_matrix_y(0, this->rotation.y);
    calc_joint_matrices(current_motion, player_zero, joint_matrices);
    pop_matrix();
}

void TObjPlayer::draw(f32 at_frame) {
    push_matrix();
    translate_matrix_vec3(NULL, (u8 *)get_position_ptr());
    rotate_matrix_y(NULL, rotation.y);
    calc_joint_matrices(current_motion, at_frame, joint_matrices);
    pop_matrix();
}

void TObjPlayer::start_fall_rumble() {
    if (is_locally_controlled()) {
        start_pad_rumble_client(0xC0, 15, get_entity_id());
    }
}

void TObjPlayer::play_heal_effect() {
    if (!this->is_body_collision_inactive() && !is_stealth_suit_active()) {
        follow_particles.emit_heal_effect();
    }
    this->play_sound_if_on_floor(0x42D08);
}

s32 TObjPlayer::is_actor_cadence_frame(s32 mask) {
    return (u8)((actor_frame_tick & mask) == get_entity_id());
}

void TObjPlayer::deactivate_body_collision() {
    set_actor_flags((u32)ACTOR_FLAG_HIDDEN);
    this->clear_player_status_flag(0, (u32)COLLISION_BODY_ENABLED);
}

void TObjPlayer::activate_body_collision() {
    clear_actor_flags((u32)ACTOR_FLAG_HIDDEN);
    set_indexed_flags(0, COLLISION_BODY_ENABLED);
}

s32 TObjPlayer::is_body_collision_inactive() {
    return test_actor_flags(ACTOR_FLAG_HIDDEN);
}

void TObjPlayer::send_enable_stealth_suit_effect() {
    G_EnableStealthSuitEffect_6x7A pkt;

    if (this == NULL || !obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = get_entity_id();
        pkt.send();
    }
}

G_EnableStealthSuitEffect_6x7A &G_EnableStealthSuitEffect_6x7A::operator=(G_EnableStealthSuitEffect_6x7A &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x7A_enable_stealth_suit_effect(game_subcommand *subcommand) {
    G_EnableStealthSuitEffect_6x7A *command = static_cast<G_EnableStealthSuitEffect_6x7A *>(subcommand);
    G_EnableStealthSuitEffect_6x7A pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x7A_enable_stealth_suit_effect(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->set_stealth_suit_flags();
        }
    }
}

void TObjPlayer::set_stealth_suit_flags() {
    set_state_flags(0x800000U);
    set_indexed_flags(0, COLLISION_BODY_NO_LOCK_ON);
}

void TObjPlayer::send_disable_stealth_suit_effect() {
    G_DisableStealthSuitEffect_6x7B pkt;

    if (this == NULL || !obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = get_entity_id();
        pkt.send();
    }
}

G_DisableStealthSuitEffect_6x7B &G_DisableStealthSuitEffect_6x7B::operator=(G_DisableStealthSuitEffect_6x7B &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x7B_disable_stealth_suit_effect(game_subcommand *subcommand) {
    G_DisableStealthSuitEffect_6x7B *command = static_cast<G_DisableStealthSuitEffect_6x7B *>(subcommand);
    G_DisableStealthSuitEffect_6x7B pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x7B_disable_stealth_suit_effect(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->clear_stealth_suit_flags();
        }
    }
}

void TObjPlayer::clear_stealth_suit_flags() {
    this->clear_state_flags(0x800000U);
    this->clear_player_status_flag(0, COLLISION_BODY_NO_LOCK_ON);
}

s32 TObjPlayer::is_stealth_suit_active() {
    return check_flag(0x800000);
}

void TObjPlayer::refresh_equipment_slot() {
    TItem *item;
    item = this->get_equipped_mag();
    if (item != NULL) {
        item->snap_to_owner();
    }
}

void TObjPlayer::update_photon_chair(TObjPlayer *player) {
    player->appear_fade.begin();
    if (player->obj_isState2_324()) {
        player->clear_flag_400000();
    }
}

s32 TObjPlayer::add_actor_exp(s32 amount) {
    s32 exp;
    s32 max_exp;
    player_stats *stat_block;

    if (!is_current_area_item_enabled()) {
        return 0;
    }
    stat_block = this->stat_block;
    exp = stat_block->exp;
    max_exp = get_class_max_exp(this);
    exp = exp + amount;
    if (exp > max_exp) {
        exp = max_exp;
    }
    if (exp < 0) {
        exp = 0;
    }
    this->stat_block->exp = exp;
    return 1;
}

s32 is_technique_ready() {
    int result;

    result = 0;
    if ((TObjPlayer::get_player_count() == 1) && (TObjPlayer::get_rules_active() == 1)) {
        result = 1;
    }
    return (u8)result;
}

void apply_battle_rules_to_players() {
    s32 i;
    LobbyRuleSettings *q;
    TObjPlayer *p;
    s32 j;
    TItem *weapon;
    s8 lv;
    q = &lobby_rule_settings;
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        p = (TObjPlayer *)get_player_by_client_id(i);
        if (p == NULL) {
            continue;
        }
        p->battle_score.reset();
        if (q->get_rules_active() == 1) {
            p->set_state_flag_6043();
            if (p->is_locally_controlled()) {
                lobby_player_count = 1;
            }
        } else {
            return;
        }
        switch (q->get_weapon_and_armor_mode()) {
        case WEAPON_AND_ARMOR_MODE_CLEAR_AND_ALLOW:
        case WEAPON_AND_ARMOR_MODE_FORBID_ALL:
        case WEAPON_AND_ARMOR_MODE_FORBID_RARES:
            p->inventory_objects->set_globals_and_update(p, 0);
            p->inventory_objects->set_globals_and_update(p, 1);
            break;
        }
        switch (q->get_mag_mode()) {
        case MAG_MODE_FORBID:
            p->inventory_objects->set_globals_and_update(p, 2);
            break;
        }
        if ((weapon = p->get_equipped_weapon()) != NULL && weapon->check_equip_requirements(p, (s16 *)0) == 0) {
            p->unequip_item(weapon);
        }
        switch (q->get_tool_mode()) {
        case TOOL_MODE_CLEAR_AND_ALLOW:
        case TOOL_MODE_FORBID_ALL:
            p->inventory_objects->set_globals_and_update(p, 3);
            break;
        }
        if (q->get_trap_mode() == TRAP_MODE_ALL_PLAYERS) {
            for (j = 0; j < 4; j++) {
                p->trap_counts.set_count(q->get_trap_count(j), j);
            }
        }
        switch (q->get_respawn_mode()) {
        case RESPAWN_MODE_LIMIT_LIVES:
            p->battle_score.set_timer(q->get_lives());
            break;
        }
        switch (q->get_replace_char()) {
        case 1:
            p->set_hp_bonus(0);
            p->set_tp_bonus(0);
            p->apply_battle_level_reset(q->get_char_level());
            break;
        }
        lv = q->get_max_tech_level();
        switch (q->get_tech_disk_mode()) {
        case TECH_DISK_MODE_FORBID_ALL:
            p->technique_state.copy_all_technique_entries(0xFF);
            p->technique_state.set_all_technique_levels(0xFF);
            break;
        case TECH_DISK_MODE_LIMIT_LEVEL:
            p->technique_state.copy_all_technique_entries(29);
            p->technique_state.set_learned_technique_levels(lv);
            break;
        }
        p->set_flag_drop_weapon_on_death();
        switch (q->get_drop_weapon()) {
        case 1:
            p->disable_drop_weapon_on_death();
            break;
        }
        if (q->get_hide_target_reticle() == 1 && p->is_locally_controlled()) {
            p->lock_on_cursor->set_flags_bit2();
        }
        if (q->get_meseta_mode() != MESETA_MODE_ALLOW) {
            p->set_meseta(0);
        }
        if (q->get_enable_sonar() == 1) {
            p->sonar_stock.set_count(q->get_sonar_count());
        }
        if (q->get_forbid_scape_dolls() == 1) {
            p->inventory_objects->reduce_items_of_kind(p, 3, 9);
        }
        p->disable_warp();
        p->recover_full();
        p->cancel_status_effects();
        lobby_char_slot_array[i].copy_from_player(p);
    }
}

s32 TObjPlayer::check_switch_available(s32 item_id) {
    if (is_technique_ready()) {
        if (lobby_rule_settings.get_weapon_and_armor_mode() == WEAPON_AND_ARMOR_MODE_FORBID_ALL) {
            TItemList *slot = static_cast<TItemList *>(inventory_objects->start_inventory_update(item_id));
            if (slot == NULL) {
                return 0;
            }
            TItem *item_owner = slot->get_owner_if_alive();
            if (item_owner == NULL) {
                return 0;
            }
            if (item_owner->get_item_type() == ITEM_TYPE_WEAPON) {
                return 0;
            }
        }
        if (lobby_rule_settings.get_mag_mode() == MAG_MODE_FORBID) {
            TItemList *slot = static_cast<TItemList *>(inventory_objects->start_inventory_update(item_id));
            if (slot == NULL) {
                return 0;
            }
            TItem *item_owner = slot->get_owner_if_alive();
            if (item_owner == NULL) {
                return 0;
            }
            if (item_owner->get_item_type() == ITEM_TYPE_MAG) {
                return 0;
            }
        }
    }
    return 1;
}

void recreate_all_players(void) {
    TObjPlayer *players[CLIENT_SLOT_COUNT];
    s32 i;
    TObjPlayer *p;
    shared_state_flags[0] |= 1;
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        players[i] = NULL;
    }
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            players[i] = p;
            delete p;
        }
    }
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        if (players[i] != NULL) {
            TObjPlayer::create_player_instance((u16)i, &lobby_char_slot_array[i]);
            TWindowCtrl::enable_client_main_menu(i);
        }
    }
    shared_state_flags[0] &= ~1;
}

s32 count_members() {
    TObjPlayer **p = player_slot_table;
    s32 n = 0;
    s32 i;
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        if (*p) {
            n++;
        }
        p++;
    }
    return n;
}

void TObjPlayer::send_disable_drop_weapon_on_death() {
    G_DisableDropWeaponOnDeath_6x81 pkt;

    if (this == NULL || !obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = get_entity_id();
        pkt.send();
    }
}

G_DisableDropWeaponOnDeath_6x81 &G_DisableDropWeaponOnDeath_6x81::operator=(G_DisableDropWeaponOnDeath_6x81 &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x81_disable_drop_weapon_on_death(game_subcommand *subcommand) {
    G_DisableDropWeaponOnDeath_6x81 *command = static_cast<G_DisableDropWeaponOnDeath_6x81 *>(subcommand);
    G_DisableDropWeaponOnDeath_6x81 pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x81_disable_drop_weapon_on_death(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->disable_drop_weapon_on_death();
        }
    }
}

void TObjPlayer::disable_drop_weapon_on_death() {
    set_state_flags(0x01000000);
}

void TObjPlayer::send_enable_drop_weapon_on_death() {
    G_EnableDropWeaponOnDeath_6x82 pkt;

    if (this == NULL || !obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = get_entity_id();
        pkt.send();
    }
}

G_EnableDropWeaponOnDeath_6x82 &G_EnableDropWeaponOnDeath_6x82::operator=(G_EnableDropWeaponOnDeath_6x82 &src) {
    copy_subcommand_header(this, &src);
    return *this;
}

void handle_6x82_enable_drop_weapon_on_death(game_subcommand *subcommand) {
    G_EnableDropWeaponOnDeath_6x82 *command = static_cast<G_EnableDropWeaponOnDeath_6x82 *>(subcommand);
    G_EnableDropWeaponOnDeath_6x82 pkt;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x82_enable_drop_weapon_on_death(&pkt.header)) {
        TObjPlayer *p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->set_flag_drop_weapon_on_death();
        }
    }
}

void TObjPlayer::set_flag_drop_weapon_on_death() {
    clear_state_flags(0x01000000);
}

s32 TObjPlayer::is_drop_weapon_on_death_disabled() {
    return check_flag(0x01000000);
}

void handle_6x90_set_player_battle_team(game_subcommand *subcommand) {
    G_SetPlayerBattleTeam_6x90 *command = static_cast<G_SetPlayerBattleTeam_6x90 *>(subcommand);
    G_SetPlayerBattleTeam_6x90 cmd;
    TObjPlayer *p;
    s32 team;
    cmd.init();
    cmd = *command;
    cmd.bswap();
    if (!validate_6x90_set_player_battle_team(&cmd)) {
        return;
    }
    p = get_player_by_client_id((u16)cmd.header.client_id);
    if (p == NULL) {
        return;
    }
    team = cmd.team_number;
    p->pk_state.set_team(team);
    if (team == 1) {
        set_collision_body_team1(p, p->bodies, 0);
    } else {
        set_collision_body_team0(p, p->bodies, 0);
    }
}

int TObjPlayer::get_pk_team() {
    return pk_state.get_team();
}

extern "C" {

void draw_status_line(TObjPlayer *player, const char *color, const char *name, s32 value) {
    text_builder_reset();
    text_builder_append(color);
    text_builder_append(name);
    text_builder_append(status_line_break);
    text_builder_append_int(value);
    text_builder_append(status_line_break);
    TWindowCtrl::append_message_all(get_shared_text_buffer(), 512);
}

void show_sub_status_window(TObjPlayer *player, const char *color, const char *name) {
    text_builder_reset();
    text_builder_append(color);
    text_builder_append(name);
    text_builder_append(status_line_break);
    TWindowCtrl::append_message_all(get_shared_text_buffer(), 512);
}
}

void draw_player_status(TObjPlayer *player, TObjBase *subject, const char *color) {
    const char *name;

    name = subject->get_name();
    if (name != NULL) {
        if (subject->check_value_equals(TObjPlayer_name)) {
            draw_status_line(player, color, name, static_cast<TObjPlayer *>(subject)->calc_battle_score());
            return;
        }
        show_sub_status_window(player, color, name);
    }
}

// Counts a kill unless the victim is a player on this player's own PK team.
void TObjPlayer::record_kill(TObject *victim, s32 count) {
    if (!victim->check_value_equals(TObjPlayer_name) || lobby_rule_settings.get_is_teams() != 1 ||
        pk_state.get_team() != ((TObjPlayer *)victim)->pk_state.get_team()) {
        accumulate_damage_stats(&battle_score.kills, victim, count);
        play_sound_effect(0x4004B20A, 0, 0, 0);
    }
}

s32 TObjPlayer::record_death(TObject *killer, s32 count) {
    return accumulate_damage_stats(&battle_score.deaths, killer, count);
}

void record_damage_stats(TObjChara *victim, TObjBase *attacker, s32 damage) {
    G_AddBattleDamageScores_6x8F pkt;
    TObjPlayer *player;
    u16 owner;
    TObjBase *source;
    if (is_technique_ready()) {
        source = attacker;
        if (source->check_value_equals(TOMineTrap::class_name) &&
            (owner = static_cast<TOMineTrap *>(source)->get_owner_entity_id()) != 0xFFFF) {
            source = find_entity_by_id(owner);
        }
        if (!static_cast<TObjCollidable *>(source)->test_actor_flags(ACTOR_FLAG_PLAYER)) {
            if (victim->is_locally_controlled()) {
                accumulate_damage_stats(&static_cast<TObjPlayer *>(victim)->battle_score.damage_taken, source, damage);
            }
        } else if (victim->is_locally_controlled() && (victim == NULL || !victim->obj_isState2_324())) {
            accumulate_damage_stats(&static_cast<TObjPlayer *>(victim)->battle_score.damage_taken, source, damage);
            if (source->get_entity_id() != victim->get_entity_id()) {
                player = get_player_by_client_id(source->get_entity_id());
                if (player != NULL) {
                    accumulate_damage_stats(&player->battle_score.damage_given, victim, damage);
                }
            }
            if (TObjPlayer::is_online()) {
                pkt.init();
                pkt.header.client_id = source->get_entity_id();
                pkt.target_entity_id = victim->get_entity_id();
                pkt.amount = damage;
                pkt.send();
            }
        }
    }
}

void handle_6x8E(game_subcommand *) {}

void TObjPlayer::apply_camera_shake(TObjCollidable *target, s32 damage) {
    if (is_technique_ready() && !target->test_actor_flags(ACTOR_FLAG_PLAYER) && is_locally_controlled()) {
        accumulate_damage_stats(&battle_score.damage_given, target, damage);
    }
}

void handle_6x8F_add_battle_damage_scores(game_subcommand *subcommand) {
    G_AddBattleDamageScores_6x8F *command = static_cast<G_AddBattleDamageScores_6x8F *>(subcommand);
    G_AddBattleDamageScores_6x8F pkt;
    TObjPlayer *player;
    TObjCollidable *target;
    TObjPlayer *other;
    pkt.init();
    pkt = *command;
    pkt.bswap();
    if (!validate_6x8F_add_battle_damage_scores(&pkt)) {
        return;
    }
    player = get_player_by_client_id(pkt.header.client_id);
    if (player == NULL) {
        return;
    }
    target = find_entity_by_id(pkt.target_entity_id);
    if (target == NULL) {
        return;
    }
    if ((u16)target->get_entity_id() != (u16)player->get_entity_id()) {
        accumulate_damage_stats(&player->battle_score.damage_given, target, pkt.amount);
    }
    if (!target->test_actor_flags(ACTOR_FLAG_PLAYER)) {
        return;
    }
    other = get_player_by_client_id((u16)target->get_entity_id());
    if (other != NULL) {
        accumulate_damage_stats(&other->battle_score.damage_taken, player, pkt.amount);
    }
}

void TObjPlayer::record_meseta_pickup(s32 amount) {
    if (!this->is_locally_controlled() || lobby_rule_settings.get_meseta_mode() != MESETA_MODE_CLEAR_AND_ALLOW ||
        !is_technique_ready()) {
        return;
    }
    battle_score.meseta.set_total((f32)amount);
}

s32 TObjPlayer::calc_battle_score() {
    f32 v;

    v = (f32)battle_score.damage_given.get_total();
    v -= (f32)battle_score.damage_taken.get_total();
    v += (f32)battle_score.kills.get_total();
    v -= (f32)battle_score.deaths.get_total();
    if (!test_actor_flags(ACTOR_FLAG_DEAD)) {
        v += (f32)get_actor_meseta() * battle_score.meseta.get_bonus_weight();
    }
    return (s32)v;
}

int TObjPlayer::get_key_machine_global_state(void *p) {
    return ((int)get_current_floor_area());
}

void TObjPlayer::sync_current_area() {
    current_area = get_key_machine_global_state(this);
}

void TObjPlayer::sync_current_floor() {
    this->current_floor = get_current_floor();
}

s32 TObjPlayer::is_on_current_floor() {
    s32 current_floor;
    s32 player_floor;
    current_floor = get_current_floor();
    player_floor = get_floor();
    return (u8)(player_floor == current_floor);
}

s32 TFontSmallLobby::is_current_area_lobby(void) {
    return (u8)(get_current_floor_area() == AREA_LOBBY);
}

s32 TObjPlayer::is_in_lobby() {
    return (u8)(get_area() == AREA_LOBBY);
}

s32 TObjPlayer::is_in_city(void) {
    s32 area;
    s32 result;

    area = get_current_floor_area();
    result = 0;
    if ((area == AREA_PIONEER2_EP1) || (area == AREA_PIONEER2_EP2)) {
        result = 1;
    }
    return (u8)result;
}

s32 TObjPlayer::check_technique_castable() {
    s32 area;

    if (is_technique_ready() || TObjPlayer::is_camera_mode_active() || is_boss_area()) {
        disable_warp();
        return 0;
    }
    area = get_current_floor_area();
    switch (area) {
    case AREA_PIONEER2_EP1:
    case AREA_LOBBY:
    case AREA_PIONEER2_EP2:
        disable_warp();
        return 0;
    default:
        enable_warp();
        return 1;
    }
}

s8 clamp_class_index(s8 cls) {
    if ((cls < 0) || (cls >= CHAR_CLASS_COUNT)) {
        return 0;
    }
    return cls;
}

s8 TObjPlayer::get_class_index() {
    return (s8)this->appearance.classId;
}

s32 TObjPlayer::get_class_flags() {
    return this->appearance.classFlags;
}

s32 TObjPlayer::get_language() {
    s32 lang;
    lang = this->language;
    if ((lang < 0) || (lang >= LANGUAGE_COUNT)) {
        return LANGUAGE_ENGLISH;
    }
    return lang;
}

s32 TObjPlayer::get_controller_port() {
    return this->controller_port;
}

void TObjPlayer::set_action_provider_variant(s16 variant) {
    if (variant != action_provider->get_motion_type() && is_game_scene_phase(&main_phase_state)) {
        action_provider->load_motion_set(get_entity_id(), has_valid_handle(), variant);
        this->apply_motion_entry();
    }
}

s16 TObjPlayer::get_handle_value() {
    return (s16)(this->action_provider->get_motion_type());
}

f32 TObjPlayer::receive_physical_attack(TObjChara *attacker, f32 scale) {
    if (obj_isState2_324()) {
        return player_zero;
    }
    return TObjChara::receive_physical_attack(attacker, scale);
}

void TObjPlayer::clamp_stats(player_stats *out, player_stats *class_stats) {
    s16 extra;
    s32 max_level;
    s32 value;
    s32 max_exp;
    s32 meseta;
    const player_stats *caps;
    player_stats *stats;

    stats = get_stats();
    caps = get_class_stat_caps(get_class_index());
    if (stats->stats.atp < 0) {
        out->stats.atp = 1;
        mark_stat_clamped();
    } else if (stats->stats.atp > caps->stats.atp) {
        out->stats.atp = caps->stats.atp;
        mark_stat_clamped();
    } else {
        out->stats.atp = stats->stats.atp;
    }
    if (stats->stats.mst < 0) {
        out->stats.mst = 1;
        mark_stat_clamped();
    } else if (stats->stats.mst > caps->stats.mst) {
        out->stats.mst = caps->stats.mst;
        mark_stat_clamped();
    } else {
        out->stats.mst = stats->stats.mst;
    }
    if (stats->stats.evp < 0) {
        out->stats.evp = 1;
        mark_stat_clamped();
    } else if (stats->stats.evp > caps->stats.evp) {
        out->stats.evp = caps->stats.evp;
        mark_stat_clamped();
    } else {
        out->stats.evp = stats->stats.evp;
    }
    if (stats->stats.hp < 0) {
        out->stats.hp = 1;
        mark_stat_clamped();
    }
    if (stats->stats.hp > caps->stats.hp) {
        out->stats.hp = caps->stats.hp;
        mark_stat_clamped();
    } else {
        out->stats.hp = stats->stats.hp;
    }
    if (stats->stats.dfp < 0) {
        out->stats.dfp = 1;
        mark_stat_clamped();
    } else if (stats->stats.dfp > caps->stats.dfp) {
        out->stats.dfp = caps->stats.dfp;
        mark_stat_clamped();
    } else {
        out->stats.dfp = stats->stats.dfp;
    }
    if (stats->stats.ata < 0) {
        out->stats.ata = 1;
        mark_stat_clamped();
    } else if (stats->stats.ata > caps->stats.ata) {
        out->stats.ata = caps->stats.ata;
        mark_stat_clamped();
    } else {
        out->stats.ata = stats->stats.ata;
    }
    if (stats->stats.lck < 0) {
        out->stats.lck = 1;
        mark_stat_clamped();
    } else if (stats->stats.lck > caps->stats.lck) {
        out->stats.lck = caps->stats.lck;
        mark_stat_clamped();
    } else {
        out->stats.lck = stats->stats.lck;
    }
    extra = stats->esp;
    if (extra < 0) {
        out->esp = 1;
        mark_stat_clamped();
    } else {
        out->esp = extra;
    }
    out->proportions = stats->proportions;
    out->knockback_resist = stats->knockback_resist;
    value = stats->level;
    max_level = TObjPlayer::get_max_level();
    if (value < 0) {
        out->level = 0;
        mark_level_clamped();
    } else if (value > max_level) {
        out->level = max_level;
        mark_level_clamped();
    } else {
        out->level = value;
    }
    value = stats->exp;
    max_exp = TObjPlayer::get_current_state_field(get_class_index(), max_level);
    if (value < 0) {
        out->exp = 0;
        mark_exp_clamped();
    } else if (value > max_exp) {
        out->exp = max_exp;
        mark_exp_clamped();
    } else {
        out->exp = value;
    }
    meseta = stats->meseta;
    if (meseta < 0) {
        out->meseta = 0;
        mark_meseta_clamped();
        return;
    }
    if (meseta > MESETA_MAX) {
        out->meseta = MESETA_MAX;
        mark_meseta_clamped();
        return;
    }
    out->meseta = meseta;
}

void queue_player_kill(TObjPlayer *player) {
    new TPlayerReadyCallback(player, player->get_entity_id(), mark_player_killed);
}

void mark_player_killed(TObjPlayer *player) {
    if (player != NULL) {
        player->set_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD);
    }
}

extern "C" {

s32 TObjPlayer::get_battle_place() {
    u16 id;
    BattleRanking *e;
    int i;

    id = get_entity_id();
    if (is_multi_view()) {
        e = get_split_screen_battle_rankings();
    } else {
        e = get_battle_rankings();
    }
    for (i = 0; i < 4; i++, e++) {
        if (id == e->client_id) {
            return e->place;
        }
    }
    return -1;
}

s32 TObjPlayer::update_movement_by_screen() {
    if (is_multi_view()) {
        return get_battle_ctrl_default();
    }
    return get_ranked_battle_ctrl_value();
}

void TObjPlayer::refill_traps() {
    trap_counts.refill(get_actor_level_index(), get_class_index());
}

s32 TObjPlayer::is_alive_and_ready() {
    if (!is_technique_ready() && this->is_android()) {
        return 1;
    }
    return 0;
}

s32 TObjPlayer::are_traps_full() {
    return trap_counts.is_full(get_actor_level_index(), get_class_index()) ? 1 : 0;
}

s32 TObjPlayer::is_action_available() {
    if (!is_current_area_item_enabled() || is_boss_area()) {
        return 0;
    }
    if (is_camera_ready()) {
        return (u32)__cntlzw(test_actor_flags(ACTOR_FLAG_ACTIONS_DISABLED)) >> 5;
    }
    return is_android() ? 1 : 0;
}

bool is_trap_stock_empty(TObjPlayer *player, s32 kind) {
    return player->trap_counts.is_empty(kind);
}

TPlayerLobbyMarker *TObjPlayer::set_lobby_marker(u8 material) {
    if (!TFontSmallLobby::is_current_area_lobby()) {
        return NULL;
    }
    if (lobby_marker == NULL) {
        lobby_marker = TPlayerLobbyMarker::create(get_entity_id(), material);
    } else {
        lobby_marker->set_material_index(material);
    }
    return lobby_marker;
}

void TObjPlayer::resurrect() {
    this->clear_actor_flags(ACTOR_FLAG_DEAD);
    restore_hp_tp();
}

void TObjPlayer::restore_hp_and_tp() {
    set_hp_clamped(hpmax);
    set_tp(tpmax);
}

void TObjPlayer::send_level_up_all_techniques(u8 num_levels) {
    G_LevelUpAllTechniques_6x9B pkt;
    if (this == NULL || !obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = get_entity_id();
        pkt.num_levels = num_levels;
        pkt.send();
    }
}
}

void handle_6x9B_level_up_all_techniques(game_subcommand *subcommand) {
    G_LevelUpAllTechniques_6x9B *command = static_cast<G_LevelUpAllTechniques_6x9B *>(subcommand);
    G_LevelUpAllTechniques_6x9B pkt;
    TObjPlayer *p;
    pkt.init();
    pkt = *command;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x9B_level_up_all_techniques(&pkt)) {
        p = get_player_by_client_id(pkt.header.client_id);
        if (p != NULL) {
            p->technique_state.level_up_all_techniques(pkt.num_levels);
        }
    }
}

f32 TObjPlayer::get_battle_value(u16 client, s16 technique) {
    if (get_player_by_client_id(client) == NULL) {
        return player_zero;
    }
    return get_class_technique_boost(get_class_index(), technique);
}

void TObjPlayer::load_action_motions(u16 entity_id) {
    if (action_provider) {
        action_provider->load_motions(entity_id);
    }
}

void TObjPlayer::apply_opposite_gender_motion_list() {
    if (action_provider->is_male()) {
        set_motion_list(action_provider->get_motion_list(1));
        return;
    }
    set_motion_list(action_provider->get_motion_list(0));
}

s32 TObjPlayer::get_regen_interval(s32 timer) {
    s32 level;
    level = get_actor_level_index();
    if (level > 99) {
        level = 99;
    }
    if (is_newman()) {
        level *= 0.8;
        return 90 - level;
    }
    level *= 0.55;
    return 60 - level;
}

s32 TObjPlayer::tick_regen_timer() {
    s32 next;
    TObjPlayer *target;
    s32 ticked = 0;
    TObjPlayer *player;
    s32 timer = get_regen_timer();
    target = player = this;
    next = timer + 1;
    if (next >= target->get_regen_interval(timer)) {
        next = 0;
        ticked = 1;
    }
    player->set_regen_timer(next);
    return ticked;
}

int TObjPlayer::get_max_level() {
    return 199;
}

void TObjPlayer::update_movement_effects() {
    if (is_technique_ready() && get_battle_place() == 0 && update_movement_by_screen() != 0 &&
        !test_action_mask(PLAYER_ACTION_MASK_DEATH | PLAYER_ACTION_MASK_OFF_FLOOR) && !is_body_collision_inactive() &&
        !is_stealth_suit_active()) {
        follow_particles.emit_movement_effect();
    }
    if (!is_body_collision_inactive() && test_action_mask(PLAYER_ACTION_MASK_IDLE) &&
        contact_surface.has_water_ground_flag()) {
        follow_particles.emit_idle_water_effect();
    }
}

void TObjPlayer::apply_switch_attack() {
    if (is_body_collision_inactive() || is_stealth_suit_active()) {
        return;
    }
    follow_particles.emit_shifta_support();
}

void TObjPlayer::enemy_spawn_jellen_effect() {
    if (is_body_collision_inactive() || is_stealth_suit_active()) {
        return;
    }
    follow_particles.emit_jellen_support_effect_default();
}

void TObjPlayer::trigger_switch_attack() {
    if (is_body_collision_inactive() || is_stealth_suit_active()) {
        return;
    }
    follow_particles.emit_deband_support();
}

// The support-technique effects: none while the body is inactive or flag 0x800000 is set.
void TObjPlayer::enemy_spawn_zalure_effect() {
    if (is_body_collision_inactive() || is_stealth_suit_active()) {
        return;
    }
    follow_particles.emit_zalure_support();
}

void TObjPlayer::update_battle_control_if_unlocked() {
    if (!is_body_collision_inactive()) {
        follow_particles.prepare_heavy_attack_particles_default();
    }
}

void TObjPlayer::stop_force_if_alive() {
    if (this->is_locally_controlled()) {
        pad_binding.set_controller(NULL);
    }
}

void TObjPlayer::init_local_pad_binding() {
    if (this->is_locally_controlled()) {
        pad_binding.init(get_entity_id(), controller_port);
    }
}

s32 TObjPlayer::get_total_deaths() {
    return get_character_save_record(this->get_entity_id())->death_count;
}

s32 TObjPlayer::is_player_valid_target(u16 client_index) {
    TObjPlayer *player;

    if (!is_local_client(client_index)) {
        return 0;
    }
    player = get_player_by_client_id(client_index);
    if (!is_palettex_enabled(client_index) || player->is_controls_locked() || !player->is_item_area_enabled_here()) {
        return 0;
    }
    return 1;
}

s32 TObjPlayer::is_multi_view() {
    return (u8)(is_split_screen_active() == 1);
}

s32 TObjPlayer::is_camera_mode_active() {
    int result;

    result = 0;
    if (TObjPlayer::is_in_quest() && (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE)) {
        result = 1;
    }
    return (u8)((u8)result);
}

s32 TObjPlayer::is_camera_ready() {
    int result;

    result = 0;
    if (TObjPlayer::is_in_quest() && (get_game_play_mode() == GAME_PLAY_MODE_BATTLE)) {
        result = 1;
    }
    return (u8)((u8)result);
}

s32 TObjPlayer::is_online() {
    return (u8)((u8)(get_main_phase() == MAIN_PHASE_ONLINE));
}

void TObjPlayer::add_hp_material(u8 amount) {
    if (TObjPlayer::is_camera_mode_active()) {
        amount *= 5;
    }
    add_actor_hp_bonus(this, amount);
}

void TObjPlayer::add_tp_material(u8 amount) {
    if (TObjPlayer::is_camera_mode_active()) {
        amount *= 5;
    }
    add_actor_tp_bonus(this, amount);
}

void TObjPlayer::add_power_material(u8 amount) {
    if (TObjPlayer::is_camera_mode_active()) {
        amount *= 5;
    }
    add_stat(amount);
    materials.try_add_item(get_class_index(), 1);
}

void TObjPlayer::add_mind_material(u8 amount) {
    if (TObjPlayer::is_camera_mode_active()) {
        amount *= 5;
    }
    add_mst(amount);
    materials.add_item_count(get_class_index(), 1);
}

void TObjPlayer::add_evp_material(u8 amount) {
    if (TObjPlayer::is_camera_mode_active()) {
        amount *= 5;
    }
    add_evp(amount);
    materials.try_add_item_count_type2(get_class_index(), 1);
}

void TObjPlayer::add_dfp_material(u8 amount) {
    if (TObjPlayer::is_camera_mode_active()) {
        amount *= 5;
    }
    add_dfp(amount);
    materials.try_add_item_count_kind3(get_class_index(), 1);
}

// The material handlers an item use calls; the gain is five times larger
// while is_camera_mode_active() holds.
void TObjPlayer::add_luck_material(u8 amount) {
    if (TObjPlayer::is_camera_mode_active()) {
        amount *= 5;
    }
    add_lck(amount);
    materials.add_item_count_kind4(get_class_index(), 1);
}

__declspec(section ".sdata2") extern const f32 player_zero = 0.0f;
__declspec(section ".sdata2") extern const char status_line_break[4] = "\n";
__declspec(section ".sdata2") extern f32 player_angle_per_degree = DEGREES_TO_ANGLE;
__declspec(section ".sdata2") extern f32 player_degrees_per_turn = 360.0f;
__declspec(section ".sdata2") extern f32 player_rand_unit = (1.0f / 32768.0f);
__declspec(section ".sdata2") extern f32 player_half = 0.5f;
__declspec(section ".sdata2") extern const f32 player_stick_deadzone = 0.1f;
__declspec(section ".sdata2") extern f32 player_one = 1.0f;
__declspec(section ".sdata2") extern const f32 player_velocity_epsilon = 1e-05f;
__declspec(section ".sdata2") extern const f32 player_velocity_neg_epsilon = -1e-05f;
__declspec(section ".sdata2") extern const f32 player_feedback_light_dir_y = -1.0f;
__declspec(section ".sdata2") extern const f32 player_feedback_light_green = 0.8f;
__declspec(section ".sdata2") extern const f32 player_feedback_light_blue = 0.63f;
__declspec(section ".sdata2") extern const f32 player_feedback_light_step = 0.2f;
__declspec(section ".sdata2") extern const f32 player_body_radius = 5.0f;
__declspec(section ".sdata2") extern const f32 player_wall_probe_margin = 4.0f;
__declspec(section ".sdata2") extern const f32 player_wall_facing_limit = -0.87f;
__declspec(section ".sdata2") extern const f32 player_front_distance = 20.0f;
__declspec(section ".sdata2") extern const f32 player_lock_range_sq = 2500.0f;
__declspec(section ".sdata2") extern const f32 player_lock_release_range_sq = 3600.0f;
__declspec(section ".sdata2") extern const f32 player_shadow_lift = 0.3f;
__declspec(section ".sdata2") extern const f32 player_view_detail_near = 150.0f;
__declspec(section ".sdata2") extern const f32 player_view_detail_far = 400.0f;
__declspec(section ".sdata2") extern const f32 player_shadow_range = 10.0f;
__declspec(section ".sdata2") extern const f32 player_rand_pick_limit = 0.99f;
__declspec(section ".sdata2") extern const f32 player_scale_initial = 0.4f;

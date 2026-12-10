#ifndef PSO_BOSS_OLGAFLOW_TBOSS6TYPE2_H
#define PSO_BOSS_OLGAFLOW_TBOSS6TYPE2_H

#include "pso/boss/Boss6ScrollStrips.h"
#include "types.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
struct TBoss6Zanzo;
#include <stddef.h>
#include "pso/enemy/TObjEnemy.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/system/ModelNodePositionCapture.h"
#include <ginja/GinjaMaterialState.h>

class ModelNodePositionCapture;
struct OlgaFlowType2ActionMsg;
struct Boss6GridBytes;
struct NJS_OBJECT;
struct CharacterAppearanceFields;
struct CollisionBody;
struct NJS_MOTION;
struct TBoss6Mag;
struct TBoss6MagSpawnParams;
class TBoss6DPB;
struct TBoss6Type1;
struct TBoss6EffFlowSoul;
struct TBoss6PlotFalz;
struct TParticleCtrl;
struct BmlResource;
struct NJS_TEXLIST;

// One body model of the two the boss cross-fades between (state_progress).
struct TBoss6Type2Model {
    NJS_TEXLIST *texlist;
    NJS_OBJECT *model;
};

// One motion track; a change of motion blends from prev_motion over blend.
struct TBoss6Type2MotionTrack {
    NJS_MOTION *motion;
    f32 frame;
    f32 speed; // frames per update
    f32 blend;
    f32 blend_step;
    NJS_MOTION *prev_motion;
    f32 prev_frame;
    void copy_from(TBoss6Type2MotionTrack *src);
};

// A head joint aim_toward_point turns: render adds aim_angle to the node's rest angle.
struct TBoss6Type2Joint {
    s32 *node_angle; // Y angle of model node 0x28
    s32 rest_angle;
    s32 aim_angle;
};

// The body's motion: its TBoss6Type2__motion_table row, that row's mode and the tracks it plays.
// init_motion_entries clears it with copy_block.
struct MotionIndexBlock {
    s32 motion_index;
    s32 motion_mode;
    TBoss6Type2MotionTrack motion_tracks[1];
};

LAYOUT_ASSERT(MotionIndexBlockSize, sizeof(MotionIndexBlock) == 0x24);

// Where the body walks to: the heading and position a 6xA5 action decodes.
struct Boss6Type2MoveTarget {
    s32 heading;
    Vec position;
};

// A player's look: TObjPlayer's body, head and attachment texture lists and its body, head,
// hair and attachment models. grab_player saves the possessed player's look, draw draws it and
// restore_target_player_state puts it back; boss6_type2_player_snapshot_table keeps one per client.
struct Boss6PlayerLook {
    NJS_TEXLIST body_textures;
    NJS_TEXLIST head_textures;
    NJS_TEXLIST attachment_textures;
    NJS_OBJECT *model;
    NJS_OBJECT *head_model;
    NJS_OBJECT *hair_model;
    NJS_OBJECT *attachment_model;
};

void copy_texlist(NJS_TEXLIST *dst, NJS_TEXLIST *src);

struct Boss6BodySpawnParams;

// One row per body motion. update_motion_tracks loops a BOSS6_MOTION_MODE_LOOP row, holds a
// BOSS6_MOTION_MODE_CHAIN row on its last frame and goes on to row `next`.
struct TBoss6Type2Motion {
    s32 mode;
    s32 next;
    s32 motion[1]; // BML motion of each track (motion_track_count tracks)
    f32 speed;     // frames per update
};

struct ParticleAttachment {
    s32 effect_id;
    s32 node;
};

struct CollisionBodyNode {
    s32 kind;
    s32 idx;
};

// Fallbacks load_battle_params uses when the boss parameter entries are not positive.
struct TBoss6Type2DefaultParams {
    s32 int_params[9];
    f32 float_params[5];
    s32 last_param;
};

struct TBoss6Type2 : public TObjEnemy {
    // The second form's actions: the rows of boss6_type2_battle_actions, named as the table names them.
    enum action_id {
        ACTION_WAIT = 0,
        ACTION_INFO_STAT = 1,
        ACTION_SEARCH = 2,
        ACTION_NIRAMU = 3,
        ACTION_WALK_CMN = 4,
        ACTION_WALK_DEF = 5,
        ACTION_WALK_CMN_X1 = 6,
        ACTION_WALK_CMN_X2 = 7,
        ACTION_WALK_CMN_X3 = 8,
        ACTION_WALK_DEF_X1 = 9,
        ACTION_WALK_DEF_X2 = 10,
        ACTION_WALK_DEF_X3 = 11,
        ACTION_KAMAE = 12,
        ACTION_BKJUMP = 13,
        ACTION_DPB = 14,
        ACTION_IAI_L = 15,
        ACTION_IAI_R = 16,
        ACTION_IAI_F = 17,
        ACTION_IAI_L2 = 18,
        ACTION_IAI_R2 = 19,
        ACTION_IAI_F2 = 20,
        ACTION_IAI_L3 = 21,
        ACTION_IAI_R3 = 22,
        ACTION_IAI_F3 = 23,
        ACTION_CHG_TO_BSK = 24,
        ACTION_BSK_AGAIN = 25,
        ACTION_CHG_TO_CMN = 26,
        ACTION_B_WAIT = 27,
        ACTION_B_BJ_WAIT = 28,
        ACTION_B_WALK_X1 = 29,
        ACTION_B_WALK_X2 = 30,
        ACTION_B_WALK_X3 = 31,
        ACTION_B_WALK_X4 = 32,
        ACTION_B_WALK_X5 = 33,
        ACTION_WAITNEXT = 34,
        ACTION_DEAD = 35,
        ACTION_COUNT = 36,
    };

    void update_collision_bodies();
    TBoss6Type2(TObject *parent, Boss6BodySpawnParams *params);
    virtual ~TBoss6Type2();
    virtual void run_task();
    virtual void render();
    virtual f32 receive_physical_attack(TObjAction *attacker, f32 scale);
    virtual f32 receive_direct_attack(TObjBase *attacker, DirectAttackPayload payload, CollisionBody *collision,
                                      s32 tech, s32 flags);
    virtual void apply_poison_status();
    virtual void apply_paralysis();
    virtual void apply_slow_status();
    virtual void apply_confusion_status();
    virtual void apply_movement_ailment(CollisionBody *);
    virtual void apply_shock_status();
    virtual void clear_harmful_statuses();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    s32 is_active();
    void decay_glow_and_calc_hp_ratio();
    void update_head_aim();
    void update_camera();
    void update_possess_target();
    void restore_target_player_state();
    void reset_fish_fields();
    void damage_possessed_player();
    void aim_toward_point(const Vec *point);
    void render_body_effects();
    s32 action_state;       // row of boss6_type2_battle_actions (set_action_state)
    s32 action_history[32]; // set_action_state shifts the last 32 states in
    TBoss6PlotFalz *plot_falz;
    BmlResource *archive; // TBoss6PlotFalz::get_scene_archive
    TBoss6Type2Model body_models[2];
    TBoss6Mag *mags[2];
    s32 berserk;            // CHG_TO_BSK sets it when its timer runs out, CHG_TO_CMN clears it
    f32 state_progress;     // 1 - state_timer / state_duration
    u32 berserk_wait_count; // B_WAIT / B_BJ_WAIT entries since CHG_TO_BSK
    s32 low_hp;             // set once hp_ratio drops below 1/3 (trigger_screen_pos)
    u32 target_mode;        // OlgaFlowType2ActionMsg::target_mode
    // An attack_kind_id (ATTACK_KIND_FIRE .. ATTACK_KIND_LIGHT) from boss6_type2_variant_id_table; set_target_state's
    // second value. The element with the lowest resistance, and the only technique kind that hurts while berserk.
    s32 variant;
    u32 target_state; // OlgaFlowType2ActionMsg::target_state
    // init_segment_range copies param_block here and points param_block at it.
    ActorParamBlock params_copy;
    s16 segment_max; // the largest of the set entry's five segment values
    s16 segment_min; // the smallest
    TBoss6Zanzo *trail_effect;
    s32 state_duration;       // what state_timer was last set to
    s32 state_timer;          // counts down to 0 in the state handlers
    u16 possess_target;       // CHG_TO_BSK's flow soul and TBoss6EffHyoui go to it; grab_player's id
    u16 target_client;        // pick_target_client; pick_walk_target walks to it
    u16 first_action_client;  // mags[0]'s (OlgaFlowType2ActionMsg)
    u16 second_action_client; // mags[1]'s
    s32 last_walk_def;        // 1 after a WALK_DEF* state, 0 after WALK_CMN*: the walks alternate
    s32 iai_count;            // IAI_* entries since the last BKJUMP (should_back_jump at 3)
    u32 action_flags;         // the action row's flags (update_parts_flags)
    s8 random_factor;         // OlgaFlowType2ActionMsg::random_factor
    u8 pad_479[0x3];
    u32 next_motion; // OlgaFlowType2ActionMsg::next_motion
    Boss6Type2MoveTarget move_target;
    MotionIndexBlock motion_state;
    s32 rock_damage;          // base damage of a rock pushed into a player, name inferred
    s32 possessed_damage;     // what a hit on the boss does to the possessed player, name inferred
    s32 dpb_damage_threshold; // should_use_dpb: damage_total at which the DPB state is used
    s32 berserk_damage;       // damage since latched_hp that sends the boss berserk
    s32 release_damage;       // is_phase_complete: damage since latched_hp that ends berserk
    s32 kamae_duration;       // KAMAE's state_timer
    s32 iai_x2_percent;       // choose_random_motion's chance of the x2 IAI rows
    s32 iai_x3_percent;       // and of the x3 rows
    s32 bj_wait_duration;     // B_BJ_WAIT's state_timer
    f32 base_walk_speed;      // set_screen_pos's walk and turn motion speeds
    f32 base_turn_speed;
    f32 low_hp_walk_speed;
    f32 low_hp_turn_speed;
    f32 berserk_damage_scale; // scales rock_damage while berserk
    s32 info_stat_duration;   // INFO_STAT's state_timer
    s32 latched_hp;           // copy_anim_state stores hp; calc_field4f0_delta returns the damage since
    s32 damage_total;         // add_damage sums it (doubled in some states)
    u32 prev_hp;              // last update's hp
    f32 hit_flash;            // run_hit_reaction sets 1, it fades out over 15 updates
    f32 hp_ratio;             // hp / referenceHp
    s32 turn_done;            // turn_toward_target_position finished
    s32 turn_sound_played;    // the full-speed turn sound plays once
    Vec move_origin;          // where the move to boss6_arena_center starts
    s32 switch_timer;         // attribute switch countdown (start_attribute_switch, update_countdown)
    s32 switch_pending;
    s32 lower_contact_index;
    Vec lower_contact_delta;
    Vec previous_lower_contact;
    TBoss6Type2Joint aim_joints[2]; // one per body model
    s32 foot_grounded[2]; // update_footstep_effects: set when a foot comes down (footstep sound), cleared when it lifts
    u16 possessed_client; // grab_player's player; NO_ENTITY_ID when none
    u8 pad_55E[0x2];
    // BML entries 0xB and 0xA (cache_fish_params); grab_player puts them on the grabbed player.
    NJS_TEXLIST *grab_texlists[2];
    NJS_OBJECT *grab_models[2];
    CharacterAppearanceFields *grab_appearance; // the possessed player's appearance, drawn by boss6type2_draw_models
    Boss6PlayerLook saved_look;
    Vec node_positions[19];      // body node positions, captured each draw
    Vec prev_node_positions[19]; // last update's node_positions
    ModelNodePositionCapture *node_capture[1];
    Boss6ScrollStrips scroll_strips;
    TParticleCtrl *particle_emitters[14];

    void update_lower_contact_delta();
    void set_screen_pos();
    s32 calc_field4f0_delta();
    s32 snap_to_ground();
    void request_player_camera_offsets(f32 a, f32 b);
    void init_parts();
    s32 turn_toward_target_position();
    static TBoss6DPB *create_dpb(TObject *parent, const Vec *position, f32 radius);
    s32 get_phase();
    static s32 is_player_in_rock_area(u16 client_id);
    void spawn_hit_effects();
    void destroy_part(s32 slot);
    void spawn_particle_slot(s32 slot);
    void update_part_positions();
    void update_footstep_effects();
    void set_feet_grounded();
    void restore_effect_values();
    void sum_offsets();
    void init_collected_entries();
    s32 grab_player(u16 client_id);
    s32 check_target();
    u16 is_falz_ready();
    void reset_counters();
    void cache_fish_params();
    void update_zako();
    s32 is_ready_to_attack();
    s32 is_phase_complete();
    void trigger_screen_pos();
    void spawn_rocks_around_players();
    void drop_random_rocks(s32 force);
    static void request_default_follow_camera();
    void init_range();
    void update_target();
    s32 push_players_away(const Vec *target, f32 range);
    void set_owner_flag_bit0();
    void set_child_flags();
    void clear_part_flags();
    void update_parts_flags();
    void advance_position();
    void copy_vec_array();
    void update_segments();
    void init_segment_range();
    s32 choose_turn_motion();
    s32 choose_random_motion();
    s32 is_target_valid();
    void update_attack_switch();
    void play_phase_sound();
    void play_sound_if_no_target();
    void update_countdown();
    void start_attribute_switch();
    void start_countdown_sound_state();
    void reset_indices();
    s32 get_hit_count();
    void add_damage(s32 diff);
    void reset_attack_counter();
    void copy_anim_state();
    void load_battle_params();
    void draw_body_models();
    void update_motion_tracks();
    void init_motion_entries();
    void set_action_state(s32 action);
    // Node 11: where create_flow_soul spawns the flow souls and where they drift back to without a player.
    void get_flow_soul_origin(Vec *out);
    void get_push_points(Vec *first, Vec *second);
    void get_first_node_position(Vec *out);
    void apply_damage(s32 diff);
    s32 get_rotation_timer();
    s32 count_matching_values(s32 action, s32 depth);
    void set_target_state(s32 mode, s32 new_variant);
    s32 choose_next_index();
    s32 pick_random_other_index();
    static s32 find_index_in_table(u32 v);
    static int get_table_entry(int a0);
    void update_attack_target();
    void update_action_state();
    void send_action_packet_if_idle(s32 action, Boss6GridBytes *grid);
    void parse_action_packet(OlgaFlowType2ActionMsg *packet);
    static TBoss6Type2 *create(Boss6BodySpawnParams *params);
    void draw();
    void select_action();
    void update_zako_timer();
    void update_rock_spawn_state();
    void tick_b_wait_timer();
    void select_next_state();
    void init_speed_from_ratio();
    void start_flow_soul_effect();
    void spawn_death_soul();
    void drop_rocks_before_timer_end();
    void init_timer();
    void update_attack_sequence();
    void update_state_34();
    void init_timers_and_copy_pos();
    void update_timer();
    void update_when_timer_zero();
    void start_death_sequence();
    void update_zako_spawn_timer();
    void reset_timers_and_spawn_particle();
    void update_zako_phase();
    void init_attack_params();
    void send_action_on_timer_end();
    void tick_action_timer();
    void pick_next_zako();
    void init_timer_and_play_sound();
    void reset_state_timers();
    void tick_wait_timer();
    void select_attack_state();
    static TBoss6Mag *create_mag(TBoss6MagSpawnParams *params);
    void on_mag_dead();
    void get_shoulder_point(s32 index, Vec *pos, s32 *rotation_y);
    static TBoss6EffFlowSoul *create_flow_soul(TObject *parent, Vec *pos, s32 player, s32 duration);
    s32 get_state();
    s32 get_variant();
    void apply_rock_hits_to_players();
    void get_phase_values(u16 *a, u16 *b, u16 *out);
    void send_state_action_packet();
    void send_action_packet(s32 action); // callers pass full words (choose_random_motion, next_motion)
    void build_state_packet(OlgaFlowType2ActionMsg *message);
    void update_charge_timer();
    void init_attack_timers();
    void send_state_action();
    // Battle action handlers (enter / idle / update; table rows: enter / idle / update)
    void update_attack_timer();
    void update_death_sequence();
    void idle_b_walk();
    void act_b_walk();
    void act_b_bj_wait();
    void act_bsk_again();
    void update_chg_to_bsk();
    void update_iai();
    void idle_bkjump();
    void update_niramu();
    void act_niramu();
    void update_info_stat();
    void act_wait();
    static MotionIndexBlock *copy_block(MotionIndexBlock *d, const MotionIndexBlock *s);
    void pick_walk_target(Boss6GridBytes *grid);
    void change_motion(s32 motion);
    void spawn_sword_wave();
    void create_mags(f32);
    void release_mags();
    void call_mags_to_shoulders();
    u16 pick_target_client();
    void pick_action_clients(u16 *first, u16 *second);
    void clear_head_aim();
    void create_dpbs();
    s32 should_back_jump();
    s32 should_use_dpb();
    void update_leg_ground_effects();
    void reset_lower_contact();
    void move_to_arena_center(s32 timer, s32 duration);
    void clear_particle_emitters();
    static void world_to_grid_pos(Vec *pos, s8 *grid_x, s8 *grid_z);
    static void grid_to_world_pos(s8 grid_x, s8 grid_z, Vec *pos);
    static TBoss6EffFlowSoul *spawn_flow_soul(TObject *parent, Vec *pos, s32 duration);
    static const TBoss6Type2DefaultParams default_battle_parameters;
    static TBoss6Type2Motion motion_table[15];
    static const s32 initial_actor_flag_masks[4];
    static const s32 player_hit_rock_indices[6];
    static const ParticleAttachment particle_attachment_table[14];
    static const s32 no_target_sound_ids[4];
    static const char *name;
    static const s32 initial_rotation[3];
    static const Vec initial_position;
};

LAYOUT_ASSERT(TBoss6Type2ActionHistoryOffset, offsetof(TBoss6Type2, action_history) == 0x378);
LAYOUT_ASSERT(TBoss6Type2_offset_action_state, (offsetof(TBoss6Type2, action_state) == 0x374));
LAYOUT_ASSERT(TBoss6Type2_offset_target_position, (offsetof(TBoss6Type2, move_target) == 0x480));
LAYOUT_ASSERT(TBoss6Type2_offset_lower_contact_index, (offsetof(TBoss6Type2, lower_contact_index) == 0x520));
LAYOUT_ASSERT(TBoss6Type2_offset_lower_contact_delta, (offsetof(TBoss6Type2, lower_contact_delta) == 0x524));
LAYOUT_ASSERT(TBoss6Type2_offset_previous_lower_contact, (offsetof(TBoss6Type2, previous_lower_contact) == 0x530));
LAYOUT_ASSERT(TBoss6Type2_offset_node_positions, (offsetof(TBoss6Type2, node_positions) == 0x59c));
LAYOUT_ASSERT(TBoss6Type2_offset_node_capture, (offsetof(TBoss6Type2, node_capture) == 0x764));
LAYOUT_ASSERT(TBoss6Type2_offset_scroll_strips, (offsetof(TBoss6Type2, scroll_strips) == 0x768));

LAYOUT_ASSERT(TBoss6Type2_size, sizeof(TBoss6Type2) == 0x7B4);

// TBoss6Type2's class name and the constructor/battle tables, first in TBoss6Type2.cpp's .rodata.
// The constructor addresses every table on its own (no shared .rodata base); TBoss6Rock reads
// boss6_arena_center as well.
extern const Vec boss6_arena_center;
// TBoss6Type2.cpp defines these with its .sdata2 constants: the arena radius and the
// motion speeds the action handlers turn into durations (frames / speed).
extern "C" {
extern const f32 boss6_arena_radius;
extern const f32 boss6_type2_search_speed;     // SEARCH
extern const f32 boss6_type2_bkjump_speed;     // BKJUMP
extern const f32 boss6_type2_iai_speed;        // IAI_*
extern const f32 boss6_type2_bsk_speed;        // CHG_TO_BSK, BSK_AGAIN
extern const f32 boss6_type2_chg_to_cmn_speed; // CHG_TO_CMN
extern const f32 boss6_type2_b_wait_speed;     // B_WAIT
}
extern const ModelNodePositionEntry boss6_type2_effect_desc_table[20];
extern const s32 boss6_type2_variant_id_table[4];
extern const s32 boss6_type2_body_model_indices[2];
extern const Boss6StripDesc boss6_type2_plot_falz_entry_table[2];
extern const Boss6Type2MoveTarget boss6_type2_zero_vec;
extern const MotionIndexBlock boss6_type2_zero_motion_block;
extern const TBoss6Type2MotionTrack boss6_type2_motion_entry_transform;
extern const CollisionBodyNode boss6_type2_collision_body_nodes[3];
extern const s32 boss6_type2_mag_spawn_offsets[2];
extern const Vec boss6_type2_player_aim_offset;

typedef void (TBoss6Type2::*TBoss6Type2BattleHandler)();

struct TBoss6Type2BattleAction {
    const char *name;
    s32 motion;
    s32 flags;
    TBoss6Type2BattleHandler enter;
    TBoss6Type2BattleHandler idle;
    TBoss6Type2BattleHandler update;
};

LAYOUT_ASSERT(TBoss6Type2BattleActionSize, sizeof(TBoss6Type2BattleAction) == 0x30);
LAYOUT_ASSERT(TBoss6Type2BattleActionEnterOffset, offsetof(TBoss6Type2BattleAction, enter) == 0xC);
LAYOUT_ASSERT(TBoss6Type2BattleActionIdleOffset, offsetof(TBoss6Type2BattleAction, idle) == 0x18);
LAYOUT_ASSERT(TBoss6Type2BattleActionUpdateOffset, offsetof(TBoss6Type2BattleAction, update) == 0x24);

extern TBoss6Type2BattleAction boss6_type2_battle_actions[36];

// One leg contact for update_leg_ground_effects: its node, the particle slot it drives and
// the node height above which (up to 20 units) the slot's dust stays alive.
struct Boss6Type2LegEffect {
    s32 node;
    s32 particle_slot;
    f32 ground_height;
};

#endif

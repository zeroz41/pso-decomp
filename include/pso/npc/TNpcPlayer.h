#ifndef PSO_NPC_TNPCPLAYER_H
#define PSO_NPC_TNPCPLAYER_H

#include "types.h"
#include "pso/player/TechniqueFlags.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjMotion.h"
#include "ArrayCount.h"

class TObjPlayer;

// One entry of NpcPlayerView's sorted list of nearby targets.
struct NpcPlayerViewTarget {
    u32 entity_id;
    s32 collider;    // collision body index
    f32 distance_sq; // squared horizontal distance
};

// NpcPlayerView::condition bits, rebuilt every frame by update_conditions,
// update_hp_change and can_recover.
enum NpcPlayerCondition {
    NPC_CONDITION_STATUS_AILMENT = 0x2,       // poisoned, paralysed or confused (actor_status_flag)
    NPC_CONDITION_HP_LOW = 0x8,               // HP <= 25% with enemies in range, <= 75% without
    NPC_CONDITION_TP_LOW = 0x10,              // TP <= 20%
    NPC_CONDITION_HAS_RECOVERY_ITEM = 0x20,   // can_recover found the item in the inventory
    NPC_CONDITION_BIG_DAMAGE = 0x40,          // lost more than 30% of max HP since the last check
    NPC_CONDITION_MEDIUM_DAMAGE = 0x80,       // more than 20%
    NPC_CONDITION_SMALL_DAMAGE = 0x100,       // more than 1%
    NPC_CONDITION_HEALED = 0x200,             // HP went up
    NPC_CONDITION_HP_CRITICAL = 0x800,        // HP <= 10%
    NPC_CONDITION_HP_HURT_IN_COMBAT = 0x1000, // HP <= 75% with enemies in range
};

// NpcPlayerView::status bits.
enum NpcPlayerStatus {
    NPC_STATUS_MOVED = 0x1, // moved more than 0.4 since the last check
    NPC_STATUS_ENEMIES_IN_RANGE = 0x2,
    NPC_STATUS_NEEDS_RECOVERY = 0x4,  // set with any HP, TP or ailment condition
    NPC_STATUS_OBSTACLE_AHEAD = 0x20, // probe_obstacles hit an object to walk around
    NPC_STATUS_ENEMY_AHEAD = 0x80,    // probe_obstacles hit an enemy (ACTOR_FLAG_ENEMY)
};

// TNpcPlayer::ai_flags bits.
enum NpcAiFlag {
    NPC_AI_DETOUR_WAYPOINT = 0x1,  // a waypoint around a wall is chosen
    NPC_AI_DETOUR_OVERSHOOT = 0x2, // steering 40 units past that waypoint
    NPC_AI_CHATTER_PENDING = 0x4,  // request_chatter queued a new line
    NPC_AI_RUNNING = 0x8,          // runs until it leaves TNpcPlayer::AI_STATE_MOVE
    NPC_AI_ATTACK_STATE = 0x10,    // set on entering TNpcPlayer::AI_STATE_ATTACK
    NPC_AI_MOVE_STATE = 0x20,      // set on entering TNpcPlayer::AI_STATE_MOVE or TNpcPlayer::AI_STATE_MOVE_UNUSED
    NPC_AI_NO_CLEAR_TARGET = 0x40, // no target in range has a clear line
    NPC_AI_ATTACK_BLOCKER = 0x80,  // an enemy within block_range blocks the way
    NPC_AI_RETURNING_TO_LEADER = 0x100,
    NPC_AI_SELF_NEEDS_RECOVERY = 0x200,
    NPC_AI_TARGET_IN_REACH = 0x1000,   // target within attack_range + 10
    NPC_AI_SURROUNDED = 0x2000,        // three or more targets in range
    NPC_AI_STUCK = 0x4000,             // stuck_frames passed 30
    NPC_AI_DOUBLE_AGGRESSION = 0x8000, // doubles the attack probability
    NPC_AI_CAST_RESTA = 0x10000,       // skips the healed chatter once
};

// What a partner recovers: the kind NpcPlayerView::can_recover checks for and TNpcPlayer::recovery_action
// (perform_recovery, use_recovery_item): HP (a mate or resta), TP (a fluid) or an ailment (anti or a status cure
// item).
enum npc_recovery_kind {
    NPC_RECOVERY_HP = 0,
    NPC_RECOVERY_TP = 1,
    NPC_RECOVERY_AILMENT = 2,
    NPC_RECOVERY_STATUS_CURE_UNUSED = 3, // a status cure item or Reverser; select_recovery_action never picks it
};

// What a partner NPC tracks about one player: its own (self_view) or the one it follows
// (leader_view): the enemies in range, its condition flags and an obstacle probe.
struct NpcPlayerView {
    NpcPlayerView(s32 id);
    ~NpcPlayerView();
    s32 is_player_lost();
    s32 update_hp_change();
    s32 update_conditions();
    s32 can_recover(npc_recovery_kind kind, s32 allow_item);
    s32 scan_targets(f32 range);
    // Marks the enemies-in-range status when the player the id names has a body within range.
    s32 try_update_target_flag(u16 id, f32 range);
    s32 find_parts_in_range(Vec *pos, u16 id, f32 range);
    s32 check_moved();
    s32 is_target_line_clear(u32 id);
    s32 scan_nearby_enemies(Vec *pos, f32 range);
    void sort_targets(NpcPlayerViewTarget *entries, s32 lo, s32 hi);
    s32 partition_targets(NpcPlayerViewTarget *a, int lo, int hi);
    s32 probe_obstacles();
    s32 get_target_collider();
    u32 get_target_id();
    s32 get_client_id();
    u32 get_prev_target_id();
    u32 get_condition();
    void copy_target(NpcPlayerViewTarget *src, NpcPlayerViewTarget *dst);
    u32 get_status();
    void clear_flags();
    NpcPlayerView *target_list();
    void set_target(u32 id, s32 collider);

    s32 target_count;
    NpcPlayerViewTarget targets[10]; // nearest first (sort_targets)
    u32 target_id;                   // entity the player attacks
    u32 prev_target_id;
    s32 target_collider; // collision body index of target_id
    s16 last_hp;
    u16 client_id; // client id of the player it watches
    u32 status;    // NpcPlayerStatus bits
    u32 condition; // NpcPlayerCondition bits
    TObjPlayer *player;
    s32 goal_angle;    // heading from the player to its goal
    Vec last_position; // where the player last moved from
    TObjColli *probe;  // collider swept ahead of the player
    CollisionBody probe_body;
    CollisionBody obstacle_body; // body of the obstacle probe hit
    s32 obstacle_angle;
};

LAYOUT_ASSERT(NpcPlayerView_size, sizeof(NpcPlayerView) == 0x108);

// Eleven per-action counters the partner AI steps and tests.
struct PartnerCounters {
    PartnerCounters();
    void clear();
    s32 clamp(s32 index, s32 limit);
    void set(s32 index, s16 value);
    s32 is_reached(s32 index, s32 value);
    s32 reset_if_reached(s32 index, s32 limit);
    s16 get(s32 index);
    void increment(s32 index);
    void reset(s32 index);

    s16 count[11];
};

struct Vec;

class TPlyInventoryItem;
class TPlyCharData;
struct disp_data_part2;

// The number of NPC templates: the records of npcplayerchar.dat and the rows of the per-template tables.
enum npc_player_template_count { NPC_PLAYER_TEMPLATE_COUNT = 64 };

extern disp_data_part2 *npc_player_char_data_buffer;
extern int partner_chatter_flags; // partner_chatter_flag bits

struct TNpcPlayer : public TObject {
    // ai_state, set by change_ai_state and run by deliver_partner_action: stay at the goal, walk or
    // run to it (send_walk_request/send_run_request), fight (update_combat_action), or carry out recovery_action
    // (perform_recovery). States 4 (an empty case) and 16 have cases but nothing enters them.
    enum ai_state_id {
        AI_STATE_IDLE = 0,
        AI_STATE_MOVE = 1,
        AI_STATE_ATTACK = 2,
        AI_STATE_RECOVER = 8,
        AI_STATE_MOVE_UNUSED = 16, // change_ai_state sets the move flags for it
    };

    // init_step, run by init_state: set up the follow target once, then nothing.
    enum init_step_id {
        INIT_STEP_FOLLOW_TARGET = 0,
        INIT_STEP_DONE = 1,
    };

    struct AiParams {
        u16 npc_id;
        u16 base_level;
        TechniqueFlags technique_flags;
        f32 enemy_lock_on_range;
        f32 min_distance_from_player; // inferred: read nowhere; 10.0 in every template, below max_distance_from_player
        f32 max_distance_from_player;
        f32 enemy_unlock_range;
        f32 block_range;
        f32 attack_range;
        u8 attack_technique_level;
        u8 support_technique_level;
        u8 attack_probability;
        u8 attack_technique_probability;
        f32 escort_keep_distance; // inferred: calc_follow_goal holds an escort partner this far short of its goal
        void copy_entry_by_index(s32 index);
    };

    TNpcPlayer(u16 leader_id, u16 self_id, int template_id, TObject *parent);
    TNpcPlayer(u16 leader_id, u16 self_id, int template_id, s32 escort, TObject *parent);
    virtual ~TNpcPlayer();
    void deliver_partner_action();
    virtual void run_task();
    virtual void render();
    void partner_request_physical_attack();
    void send_partner_attack_stage_request();
    void partner_request_technique_cast(s32 kind);
    s32 in_combat;
    s32 zeroed_word; // written 0 by both constructors, read nowhere
    s32 chatter_id;  // partner_remark_kind the next remark shows
    init_step_id init_step;
    s16 template_index; // row of npc_player_ai_templates
    u8 _pad2E[0x2];
    AiParams ai_params;
    f32 leader_distance_sq;
    PartnerCounters partner_counters;
    u8 _pad72[0x2];
    NpcPlayerView *leader_view; // the player the partner follows
    NpcPlayerView *self_view;   // the partner's own player
    u32 ai_state;               // ai_state_id
    u32 ai_flags;               // NpcAiFlag bits
    s32 escort_leader;
    f32 escort_distance_sq;
    s8 stuck_frames;
    s8 still_frames;
    s16 attack_delay;
    s16 detour_frames;
    s16 recovery_action; // npc_recovery_kind
    Vec waypoint_dir;
    Vec waypoint;
    Vec move_target;
    u8 _padB8[0xC];
    s32 zeroed_words[3]; // written 0 by both constructors, read nowhere
    Vec steer_point;
    Vec goal;
    void perform_recovery(s32 kind);
    void change_ai_state(ai_state_id state);
    void use_recovery_item(s32 kind);
    void request_chatter(u32 id);
    static const char *name;
    static bool is_small_obstacle(f32 size);
    static bool is_hp_low(f32 hp, f32 max_hp);
    s32 check_movement_progress();
    s32 needs_movement();
    void select_path_waypoint();
    s32 partner_find_wall_segment(Vec *from, Vec *to, Vec *point, Vec *normal);
    s32 partner_route_around_wall(Vec *from, Vec *to, Vec *d, Vec *out, Vec *out2);
    void partner_compute_stalled_detour(Vec *from, Vec *to, Vec *d, Vec *out);
    s32 partner_clip_path_point(Vec *from, Vec *to, Vec *out);
    void deliver_partner_chatter();
    void partner_observe_surroundings();
    void init_follow_target();
    void update_condition_flags();
    void init_state();
    void send_run_request();
    void send_walk_request();
    s32 calc_follow_goal();
    s32 choose_attack_target();
    s32 check_return_to_leader();
    s32 update_follow_target();
    void decide_action();
    static TPlyCharData *build_npc_player_record(s32 index);
    static void ensure_rock_singleton();
    void init_equipment();
    void update_combat_action();
    void request_technique_cast(s32 kind);
    s32 select_recovery_action(s32 check_leader);
    s32 route_around_object(Vec *out);
    void calc_box_escape_axis(Vec *a, Vec *b, Vec *c, Vec *d, Vec *pos, Vec *axis, f32 *reach);
};

LAYOUT_ASSERT(TNpcPlayer_size, sizeof(TNpcPlayer) == 0xE8);

// Builds the character record of NPC template index, scaled to the selected difficulty.
TPlyCharData *load_npc_player_template(s32 index);
// The NPC AI parameter rows, indexed by TNpcPlayer::AiParams::copy_entry_by_index.
extern TNpcPlayer::AiParams npc_player_ai_templates[NPC_PLAYER_TEMPLATE_COUNT];
extern s32 quest_npc_visual_pending;
// The visual record qst_op_prepare_npc_visual copies from the quest script for the quest NPCs.
extern disp_data_part2 quest_npc_visual_record;
// Sets quest_npc_visual_pending for the quest opcode that shows the quest NPCs.
void enable_quest_npc_visual();

inline void PartnerCounters::clear() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(count); i++) {
        count[i] = 0;
    }
}

inline PartnerCounters::PartnerCounters() {
    clear();
}

inline void NpcPlayerView::set_target(u32 id, s32 collider) {
    prev_target_id = target_id;
    target_id = id;
    target_collider = collider;
}

inline NpcPlayerView *NpcPlayerView::target_list() {
    return this;
}

inline s32 PartnerCounters::clamp(s32 index, s32 limit) {
    if (is_reached(index, limit)) {
        count[index] = limit;
        return 1;
    }
    return 0;
}

inline void NpcPlayerView::clear_flags() {
    status = 0;
    condition = 0;
}

inline u32 NpcPlayerView::get_status() {
    return status;
}

inline void NpcPlayerView::copy_target(NpcPlayerViewTarget *src, NpcPlayerViewTarget *dst) {
    *dst = *src;
}

inline u32 NpcPlayerView::get_condition() {
    return condition;
}

inline u32 NpcPlayerView::get_prev_target_id() {
    return prev_target_id;
}

inline void PartnerCounters::set(s32 index, s16 value) {
    count[index] = value;
}

inline s32 PartnerCounters::is_reached(s32 index, s32 value) {
    return value <= count[index] ? 1 : 0;
}

inline s32 PartnerCounters::reset_if_reached(s32 index, s32 limit) {
    if (is_reached(index, limit)) {
        count[index] = 0;
        return 1;
    }
    return 0;
}

inline s16 PartnerCounters::get(s32 index) {
    return count[index];
}

inline s32 NpcPlayerView::get_client_id() {
    return client_id;
}

inline u32 NpcPlayerView::get_target_id() {
    return target_id;
}

inline s32 NpcPlayerView::get_target_collider() {
    return target_collider;
}

inline void PartnerCounters::increment(s32 index) {
    count[index]++;
}

inline void PartnerCounters::reset(s32 index) {
    count[index] = 0;
}

#endif

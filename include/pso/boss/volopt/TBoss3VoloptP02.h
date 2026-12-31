#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTP02_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTP02_H

#include "types.h"
#include "pso/network/protocol/protocol_types.h"
#include "dolphin/mtx.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/render/TCloseUpAlpha.h"
#include "pso/system/BmlResource.h"

// The 6x85 message: Vol Opt ver.2 phase-2 commands.
struct VoloptPhase2Message : G_UnusedHeader {
    // mode: the one command there is, which carries the P02 wave delays.
    enum mode_id { WAVE_DELAYS = 0 };

    s16 mode;
    s16 delays[7];

    void init();
    void swap();
    void send();
};

// The P02's four breakable parts, lettered as in break_off_part_b / break_off_part_c and the breakup_flags_a..d node
// lists. bodies[part] is the part's collision body; part_hp[part] its HP.
enum TBoss3VoloptP02_part {
    VOLOPT_P02_PART_A = 0,
    VOLOPT_P02_PART_B = 1,
    VOLOPT_P02_PART_C = 2,
    VOLOPT_P02_PART_D = 3,
    VOLOPT_P02_PART_COUNT = 4,
};

// The 6x18 message: the P02 part HP, which breaks the parts that reached zero.
struct VoloptPartsMessage : G_EntityIDHeader {
    s16 part_hp[VOLOPT_P02_PART_COUNT];

    void init();
    void swap();
    void send();
};

struct VoloptP02Params {
    f32 float_params[6];
    s32 int_params[6];
};

// The steps of each mode's handler in TObjEnemyCustom::state, after TObjEnemyCustom::STATE_ENTER.

class TBoss3VoloptP02 : public TObjEnemyCustom {
public:
    // The P02's own bits in TObjEnemyCustom::behavior_flags. A broken part takes attacks away (the can_* members and
    // the attack starters test the bits).
    enum behavior_flag_id {
        BEHAVIOR_FLAG_PART_A_BROKEN = 0x10000,        // no front attack
        BEHAVIOR_FLAG_PART_B_BROKEN = 0x20000,        // no attack and no ring attack
        BEHAVIOR_FLAG_PART_C_BROKEN = 0x40000,        // no pillar heal
        BEHAVIOR_FLAG_PART_D_BROKEN = 0x80000,        // no back attack
        BEHAVIOR_FLAG_CAGE_SHOT_IN_FLIGHT = 0x100000, // until the TObjVoloptBeam ends (clear_cage_shot_in_flight)
        BEHAVIOR_FLAG_CAGE_CREATED = 0x200000,        // the shot caged its target (create_cage)
        BEHAVIOR_FLAG_HAS_PART_HP = 0x400000,         // the parameter table gives the parts HP
        BEHAVIOR_FLAG_PART_A_HIT = 0x800000,          // << part: the part's body took the hit being handled
    };

    // The modes, named after their handlers in dispatch_state; run_hit_reaction requests MODE_HIT. MOVE and MISS
    // are the base's numbers (TObjEnemyCustom::MODE_MOVE / _MISS): here MOVE goes straight back to IDLE and MISS
    // does nothing. dispatch_state's cases 6 and 8 are empty too (the base has no name for them).
    enum mode_id {
        MODE_IDLE = 0,
        MODE_MOVE = 1,
        MODE_ATTACK = 2,
        MODE_MISS = 3,
        MODE_HIT = 4,
        MODE_DEATH = 5,
        MODE_FADE = 7,
        MODE_FRONT_ATTACK = 9,
        MODE_BACK_ATTACK = 10,
        MODE_PILLAR_HEAL = 11,
        MODE_RING_ATTACK = 12,
    };

    // update_attack: two cycles of three pillar waves on the players in the arc.
    enum attack_step_id {
        ATTACK_STEP_START_CYCLE = 1,
        ATTACK_STEP_AIM = 2,           // turns toward the target for 90 frames, lines on the players in the arc
        ATTACK_STEP_WIND_UP = 3,       // the attack motion up to the frame the particle emitter starts on
        ATTACK_STEP_CHARGE = 4,        // the emitter runs for 30 frames
        ATTACK_STEP_SPAWN_PILLARS = 5, // a TObjVoloptPillar on each player in the arc
        ATTACK_STEP_PILLARS = 6,       // for int param 5 frames, then the lines go
        ATTACK_STEP_WAVE_DELAY = 7,    // 20 frames, or the 6x85 message's delay for the wave (ver.2)
        ATTACK_STEP_NEXT_WAVE = 8,     // the next wave, the next cycle, or idle
    };

    // update_front_attack: a cage shot at the target; if it cages the player, the chains light up and sweep lines hit
    // the cage.
    enum front_attack_step_id {
        FRONT_ATTACK_STEP_TURN = 1,         // turns to face the target
        FRONT_ATTACK_STEP_CHARGE_SHOT = 2,  // 45 frames, then creates the TObjVoloptBeam
        FRONT_ATTACK_STEP_WAIT_SHOT = 3,    // until the shot ends: idle if it made no cage
        FRONT_ATTACK_STEP_WIND_UP = 4,      // the motion up to frame 30
        FRONT_ATTACK_STEP_SHOW_CHAINS = 5,  // the chain nodes appear one by one while the pulse speeds up
        FRONT_ATTACK_STEP_CHARGE_SWEEP = 6, // 15 frames, then damages the caged player
        FRONT_ATTACK_STEP_SWEEP = 7,        // the TEffVoloptCageLaser lasers run for 30 frames
        FRONT_ATTACK_STEP_RECOVER = 8,      // the motion ends
    };

    // update_back_attack: missile volleys at the players behind it.
    enum back_attack_step_id {
        BACK_ATTACK_STEP_TURN = 1,              // turns its back to the target for 60 frames
        BACK_ATTACK_STEP_WIND_UP = 2,           // the motion up to frame 22
        BACK_ATTACK_STEP_WAIT_FIRST_VOLLEY = 3, // 10 frames
        BACK_ATTACK_STEP_FIRE = 4,              // a TBoss3VoloptMissile at each player behind it
        BACK_ATTACK_STEP_WAIT_NEXT_VOLLEY = 5,  // 15 frames, then the next volley (4, online 2) or the end
        BACK_ATTACK_STEP_RECOVER = 6,           // the motion ends
    };

    // update_pillar_heal_state.
    enum pillar_heal_step_id {
        PILLAR_HEAL_STEP_WIND_UP = 1, // the motion up to frame 38
        PILLAR_HEAL_STEP_CHARGE = 2,  // heal_emitter runs for 30 frames, then HP and part HP go up
        PILLAR_HEAL_STEP_HEAL = 3,    // the second emitter runs for 60 frames
        PILLAR_HEAL_STEP_RECOVER = 4, // the motion ends
    };

    // update_death_sequence.
    enum death_step_id {
        DEATH_STEP_START_CAMERA = 1,
        DEATH_STEP_PLAY_CAMERA = 2, // until the scripted camera is done
        DEATH_STEP_RISE = 3,        // rises with the death motion, then breaks up
        DEATH_STEP_DESTROY = 4,     // 16 frames of sounds, then the task ends
    };

    // update_ring_attack: three waves of four pillars on a ring that turns around the P02.
    enum ring_attack_step_id {
        RING_ATTACK_STEP_WIND_UP = 1,    // the attack motion up to the frame the particle emitter starts on
        RING_ATTACK_STEP_CHARGE = 2,     // the emitter runs for 30 frames
        RING_ATTACK_STEP_START_WAVE = 3, // sets ring_timer
        // the ring turns (the first wave until a player is on a point or `timer` ends)
        RING_ATTACK_STEP_SPIN = 4,
        RING_ATTACK_STEP_SPAWN_PILLARS = 5, // a TObjVoloptPillar on each ring position
        RING_ATTACK_STEP_PILLARS = 6,       // for int param 5 frames
        RING_ATTACK_STEP_WAVE_DELAY = 7,    // 20 frames
        RING_ATTACK_STEP_NEXT_WAVE = 8,     // 5 frames, then the next wave or idle
    };

    // update_fade_state: STATE_ENTER plays motion 8 and goes straight to this step.
    enum fade_step_id {
        FADE_STEP_APPEAR = 2, // fades in from frame 20 while it comes down to y 0, idles at frame 38
    };

    TBoss3VoloptP02(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss3VoloptP02();
    virtual void run_task();
    virtual void render();
    virtual f32 receive_physical_attack(TObjAction *, f32);
    virtual f32 receive_direct_attack(TObjBase *source, DirectAttackPayload payload, CollisionBody *collider,
                                      s32 technique, s32 flags);
    virtual void apply_enemy_state(EnemyStateRecord *);

    // Body 0's COLLISION_BODY_NO_LOCK_ON: the lock-on cursor skips the body while it is set.
    void include_in_lock_on();
    void exclude_from_lock_on();
    void distribute_part_damage();
    void destroy_sub_objects();
    void spawn_sub_objects();
    void update_ring_attack();
    void start_ring_attack(f32 extra_radius); // ring_radius = 55 + extra_radius
    static void copy_phase2_positions_to_global(const VoloptPhase2Message *message);
    static void send_random_params();
    s32 count_dead_parts();
    void collect_targets_in_arc();
    void rebuild_parts();
    void destroy_children();
    void push_players_out_of_radius();
    void broadcast_values();
    u16 find_facing_player();
    s16 collect_targets_in_front();
    void trigger_breakup();
    void apply_broken_part_visibility();
    void break_off_part_c();
    void break_off_part_b();
    void spawn_breakup_models();
    void reset_visual_state();
    void spawn_ambient_particles();
    void update_death_sequence();
    void update_fade_state();
    void update_pillar_heal_state();
    void update_back_attack();
    void check_and_notify();
    void update_front_attack();
    void update_attack();
    void update_idle();
    void update_hit();
    void update_move();
    void start_back_attack(u16 target_id);
    void start_front_attack(u16 target_id);
    void start_pillar_heal();
    void start_attack(u16 target_id);
    BOOL is_idle();
    BOOL can_front_attack();
    BOOL can_pillar_heal();
    BOOL can_attack();
    BOOL can_back_attack();
    void dispatch_state();
    static void free_resources();
    static void load_resources();
    static TObjEnemy *create(EnemyPlacement *set_data);
    void init_params();
    void load_params_from_table(s32 index);
    static f32 get_float_param(s32 index);
    static s32 get_int_param(s32 index);

    u16 front_target_ids[4];
    s16 front_target_count;
    s16 volley_count;
    s16 cycle_count;
    s16 wave_index;
    s16 arc_target_count;
    u16 arc_target_ids[4];
    u8 pad_3A6[0x2];
    Vec arc_target_positions[4];
    Vec line_origin;
    TObject *arc_lines[4];
    Vec chain_positions[10];
    s32 hit_timer;
    s32 saved_state;
    TObject *heal_emitter;
    TObject *emitter;
    s32 pulse_angle;
    s32 pulse_speed;
    f32 pulse_color[3];
    TCloseUpAlpha fade;
    s16 part_hp[VOLOPT_P02_PART_COUNT];
    s16 part_hp_max[VOLOPT_P02_PART_COUNT];
    u8 pad_4BC[0x4];
    s32 ring_angle;
    s32 ring_timer;
    Vec ring_positions[4];
    TObject *ring_lines[4];
    f32 ring_radius;
    s32 ring_phase;
};

extern BmlResource *volopt_p02_resources;
extern VoloptP02Params *volopt_p02_movement_params;

void handle_6x18_vol_opt2_boss_actions(game_subcommand *subcommand);

LAYOUT_ASSERT(TBoss3VoloptP02_size, sizeof(TBoss3VoloptP02) == 0x510);

inline BOOL TBoss3VoloptP02::is_idle() {
    return mode == MODE_IDLE;
}

inline BOOL TBoss3VoloptP02::can_front_attack() {
    return !(behavior_flags & BEHAVIOR_FLAG_PART_A_BROKEN);
}

inline BOOL TBoss3VoloptP02::can_pillar_heal() {
    return !(behavior_flags & BEHAVIOR_FLAG_PART_C_BROKEN);
}

inline BOOL TBoss3VoloptP02::can_attack() {
    return !(behavior_flags & BEHAVIOR_FLAG_PART_B_BROKEN);
}

inline BOOL TBoss3VoloptP02::can_back_attack() {
    return !(behavior_flags & BEHAVIOR_FLAG_PART_D_BROKEN);
}

#endif

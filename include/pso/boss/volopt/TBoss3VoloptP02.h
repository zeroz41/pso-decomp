#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTP02_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTP02_H

#include "types.h"
#include "pso/network/protocol/protocol_types.h"
#include "dolphin/mtx.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/render/RenderFadeState.h"
#include "pso/system/BmlResource.h"

// VoloptPhase2Message::mode: the one command there is, which carries the P02 wave delays.
enum VoloptPhase2Message_mode { VOLOPT_PHASE2_MESSAGE_WAVE_DELAYS = 0 };

// The 6x85 message: Vol Opt ver.2 phase-2 commands.
struct VoloptPhase2Message {
    G_UnusedHeader header;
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

// The P02's own bits in TObjEnemyCustom::behavior_flags. A broken part takes attacks away (the can_* members and
// the attack starters test the bits).
enum TBoss3VoloptP02_behavior_flag {
    VOLOPT_P02_PART_A_BROKEN = 0x10000,        // no front attack
    VOLOPT_P02_PART_B_BROKEN = 0x20000,        // no attack and no ring attack
    VOLOPT_P02_PART_C_BROKEN = 0x40000,        // no pillar heal
    VOLOPT_P02_PART_D_BROKEN = 0x80000,        // no back attack
    VOLOPT_P02_CAGE_SHOT_IN_FLIGHT = 0x100000, // until the TBoss3VoloptCageShot ends (clear_cage_shot_in_flight)
    VOLOPT_P02_CAGE_CREATED = 0x200000,        // the shot caged its target (create_cage)
    VOLOPT_P02_HAS_PART_HP = 0x400000,         // the parameter table gives the parts HP
    VOLOPT_P02_PART_A_HIT = 0x800000,          // << part: the part's body took the hit being handled
};

// The 6x18 message: the P02 part HP, which breaks the parts that reached zero.
struct VoloptPartsMessage {
    G_EntityIDHeader header;
    s16 part_hp[VOLOPT_P02_PART_COUNT];

    void init();
    void swap();
    void send();
};

struct VoloptP02Params {
    f32 float_params[6];
    s32 int_params[6];
};

// The modes, named after their handlers in run_state; run_hit_reaction requests VOLOPT_P02_MODE_HIT. MOVE and MISS are
// the base's numbers (ENEMY_CUSTOM_MODE_MOVE / _MISS): here MOVE goes straight back to IDLE and MISS does nothing.
// run_state's cases 6 and 8 are empty too (the base has no name for them).
enum TBoss3VoloptP02_mode {
    VOLOPT_P02_MODE_IDLE = 0,
    VOLOPT_P02_MODE_MOVE = 1,
    VOLOPT_P02_MODE_ATTACK = 2,
    VOLOPT_P02_MODE_MISS = 3,
    VOLOPT_P02_MODE_HIT = 4,
    VOLOPT_P02_MODE_DEATH = 5,
    VOLOPT_P02_MODE_FADE = 7,
    VOLOPT_P02_MODE_FRONT_ATTACK = 9,
    VOLOPT_P02_MODE_BACK_ATTACK = 10,
    VOLOPT_P02_MODE_PILLAR_HEAL = 11,
    VOLOPT_P02_MODE_RING_ATTACK = 12,
};

// The steps of each mode's handler in TObjEnemyCustom::state, after ENEMY_CUSTOM_STATE_ENTER.

// update_attack: two cycles of three pillar waves on the players in the arc.
enum TBoss3VoloptP02_attack_step {
    VOLOPT_P02_ATTACK_STEP_START_CYCLE = 1,
    VOLOPT_P02_ATTACK_STEP_AIM = 2,           // turns toward the target for 90 frames, lines on the players in the arc
    VOLOPT_P02_ATTACK_STEP_WIND_UP = 3,       // the attack motion up to the frame the particle emitter starts on
    VOLOPT_P02_ATTACK_STEP_CHARGE = 4,        // the emitter runs for 30 frames
    VOLOPT_P02_ATTACK_STEP_SPAWN_PILLARS = 5, // a TObjVoloptPillar on each player in the arc
    VOLOPT_P02_ATTACK_STEP_PILLARS = 6,       // for int param 5 frames, then the lines go
    VOLOPT_P02_ATTACK_STEP_WAVE_DELAY = 7,    // 20 frames, or the 6x85 message's delay for the wave (ver.2)
    VOLOPT_P02_ATTACK_STEP_NEXT_WAVE = 8,     // the next wave, the next cycle, or idle
};

// update_front_attack: a cage shot at the target; if it cages the player, the chains light up and sweep lines hit
// the cage.
enum TBoss3VoloptP02_front_attack_step {
    VOLOPT_P02_FRONT_ATTACK_STEP_TURN = 1,         // turns to face the target
    VOLOPT_P02_FRONT_ATTACK_STEP_CHARGE_SHOT = 2,  // 45 frames, then creates the TBoss3VoloptCageShot
    VOLOPT_P02_FRONT_ATTACK_STEP_WAIT_SHOT = 3,    // until the shot ends: idle if it made no cage
    VOLOPT_P02_FRONT_ATTACK_STEP_WIND_UP = 4,      // the motion up to frame 30
    VOLOPT_P02_FRONT_ATTACK_STEP_SHOW_CHAINS = 5,  // the chain nodes appear one by one while the pulse speeds up
    VOLOPT_P02_FRONT_ATTACK_STEP_CHARGE_SWEEP = 6, // 15 frames, then damages the caged player
    VOLOPT_P02_FRONT_ATTACK_STEP_SWEEP = 7,        // the TBoss3VoloptSweepLines run for 30 frames
    VOLOPT_P02_FRONT_ATTACK_STEP_RECOVER = 8,      // the motion ends
};

// update_back_attack: missile volleys at the players behind it.
enum TBoss3VoloptP02_back_attack_step {
    VOLOPT_P02_BACK_ATTACK_STEP_TURN = 1,              // turns its back to the target for 60 frames
    VOLOPT_P02_BACK_ATTACK_STEP_WIND_UP = 2,           // the motion up to frame 22
    VOLOPT_P02_BACK_ATTACK_STEP_WAIT_FIRST_VOLLEY = 3, // 10 frames
    VOLOPT_P02_BACK_ATTACK_STEP_FIRE = 4,              // a TBoss3VoloptMissile at each player behind it
    VOLOPT_P02_BACK_ATTACK_STEP_WAIT_NEXT_VOLLEY = 5,  // 15 frames, then the next volley (4, online 2) or the end
    VOLOPT_P02_BACK_ATTACK_STEP_RECOVER = 6,           // the motion ends
};

// update_pillar_heal_state.
enum TBoss3VoloptP02_pillar_heal_step {
    VOLOPT_P02_PILLAR_HEAL_STEP_WIND_UP = 1, // the motion up to frame 38
    VOLOPT_P02_PILLAR_HEAL_STEP_CHARGE = 2,  // heal_emitter runs for 30 frames, then HP and part HP go up
    VOLOPT_P02_PILLAR_HEAL_STEP_HEAL = 3,    // the second emitter runs for 60 frames
    VOLOPT_P02_PILLAR_HEAL_STEP_RECOVER = 4, // the motion ends
};

// update_death_sequence.
enum TBoss3VoloptP02_death_step {
    VOLOPT_P02_DEATH_STEP_START_CAMERA = 1,
    VOLOPT_P02_DEATH_STEP_PLAY_CAMERA = 2, // until the scripted camera is done
    VOLOPT_P02_DEATH_STEP_RISE = 3,        // rises with the death motion, then breaks up
    VOLOPT_P02_DEATH_STEP_DESTROY = 4,     // 16 frames of sounds, then the task ends
};

// update_ring_attack: three waves of four pillars on a ring that turns around the P02.
enum TBoss3VoloptP02_ring_attack_step {
    VOLOPT_P02_RING_ATTACK_STEP_WIND_UP = 1,    // the attack motion up to the frame the particle emitter starts on
    VOLOPT_P02_RING_ATTACK_STEP_CHARGE = 2,     // the emitter runs for 30 frames
    VOLOPT_P02_RING_ATTACK_STEP_START_WAVE = 3, // sets ring_timer
    // the ring turns (the first wave until a player is on a point or `timer` ends)
    VOLOPT_P02_RING_ATTACK_STEP_SPIN = 4,
    VOLOPT_P02_RING_ATTACK_STEP_SPAWN_PILLARS = 5, // a TObjVoloptPillar on each ring position
    VOLOPT_P02_RING_ATTACK_STEP_PILLARS = 6,       // for int param 5 frames
    VOLOPT_P02_RING_ATTACK_STEP_WAVE_DELAY = 7,    // 20 frames
    VOLOPT_P02_RING_ATTACK_STEP_NEXT_WAVE = 8,     // 5 frames, then the next wave or idle
};

class TBoss3VoloptP02 : public TObjEnemyCustom {
public:
    TBoss3VoloptP02(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss3VoloptP02();
    virtual void run_task();
    virtual void render();
    virtual f32 receive_physical_attack(TObjChara *, f32);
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
    void update_state();
    void dispatch_state();
    void set_action_wait(u16 target_id);
    void set_motion(u16 target_id);
    void check_and_trigger();
    void set_action(u16 target_id);
    BOOL is_mode_0();
    BOOL can_set_motion();
    BOOL can_trigger();
    BOOL can_action();
    BOOL can_action_wait();
    void run_state();
    static void free_resources();
    static void load_resources();
    static void *create(EnemyPlacement *set_data);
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
    RenderFadeState fade;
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
extern VoloptP02Params *volopt_p02_params;

void handle_6x18_vol_opt2_boss_actions(VoloptPartsMessage *message);

LAYOUT_ASSERT(TBoss3VoloptP02_size, sizeof(TBoss3VoloptP02) == 0x510);

#endif

#ifndef PSO_ENEMY_CANADIN_TOBJENEME1CANADIN_H
#define PSO_ENEMY_CANADIN_TOBJENEME1CANADIN_H

#include "types.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/enemy/canadin/TObjEneMe1Canadin_EffLight.h"
#include "pso/system/NinjaTypes.h"

class TObjEneMe1Canadin_EffLine;
class TParticleCtrl;

// The kind's parameter block (kind_params, from dispatch_shared_handler_a); the field layout is
// shared with TObjEneMe1GeeParams.
struct TObjEneMe1CanadinParams {
    f32 melee_speed;         // chase step of the melee attack
    f32 ranged_power;        // power of the discharge (deliver_discharge_attack)
    f32 self_destruct_power; // power of the self-destruct blast
    u8 pad_c[0xC];
    s32 aim_time;         // ranged attack: frames the beam tracks the target
    s32 fire_delay;       // ranged attack: frames from the end of the aim to the discharge
    s32 shot_interval;    // ranged attack: frames after a shot before the next aim
    s32 shots_per_attack; // ranged attack: shots before the attack ends
    s32 hurt_wait_time;   // hurt state: frames of the last stage
    s32 group_size;       // members per attack group (spawn_members, remove_member)
};

// The mode numbers, named after their handlers in dispatch_action.
enum TObjEneMe1Canadin_state {
    CANADIN_STATE_SPAWN = 0,
    CANADIN_STATE_APPEAR = 1,
    CANADIN_STATE_HOVER = 2,
    CANADIN_STATE_ACTIVATE = 3,
    CANADIN_STATE_RISE = 4,
    CANADIN_STATE_FORMATION = 5,
    CANADIN_STATE_RANGED_ATTACK = 6,
    CANADIN_STATE_MELEE_ATTACK = 7,
    CANADIN_STATE_ORBIT = 8,
    CANADIN_STATE_REGROUP = 9,
    CANADIN_STATE_SELF_DESTRUCT = 10,
    CANADIN_STATE_VANISH = 11,
    CANADIN_STATE_HURT = 12,
    CANADIN_STATE_DEAD = 13,
    CANADIN_STATE_RETURN_HOME = 14,
    CANADIN_STATE_MOTION_TEST = 16,
    CANADIN_STATE_MOVE_FORWARD = 17,
};

// TObjEneMe1Canadin::fade_mode: what update_fade_sequence does to core_color.
enum TObjEneMe1Canadin_fade_mode {
    CANADIN_FADE_NONE = 0,
    CANADIN_FADE_OUT = 1,      // alpha down to 0
    CANADIN_FADE_IN = 2,       // alpha up to 1
    CANADIN_FADE_SEQUENCE = 3, // steps through fade_sequence's row (start_fade_sequence)
};

// The stages (stage) of the handlers that run in several stages.
enum TObjEneMe1Canadin_activate_stage {
    CANADIN_ACTIVATE_STAGE_DELAY = 0,   // counts attack_delay down
    CANADIN_ACTIVATE_STAGE_FADE_IN = 1, // until the core has faded in
    CANADIN_ACTIVATE_STAGE_UNUSED = 2,  // empty case, never set
    CANADIN_ACTIVATE_STAGE_DONE = 3,    // waits for the formation order
};

enum TObjEneMe1Canadin_formation_stage {
    CANADIN_FORMATION_STAGE_WAIT = 0,  // for the leader's attack order
    CANADIN_FORMATION_STAGE_FADE = 1,  // first wave: plays its fade sequence
    CANADIN_FORMATION_STAGE_HOVER = 2, // second wave: hovers until ordered
    CANADIN_FORMATION_STAGE_DONE = 3,  // picks the next attack state
};

enum TObjEneMe1Canadin_ranged_attack_stage {
    CANADIN_RANGED_ATTACK_STAGE_APPROACH = 1,  // until check_target passes
    CANADIN_RANGED_ATTACK_STAGE_START_AIM = 2, // creates the aim line
    CANADIN_RANGED_ATTACK_STAGE_AIM = 3,       // aim_time frames
    CANADIN_RANGED_ATTACK_STAGE_SHOOT = 4,     // fire_delay frames, then the discharge
    CANADIN_RANGED_ATTACK_STAGE_WAIT = 5,      // shot_interval frames between shots
    CANADIN_RANGED_ATTACK_STAGE_DONE = 6,      // on to orbit or regroup
};

enum TObjEneMe1Canadin_melee_attack_stage {
    CANADIN_MELEE_ATTACK_STAGE_WAIT = 0,     // 40 frames, then picks the next stage by distance
    CANADIN_MELEE_ATTACK_STAGE_DASH = 1,     // 4-frame sidestep toward the target
    CANADIN_MELEE_ATTACK_STAGE_APPROACH = 2, // closes in and comes down
    CANADIN_MELEE_ATTACK_STAGE_STRIKE = 3,   // hits at frame 25
    CANADIN_MELEE_ATTACK_STAGE_DONE = 4,     // on to orbit
};

enum TObjEneMe1Canadin_orbit_stage {
    CANADIN_ORBIT_STAGE_WAIT = 0,   // 30 frames between arcs
    CANADIN_ORBIT_STAGE_CIRCLE = 1, // 8-frame arc around the target
};

enum TObjEneMe1Canadin_return_home_stage {
    CANADIN_RETURN_HOME_STAGE_WAIT = 0,   // 60 frames
    CANADIN_RETURN_HOME_STAGE_RETURN = 1, // flies to home_position
    CANADIN_RETURN_HOME_STAGE_DONE = 2,   // linked up again: picks the next attack state
};

// The hurt state keeps its stage in stage_timer (stage counts the frames of the last one).
enum TObjEneMe1Canadin_hurt_stage {
    CANADIN_HURT_STAGE_DROP = 0,  // hit while more than 5 above its hover height: falls
    CANADIN_HURT_STAGE_BRAKE = 1, // slows down and settles at the hover height
    CANADIN_HURT_STAGE_WAIT = 2,  // stage counts hurt_wait_time frames
    CANADIN_HURT_STAGE_DONE = 3,  // on to next_mode
};

struct TObjEneMe1Canadin : public TObjEneDD_ST {
    TObjEneMe1Canadin(TObject *parent, EnemyPlacement *set_data, s32 kind);
    TObjEneMe1Canadin(TObject *parent, TObjEneMe1Canadin *leader, Vec *pos, s32 id, s32 sub_id);
    virtual ~TObjEneMe1Canadin();
    virtual void dispatch_action(u32 state, s32 reason);
    virtual s32 acquire_target(f32);
    virtual void update_body_colliders();
    virtual CsnHit *move_xz_on_ground(const Vec *);
    virtual void check_collisions();
    virtual void select_next_attack_state();
    virtual void select_model();
    virtual void spawn_members();
    virtual s32 check_retreat_trigger();
    virtual int has_no_members();
    virtual void state_activate(s32);
    virtual void state_rise(s32);
    virtual void state_dead(s32);
    virtual void apply_model_color();
    virtual void run_demo_task();
    virtual void render_demo();
    virtual int can_member_attack_target(TObjChara *);
    virtual void remove_member(TObjEneMe1Canadin *member);
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void refresh_target();
    void render();
    TObjEneMe1Canadin *leader;
    s32 kind;
    u32 status_flags;
    TObjEnemyColorFade fade;
    f32 upper_hover_height;
    f32 hover_height;
    f32 random_hover_height;
    f32 hover_offset;
    f32 hover_y;
    s32 move_action;
    s32 attack_delay;
    s32 attack_count;
    TObjEneMe1Canadin_EffLight *eff_light; // created in setup_enemy, queued in the dtor
    s32 pad_40c;
    s32 alt_model_color;
    Vec node_points[7];
    TObjEneMe1CanadinParams *kind_params;
    s32 attack_pattern;
    s32 stage;
    s32 stage_timer;
    s32 stage_counter;
    s32 pad_47c;
    s32 orbit_angle_step;
    // Scratch of the attack states, shared with the TObjEneMe1Gee twin at the same place.
    f32 work_speed;        // melee: approach step; orbit: climb step; hurt: fall speed; move forward: x step
    f32 orbit_radius;      // orbit: radius; melee: climb step; hurt: fall acceleration; move forward: z step
    f32 orbit_radius_step; // orbit: radius step towards 70
    Vec work_point;        // ranged attack: aim point; orbit: direction from the target
    TObjEneMe1Canadin_EffLine *eff_line;
    TParticleCtrl *particle_emitter; // queued for destruction in the dtor
    NJS_ARGB core_color;
    s32 core_color_packed;
    TObjEneMe1Canadin_fade_mode fade_mode;
    s32 fade_sequence;
    s32 fade_step_timer;
    s32 fade_cursor;
    u16 leader_id;
    u8 pad_4ca[0x2];
    void state_move_forward(s32 msg);
    void state_motion_test(s32 msg);
    void state_regroup(s32 msg);
    void state_formation(s32 msg);
    void state_hover(s32 msg);
    void state_spawn(s32 msg);
    void pack_color_rgba();
    void set_core_color(const NJS_ARGB *color);
    s32 try_trigger_action();
    void advance_state_4_to_5();
    s32 check_target();
    void update_move();
    void advance_state_5_to_4();
    void calc_move_vector(Vec *out);
    void noop();
    void update_angle();
    void update_upper_hover_height();
    void update_hover_height();
    void approach_upper_hover_height();
    void apply_parameters();
    void copy_pos();
    void run_task();
    void setup_enemy();
    static void *create(EnemyPlacement *set_data);
    static void load_resources();
    static void free_resources();
    void state_return_home(s32 msg);
    void state_vanish(s32 msg);
    void state_self_destruct(s32 msg);
    // Entered by run_hit_reaction; back to next_mode once the damage motion ends.
    void hurt_state(s32 msg);
    void state_orbit(s32 msg);
    void state_melee_attack(s32 msg);
    void state_ranged_attack(s32 msg);
    void state_appear(s32 msg);
    s32 is_hover_low(); // hover_offset < 20; gates the melee contact checks (name inferred)
    s32 find_attack_target(f32 *out, f32 squared_range);
    void clear_melee_body_flags();
    void set_melee_body_flags();
    void release_from_formation();
    void order_attack();
    s32 has_status_flag(s32 mask);
    void set_out_fighter();
    void set_in_fighter();
    int is_activated();
    void start_fade_sequence(s32 sequence);
    void deliver_discharge_attack(Vec *pos);
    void order_activation_now();
    // current_target while status 0x40000 (set by the attack states) is on, else NULL; the leader counts members on its target (name inferred)
    TObjChara *get_attacking_target();
    void wake_leader();
    void hover_toward(f32 height);
    void approach_hover_y(f32 height);
    void set_flag3c8_bit40();
    void set_flag3c8_bit20();
    void set_flag3c8_bit8();
    void start_formation();
    void order_activation(TObjChara *target, s32 delay);
    void update_fade_sequence();
};

// Stat ids of the three kinds (CanadinData); load_resources registers them with TLobby.
extern const u32 canadin_base_stat_ids[3];
extern const u32 canadin_attack_stat_ids[3];
extern const u32 canadin_resist_stat_ids[3];
extern const u32 canadin_param_ids[3];

LAYOUT_ASSERT(TObjEneMe1Canadin_size, sizeof(TObjEneMe1Canadin) == 0x4CC);

void canadin_capture_node_points(NJS_OBJECT *);

#endif

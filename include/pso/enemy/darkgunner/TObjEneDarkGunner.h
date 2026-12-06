#ifndef PSO_ENEMY_DARKGUNNER_TOBJENEDARKGUNNER_H
#define PSO_ENEMY_DARKGUNNER_TOBJENEDARKGUNNER_H
#include "types.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/render/MaterialShadeFade.h"

struct BmlResource;

class TObject;
class TParticleCtrl;
class TeneFakeTecThunderEff;

// The record dispatch_shared_handler_a(30) returns (dark_gunner_behavior_params).
struct TObjEneDarkGunnerBehaviorParams {
    f32 float_params[6]; // get_float_parameter: 0 move speed, 1 move distance, 2 damage limit, 3 dark_gunner_shot_speed
    // get_int_parameter: 0 attack timer, 1 hide timer, 2 bodies->defense while behavior_flags bit 22, 3 TObjEneDarkGunnerShot t.b
    s32 int_params[4];
};

// The mode numbers, named after the handlers update_state calls for them.
enum TObjEneDarkGunner_mode {
    DARK_GUNNER_MODE_WAIT = 0,
    DARK_GUNNER_MODE_MOVE = 1,
    DARK_GUNNER_MODE_ATTACK = 2,
    DARK_GUNNER_MODE_MISS = 3, // update_state_machine (never requested)
    DARK_GUNNER_MODE_DAMAGE = 4,
    DARK_GUNNER_MODE_DYING = 5,
    DARK_GUNNER_MODE_HIDE = 6,
    DARK_GUNNER_MODE_RETURN_HOME = 8,
};

// The steps (state) of the handlers that run in several steps.
enum TObjEneDarkGunner_wait_step {
    DARK_GUNNER_WAIT_STEP_CEILING = 1, // hangs upside down, untargetable
    DARK_GUNNER_WAIT_STEP_GROUND = 2,  // stands in motion 0
};

enum TObjEneDarkGunner_move_step {
    DARK_GUNNER_MOVE_STEP_DROP = 1,        // falls from the ceiling, turning upright
    DARK_GUNNER_MOVE_STEP_LAND = 2,        // landing motion until it hands over to motion 0
    DARK_GUNNER_MOVE_STEP_IDLE = 3,        // stands until start_move orders a move
    DARK_GUNNER_MOVE_STEP_START_SLIDE = 4, // sets the heading and speed
    DARK_GUNNER_MOVE_STEP_SLIDE = 5,       // slides until the move distance is covered
    DARK_GUNNER_MOVE_STEP_SPIN = 6,        // four frames of turning before the slide
};

enum TObjEneDarkGunner_attack_step {
    DARK_GUNNER_ATTACK_STEP_OPEN = 1,   // motion 3 until it hands over to motion 4
    DARK_GUNNER_ATTACK_STEP_CHARGE = 2, // thunder effects for attack_timer frames
    DARK_GUNNER_ATTACK_STEP_FLASH = 3,  // four frames after the charge particle, then the shot
    DARK_GUNNER_ATTACK_STEP_RECOIL = 4, // 15 frames after the shot
    DARK_GUNNER_ATTACK_STEP_CLOSE = 5,  // motion 13 to its end, then the second shot or back to moving
};

struct TObjEneDarkGunner : public TObjEnemyCustom {
    TObjEneDarkGunner(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneDarkGunner();
    static void *create(EnemyPlacement *set_data);
    // DARK_GUNNER_MODE_WAIT: wait motion (upside down on the ceiling with behavior_flags bit 16)
    void update_wait();
    void update_move();          // DARK_GUNNER_MODE_MOVE: drop, spin and glide (drop/move motions)
    void update_attack();        // DARK_GUNNER_MODE_ATTACK: attack/await/pullback, fires the thunder shots
    void update_state_machine(); // DARK_GUNNER_MODE_MISS: wait motion until timer runs out, then start_move
    void update_damage();        // DARK_GUNNER_MODE_DAMAGE: damage/duckdame motions
    void update_dying();         // DARK_GUNNER_MODE_DYING: die motion, then the death fade
    virtual void run_task();
    virtual void render();
    void load_model_and_texlist(s32 index);
    void update_hover();   // hover_height bob; shadow_pos and child_offsets from it
    void update_state();   // run_task's mode switch
    int is_death_gunner(); // behavior_flags bit 26, set by become_death_gunner
    // DARK_GUNNER_MODE_RETURN_HOME when over 10 units from home_position, else DARK_GUNNER_MODE_WAIT
    void return_home_or_wait();
    void start_move();           // DARK_GUNNER_MODE_MOVE unless the gunner is down (ACTOR_FLAG_DEAD)
    void start_hide();           // DARK_GUNNER_MODE_HIDE unless down or already hiding (behavior_flags bit 23)
    void update_hide_sequence(); // DARK_GUNNER_MODE_HIDE: duck motion for hide_timer frames, then start_move
    virtual s32 update_movement_status();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    virtual void run_move_action();
    virtual void run_idle_action();
    virtual s32 update_action_hold_status();
    virtual void refresh_target();
    void step_along_ground();
    void update_return_home(); // DARK_GUNNER_MODE_RETURN_HOME: walks back to home_position, then return_home_or_wait
    int is_on_ground();        // ACTOR_FLAG_ON_GROUND
    void spawn_hamon_effects(s32 type, s32 variant, f32 scale);
    void render_shadow();
    static void cleanup_effects();
    static f32 get_float_parameter(s32 index); // f32 entries of the gunner's behavior params
    static s32 get_int_parameter(s32 index);   // its s32 entries, from +0x18
    void load_params();                        // dark_gunner_shot_speed from float param 3
    void run_demo_task();
    void clear_state7_flag();   // empty here; the hook TObjEneDubchik::clear_state7_flag fills
    void become_death_gunner(); // the gun center's selected gunner: behavior_flags bit 26, param 0x23
    void become_dark_gunner();  // every other gunner: clears bit 26, param 0x22
    f32 render_y_offset;
    f32 hover_height; // integrated from hover_speed, clamped to 0..9
    f32 hover_speed;
    s16 spin_count; // 0x555 turns before the move state
    s16 attack_timer;
    s16 hide_timer;
    s16 pad_39e;
    f32 move_speed;    // fed to enemy_set_heading_velocity, decays each frame
    f32 move_distance; // sum of move_speed; the move ends past a parameter
    s32 move_heading;
    s32 turn_delay;
    s32 attack_count;
    Vec shadow_pos; // above position by 5 + hover_height; render_shadow draws here
    Vec child_offsets[4];
    TeneFakeTecThunderEff *children[4]; // the beams update_attack spawns at child_offsets
    TParticleCtrl *trail_emitter;       // particle 0xD9/0xD4 at shadow_pos while behavior_flags & 0x200000
    TParticleCtrl *glow_emitter;        // particle 0xDB at body_center while behavior_flags & 0x800000
    MaterialShadeFade render_control;
    s32 material_phase;
    // bm_ene_darkgunner.bml, loaded with the Dark Gunner's resources.
    static BmlResource *bml_resource;
    u16 center_id; // entity id of the TObjEneDarkGunCenter that links it
    u8 pad_42a[2];
};

extern "C" const char *dark_gunner_class_name;

LAYOUT_ASSERT(DarkGunnerSize, sizeof(TObjEneDarkGunner) == 0x42C);
// The shot speed per frame (float param 3, set by load_params); the shot (TObjEneDarkGunnerShot) moves by it.
extern f32 dark_gunner_shot_speed;

#endif

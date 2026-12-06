#ifndef PSO_BOSS_BARBARAY_TBOSS7CRAWFISH_H
#define PSO_BOSS_BARBARAY_TBOSS7CRAWFISH_H

#include "types.h"
#include <stddef.h>
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjMotion.h"

class TParticleCtrl;
struct BmlResource;

// The tuning record dispatch_shared_handler_a hands the crawfish.
struct Boss7CrawfishParams {
    f32 speed;
    u8 pad_4[0x14];
    s32 wait_time;
};

// The rows of crawfish_action_table (TObjMotion::requested_action), named after the motion file each one
// plays.
enum TBoss7Crawfish_motion {
    BARBA_RAY_CRAWFISH_MOTION_BEGIN = 0,
    BARBA_RAY_CRAWFISH_MOTION_DAMAGE = 1,
    BARBA_RAY_CRAWFISH_MOTION_RIDE = 2,
    BARBA_RAY_CRAWFISH_MOTION_WALK = 3,
    BARBA_RAY_CRAWFISH_MOTION_DIVE = 4,
    BARBA_RAY_CRAWFISH_MOTION_WAIT = 5,
    BARBA_RAY_CRAWFISH_MOTION_COUNT = 6,
};

// TBoss7Crawfish::mode, named after run_task's handlers and the motion change_state starts for the mode.
enum TBoss7Crawfish_mode {
    BARBA_RAY_CRAWFISH_MODE_ATTACK = 0,  // update_attack_state
    BARBA_RAY_CRAWFISH_MODE_AIM = 1,     // aim_at_nearest_player
    BARBA_RAY_CRAWFISH_MODE_WALK = 2,    // update_motion_and_release: begin, then walk
    BARBA_RAY_CRAWFISH_MODE_DIVE = 3,    // update
    BARBA_RAY_CRAWFISH_MODE_DAMAGE = 4,  // advance_to_band_check: entered when the crawfish is dead
    BARBA_RAY_CRAWFISH_MODE_DESTROY = 5, // check_band_and_destroy
};

struct TBoss7Crawfish : public TObjEnemy {
    TBoss7Crawfish(TObject *parent, EnemyPlacement *set);
    virtual ~TBoss7Crawfish();
    s32 is_small_variant();
    s32 is_visible();
    s32 is_within_x_limit();
    virtual void clear_harmful_statuses();
    virtual void apply_shock_status();
    virtual void apply_movement_ailment(CollisionBody *);
    virtual void apply_confusion_status();
    virtual void apply_slow_status();
    virtual void apply_paralysis();
    virtual void apply_poison_status();
    CollisionBody collision_body;
    Boss7CrawfishParams *params;
    s32 hit_count;
    ActorBodyHit hits[4];
    s32 attack_timer;
    TParticleCtrl *effect;
    void play_persistent_sound_at_position(s32 sound_id);
    void spawn_effect(s32 sound_id);
    void free_child();
    void spawn_ground_effects();
    void apply_hit_to_target(ActorBodyHit *hit);
    virtual void render();
    void clear_object_state_exchange();
    void check_band_and_destroy();
    void advance_to_band_check();
    void update();
    void update_motion_and_release();
    void aim_at_nearest_player();
    void update_attack_state();
    s32 try_move_by_delta(const Vec *delta);
    void change_state(TBoss7Crawfish_mode state);
    virtual void run_task();
    static void destroy_instance();
    static void load_static_resource();
    f32 get_health();
    void set_anim_timer(s16 v);
    void register_attack_hits();
    static BmlResource *shared_resource;
    static const char *class_name;
};

LAYOUT_ASSERT(TBoss7Crawfish_collision_body, offsetof(TBoss7Crawfish, collision_body) == 0x374);
LAYOUT_ASSERT(TBoss7Crawfish_hits, offsetof(TBoss7Crawfish, hits) == 0x3A8);
LAYOUT_ASSERT(TBoss7Crawfish_size, sizeof(TBoss7Crawfish) == 0x3D0);

#endif

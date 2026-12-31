#ifndef PSO_ENEMY_RECON_TOBJENERECOBOX_H
#define PSO_ENEMY_RECON_TOBJENERECOBOX_H

#include "types.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/render/TCloseUpAlpha.h"
#include "pso/enemy/TAppearAlpha.h"

struct BmlResource;
struct TObjEneRecon;

struct TObjEneRecobox : public TObjEneDD_ST {
    // Mode numbers, named after their handlers in dispatch_action or what they run (FADE_IN fades the box in,
    // OPEN plays the opening motion to its end, SPAWN_RECONS spawns recons with update_child_spawn).
    enum mode_id {
        MODE_IDLE = 0,
        MODE_FADE_IN = 1,
        MODE_CLOSED = 2,
        MODE_OPEN = 3,
        MODE_SPAWN_RECONS = 4,
        MODE_CLOSE = 5,
        MODE_DEATH = 6,
    };

    // How the box is mounted (mount_type, from the set data's variant); names from the debug display.
    enum mount_type_id {
        MOUNT_TYPE_NORMAL = 0, // on the floor: Recons leave upward
        MOUNT_TYPE_BOTTOM = 1, // hanging upside down (rotated 180 degrees): Recons leave downward
        MOUNT_TYPE_SIDE = 2,   // on a wall (rotated 90 degrees): Recons leave forward
    };

    TObjEneRecobox(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneRecobox();
    virtual void run_task();
    virtual void render();
    virtual void refresh_target();
    virtual void run_miss_reaction();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void update_body_colliders();
    virtual void update_demo_mode();
    virtual void draw_with_debug_info();
    s32 render_trap_model_if_visible();
    void apply_set_parameters();
    void state_idle(s32 reason);
    void state_fade_in(s32 reason);
    void state_closed(s32 reason);
    void state_open(s32 reason);
    void state_spawn_recons(s32 reason);
    void state_close(s32 reason);
    void state_death(s32 reason);
    s32 can_spawn_recons();
    void update_floor_probe();
    // Child bookkeeping: each Recon calls these on its owner box (the entity its 0x434 id names).
    void remove_tracked_id(s32 id);
    s32 alloc_child_id();
    s32 is_dying();
    void update_child_spawn();
    s32 is_out_of_range();
    void restore_position();
    void remove_child_entity(TObjColli *child);
    void remove_tracked_target(TObjEneRecon *child);
    s32 has_child_fading_out();
    s32 is_below_child_limit(u16 id);
    void spawn_debris_chips();
    static u32 remap_area_sound_id(u32 id);
    static void release_static_instance();
    static void load_resources();
    Vec *get_position_ptr();
    static TObjEnemy *create(EnemyPlacement *set_data);
    static BmlResource *get_bml_resource();
    static EnemyMoveParams movement;
    f32 get_recon_rotate_rad();
    f32 get_recon_offset_max();

    TAppearAlpha fade;
    mount_type_id mount_type;
    s32 floor_flags; // flags of the floor under the box (update_floor_probe); 0x4000 = reflective
    Vec floor_point; // that floor point: the reflection plane of render_trap_model_if_visible
    u8 pad_3F0[0x4];
    s32 recon_total; // Recons it may spawn in all (30, capped by its set-data id range)
    s32 recon_max;   // live Recons at once (debug "RECON MAX(Min:0 Max:6)")
    s32 pad_3FC[4];
    u32 status_flags;       // bit 0 set while idle (state_idle), cleared on activation
    s32 live_recons;        // Recons alive now (against recon_max)
    s32 spawned_recons;     // Recons spawned so far (against recon_total)
    u16 live_recon_ids[6];  // entity ids of the live Recons
    u16 recon_id_slots[30]; // entity ids handed out by alloc_child_id, NO_ENTITY_ID free
    TCloseUpAlpha fades[4];
    f32 recon_offset_max; // debug "RECON OFFSET MAX(+45.f)": added to each Recon's orbit height
    f32 recon_rotate_rad; // debug "RECON ROTATE RAD(+50.f)": added to each Recon's orbit radius, >= -30
    s32 spawn_timer;      // frames since the last spawn (update_child_spawn)
    s32 spawn_interval;   // frames between spawns (30)
    s32 pad_4E0[4];
    f32 pad_4f0;
};

LAYOUT_ASSERT(TObjEneRecobox_size, sizeof(TObjEneRecobox) == 0x4F4);

inline f32 TObjEneRecobox::get_recon_rotate_rad() {
    return recon_rotate_rad;
}

inline f32 TObjEneRecobox::get_recon_offset_max() {
    return recon_offset_max;
}

#endif

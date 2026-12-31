#ifndef PSO_OBJECT_TRAP_TOMINE_H
#define PSO_OBJECT_TRAP_TOMINE_H

#include <stddef.h>
#include "types.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/NinjaTypes.h"

struct QuestObjectEntry;

struct NJS_TEXLIST;
struct NJS_OBJECT;

struct TOMine : public TObjAction {
    // mode values, shared by TOMineTrap. WAIT and ARMED both look for a target; set_armed sets ARMED,
    // update_trigger/set_triggered TRIGGERED, run_task detonates in DETONATE, detonate() ends in DETONATED; DESTROYED is
    // the saved state receive_physical_attack sends (the mine is removed).
    enum mode_id {
        MODE_WAIT = 0,
        MODE_UNUSED = 1,
        MODE_ARMED = 2,
        MODE_TRIGGERED = 3,
        MODE_DETONATE = 4,
        MODE_DESTROYED = 5,
        MODE_DETONATED = 6,
    };

    // behavior values (from scale.z), named after the function run_task calls for each.
    enum behavior_id {
        BEHAVIOR_STAY = 0,
        BEHAVIOR_GROUP = 1,
        BEHAVIOR_FOLLOW = 2,
    };

    TOMine(TObject *parent);
    virtual ~TOMine();
    virtual f32 receive_weapon_special_attack(TObjAction *, CollisionBody *);
    void detonate();
    void update_float_height();
    void sync_position();
    // Calls sync_position (name inferred).
    void apply_float_position();
    void trigger_group();
    void follow_target();
    void update_trigger();
    void play_trigger_effects();
    void update_state();
    s32 is_target_in_list(TObjBase *obj);
    // Runs first in each frame's run_task; empty in every mine class.
    virtual void begin_update();
    virtual void play_trigger_sound();
    virtual void play_effect_sound();
    virtual void spawn_blast_particle();
    virtual void spawn_disp_objects();
    // The demo-mode counterpart of run_task, which no longer calls it.
    virtual void run_demo_task();
    virtual void vfunc_85();
    virtual void set_armed();
    virtual f32 receive_direct_attack(TObjBase *, DirectAttackPayload, CollisionBody *, s32, s32);
    virtual void apply_saved_state(QuestObjectEntry *, s32);
    virtual f32 receive_physical_attack(TObjAction *, f32);
    virtual s32 select_melee_contact_body(TObjAction *, f32);
    virtual int calc_distance_accuracy_penalty(TObjAction *, CollisionBody *, const Vec *, float);
    virtual const char *get_name();
    virtual void apply_object_set_data(ObjectSetData *set_data);
    virtual void apply_knockback_from_attacker(TObjBase *, f32);
    virtual s32 try_start_action(TObjAction *, s32, f32);
    virtual s32 roll_physical_accuracy(TObjAction *, s32, f32);
    Vec float_position;         // copied from position on spawn; y bobs in update_float_height
    u32 float_flags;            // bit 2: it has reached its float height
    s32 behavior;               // a behavior_id (from scale.z)
    s32 group_id;               // scale.z: mines of one group are triggered together (BEHAVIOR_GROUP)
    f32 detect_radius;          // inferred: detection radius (find_target_in_range squares it)
    f32 trigger_radius;         // trigger radius (squared against horizontal_distance_squared)
    DirectAttackPayload attack; // passed by value to receive_direct_attack
    u16 target_id;
    u8 pad_35E[0x2];
    NJS_ARGB color; // the constant material colour render draws it with
    u32 facing;
    NJS_OBJECT *light_model;
    NJS_TEXLIST *light_textures;
    // Offers this mine to player `client`'s lock-on cursor.
    void submit_cursor_target(s32 client);
    int find_target_player();
    virtual void run_task();
    // Draws the light model with its textures.
    void draw_light();
    // Draws the mine model with its textures.
    void draw_body();
    virtual void render();
    static void free_instance();
    static void load_static_resource();
};

LAYOUT_ASSERT(TOMine_size, sizeof(TOMine) == 0x37C);
LAYOUT_ASSERT(TOMineLightModelOffset, offsetof(TOMine, light_model) == 0x374);
LAYOUT_ASSERT(TOMineLightTexturesOffset, offsetof(TOMine, light_textures) == 0x378);

struct BmlResource;
// bm_o_mine.bml, loaded by TOMine::load_static_resource; the mine models of every TOMine class.
extern BmlResource *mine_model_archive;
// The one collision sphere TOMineTrap and the four TOMineIcon constructors install.
extern CollisionBody mine_collision_body_parts[1];
struct game_subcommand;

void handle_6x80_trigger_trap(game_subcommand *subcommand);
void set_mine_trap_damage(f32 power);

#endif

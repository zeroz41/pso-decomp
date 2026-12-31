#ifndef PSO_ITEM_TITEM_H
#define PSO_ITEM_TITEM_H

#include "types.h"
#include <stddef.h>
#include "pso/object/base/TObjMotion.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/data/FlagWord.h"
#include "pso/item/ItemFlags.h"

struct TItemData;
struct AttackParams;
struct ActorParamBlock;
struct player_stats;
class TPlyInventoryItem;
struct TObjPlayer;
struct PlayerSyncRecord;
class TPlyCharData;
struct game_subcommand;

// item_render_state bits: what the item model draw switched on.
enum {
    ITEM_RENDER_MATERIAL = 0x1, // the material colour was overridden
    ITEM_RENDER_EFFECT = 0x2,   // begin_effect_render ran
    ITEM_RENDER_PARTICLE_TEV = 0x8,
    ITEM_RENDER_SHIELD_TEV = 0x10,
};

// TItem::mode values.
enum {
    ITEM_MODE_GROUND = 0,
    ITEM_MODE_OWNED = 1,    // in an inventory
    ITEM_MODE_EQUIPPED = 2, // carried and drawn with its owner
    ITEM_MODE_INACTIVE = 3,
};

// Ground models; 6 and 7 are the present boxes, wrapped items use 6.
#define ITEM_MODEL_COUNT 11

// The base of every item object: an entry in the id-sorted item registry,
// drawn on the floor, in an inventory or with its owner.
struct TItem : public TObjColli {
    TItem(TObject *parent, TItemData *item);
    virtual ~TItem();
    virtual void run_task();
    virtual void render();
    virtual void render_shadows();
    virtual s32 update_object_view_visibility(f32 depth, f32 radius);
    virtual const char *get_name();
    // The player interacting with the item: try to pick it up.
    virtual void interact(u16 client);
    virtual void update_owned();
    virtual void update_in_inventory();
    virtual void update_equipped();
    virtual void activate_effect(s32 effect);
    virtual void write_item_data(TItemData *data);
    virtual void set_attach_slot(s8 slot);
    virtual void equip();
    virtual void unequip();
    virtual void add_equip_stats(s32 apply);
    virtual void remove_equip_stats(s32 apply);
    virtual void subtract_item_stat_bonus(AttackParams *attack, ActorParamBlock *params, s16 *stats);
    virtual void subtract_equip_stats(AttackParams *attack, ActorParamBlock *params, player_stats *stats);
    virtual void render_equipped();
    virtual void render_equipped_shadow();
    virtual void render_equipped_deferred();
    virtual void destroy();
    // The equipped weapon's shot or shield's guard, from the player's action.
    virtual void perform_action();
    virtual void use();
    virtual u32 get_attack_flags();
    virtual s8 get_attach_slot();
    // Re-applies the weapon special to the owner (TItemWeapon: an unidentified
    // weapon's special loses bit 7 first). Nothing in this build calls it.
    virtual void refresh_special();
    virtual s32 is_identified();
    virtual s32 get_amount();
    virtual s32 remove_amount(s32 count);
    virtual s32 add_amount(s32 count);
    virtual u8 get_slot_count();
    virtual void add_slot();
    virtual s32 feed(TItemData *food);
    // Moves what follows the owner (the mag) straight to them after a warp.
    virtual void snap_to_owner();
    virtual u8 get_motion_type();

    static void *operator new(size_t size);
    static void operator delete(void *p);

    s32 is_wrapped();
    void unwrap();
    void use_combination_recipe();
    void assign_item_id();
    void apply_item_flags(TItemData *data);
    void render_ground();
    void render_owned();
    void render_following_owner();
    void render_present_box();
    void render_model();
    void set_drop_model(u8 model);
    u16 get_kill_count();
    void set_kill_count(u16 count);
    void notify_owner(s32 sound);
    void apply_switch_attack(s32 effect);
    void set_owner_technique_level(s16 technique, s16 level);
    s32 has_no_defer_render(); // tests RENDERING_SHADOWS (set_shadow_flag sets it during the shadow pass)
    s32 is_model_shown();
    s32 get_name_style();
    void set_item_index(u8 index);
    void set_item_group(u8 group);
    s32 get_icon_index();
    void refresh_if_current_player();
    f32 get_owner_alpha();
    void update_owner_visibility();
    // Switch the item_render_state settings on once per draw and off again.
    static void begin_constant_material_color(const NJS_ARGB *color);
    static void begin_offset_material_color(const NJS_ARGB *color);
    static void end_material_color();
    static void begin_effect_render();
    static void end_effect_render();
    void begin_particle_tev();
    void end_particle_tev();
    void request_particle_indirect_effect();
    void load_projection_tex(s32 rotation_y);
    void end_shield_tev();
    void send_activate_effect(s32 effect);
    s32 has_bonus_stats();
    s32 is_custom_name_srank();
    s32 is_rare_item();
    s32 calc_price();
    // Which of the action flags in mask the player (the owner when NULL) may
    // use the item for.
    u32 get_usable_action_flags(u32 mask, TObjPlayer *player);
    void unregister_from_world();
    void register_in_world(s32 disable_collision);
    void set_mode(s8 new_mode);
    int calc_display_grade();
    // Nonzero when player may equip the item; *result (if given) gets
    // the requirement it falls short on.
    s32 check_equip_requirements(TObjPlayer *player, s16 *result);
    void draw_model();
    void draw_model_nodes(GC_Mtx *matrices);
    void apply_sign_effect(GC_Mtx *matrices);
    void visit_model_nodes(GC_Mtx *matrices);
    s32 get_max_stack_size();
    void set_owner_client(u16 client);
    s32 unregister_item();
    s32 insert_sorted_by_id();
    s32 copy_to_item_data(TItemData *data);
    s32 export_inventory_entry(TPlyInventoryItem *dest);
    void snap_to_ground();
    void play_pickup_effect(s16 floor, TObjPlayer *player);
    void handle_pickup(s16 floor, TObjPlayer *player);
    void update_timer();
    void place_on_ground(s16 floor, f32 *pos, s32 quiet);
    u32 test_item_flags(u32 mask);
    s32 is_equipped();
    s32 is_stackable();
    void clear_item_flags(u32 mask);
    void add_item_flags(u32 mask);
    int is_at_tekker();
    s8 get_mode();
    u16 get_owner_client();
    u8 get_item_type();
    int is_hidden();
    void hide();
    void show();
    s32 get_item_id();

    s32 get_item_flags() {
        return item_flags;
    }

    u8 get_item_group();
    // data1[0] 1 (armour class), data1[1] 3: a unit.
    s32 is_unit();
    u8 get_item_index();
    NJS_OBJECT *get_item_model();
    static void push_equipped_id(s32 id);
    s32 feed_item_to_mag(TItem *item);

    CollisionBody collision_body; // the pick-up sphere (item_collider_body)
    u32 item_id;
    u32 item_flags;                                  // ITEM_FLAG_*
    void (*model_node_callback)(NJS_OBJECT *object); // visit callback for draw_model_nodes
    u16 owner_client_id;                             // NO_ENTITY_ID: nobody's
    s16 pickup_wait_frames;                          // frames a pick-up request has been pending
    u16 kill_count;                                  // ITEM_FLAG_KILL_COUNTER items
    char box_color;                                  // present/drop box colour (item_box_*_colors)
    u8 mode;                                         // ITEM_MODE_*
    u8 item_type;                                    // the item code bytes data1[0..2]
    u8 item_group;
    u8 item_index;
    u8 drop_model;          // ground model, < ITEM_MODEL_COUNT
    TObjPlayer *owner;      // the player carrying it
    NJS_OBJECT *item_model; // the object tree drawn for it
    static const char *name;
};

LAYOUT_ASSERT(TItemCollisionOffset, offsetof(TItem, collision_body) == 0xAC);
LAYOUT_ASSERT(TItemIdOffset, offsetof(TItem, item_id) == 0xD8);
LAYOUT_ASSERT(TItemModeOffset, offsetof(TItem, mode) == 0xEB);
LAYOUT_ASSERT(TItemModelOffset, offsetof(TItem, drop_model) == 0xEF);
LAYOUT_ASSERT(TItemSize, sizeof(TItem) == 0xF8);

extern NJS_ARGB item_box_primary_colors[6];
extern NJS_ARGB item_box_secondary_colors[6];

// The item registry: every live item, sorted by id.
enum item_registry_capacity { ITEM_REGISTRY_CAPACITY = 1024 };

extern int item_registry_count;
extern TItem **item_registry_sorted_entries;

extern FlagWord item_render_state;
extern struct TItemIdCounters *item_id_counters;

// Bumped each time the item system is set up for a game.
extern int item_system_generation;

// draw_model_node_tree's callbacks; when model_node_matrix_output_cursor
// is set each node's matrix is stored there.
extern void (*model_node_draw_callback)(void *model);
extern void (*model_node_visit_callback)(NJS_OBJECT *object);
extern GC_Mtx *model_node_matrix_output_cursor;
extern s32 model_node_counter;

// Empty in this build: the inventory of a player record is decoded when
// the record arrives (a player created here or joining) and encoded when it
// is saved or uploaded; debug_print_item_param printed an item's parameters.
void decode_created_player_inventory(TPlyCharData *record);
void decode_remote_player_inventory(PlayerSyncRecord *record);
void encode_player_record_inventory(PlayerSyncRecord *record);
void encode_uploaded_player_inventory(TPlyCharData *record);
void debug_print_item_param(void *item);
TItem *find_item_by_id(s32 id);
s32 consume_item_by_id(s32 id);
s32 is_item_stackable(s32 type, s32 kind);
void handle_6x59_pick_up_item(game_subcommand *subcommand);
TItem *find_equipped_item(s32 id);
void scroll_item_model_uvs(NJS_OBJECT *object, s32 du, s32 dv, u16 mesh);
void give_item_to_client(u16 client, TItemData *data);
void replace_item_with_new_code(const TItemData *data, TItem *item);
s32 is_point_on_screen(const Vec *pos, f32 range, f32 radius);
s32 is_default_camera();
s16 calc_base_tp_bonus(u16 client);
s16 calc_base_hp_bonus(u16 client);
void handle_6x61_activate_item_effect(game_subcommand *subcommand);
void draw_model_node_tree(NJS_OBJECT *object);
void draw_node_tree_with_callback(NJS_OBJECT *object, void (*visit)(NJS_OBJECT *));
TItem *get_sorted_item_registry_entry(int index);
int get_item_registry_count();
void handle_6x5E_buy_shop_item(game_subcommand *subcommand);
void send_buy_shop_item(TItemData *data, u16 client);
void buy_item_for_client(TItemData *data, u16 client);
void handle_6x5D_drop_stacked_item(game_subcommand *subcommand);
void send_drop_stacked_item(TItemData *data, u16 client, f32 *pos);
void drop_stacked_item(TItemData *data, u16 client, f32 *pos);
int get_item_system_generation();
void advance_item_system_generation();
TItem *create_item(TItemData *data);
void free_item_system();
void init_item_system();

inline NJS_OBJECT *TItem::get_item_model() {
    return item_model;
}

inline u8 TItem::get_item_group() {
    return this->item_group;
}

inline s32 TItem::is_equipped() {
    return test_item_flags(ITEM_FLAG_EQUIPPABLE) != 0 && test_item_flags(ITEM_FLAG_EQUIPPED) != 0;
}

inline s32 TItem::is_stackable() {
    return is_item_stackable(get_item_type(), get_item_group());
}

inline void on_inventory_item_added(TItem *item) {}

inline void TItem::show() {
    item_flags &= ~ITEM_FLAG_HIDDEN;
}

inline void TItem::hide() {
    item_flags |= ITEM_FLAG_HIDDEN;
}

inline int TItem::is_hidden() {
    return item_flags & ITEM_FLAG_HIDDEN;
}

inline u8 TItem::get_item_type() {
    return item_type;
}

inline u16 TItem::get_owner_client() {
    return owner_client_id;
}

inline s8 TItem::get_mode() {
    return mode;
}

inline int TItem::is_at_tekker() {
    return test_item_flags(ITEM_FLAG_AT_TEKKER);
}

inline void TItem::add_item_flags(u32 mask) {
    item_flags |= mask;
}

inline void TItem::clear_item_flags(u32 mask) {
    item_flags &= ~mask;
}

inline u32 TItem::test_item_flags(u32 mask) {
    return item_flags & mask;
}

inline u8 TItem::get_motion_type() {
    return 0;
}

inline s8 TItem::get_attach_slot() {
    return 0;
}

#endif

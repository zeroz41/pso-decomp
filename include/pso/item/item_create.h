#ifndef PSO_ITEM_ITEM_CREATE_H
#define PSO_ITEM_ITEM_CREATE_H

#include "types.h"
#include "pso/system/data/FlagWord.h"

struct TItemData;
struct FlagWord;
struct Vec;

// Bit 0 is set on entering Pioneer 2; apply_sync_item_state then respawns floor 0's missing items.
extern FlagWord floor_item_respawn_requested;

void set_boss_buf_entry(int value, u16 index);
int get_sync_counter(u16 index);
s32 get_item_data(const TItemData *item);
void forward_message(char *buf, TItemData *item);
void mark_selected();
int get_drop_flag();
void handle_select_confirm();

s32 is_valid_drop_floor(s32 floor);
s32 is_valid_area_id(s32 index);
class TObjAction;
struct TObjPlayer;
struct TObjEnemy;
struct TItem;
struct TItemData;
struct ItemCombination;

// The classes an item allows (the item parameters' class_flags; check_class_equip_permission's perm). Unlike
// player_class_flags, one bit per class type, race and sex that may use it.
enum equip_class_flag {
    EQUIP_CLASS_HUNTER = 0x01,
    EQUIP_CLASS_RANGER = 0x02,
    EQUIP_CLASS_FORCE = 0x04,
    EQUIP_CLASS_HUMAN = 0x08,
    EQUIP_CLASS_ANDROID = 0x10,
    EQUIP_CLASS_NEWMAN = 0x20,
    EQUIP_CLASS_MALE = 0x40,
    EQUIP_CLASS_FEMALE = 0x80,
    EQUIP_CLASS_ANY_TYPE = EQUIP_CLASS_HUNTER | EQUIP_CLASS_RANGER | EQUIP_CLASS_FORCE,
    EQUIP_CLASS_ANY_RACE = EQUIP_CLASS_HUMAN | EQUIP_CLASS_ANDROID | EQUIP_CLASS_NEWMAN,
    EQUIP_CLASS_ANY_SEX = EQUIP_CLASS_MALE | EQUIP_CLASS_FEMALE,
    EQUIP_CLASS_ANY_HUNTER = EQUIP_CLASS_HUNTER | EQUIP_CLASS_ANY_RACE | EQUIP_CLASS_ANY_SEX,
    EQUIP_CLASS_ANY_RANGER = EQUIP_CLASS_RANGER | EQUIP_CLASS_ANY_RACE | EQUIP_CLASS_ANY_SEX,
    EQUIP_CLASS_ANY_FORCE = EQUIP_CLASS_FORCE | EQUIP_CLASS_ANY_RACE | EQUIP_CLASS_ANY_SEX,
    EQUIP_CLASS_ANY_ANDROID = EQUIP_CLASS_ANY_TYPE | EQUIP_CLASS_ANDROID | EQUIP_CLASS_ANY_SEX,
    EQUIP_CLASS_ANY_MALE = EQUIP_CLASS_ANY_TYPE | EQUIP_CLASS_ANY_RACE | EQUIP_CLASS_MALE,
};

// Whether perm (equip_class_flag bits) allows the player's class type, race and sex.
int check_class_equip_permission(TObjPlayer *player, s32 perm);
// Not const: the game declares it on plain item pointers.
s32 item_identity_matches(TItemData *item, TItemData *other);
s32 compare_item_data_masked(const TItemData *item, const TItemData *other, s32 mode);

void normalize_drop_area(s32 *p);

// Sends the 6x60 standard drop request for a killed enemy.
void send_6x60_standard_drop_item_request(TObjEnemy *enemy);
// Sends the 6xA2 drop request for an opened box.
void send_6xA2_box_drop_request(TObjAction *box, const Vec *position, s32 random_item);

ItemCombination *find_eligible_combination_recipe(TObjPlayer *player, TItemData *item);

void item_class_slot7_load(void);

// The one equipped item item combines with, or NULL when none or several do.
TItem *find_unique_combination_target(TObjPlayer *player, TItemData *item);

u8 roll_weapon_special_channel15(u8 stars);
// Whether the character meets the item's requirements; *requirement gets the
// stat it falls short on.
s32 check_equip_requirements(TObjAction *chara, TItemData *item, s32 *requirement);

// Builds the item object for `data` with its type's create function.
TItem *construct_item(TItemData *data);
void forward_to_player(int id, TItemData *item);
void handle_player_event(s32 client, s32 slot);

struct FloorItem;
// Creates the item a 6x5D/6x5F drop describes and puts it on the floor.
TItem *spawn_dropped_item_from_msg(FloorItem *drop, s32 quiet);
s32 calc_price_of(TItemData *data);
u8 find_adjacent_matching_slot(u8 slot);
u8 get_next_matching_special_index(u8 slot);
void cleanup_game_objects();
void free_item_globals();
void init_game_resources();

#endif

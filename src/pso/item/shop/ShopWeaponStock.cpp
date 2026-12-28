#include "types.h"
#include <string.h>
#include "pso/network/protocol/protocol_types.h"
#include "pso/item/shop/ShopWeaponStock.h"
#include "pso/item/item_create.h"
#include "pso/item/shop/ShopItemSort.h"
#include "pso/item/shop/ShopPool.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/object/base/TObjAction.h"
#include <stdlib.h>
#include "pso/item/TItemData.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/ui/city/TShopGetItemWindow.h"
#include "pso/ui/city/TShopItemListWindow.h"
#include "ArrayCount.h"
#include "pso/system/Difficulty.h"
#include "pso/item/ItemType.h"
#include "pso/player/SectionId.h"

// inferred: a data-only unit. ShopWeaponStock reaches each table with its own lis/addi while it
// reaches its own .bss off one shared base, so the tables were not defined in that file.

const ShopWeaponCode shop_weapon_group_subtype_table[72] = {
    { WEAPON_GROUP_SABER, 0 },
    { WEAPON_GROUP_SABER, 1 },
    { WEAPON_GROUP_SABER, 2 },
    { WEAPON_GROUP_SABER, 3 },
    { WEAPON_GROUP_SABER, 4 },
    { WEAPON_GROUP_DAGGER, 0 },
    { WEAPON_GROUP_DAGGER, 1 },
    { WEAPON_GROUP_DAGGER, 2 },
    { WEAPON_GROUP_DAGGER, 3 },
    { WEAPON_GROUP_DAGGER, 4 },
    { WEAPON_GROUP_SWORD, 0 },
    { WEAPON_GROUP_SWORD, 1 },
    { WEAPON_GROUP_SWORD, 2 },
    { WEAPON_GROUP_SWORD, 3 },
    { WEAPON_GROUP_SWORD, 4 },
    { WEAPON_GROUP_SLICER, 0 },
    { WEAPON_GROUP_SLICER, 1 },
    { WEAPON_GROUP_SLICER, 2 },
    { WEAPON_GROUP_SLICER, 3 },
    { WEAPON_GROUP_SLICER, 4 },
    { WEAPON_GROUP_PARTISAN, 0 },
    { WEAPON_GROUP_PARTISAN, 1 },
    { WEAPON_GROUP_PARTISAN, 2 },
    { WEAPON_GROUP_PARTISAN, 3 },
    { WEAPON_GROUP_PARTISAN, 4 },
    { WEAPON_GROUP_HANDGUN, 0 },
    { WEAPON_GROUP_HANDGUN, 1 },
    { WEAPON_GROUP_HANDGUN, 2 },
    { WEAPON_GROUP_HANDGUN, 3 },
    { WEAPON_GROUP_HANDGUN, 4 },
    { WEAPON_GROUP_RIFLE, 0 },
    { WEAPON_GROUP_RIFLE, 1 },
    { WEAPON_GROUP_RIFLE, 2 },
    { WEAPON_GROUP_RIFLE, 3 },
    { WEAPON_GROUP_RIFLE, 4 },
    { WEAPON_GROUP_MECHGUN, 0 },
    { WEAPON_GROUP_MECHGUN, 1 },
    { WEAPON_GROUP_MECHGUN, 2 },
    { WEAPON_GROUP_MECHGUN, 3 },
    { WEAPON_GROUP_MECHGUN, 4 },
    { WEAPON_GROUP_SHOT, 0 },
    { WEAPON_GROUP_SHOT, 1 },
    { WEAPON_GROUP_SHOT, 2 },
    { WEAPON_GROUP_SHOT, 3 },
    { WEAPON_GROUP_SHOT, 4 },
    { WEAPON_GROUP_CANE, 0 },
    { WEAPON_GROUP_CANE, 1 },
    { WEAPON_GROUP_CANE, 2 },
    { WEAPON_GROUP_CANE, 3 },
    { WEAPON_GROUP_ROD, 0 },
    { WEAPON_GROUP_ROD, 1 },
    { WEAPON_GROUP_ROD, 2 },
    { WEAPON_GROUP_ROD, 3 },
    { WEAPON_GROUP_WAND, 0 },
    { WEAPON_GROUP_WAND, 1 },
    { WEAPON_GROUP_WAND, 2 },
    { WEAPON_GROUP_WAND, 3 },
    { -1, -1 },
    { -1, -1 },
    { WEAPON_GROUP_SABER, 5 },
    { WEAPON_GROUP_SWORD, 5 },
    { WEAPON_GROUP_HANDGUN, 5 },
    { WEAPON_GROUP_MECHGUN, 5 },
    { WEAPON_GROUP_CANE, 4 },
    { WEAPON_GROUP_WAND, 4 },
    { WEAPON_GROUP_ROD, 4 },
    { WEAPON_GROUP_SABER, 6 },
    { WEAPON_GROUP_DAGGER, 5 },
    { WEAPON_GROUP_RIFLE, 5 },
    { WEAPON_GROUP_CANE, 5 },
    { WEAPON_GROUP_WAND, 5 },
    { WEAPON_GROUP_ROD, 5 },
};
const ShopWeaponCode shop_section_id_weapon_table_a[SECTION_ID_COUNT] = {
    { WEAPON_GROUP_HARISEN_BATTLE_FAN, 0 }, { WEAPON_GROUP_AKIKOS_WOK, 0 },  { WEAPON_GROUP_TOY_HAMMER, 0 },
    { WEAPON_GROUP_CRAZY_TUNE, 0 },         { WEAPON_GROUP_FLOWER_CANE, 0 }, { WEAPON_GROUP_SAMBA_MARACAS, 0 },
    { WEAPON_GROUP_CHAMELEON_SCYTHE, 0 },   { WEAPON_GROUP_BROOM, 0 },       { WEAPON_GROUP_SANGE, 0 },
    { WEAPON_GROUP_ANGEL_HARP, 0 },
};
const ShopWeaponCode shop_section_id_weapon_table_b[SECTION_ID_COUNT] = {
    { WEAPON_GROUP_ANGEL_HARP, 0 },    { WEAPON_GROUP_CHAMELEON_SCYTHE, 0 },
    { WEAPON_GROUP_SANGE, 0 },         { WEAPON_GROUP_HARISEN_BATTLE_FAN, 0 },
    { WEAPON_GROUP_BROOM, 0 },         { WEAPON_GROUP_TOY_HAMMER, 0 },
    { WEAPON_GROUP_FLOWER_CANE, 0 },   { WEAPON_GROUP_AKIKOS_WOK, 0 },
    { WEAPON_GROUP_SAMBA_MARACAS, 0 }, { WEAPON_GROUP_CRAZY_TUNE, 0 },
};
const s32 shop_weapon_bonus_table[20] = {
    -50, -45, -40, -35, -30, -25, -20, -15, -10, -5, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50,
};

ShopWeaponRandomTables *lobby_weapon_random_tables_ptr;
int shop_weapon_stock_level;

s32 shop_weapon_stock_target_counts[4];
s32 shop_weapon_stock_counts[4];
s32 shop_weapon_stock_generated_flags[4];
TItemData *shop_weapon_stock_buffers[4]; // each stock table's generated items, 16 of 0x14 bytes

void load_weapon_random_tables(void) {
    s32 i;
    s32 j;
    switch (shop_difficulty_tier) {
    case DIFFICULTY_NORMAL:
        lobby_weapon_random_tables_ptr = (ShopWeaponRandomTables *)create_named_object("WeaponRandomNormal.rel");
        break;
    case DIFFICULTY_HARD:
        lobby_weapon_random_tables_ptr = (ShopWeaponRandomTables *)create_named_object("WeaponRandomHard.rel");
        break;
    case DIFFICULTY_VERY_HARD:
        lobby_weapon_random_tables_ptr = (ShopWeaponRandomTables *)create_named_object("WeaponRandomVeryHard.rel");
        break;
    case DIFFICULTY_ULTIMATE:
        lobby_weapon_random_tables_ptr = (ShopWeaponRandomTables *)create_named_object("WeaponRandomUltimate.rel");
        break;
    default:
        lobby_weapon_random_tables_ptr = (ShopWeaponRandomTables *)create_named_object("WeaponRandomNormal.rel");
        break;
    }
    for (j = 0; j < ARRAY_COUNT(shop_weapon_stock_buffers); j++) {
        shop_weapon_stock_buffers[j] = NULL;
    }
    if (is_split_screen() == 1) {
        for (i = 0; i < ARRAY_COUNT(shop_weapon_stock_buffers); i++) {
            shop_weapon_stock_buffers[i] = new TItemData[16];
        }
    } else {
        shop_weapon_stock_buffers[0] = new TItemData[16];
    }
    shop_weapon_stock_level = 0;
}

void free_weapon_random_tables(void) {
    s32 i;
    for (i = ARRAY_COUNT(shop_weapon_stock_buffers) - 1; i >= 0; i--) {
        if (shop_weapon_stock_buffers[i] != NULL) {
            delete[] shop_weapon_stock_buffers[i];
            shop_weapon_stock_buffers[i] = NULL;
        }
    }
    if (lobby_weapon_random_tables_ptr != NULL) {
        free_resource_files_with_root(lobby_weapon_random_tables_ptr);
        lobby_weapon_random_tables_ptr = NULL;
    }
}

void mark_shop_weapon_sold_out(s32 index, s32 slot) {
    TItemData *arr = shop_weapon_stock_buffers[slot];
    if (index >= 0 && index <= 15) {
        if (arr[index].data2.price != -1) {
            arr[index].data2.price = -1;
        }
    }
}

void clear_shop_weapon_flags(void) {
    memset(shop_weapon_stock_generated_flags, 0, sizeof(shop_weapon_stock_generated_flags));
}

void get_shop_weapon_stock_item(TItemData *dst, s32 idx, s32 tbl) {
    __memcpy(dst, &shop_weapon_stock_buffers[tbl][idx], sizeof(TItemData));
}

void generate_shop_weapon_stock(s32 tbl) {
    long long row_offset;
    TItemData item;
    ShopPool pool;
    TItemData *stock;
    s32 n;
    ShopStockEntry *e;
    s32 i;
    u8 c;
    s32 id;
    ShopStockTier *t;
    ShopStockEntry *ents;
    if ((lobby_weapon_random_tables_ptr != NULL) && (shop_weapon_stock_generated_flags[tbl] == 0)) {
        shop_weapon_stock_generated_flags[tbl] = 1;
        shop_weapon_stock_target_counts[tbl] = 0;
        shop_weapon_stock_counts[tbl] = 0;
        stock = shop_weapon_stock_buffers[tbl];
        shop_weapon_stock_target_counts[tbl] = level_to_reward(shop_weapon_stock_level);
        pool.clear();
        id = get_level_tier(shop_weapon_stock_level);
        t = &lobby_weapon_random_tables_ptr->stock_tiers[id];
        i = 0;
        n = t->count;
        ents = t->ents;
        row_offset = n * shop_section_id;
        e = ents + row_offset;
        while ((i++) < n) {
            for (c = e->count; c != 0; c--) {
                pool.push(e->id);
            }
            e++;
        }
        pool.shuffle_n_times(4);
        while (shop_weapon_stock_counts[tbl] < shop_weapon_stock_target_counts[tbl]) {
            id = pool.pop();
            if (id == (-1)) {
                continue;
            }
            item.init();
            if (id == 0x39) {
                if (shop_section_id_weapon_table_a[shop_section_id].group != (-1)) {
                    item.data1.data_u8[0] = ITEM_TYPE_WEAPON;
                    item.data1.data_u8[1] = shop_section_id_weapon_table_a[shop_section_id].group;
                    item.data1.data_u8[2] = shop_section_id_weapon_table_a[shop_section_id].subtype;
                }
            } else if (id == 0x3A) {
                if (shop_section_id_weapon_table_b[shop_section_id].group != (-1)) {
                    item.data1.data_u8[0] = ITEM_TYPE_WEAPON;
                    item.data1.data_u8[1] = shop_section_id_weapon_table_b[shop_section_id].group;
                    item.data1.data_u8[2] = shop_section_id_weapon_table_b[shop_section_id].subtype;
                }
            } else {
                item.data1.data_u8[0] = ITEM_TYPE_WEAPON;
                item.data1.data_u8[1] = shop_weapon_group_subtype_table[id].group;
                item.data1.data_u8[2] = shop_weapon_group_subtype_table[id].subtype;
            }
            roll_shop_weapon_grind(&item);
            roll_shop_weapon_special(&item);
            roll_shop_weapon_first_bonus(&item);
            roll_shop_weapon_second_bonus(&item);
            item.data1.weapon.attributes[2].area = 0;
            item.data1.weapon.attributes[2].percent = 0;
            if (is_duplicate_shop_weapon(&item, tbl) == 1) {
                stock[shop_weapon_stock_counts[tbl]++].copy_from(&item);
            }
        }
        sort_shop_items(stock, shop_weapon_stock_counts[tbl], SHOP_SORT_BY_CODE);
    }
}

void generate_shop_weapon_stock_at_level(s32 shop, s32 level) {
    shop_weapon_stock_level = level;
    generate_shop_weapon_stock(shop);
}

void roll_shop_weapon_grind(TItemData *item) {
    ShopRollRange *lo;
    ShopRollRange *hi;
    s32 b;
    u8 v;
    u8 m;
    lo = lobby_weapon_random_tables_ptr->grind_ranges;
    hi = lobby_weapon_random_tables_ptr->favored_grind_ranges;
    b = classify_level_bracket_narrow(shop_weapon_stock_level);
    if (b != -1) {
        if (section_id_favored_grind_table[shop_section_id] != -1 &&
            item->data1.data_u8[1] == section_id_favored_grind_table[shop_section_id]) {
            v = (hi[b].max + 1) * ((1.0f / 32768.0f) * (f32)rand());
            if (v < hi[b].min) {
                v = hi[b].min;
            }
        } else {
            v = (lo[b].max + 1) * ((1.0f / 32768.0f) * (f32)rand());
            if (v < lo[b].min) {
                v = lo[b].min;
            }
        }
        item->data1.data_u8[3] = v;
    }
    m = item->get_max_grind();
    if (item->data1.data_u8[3] > m) {
        item->data1.data_u8[3] = m;
    }
}

void roll_shop_weapon_special(TItemData *item) {
    ShopPool pool;
    ShopPoolEntry *e;
    s32 idx;
    s32 i;
    s32 n;
    pool.clear();
    e = lobby_weapon_random_tables_ptr->special_ents;
    idx = get_special_level_bracket(shop_weapon_stock_level);
    i = 0;
    idx *= 3;
    while (i++ < 3) {
        n = e[idx].weight;
        while (n != 0) {
            pool.push(e[idx].id);
            n--;
        }
        idx++;
    }
    pool.shuffle_n_times(3);
    switch (pool.pop()) {
    case 1:
        item->data1.data_s8[4] = roll_weapon_special_channel15(0);
        break;
    case 2:
        item->data1.data_s8[4] = roll_weapon_special_channel15(1);
        break;
    case 0:
    default:
        item->data1.data_s8[4] = 0;
        break;
    }
}

void roll_shop_weapon_first_bonus(TItemData *item) {
    ShopPool pool;
    ShopPoolEntry *e;
    ShopRollRange *r;
    s32 idx;
    s32 i;
    s32 n;
    s32 v;
    s32 x;
    s32 lo;
    s32 hi;
    pool.clear();
    e = lobby_weapon_random_tables_ptr->first_bonus_ents;
    r = lobby_weapon_random_tables_ptr->first_bonus_ranges;
    idx = get_level_bracket(shop_weapon_stock_level);
    lo = r[idx].min;
    hi = r[idx].max;
    i = 0;
    idx *= 6;
    while (i++ < 6) {
        n = e[idx].weight;
        while (n != 0) {
            pool.push(e[idx].id);
            n--;
        }
        idx++;
    }
    pool.shuffle_n_times(3);
    v = pool.pop();
    if (v != -1) {
        item->data1.weapon.attributes[0].area = v;
        item->data1.weapon.attributes[0].percent = 0;
    } else {
        item->data1.weapon.attributes[0].area = 0;
        item->data1.weapon.attributes[0].percent = 0;
        v = 0;
    }
    switch (v) {
    case 0:
        item->data1.weapon.attributes[0].percent = 0;
        break;
    default:
        x = (s32)((hi + 1) * ((1.0f / 32768.0f) * (f32)rand()));
        if (x < lo) {
            x = lo;
        }
        item->data1.weapon.attributes[0].percent = shop_weapon_bonus_table[x];
        break;
    }
}

void roll_shop_weapon_second_bonus(TItemData *item) {
    ShopPool pool;
    ShopPoolEntry *e;
    ShopRollRange *r;
    s32 idx;
    s32 i;
    s32 n;
    s32 v;
    s32 x;
    s32 hi;
    s32 lo;
    pool.clear();
    e = lobby_weapon_random_tables_ptr->second_bonus_ents;
    r = lobby_weapon_random_tables_ptr->second_bonus_ranges;
    idx = classify_level_bracket_wide(shop_weapon_stock_level);
    lo = r[idx].min;
    hi = r[idx].max;
    i = 0;
    idx *= 6;
    while (i++ < 6) {
        n = e[idx].weight;
        while (n != 0) {
            pool.push(e[idx].id);
            n--;
        }
        idx++;
    }
    pool.shuffle_n_times(3);
    do {
        v = pool.pop();
        if (v < 0) {
            v = 0;
            break;
        }
    } while (v == item->data1.weapon.attributes[0].area);
    item->data1.weapon.attributes[1].area = v;
    item->data1.weapon.attributes[1].percent = 0;
    switch (v) {
    case 0:
        item->data1.weapon.attributes[1].percent = 0;
        break;
    default:
        x = (s32)((hi + 1) * ((1.0f / 32768.0f) * (f32)rand()));
        if (x < lo) {
            x = lo;
        }
        item->data1.weapon.attributes[1].percent = shop_weapon_bonus_table[x];
        break;
    }
}

s32 is_duplicate_shop_weapon(TItemData *item, s32 tbl) {
    s32 n;
    TItemData *p;
    s32 i;
    if (shop_weapon_stock_counts[tbl] == 0) {
        return 1;
    }
    n = 0;
    p = shop_weapon_stock_buffers[tbl];
    for (i = 0; i < shop_weapon_stock_counts[tbl]; i++, p++) {
        if (memcmp(item, p, sizeof(*item)) == 0) {
            return 0;
        }
        if (p->data1.data_u8[0] == item->data1.data_u8[0] && p->data1.data_u8[1] == item->data1.data_u8[1]) {
            n++;
        }
    }
    return (n <= 1) ? 1 : 0;
}

s32 level_to_reward(s32 shop_weapon_stock_level) {
    if ((shop_weapon_stock_level >= 1) && (shop_weapon_stock_level <= 10)) {
        return 10;
    }
    if ((shop_weapon_stock_level >= 11) && (shop_weapon_stock_level <= 25)) {
        return 12;
    }
    if ((shop_weapon_stock_level >= 26) && (shop_weapon_stock_level <= 42)) {
        return 12;
    }
    if ((shop_weapon_stock_level >= 43) && (shop_weapon_stock_level <= 100)) {
        return 16;
    }
    if (shop_weapon_stock_level >= 101) {
        return 16;
    }
    return 0;
}

s32 get_level_tier(s32 level) {
    if (shop_difficulty_tier != DIFFICULTY_ULTIMATE) {
        if ((level >= 1) && (level <= 10)) {
            return 0;
        }
        if ((level >= 11) && (level <= 25)) {
            return 1;
        }
        if ((level >= 26) && (level <= 42)) {
            return 2;
        }
        if ((level >= 43) && (level <= 60)) {
            return 3;
        }
        if ((level >= 61) && (level <= 100)) {
            return 4;
        }
        if (level >= 101) {
            return 4;
        }
        return -1;
    }
    if ((level >= 1) && (level <= 10)) {
        return 0;
    }
    if ((level >= 11) && (level <= 25)) {
        return 1;
    }
    if ((level >= 26) && (level <= 42)) {
        return 2;
    }
    if ((level >= 43) && (level <= 60)) {
        return 3;
    }
    if ((level >= 61) && (level <= 99)) {
        return 4;
    }
    if ((level >= 100) && (level <= 150)) {
        return 5;
    }
    if (level >= 151) {
        return 6;
    }
    return -1;
}

s32 classify_level_bracket_narrow(s32 shop_weapon_stock_level) {
    if ((shop_weapon_stock_level >= 1) && (shop_weapon_stock_level <= 3)) {
        return 0;
    }
    if ((shop_weapon_stock_level >= 4) && (shop_weapon_stock_level <= 10)) {
        return 1;
    }
    if ((shop_weapon_stock_level >= 11) && (shop_weapon_stock_level <= 25)) {
        return 2;
    }
    if ((shop_weapon_stock_level >= 26) && (shop_weapon_stock_level <= 40)) {
        return 3;
    }
    if ((shop_weapon_stock_level >= 41) && (shop_weapon_stock_level <= 55)) {
        return 4;
    }
    if ((shop_weapon_stock_level >= 56) && (shop_weapon_stock_level <= 100)) {
        return 5;
    }
    if (shop_weapon_stock_level >= 101) {
        return 5;
    }
    return -1;
}

s32 get_special_level_bracket(s32 shop_weapon_stock_level) {
    if ((shop_weapon_stock_level >= 1) && (shop_weapon_stock_level <= 10)) {
        return 0;
    }
    if ((shop_weapon_stock_level >= 11) && (shop_weapon_stock_level <= 17)) {
        return 1;
    }
    if ((shop_weapon_stock_level >= 18) && (shop_weapon_stock_level <= 25)) {
        return 2;
    }
    if ((shop_weapon_stock_level >= 26) && (shop_weapon_stock_level <= 35)) {
        return 3;
    }
    if ((shop_weapon_stock_level >= 36) && (shop_weapon_stock_level <= 45)) {
        return 4;
    }
    if ((shop_weapon_stock_level >= 46) && (shop_weapon_stock_level <= 60)) {
        return 5;
    }
    if ((shop_weapon_stock_level >= 61) && (shop_weapon_stock_level <= 75)) {
        return 6;
    }
    if ((shop_weapon_stock_level >= 76) && (shop_weapon_stock_level <= 100)) {
        return 7;
    }
    if (shop_weapon_stock_level >= 101) {
        return 7;
    }
    return -1;
}

s32 get_level_bracket(s32 shop_weapon_stock_level) {
    if ((shop_weapon_stock_level >= 1) && (shop_weapon_stock_level <= 3)) {
        return 0;
    }
    if ((shop_weapon_stock_level >= 4) && (shop_weapon_stock_level <= 10)) {
        return 1;
    }
    if ((shop_weapon_stock_level >= 11) && (shop_weapon_stock_level <= 17)) {
        return 2;
    }
    if ((shop_weapon_stock_level >= 18) && (shop_weapon_stock_level <= 25)) {
        return 3;
    }
    if ((shop_weapon_stock_level >= 26) && (shop_weapon_stock_level <= 35)) {
        return 4;
    }
    if ((shop_weapon_stock_level >= 36) && (shop_weapon_stock_level <= 45)) {
        return 5;
    }
    if ((shop_weapon_stock_level >= 46) && (shop_weapon_stock_level <= 60)) {
        return 6;
    }
    if ((shop_weapon_stock_level >= 61) && (shop_weapon_stock_level <= 75)) {
        return 7;
    }
    if ((shop_weapon_stock_level >= 76) && (shop_weapon_stock_level <= 100)) {
        return 8;
    }
    if (shop_weapon_stock_level >= 101) {
        return 8;
    }
    return -1;
}

s32 classify_level_bracket_wide(s32 shop_weapon_stock_level) {
    if ((shop_weapon_stock_level >= 1) && (shop_weapon_stock_level <= 5)) {
        return 0;
    }
    if ((shop_weapon_stock_level >= 6) && (shop_weapon_stock_level <= 10)) {
        return 1;
    }
    if ((shop_weapon_stock_level >= 11) && (shop_weapon_stock_level <= 17)) {
        return 2;
    }
    if ((shop_weapon_stock_level >= 18) && (shop_weapon_stock_level <= 25)) {
        return 3;
    }
    if ((shop_weapon_stock_level >= 26) && (shop_weapon_stock_level <= 35)) {
        return 4;
    }
    if ((shop_weapon_stock_level >= 36) && (shop_weapon_stock_level <= 45)) {
        return 5;
    }
    if ((shop_weapon_stock_level >= 46) && (shop_weapon_stock_level <= 60)) {
        return 6;
    }
    if ((shop_weapon_stock_level >= 61) && (shop_weapon_stock_level <= 75)) {
        return 7;
    }
    if ((shop_weapon_stock_level >= 76) && (shop_weapon_stock_level <= 100)) {
        return 8;
    }
    if (shop_weapon_stock_level >= 101) {
        return 8;
    }
    return -1;
}

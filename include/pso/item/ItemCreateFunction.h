#ifndef PSO_ITEM_ITEMCREATEFUNCTION_H
#define PSO_ITEM_ITEMCREATEFUNCTION_H

#include "types.h"

struct TItem;
struct TItemData;

typedef TItem *(*ItemCreateFunction)(TItemData *item);

ItemCreateFunction get_weapon_factory_for_item(TItemData *item);
TItem *create_weapon_for_item(TItemData *item);
ItemCreateFunction get_tool_factory_for_item(TItemData *item);
TItem *create_armor_for_item(TItemData *item);

#endif

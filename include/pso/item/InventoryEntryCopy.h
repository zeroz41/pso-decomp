#ifndef PSO_ITEM_INVENTORYENTRYCOPY_H
#define PSO_ITEM_INVENTORYENTRYCOPY_H

#include "types.h"

class TPlyInventoryItem;

// The templates are const, but init_class_starting_inventory copies them with copy_item_entry_array, which takes
// TPlyInventoryItem * (it stores each presence byte before it reads the next).
TPlyInventoryItem *get_class_starting_inventory(s8 class_index);
TPlyInventoryItem *copy_inventory_item(TPlyInventoryItem *destination, const TPlyInventoryItem *source);
void copy_entries(s32 count, const TPlyInventoryItem *source, TPlyInventoryItem *destination);
void copy_item_entry_array(s32 count, TPlyInventoryItem *source, TPlyInventoryItem *destination);
#endif

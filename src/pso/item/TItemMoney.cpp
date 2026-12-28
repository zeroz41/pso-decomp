#include "types.h"
#include "pso/item/TItemMoney.h"
#include "pso/item/Meseta.h"
#include "pso/item/TItemData.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemInline.h"

const char *TItemMoney::name = "TItemMoney";

TItem *TItemMoney::create(TItemData *item) {
    if (item != NULL) {
        return new TItemMoney(tl_05, item);
    }
    return NULL;
}

TItemMoney::TItemMoney(TObject *parent, TItemData *data) : TItem(parent, data) {
    int max = MESETA_MAX; // an int cap, not the s32 amount
    m_name = name;
    amount = data->data2.data_u32;
    if (max < amount) {
        amount = max;
    }
}

TItemMoney::~TItemMoney() {}

void TItemMoney::write_item_data(TItemData *data) {
    data->data2.data_u32 = amount;
}

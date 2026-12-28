#include "pso/item/ItemCreateFunction.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/map/FloorArea.h"
#include "pso/item/TItemObject.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/item/TItemData.h"
#include "pso/system/task/TMainTask.h"

#include "types.h"
#include "pso/system/byteswap.h"
#include "pso/network/TGameProtocol.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/item/TItem.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/hud/TLockOnCursor.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/player/PlayerCommands.h"
#include "pso/render/render_util.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/item/ItemType.h"
#include "ArrayCount.h"
#include "pso/network/protocol/subcmd_6x_player.h"

extern "C" {
const char *TItemObject_name = "TItemObject";
}
extern const char *TItemObject_name;

LockOnTargetRecord *LockOnTargetRecordList::get_record(s32 index) {
    return &records[index];
}

u16 LockOnTargetRecord::get_entity_id() {
    return id;
}

void G_UseStarAtomizer_6x66::init_header() {
    subcommand = SUBCMD_6x66_USE_STAR_ATOMIZER;
    size = 3;
}

void G_UseStarAtomizer_6x66::send() {
    bswap();
    send_subcommand(this);
}

void G_UseStarAtomizer_6x66::bswap() {
    bswap_header();
    {
        int i;
        for (i = 0; i < ARRAY_COUNT(target_client_ids); i++) {
            bswap_16((u16 *)&target_client_ids[i]);
        }
    }
}

s32 TItem::get_item_flags() {
    return this->item_flags;
}

s32 TItemObject::get_amount() {
    return encoded_amount ^ (s32)(uaddr)&encoded_amount;
}

TItemObject::~TItemObject() {}

TItem *TItemObject::create_tool(TItemData *item) {
    if (item != NULL) {
        ItemCreateFunction factory = get_tool_factory_for_item(item);
        return factory(item);
    }
    return NULL;
}

TItem *TItemObject::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObject(tl_05, item);
    }
    return NULL;
}

TItemObject::TItemObject(TObject *parent, TItemData *item) : TItem(parent, item) {
    s16 type;

    m_name = TItemObject_name;
    pmt = (ItemToolPmt *)lookup_item_pmt_record(item->data1.data_u8);
    technique = item->data1.data_u8[4];
    set_amount(item->get_stack_count());
    if (pmt->flags & 1) {
        add_item_flags(ITEM_FLAG_CONSUMABLE);
    } else {
        clear_item_flags(ITEM_FLAG_CONSUMABLE);
    }
    type = pmt->type;
    if (type != 0) {
        set_drop_model(type + 4);
    }
}

void TItemObject::write_item_data(TItemData *data) {
    if (get_item_group() == TOOL_GROUP_TECHNIQUE_DISK) {
        data->data1.data_u8[4] = technique;
    }
    data->set_stack_count(get_amount());
}

void TItemObject::apply_use_effect() {
    TItem::use();
    skip_use_feedback = 1;
}

void TItemObject::use() {
    if (is_wrapped()) {
        unwrap();
        return;
    }
    if (owner != NULL) {
        skip_use_feedback = 0;
        apply_use_effect();
        if (skip_use_feedback == 0) {
            apply_switch_attack(431);
            notify_owner(0x5B211);
        }
        if (get_item_flags() & ITEM_FLAG_CONSUMABLE) {
            consume_item_by_id(get_item_id());
        }
    }
}

s32 TItemObject::remove_amount(s32 count) {
    s32 amount = get_amount();
    if (count <= amount) {
        set_amount(amount - count);
        return 1;
    }
    return 0;
}

s32 TItemObject::add_amount(s32 count) {
    s32 amount = count + get_amount();
    if (amount <= get_max_stack_size()) {
        set_amount(amount);
        return 1;
    }
    return 0;
}

Vec *TItemObject::get_center() {
    if (owner != NULL) {
        return &owner->position;
    }
    return &position;
}

void send_star_atomizer_targets(TObjPlayer *player) {
    G_UseStarAtomizer_6x66 cmd;
    LockOnActionSlot *slot;
    s32 i;
    if (player == NULL) {
        return;
    }
    if (!player->is_local_or_split_screen()) {
        return;
    }
    if (player->lock_on_cursor == NULL) {
        return;
    }
    slot = player->lock_on_cursor->find_by_palette_tag(ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_STAR_ATOMIZER);
    if (slot != NULL) {
        cmd.init_header();
        cmd.target_client_ids[0] = player->get_entity_id();
        for (i = 0; i != ARRAY_COUNT(cmd.target_client_ids) - 1; i++) {
            cmd.target_client_ids[i + 1] = slot->target_records.get_record(i)->get_entity_id();
        }
        cmd.send();
    }
}

void send_nearby_player_ids(TObjPlayer *user, f32 range) {
    G_UseStarAtomizer_6x66 cmd;
    s32 j;
    u16 i;
    TObjPlayer *player;
    if (user != NULL && user->is_local_or_split_screen()) {
        cmd.init_header();
        j = 0;
        for (i = 0; i != 4; i++) {
            player = get_player_by_client_id(i);
            if (player != NULL) {
                if (horizontal_distance_squared(&user->position, &player->position) < range) {
                    cmd.target_client_ids[j++] = player->get_entity_id();
                } else {
                    cmd.target_client_ids[j++] = -1;
                }
            } else {
                cmd.target_client_ids[j++] = -1;
            }
        }
        cmd.send();
    }
}

void handle_6x66_use_star_atomizer(game_subcommand *subcommand) {
    G_UseStarAtomizer_6x66 *packet = static_cast<G_UseStarAtomizer_6x66 *>(subcommand);
    TObjPlayer *user;
    s32 i;
    TObjPlayer *target;
    packet->bswap();
    user = get_player_by_client_id(packet->target_client_ids[0]);
    if (user != NULL) {
        i = 0;
        do {
            target = get_player_by_client_id(packet->target_client_ids[i]);
            if (target != NULL && !target->is_actor_dead()) {
                if (user->get_floor() == target->get_floor()) {
                    target->set_hp_clamped(target->get_hpmax());
                    if (is_current_area_item_enabled()) {
                        if (i == 0) {
                            spawn_particle_effect(&target->body_center, 25);
                        }
                        spawn_particle_effect(&target->body_center, 194);
                    }
                }
            }
            i += 1;
        } while (i != ARRAY_COUNT(packet->target_client_ids));
    }
}

s32 get_tool_palette_index(TItem *item) {
    if (item != NULL) {
        u8 group = item->get_item_group();
        u8 index = item->get_item_index();
        switch (group) {
        case TOOL_GROUP_MATE:
            switch (index) {
            case 0:
                return ACTION_PALETTE_ITEM_MONOMATE;
            case 1:
                return ACTION_PALETTE_ITEM_DIMATE;
            case 2:
                return ACTION_PALETTE_ITEM_TRIMATE;
            }
            break;
        case TOOL_GROUP_FLUID:
            switch (index) {
            case 0:
                return ACTION_PALETTE_ITEM_MONOFLUID;
            case 1:
                return ACTION_PALETTE_ITEM_DIFLUID;
            case 2:
                return ACTION_PALETTE_ITEM_TRIFLUID;
            }
            break;
        case TOOL_GROUP_STATUS_CURE:
            switch (index) {
            case 0:
                return ACTION_PALETTE_ITEM_ANTIDOTE;
            case 1:
                return ACTION_PALETTE_ITEM_ANTIPARALYSIS;
            }
            break;
        case TOOL_GROUP_SOL_ATOMIZER:
            return ACTION_PALETTE_ITEM_SOL_ATOMIZER;
        case TOOL_GROUP_MOON_ATOMIZER:
            return ACTION_PALETTE_ITEM_MOON_ATOMIZER;
        case TOOL_GROUP_STAR_ATOMIZER:
            return ACTION_PALETTE_ITEM_STAR_ATOMIZER;
        case TOOL_GROUP_TELEPIPE:
            return ACTION_PALETTE_ITEM_TELEPIPE;
        case TOOL_GROUP_TRAP_VISION:
            return ACTION_PALETTE_ITEM_TRAP_VISION;
        default:
            return -1;
        }
    }
    return -1;
}

void TItemObject::update_owned() {
    if (get_amount() > get_max_stack_size()) {
        refresh_if_current_player();
    }
}

u8 TItemObject::get_pmt_amount() {
    return pmt->amount;
}

u8 TItemObject::get_technique() {
    return technique;
}

void TItemObject::set_amount(s32 amount) {
    encoded_amount = amount ^ (s32)(uaddr)&encoded_amount;
}

void TItemObject::carry_over_stats(TItemData *, TItem *) {}

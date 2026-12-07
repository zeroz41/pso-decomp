#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowSpritePart.h"
#include "pso/ui/window/TWindowStatusGauge.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "types.h"
#include "pso/ui/window/ItemListRow.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/item/TItem.h"
#include "pso/ui/window/HelpItemRarityStarRow.h"
#include "pso/ui/window/WindowTextEntry.h"
#include "pso/ui/window/TWindowStatusGaugeFeedback.h"
#include "pso/ui/window/TWindowSimpleStatus.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowComCard.h"
#include "pso/ui/window/TWindowBase.h"
#include <stddef.h>
#include "pso/ui/window/TWindowLockOn.h"
#include "pso/system/task/TObject.h"
#include "pso/item/armor/TItemProShield.h"
#include "pso/object/switch/TOSwitchItem.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowDuelResult.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/DisplayNames.h"
#include "pso/ui/window/WindowTextEntry.h"
#include "pso/ui/window/TWindowComCardFollower.h"
#include "pso/object/base/EntityId.h"
#include "pso/item/ItemType.h"
#include "pso/enemy/EnemyRtIndex.h"

const char *TWindowLockOn::class_name = "TWindowLockOn";

LockOnPlayerLayout lock_on_window_params = {
    2,
    1,
    { LAYOUT_RECORD_SPRITE_PART, { 10.0f, 0.0f }, { 34.0f, 29.0f }, 34.0f, 202.0f, 0.5f, -1, &hud_texlist, 0, 4 },
    { LAYOUT_RECORD_TEXT, { 44.0f, 5.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
};

LockOnItemLayout lockon_window_layout_entries = {
    2,
    1,
    { LAYOUT_RECORD_ITEM_LIST_ROW },
    { LAYOUT_RECORD_HELP_ITEM_RARITY_STAR_ROW, { 10.0f, 20.0f } },
};

LockOnEnemyLayout lock_on_window_layout_entries = {
    9,
    1,
    { LAYOUT_RECORD_TEXT, { 10.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 10.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 10.0f, 20.0f }, 0.7f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_SPRITE_PART, { 10.0f, 44.0f }, { 32.0f, 28.0f }, 0.0f, 0.0f, 0.1f, -1, &hud_texlist, 1, 6 },
    { LAYOUT_RECORD_SPRITE_PART, { 26.0f, 44.0f }, { 32.0f, 28.0f }, 0.0f, 0.0f, 0.2f, -1, &hud_texlist, 1, 6 },
    { LAYOUT_RECORD_SPRITE_PART, { 42.0f, 44.0f }, { 32.0f, 28.0f }, 0.0f, 0.0f, 0.3f, -1, &hud_texlist, 1, 6 },
    { LAYOUT_RECORD_SPRITE_PART, { 58.0f, 44.0f }, { 32.0f, 28.0f }, 0.0f, 0.0f, 0.4f, -1, &hud_texlist, 1, 6 },
    { { LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK, { 10.0f, 50.0f }, 0.5f, 0xFF00FF15, 0x2A, 100.0f, 0, 0 },
      0xFF00CA9E,
      0xFFFF2924 },
    { { LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK, { 10.0f, 62.0f }, 0.5f, 0xFF008CFC, 0x2A, 100.0f, 0, 0 },
      0xFF008DEE,
      0xFFFF2924 },
};

WindowDescriptor lock_on_window_descriptor = {
    { 0.0f, 0.0f },
    50000.0f,
    NULL,
    0x23,
};

TWindowLockOn::TWindowLockOn(s32 player, u16 id)
    : TWindowBase((u8 *)&lock_on_window_descriptor, player, (u8 *)get_window_layout_position(30)) {
    this->m_name = TWindowLockOn::class_name;
    if (TCameraCtrl::get_camera_id() > 2) {
        this->scale = 0.7f;
        this->height_scale = 0.7f;
    } else {
        this->scale = 1.0f;
        this->height_scale = 1.0f;
    }
    this->target_id = NO_ENTITY_ID;
    this->client_index = player;
    this->frames_left = 0;
    this->refresh = NULL;
    this->bind_target(id);
    this->tween_ticks = 0;
}

TWindowLockOn::~TWindowLockOn() {}

void TWindowLockOn::run_task() {
    s32 old;
    open_tick = 0x01000000;
    if (refresh) {
        (this->*refresh)();
    }
    validate_target();
    update_window();
    update_fade();
    update_window_entry_list(reinterpret_cast<const WindowLayoutEntries *>(&entry_list));
    old = frames_left;
    frames_left = old - 1;
    if (old < 0) {
        close();
    }
}

void TWindowLockOn::render() {
    WindowDrawContext *context;

    context = setup_window_draw_context((f32 *)&scale);
    draw_window_frame(context);
    if (target_position[0] == frame_position[0] && target_position[1] == frame_position[1] &&
        target_size[0] == frame_size[0] && target_size[1] == frame_size[1]) {
        draw_visible_window_entries(this, reinterpret_cast<const WindowLayoutEntries *>(&entry_list), context);
    }
}

TWindowLockOn *TWindowLockOn::create_for_target(s32 player, u16 id) {
    TWindowLockOn *p;
    if (id == NO_ENTITY_ID) {
        return NULL;
    }
    if (!is_lockable_target(find_entity_by_id(id))) {
        return NULL;
    }
    p = new TWindowLockOn(player, id);
    return p;
}

void TWindowLockOn::bind_target(u16 id) {
    TObjCollidable *actor;

    if (id == NO_ENTITY_ID) {
        queue_destruction();
        return;
    }
    actor = find_entity_by_id(id);
    if (!is_lockable_target(actor)) {
        return;
    }
    if (target_id == id) {
        frames_left = 90;
        return;
    }
    if ((f32)frames_left > 90.0f) {
        return;
    }
    target_id = id;
    frames_left = 90;
    update_for_target(actor);
    if (refresh) {
        (this->*refresh)();
    }
}

void TWindowLockOn::update_for_target(TObjCollidable *actor) {
    reinterpret_cast<WindowLayoutEntries *>(&entry_list)->destroy_all_items();
    if (actor->test_actor_flags(ACTOR_FLAG_PLAYER)) {
        update_for_other_player(actor);
        return;
    }
    if (actor->test_actor_flags(ACTOR_FLAG_ITEM)) {
        update_for_item((TItem *)actor);
        return;
    }
    if (actor->test_actor_flags(ACTOR_FLAG_ENEMY)) {
        update_for_enemy((TObjChara *)actor);
    }
}

void TWindowLockOn::update_for_other_player(TObjCollidable *player) {
    WindowTextEntry *name;
    u16 id;
    init_window_layout_entries(reinterpret_cast<WindowLayoutEntries *>(&entry_list), &lock_on_window_params,
                               client_index);
    refresh = &TWindowLockOn::update_photon_blast_marker;
    name = (WindowTextEntry *)get_array_entry(1);
    id = player->get_entity_id();
    name->show_player_name(id);
    name->reveal_all();
    measure_message_text_width_default(name);
    target_size[0] = 34.0f + name->width;
    target_size[1] = 49.0f;
    target_size[0] += 28.0f;
    target_position[1] = __fnmsubs(target_size[1], height_scale, get_window_layout_y(30));
    tween_ticks = 0;
}

void TWindowLockOn::update_for_item(TItem *item) {
    ItemListRow *e;
    HelpItemRarityStarRow *e2;
    f32 r;
    init_window_layout_entries(reinterpret_cast<WindowLayoutEntries *>(&entry_list), &lockon_window_layout_entries,
                               client_index);
    refresh = &TWindowLockOn::refresh_ground_item;
    e = (ItemListRow *)get_array_entry(0);
    e->init_item_row(item, 0);
    e->calc_row_width();
    e->x = -8.0f;
    if (e->status_icon != ITEM_LIST_ICON_NONE) {
        e->x += 18.0f;
    }
    target_size[0] = e->width;
    target_size[1] = 38.0f;
    e2 = (HelpItemRarityStarRow *)get_array_entry(1);
    if (item->get_item_type() == ITEM_TYPE_WEAPON || item->get_item_type() == ITEM_TYPE_ARMOR) {
        e2->stars = (u8)item->calc_display_grade();
        target_size[1] += 20.0f;
        e2->flags &= ~2;
        r = e2->get_item_star_row_width();
        if (target_size[0] < r) {
            target_size[0] = r;
        }
    } else {
        e2->flags |= 2;
    }
    target_size[0] += 28.0f;
    target_position[1] = __fnmsubs(target_size[1], height_scale, get_window_layout_y(30));
    tween_ticks = 0;
}

#pragma push
#pragma opt_propagation off

void TWindowLockOn::update_for_enemy(TObjChara *enemy) {
    static const char *type_names[LOCK_ON_ENEMY_TYPE_COUNT] = { "Native", "A.Beast", "Machine", "Dark", "\tCG???" };
    static u32 type_colors[LOCK_ON_ENEMY_TYPE_COUNT] = { 0xFFA5FFAA, 0xFFF5FF99, 0xFFFF958B, 0xFFE1A9FF, 0xFFFFFFFF };
    u32 width;
    WindowTextEntry *e;
    lock_on_enemy_type_id kind;
    TWindowStatusGaugeFeedback *p;
    u32 w2;

    init_window_layout_entries(reinterpret_cast<WindowLayoutEntries *>(&entry_list), &lock_on_window_layout_entries,
                               client_index);
    refresh = &TWindowLockOn::refresh_enemy_statuses;
    e = (WindowTextEntry *)get_array_entry(1);
    TWindowDuelResult::set_default_status(e, TWindowSubStatusDisp::get_message_10(TEXT_MENU_ATTRIBUTE));
    e->reveal_all();
    width = calc_text_width(e->get_text());
    e = (WindowTextEntry *)get_array_entry(0);
    TWindowDuelResult::set_default_status(e, enemy_name_for_rt_index(((TObjEnemy *)enemy)->get_rt_index()));
    e->reveal_all();
    target_size[0] = (f32)calc_text_width(e->get_text());
    target_size[1] = 64.0f;
    if (!is_split_screen()) {
        target_size[1] += 29.0f;
    }
    if (enemy->has_target_attribute(0x40)) {
        kind = LOCK_ON_ENEMY_TYPE_UNKNOWN;
    } else if (enemy->has_target_attribute(TARGET_ATTRIBUTE_NATIVE)) {
        kind = LOCK_ON_ENEMY_TYPE_NATIVE;
    } else if (enemy->has_target_attribute(TARGET_ATTRIBUTE_A_BEAST)) {
        kind = LOCK_ON_ENEMY_TYPE_A_BEAST;
    } else if (enemy->has_target_attribute(TARGET_ATTRIBUTE_MACHINE)) {
        kind = LOCK_ON_ENEMY_TYPE_MACHINE;
    } else if (enemy->has_target_attribute(TARGET_ATTRIBUTE_DARK)) {
        kind = LOCK_ON_ENEMY_TYPE_DARK;
    } else {
        kind = LOCK_ON_ENEMY_TYPE_UNKNOWN;
    }
    e = (WindowTextEntry *)get_array_entry(2);
    TWindowDuelResult::set_default_status(e, type_names[kind]);
    e->reveal_all();
    e->x = 10.0f + (f32)width;
    e->color = type_colors[kind];
    w2 = calc_text_width(e->get_text());
    w2 += width;
    if ((f32)w2 > target_size[0]) {
        target_size[0] = (f32)w2;
    }
    target_size[0] += 28.0f;
    target_position[1] = __fnmsubs(target_size[1], height_scale, get_window_layout_y(30));
    tween_ticks = 0;
    p = (TWindowStatusGaugeFeedback *)get_array_entry(7);
    p->length = target_size[0] - 28.0f;
    p->maximum = (f32)enemy->get_hpmax();
    p->target = (f32)enemy->hp;
    p = (TWindowStatusGaugeFeedback *)get_array_entry(8);
    p->length = target_size[0] - 28.0f;
    p->maximum = (f32)enemy->get_tpmax();
    p->target = (f32)enemy->tp;
}

#pragma pop

void TWindowLockOn::update_photon_blast_marker() {
    update_photon_blast_player_marker(static_cast<WindowSpritePart *>(get_array_entry(0)), target_id);
}

void TWindowLockOn::refresh_ground_item() {}

void TWindowLockOn::refresh_enemy_statuses() {
    s32 i;
    TObjChara *enemy;
    s32 mode;
    TWindowStatusGaugeFeedback *g;
    if (target_id == NO_ENTITY_ID) {
        return;
    }
    enemy = (TObjChara *)find_entity_by_id(target_id);
    if (enemy == NULL) {
        return;
    }
    i = 0;
    do {
        mode = get_status_effect_icon_index(enemy->get_status_effect_type(i));
        static_cast<WindowSpritePart *>(get_array_entry(i + 3))->set_help_mode(mode);
        i++;
    } while (i < 4);
    {
        g = (TWindowStatusGaugeFeedback *)get_array_entry(7);
        g->maximum = enemy->get_hpmax();
        g->target = enemy->hp;
        g->hide();
    }
    {
        g = (TWindowStatusGaugeFeedback *)get_array_entry(8);
        g->maximum = enemy->get_tpmax();
        g->target = enemy->tp;
        g->hide();
    }
}

s32 TWindowLockOn::is_lockable_target(TObjCollidable *actor) {
    if (actor == NULL) {
        return 0;
    }
    if (actor->test_actor_flags(ACTOR_FLAG_PLAYER)) {
        if (((TObjChara *)actor)->obj_isState3_324() || ((TObjPlayer *)actor)->is_script_controlled()) {
            return 0;
        }
        return 1;
    }
    if (actor->test_actor_flags(ACTOR_FLAG_ENEMY)) {
        if (actor->test_actor_flags(ACTOR_FLAG_OBJECT)) {
            return 0;
        }
        if (((TObjEnemy *)actor)->get_rt_index() != RT_INDEX_UNKNOWN) {
            return 1;
        }
        return 0;
    }
    if (actor->test_actor_flags(ACTOR_FLAG_ITEM)) {
        return 1;
    }
    return 0;
}

void TWindowLockOn::validate_target() {
    u16 id;
    TObjCollidable *target;
    id = target_id;
    if (id != NO_ENTITY_ID) {
        target = find_entity_by_id(id);
        if (target == NULL || !target->all_parents_unqueued_for_destruction()) {
            target_id = NO_ENTITY_ID;
            if ((f32)frames_left > 15.0f) {
                frames_left = 15;
            }
        } else if (!target->test_actor_flags(ACTOR_FLAG_PLAYER)) {
            if (target->test_actor_flags(ACTOR_FLAG_ENEMY)) {
                if (((TObjChara *)target)->is_actor_dead()) {
                    target_id = NO_ENTITY_ID;
                    if ((f32)frames_left > 15.0f) {
                        frames_left = 15;
                    }
                }
            } else if (target->test_actor_flags(ACTOR_FLAG_ITEM) && ((TItem *)target)->get_mode() != ITEM_MODE_GROUND) {
                target_id = NO_ENTITY_ID;
                if ((f32)frames_left > 15.0f) {
                    frames_left = 15;
                }
            }
        }
    }
}

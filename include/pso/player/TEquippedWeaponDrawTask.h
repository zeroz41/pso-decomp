#ifndef PSO_PLAYER_TEQUIPPEDWEAPONDRAWTASK_H
#define PSO_PLAYER_TEQUIPPEDWEAPONDRAWTASK_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include <stddef.h>
#include "ArrayCount.h"

// Draws the equipped weapons TItemWeapon::render_equipped queues (WEAPON_FLAG_DEFERRED_DRAW) in two
// draw-list passes, and scrolls the texture of drop model 5 each frame.
class TEquippedWeaponDrawTask : public TObject {
public:
    virtual ~TEquippedWeaponDrawTask();
    TEquippedWeaponDrawTask(TObject *parent);
    virtual void render();
    virtual void run_task();

    static void create(TObject *parent);
    static void create_queue();
    static void destroy_queue();
    static void queue_weapon(s32 item_id);
    // Save and restore the model render state around a faded item draw.
    static void save_model_render_state();
    static void restore_model_render_state();
    static void push_fade_color(NJS_ARGB *color);
    static void pop_fade_color();
    static void set_fade_alpha(f32 alpha);
    static void end_fade();
};

LAYOUT_ASSERT(TEquippedWeaponDrawTask_size, sizeof(TEquippedWeaponDrawTask) == 0x1C);

// The item ids queued for a deferred draw (equipped_weapon_draw_queue, player_item_id_list) and the render state
// saved around a faded draw; create_queue and destroy_queue own the weapon queue.
struct EquippedItemDrawQueue {
    u32 saved_model_render_flags;
    u32 saved_chunk_polygon_flags_and_mask;
    u32 saved_chunk_polygon_flags_or_mask;
    NJS_ARGB saved_model_material_color;
    NJS_ARGB saved_fade_color;
    f32 fade_alpha;
    u32 item_ids[32];
    s32 count;

    EquippedItemDrawQueue();
    void reset();
    void push(s32 id);
};

LAYOUT_ASSERT(EquippedDrawIdsOffset, offsetof(EquippedItemDrawQueue, item_ids) == 0x30);
LAYOUT_ASSERT(EquippedDrawCountOffset, offsetof(EquippedItemDrawQueue, count) == 0xB0);
LAYOUT_ASSERT(EquippedDrawQueueSize, sizeof(EquippedItemDrawQueue) == 0xB4);

inline void EquippedItemDrawQueue::push(s32 id) {
    s32 n = count;
    if (n < ARRAY_COUNT(item_ids)) {
        item_ids[n] = (u32)id;
        count += 1;
    }
}

inline void EquippedItemDrawQueue::reset() {
    u32 *p = item_ids;
    int i;
    for (i = 0; i < ARRAY_COUNT(item_ids); i++) {
        *p++ = -1;
    }
    count = 0;
}

inline EquippedItemDrawQueue::EquippedItemDrawQueue() {
    reset();
}

#endif

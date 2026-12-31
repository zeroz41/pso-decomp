#ifndef PSO_UI_HUD_TLOCKONCURSOR_H
#define PSO_UI_HUD_TLOCKONCURSOR_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/data/FlagWord.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/ui/hud/TMainCursor.h"
#include "pso/player/TargetCursorList.h"
#include "pso/ui/hud/LockOnPaletteOverride.h"
#include "pso/render/ConstantColorDraw.h"

// A priority and an index into the player's action palette.
struct CollisionBody;

class ActionPriorityEntry {
public:
    s16 priority;
    s16 index;

    ActionPriorityEntry();
    s16 get_priority();
    s16 get_index();
    void set_priority(s16 v);
    void set_index(s16 v);
};

// A count and a pointer to that many entries; the base of ActionPriorityList.
class ActionListBase {
public:
    s32 count;
    ActionPriorityEntry *entries;

    ActionListBase();
    ~ActionListBase();
    s32 get_count();
    ActionPriorityEntry *get_entries();
    void set_count(s32 v);
    void set_entries(ActionPriorityEntry *v);
};

// TLockOnCursor +0x24.
class ActionPriorityList : public ActionListBase {
public:
    ActionPriorityEntry slots[4];

    ActionPriorityList();
    ~ActionPriorityList();
    // Bubble sorts entries by priority, lowest first.
    s32 sort_actions_by_priority();
};

// TLockOnCursor +0x3C: the TLOC_Start, TLOC_End and TLOC_ListClear tasks that
// reset_and_spawn_cursors creates and ~TLockOnCursor deletes. Each task clears its
// own slot when it is destroyed.
class LockOnTasks {
public:
    TObject *start_task;
    TObject *end_task;
    TObject *list_clear_task;

    LockOnTasks();
    ~LockOnTasks();
    void set_list_clear_task(TObject *task);
    void set_end_task(TObject *task);
    void set_start_task(TObject *task);
    TObject *get_list_clear_task();
    TObject *get_end_task();
    TObject *get_start_task();
};

// A TargetCursorRecord (id 0xFFFF when the slot has no target) and a flag word.
struct LockOnTargetRecord : public TargetCursorRecord {
    FlagWord flags;

    LockOnTargetRecord();
    ~LockOnTargetRecord();
    s16 get_part();

    u16 get_entity_id() {
        return id;
    }

    // Bit 1: the selected (primary) target, drawn by its own TMainCursor.
    int is_primary();
    void set_primary();
    void clear_primary();
    // Bit 2: shown in the list but not lockable (inactive cursor, button test, COLLISION_BODY_NO_LOCK_ON).
    int is_excluded();
    void set_excluded();
    void clear_excluded();
};

// A count and eleven LockOnTargetRecord.
struct LockOnTargetRecordList {
    s32 count;
    LockOnTargetRecord records[11];

    LockOnTargetRecordList();
    ~LockOnTargetRecordList();
    void clear();

    LockOnTargetRecord *get_record(s32 index) {
        return &records[index];
    }

    s32 get_count();
    void set_count(s32 count);
};

// TLockOnCursor +0x5C, four of them.
class LockOnActionSlot {
public:
    gc_tag palette_tag;
    // How many targets publish_target_list keeps.
    s32 max_targets;
    // Collision body flags a candidate body must have / must not have.
    s32 body_include_mask;
    s32 body_exclude_mask;
    // Actor flags a candidate must have / must not have.
    s32 actor_include_mask;
    s32 actor_exclude_mask;
    // The farthest candidate distance in target_list; a closer one replaces it once the list is full.
    f32 max_candidate_dist;
    Vec origin;
    // Added to a candidate's radius.
    f32 lock_range;
    // Cosines of the half-angles of the cone a candidate must lie in.
    f32 horizontal_cone_cos;
    f32 vertical_cone_cos;
    // Half-angles of that cone; the cosines above are taken from them.
    s32 horizontal_cone_angle;
    s32 vertical_cone_angle;
    // How far behind origin the cone's apex sits.
    f32 cone_apex_offset;
    TargetCursorList target_list;
    LockOnTargetRecordList target_records;

    LockOnActionSlot();
    ~LockOnActionSlot();
    void reset_target_list();
    void reset_state();
    s32 get_max_targets();
    // Sorts records[lo..hi] by value, nearest first.
    void quick_sort(TargetCursorRecord *records, s32 lo, s32 hi);
    s32 quick_sort_partition(TargetCursorRecord *a, s32 lo, s32 hi);
    void store_sorted_record(TargetCursorRecord *src, TargetCursorRecord *dst);
    s32 get_body_exclude_mask();
    // Whether the slot's action channel is on and its palette tag is mode/tag_slot.
    s32 is_active_channel_matching(u8 mode, u8 tag_slot);
    int is_active();
    u8 get_palette_slot();
    u8 get_cursor_palette_mode();
    s32 get_body_include_mask();
    s32 get_actor_exclude_mask();
    s32 get_actor_include_mask();
    void set_max_targets(s32 v);
    void set_body_include_mask(s32 v);
    void set_body_exclude_mask(s32 v);
    void set_actor_include_mask(s32 v);
    void set_actor_exclude_mask(s32 v);
    void activate_action_channel();
    void deactivate_action_channel();
    void set_cursor_slot(u8 v);
    void set_cursor_mode(u8 v);
};

// TLockOnCursor::selection. When the player confirms a lock-on candidate, its
// entity id, part and palette action go into target; the player acts on that entity.
class LockOnSelection {
public:
    // The fields and defaults of an empty TargetCursorRecord, then a palette tag. Nothing reads them.
    u16 id;
    s16 flag;
    f32 value;
    gc_tag palette_tag;
    CursorTarget target;
    CursorTarget cursor_target; // update_cursor_pos copies target here

    LockOnSelection();
    ~LockOnSelection();
    void reset_state();
    void update_cursor_pos();
    CursorTarget *get_target();
    // target and cursor_target name the same entity, part and palette action.
    int is_cursor_on_target();
};

// TLockOnCursor +0x508.
class LockOnTargetPart {
public:
    u16 actor_id;
    s16 collider;
    u16 unk_4;

    LockOnTargetPart();
    void set_target_part(u16 actor_id, s32 collider, s32 flag);
    void reset_target_part_entry();
};

// TLockOnCursor +0x510. TMainCursor::try_add_target_candidate keeps the closest
// candidate here while it scans; publish() copies its id and distance to the
// published pair.
class LockOnNearestTarget {
public:
    s32 candidate_part_index; // the candidate's collision entry
    u16 published_target_id;
    u16 candidate_target_id;
    f32 published_target_dist;
    f32 candidate_target_dist;

    LockOnNearestTarget();
    void publish();
    void set_published_target_dist(f32 dist);
    f32 get_candidate_target_dist();
    void set_published_target_id(u16 id);
    u16 get_candidate_target_id();
    void reset();
    s32 get_candidate_part_index();
    f32 get_published_target_dist();
    u16 get_published_target_id();
};

struct TLockOnCursor : public TObject {
    // What publish_target_list does with one target of an action slot.
    enum publish_mode_id {
        PUBLISH_SKIP,      // not published
        PUBLISH_SECONDARY, // published without the primary mark
        PUBLISH_PRIMARY,   // published as the slot's primary target, which gets the cursor
    };

    static NJS_OBJECT *target_cursor_model;
    FlagWord flags;
    u16 target_id; // read by get_target_id()
    ActionPriorityList action_list;
    LockOnTasks tasks;
    ConstantColorDraw color_draw;
    LockOnActionSlot action_slots[4]; // inferred: one action palette tag and its targets each (find_by_palette_tag)
    LockOnSelection selection;
    LockOnTargetPart target_part;
    LockOnNearestTarget nearest_target;
    LockOnPaletteOverride palette_override; // the palette action forced by update_cursor or the short list

    TLockOnCursor(TObject *parent, u16 target_id);
    virtual ~TLockOnCursor();
    u16 get_target_id();
    void set_target_id(u16 target_id);
    virtual void render();
    void renderSecondaryCursor(CollisionBody *body, s16 mode, s32 tag_slot);
    virtual void run_task();
    static void free_cursor_resources();
    int is_target_reticle_shown();
    LockOnActionSlot *get_action_slot(s32 i);
    // Copies the best of an action slot's sorted candidates into its target_records.
    void publish_target_list(s32 slot);
    // Sorts an action slot's candidates by distance.
    void sort_list(s32 index);
    void set_list_clear_task(TObject *task);
    void set_end_task(TObject *task);
    void set_start_task(TObject *task);
    TObject *get_list_clear_task();
    TObject *get_end_task();
    TObject *get_start_task();
    void reset_and_spawn_cursors();
    LockOnActionSlot *find_by_palette_tag(s16 mode, s16 tag_slot);
    // Fills the four action slots from the player's action palette.
    void bind_action_channels();
    void setup_action_channel(TObjPlayer *player, s32 slot, s16 mode, s16 tag_slot);
    s32 get_action_cursor_priority(TObjPlayer *player, s32 index);
    void set_cursor_color(TObjPlayer *player, LockOnActionSlot *main_cursor);
    void set_display_flags(TObjPlayer *player, LockOnActionSlot *main_cursor);
    void setup_flags(TObjPlayer *player, LockOnActionSlot *main_cursor);
    void init_slots();
    void init_slot(s32 i);
    void reset_slots();
    void set_cursor_pos(u16 actor_id, s32 collider);
    int is_cursor_enabled();
    void hide_target_reticle();
    void disable_cursor();
    void enable_cursor();
};

LAYOUT_ASSERT(TLockOnCursor_size, sizeof(TLockOnCursor) == 0x52C);

inline void TLockOnCursor::hide_target_reticle() {
    flags.set(2);
}

inline void TLockOnCursor::disable_cursor() {
    flags.set(1);
}

inline void TLockOnCursor::enable_cursor() {
    flags.clear(1);
}

inline s32 LockOnNearestTarget::get_candidate_part_index() {
    return candidate_part_index;
}

inline f32 LockOnNearestTarget::get_published_target_dist() {
    return published_target_dist;
}

inline u16 LockOnNearestTarget::get_published_target_id() {
    return published_target_id;
}

#endif

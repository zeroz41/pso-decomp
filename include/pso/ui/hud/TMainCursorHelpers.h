#ifndef PSO_UI_HUD_TMAINCURSORHELPERS_H
#define PSO_UI_HUD_TMAINCURSORHELPERS_H

#ifndef TMAINCURSOR_CPP
#error "TMainCursorHelpers.h holds definitions of TMainCursor.cpp; include it only there"
#endif

// The inline lock-on task, target and cursor accessors of TMainCursor.cpp, which includes this before
// TLockOnCursor's constructor.

inline LockOnTask::~LockOnTask() {}

inline void TLockOnCursor::set_list_clear_task(TObject *task) {
    tasks.set_list_clear_task(task);
}

inline void LockOnTasks::set_list_clear_task(TObject *task) {
    list_clear_task = task;
}

inline LockOnTask::LockOnTask(TObject *parent, u16 id) : TObject(parent) {
    disallow_rendering();
    m_target.set_client_id(id);
}

inline void LockOnNearestTarget::publish() {
    set_published_target_id(get_candidate_target_id());
    set_published_target_dist(get_candidate_target_dist());
}

inline void LockOnNearestTarget::set_published_target_dist(f32 dist) {
    published_target_dist = dist;
}

inline f32 LockOnNearestTarget::get_candidate_target_dist() {
    return candidate_target_dist;
}

inline void LockOnNearestTarget::set_published_target_id(u16 id) {
    published_target_id = id;
}

inline u16 LockOnNearestTarget::get_candidate_target_id() {
    return candidate_target_id;
}

inline void TLockOnCursor::set_end_task(TObject *task) {
    tasks.set_end_task(task);
}

inline void LockOnTasks::set_end_task(TObject *task) {
    end_task = task;
}

inline void CursorTarget::set_entity_id(u16 id) {
    entity_id = id;
}

inline void LockOnSelection::update_cursor_pos() {
    cursor_target.copy_from(&target);
}

inline CursorTarget *CursorTarget::copy_from(CursorTarget *src) {
    palette_tag = src->palette_tag;
    entity_id = src->entity_id;
    target_id = src->target_id;
    return this;
}

inline void LockOnNearestTarget::reset() {
    candidate_part_index = 0;
    published_target_id = NO_ENTITY_ID;
    candidate_target_id = NO_ENTITY_ID;
    published_target_dist = cursor_float_zero;
    candidate_target_dist = lock_on_max_target_dist;
}

inline void TLockOnCursor::set_start_task(TObject *task) {
    tasks.set_start_task(task);
}

inline void LockOnTasks::set_start_task(TObject *task) {
    start_task = task;
}

inline s16 ActionPriorityEntry::get_priority() {
    return priority;
}

inline s32 ActionListBase::get_count() {
    return count;
}

inline ActionPriorityEntry *ActionListBase::get_entries() {
    return entries;
}

inline ActionPriorityEntry::ActionPriorityEntry() {
    index = 0;
    priority = 0;
}

inline void LockOnTargetRecordList::clear() {
    count = 0;
}

inline void LockOnActionSlot::set_max_targets(s32 v) {
    max_targets = v;
}

SHARED_INLINE NJS_OBJECT *TMainCursor::get_cursor_model() {
    return main_cursor_model;
}

inline NJS_OBJECT *get_lock_on_cursor_model(void) {
    return lock_on_cursor_model;
}

inline TObjPlayer *TMainCursor::get_owner_player() {
    return owner.get_player();
}

SHARED_INLINE u16 CursorTarget::get_entity_id() {
    return entity_id;
}

inline void TMainCursor::hide() {
    state_flags.set(2);
}

inline u8 get_target_palette_slot(gc_tag *p) {
    return get_action_palette_tag_slot(p);
}

inline u8 get_target_palette_mode(gc_tag *p) {
    return get_action_palette_tag_mode(p);
}

inline int CursorTarget::is_same_target(CursorTarget *other) {
    u8 result = 0;
    if (matches_id(other->get_entity_id())) {
        if (get_action_palette_tag_mode(&palette_tag) == get_action_palette_tag_mode(&other->palette_tag)) {
            if (get_action_palette_tag_slot(&palette_tag) == get_action_palette_tag_slot(&other->palette_tag)) {
                result = 1;
            }
        }
    }
    return result;
}

inline int CursorTarget::matches_id(u16 id) {
    return (u8)(id == get_entity_id());
}

inline CursorTarget *LockOnSelection::get_target() {
    return &target;
}

inline void TMainCursor::mark_target_invalid() {
    state_flags.set(1);
}

inline u16 TMainCursor::get_client_id() {
    return owner.get_client_id();
}

inline u16 CursorOwner::get_client_id() {
    return client_id;
}

inline int TMainCursor::is_hidden() {
    return state_flags.test_flags_any(2);
}

inline int TMainCursor::is_flag_8_set() {
    return state_flags.test_flags_any(8);
}

inline int TMainCursor::is_unpickable_target() {
    return state_flags.test_flags_any(4);
}

inline int TMainCursor::is_target_invalid() {
    return state_flags.test_flags_any(1);
}

inline u8 TMainCursor::is_position_moved() {
    return (u8)(target.get_target_id());
}

inline s16 CursorTarget::get_target_id() {
    return target_id;
}

inline void TMainCursor::set_unpickable_target() {
    state_flags.set(4);
}

inline u8 TMainCursor::get_palette_slot() {
    return get_target_palette_slot(&target.palette_tag);
}

inline u8 TMainCursor::get_palette_mode() {
    return get_target_palette_mode(&target.palette_tag);
}

inline CursorOwner::~CursorOwner() {}

inline CursorTarget::~CursorTarget() {}

inline void TMainCursor::set_client_id(u16 id) {
    owner.set_client_id(id);
}

inline void CursorOwner::set_client_id(u16 id) {
    client_id = id;
}

inline void TMainCursor::set_palette_slot(u8 slot) {
    set_cursor_palette_slot(&target.palette_tag, slot);
}

inline void set_cursor_palette_slot(gc_tag *tag, u8 slot) {
    set_action_palette_tag_slot(tag, slot);
}

inline void set_cursor_action_palette_mode(TMainCursor *cursor, u8 mode) {
    set_cursor_palette_mode(&cursor->target.palette_tag, mode);
}

inline void set_cursor_palette_mode(gc_tag *tag, u8 mode) {
    set_action_palette_tag_mode(tag, mode);
}

inline void TMainCursor::set_size(f32 v) {
    this->size = v;
}

inline void TMainCursor::set_target_id(u8 target_id) {
    target.set_target_id(target_id);
}

inline void CursorTarget::set_target_id(s16 id) {
    target_id = id;
}

inline void TMainCursor::set_entity_id(u16 id) {
    target.set_entity_id(id);
}

inline CursorTarget::CursorTarget() {
    reset_target();
}

inline void CursorTarget::reset_target() {
    palette_tag.init();
    set_entity_id(NO_ENTITY_ID);
    set_target_id(0);
}

inline CursorOwner::CursorOwner() {
    client_id = NO_ENTITY_ID;
}

inline s32 LockOnActionSlot::get_body_exclude_mask() {
    return body_exclude_mask;
}

inline s32 LockOnActionSlot::get_body_include_mask() {
    return body_include_mask;
}

inline s32 LockOnActionSlot::get_actor_exclude_mask() {
    return actor_exclude_mask;
}

inline s32 LockOnActionSlot::get_actor_include_mask() {
    return actor_include_mask;
}

inline void LockOnActionSlot::store_sorted_record(TargetCursorRecord *src, TargetCursorRecord *dst) {
    dst->copy_from(src);
}

inline void TargetCursorRecord::copy_from(TargetCursorRecord *src) {
    id = src->id;
    flag = src->flag;
    value = src->value;
}

inline void TLockOnCursor::init_slot(s32 i) {
    deactivate_action_channel(&action_slots[i]);
}

inline void deactivate_action_channel(LockOnActionSlot *slot) {
    set_action_channel_inactive(&slot->palette_tag);
}

SHARED_INLINE int LockOnActionSlot::is_active() {
    return is_channel_active(&palette_tag);
}

inline u8 LockOnActionSlot::get_palette_slot() {
    return get_action_palette_tag_slot(&palette_tag);
}

SHARED_INLINE u8 get_cursor_palette_mode(LockOnActionSlot *slot) {
    return get_action_palette_tag_mode(&slot->palette_tag);
}

inline s16 ActionPriorityEntry::get_index() {
    return index;
}

inline void ActionPriorityEntry::set_index(s16 v) {
    index = v;
}

inline void ActionPriorityEntry::set_priority(s16 v) {
    priority = v;
}

inline u16 TLockOnCursor::get_target_id() {
    return target_id;
}

SHARED_INLINE int TLockOnCursor::is_cursor_clear() {
    return (flags.test_flags_any(1)) == 0;
}

inline void set_target_part(LockOnTargetPart *target, u16 part, s32 index, s32 flag) {
    target->actor_id = part;
    target->collider = index;
    target->unk_4 = flag;
}

inline void LockOnActionSlot::set_actor_include_mask(s32 v) {
    actor_include_mask = v;
}

inline void LockOnActionSlot::set_body_include_mask(s32 v) {
    body_include_mask = v;
}

inline void LockOnActionSlot::set_body_exclude_mask(s32 v) {
    body_exclude_mask = v;
}

inline void LockOnActionSlot::set_actor_exclude_mask(s32 v) {
    actor_exclude_mask = v;
}

inline void activate_action_channel(LockOnActionSlot *slot) {
    set_action_channel_active(&slot->palette_tag);
}

inline void set_cursor_slot(LockOnActionSlot *slot, u8 v) {
    set_action_palette_tag_slot(&slot->palette_tag, v);
}

inline void set_cursor_mode(LockOnActionSlot *slot, u8 v) {
    set_action_palette_tag_mode(&slot->palette_tag, v);
}

inline void LockOnTargetRecordList::set_count(s32 count) {
    this->count = count;
}

inline int LockOnTargetRecord::is_excluded() {
    return flags.test_flags_any(2);
}

inline int LockOnSelection::is_cursor_on_target() {
    return target.is_same_target(&cursor_target);
}

inline void LockOnTargetRecord::set_primary() {
    flags.set(1);
}

inline void LockOnTargetRecord::clear_primary() {
    flags.clear(1);
}

inline void LockOnTargetRecord::set_excluded() {
    flags.set(2);
}

inline int TLockOnCursor::is_inactive() {
    return (this->flags.test_flags_any(2)) == 0;
}

inline void LockOnTargetRecord::clear_excluded() {
    flags.clear(2);
}

inline s32 LockOnActionSlot::get_max_targets() {
    return max_targets;
}

inline NJS_OBJECT *get_target_cursor_model(void) {
    return TLockOnCursor::target_cursor_model;
}

inline int LockOnTargetRecord::is_primary() {
    return flags.test_flags_any(1);
}

SHARED_INLINE s32 LockOnTargetRecordList::get_count() {
    return count;
}

inline LockOnActionSlot *TLockOnCursor::get_action_slot(s32 i) {
    return &action_slots[i];
}

inline void LockOnPaletteOverride::clear_active() {
    active = 0;
}

inline void LockOnPaletteOverride::set_active() {
    active = 1;
}

inline TObject *TLockOnCursor::get_list_clear_task() {
    return tasks.get_list_clear_task();
}

inline TObject *LockOnTasks::get_list_clear_task() {
    return list_clear_task;
}

inline TObject *TLockOnCursor::get_end_task() {
    return tasks.get_end_task();
}

inline TObject *LockOnTasks::get_end_task() {
    return end_task;
}

inline TObject *TLockOnCursor::get_start_task() {
    return tasks.get_start_task();
}

inline TObject *LockOnTasks::get_start_task() {
    return start_task;
}

inline void reset_target_part_entry(LockOnTargetPart *entry) {
    entry->actor_id = NO_ENTITY_ID;
    entry->collider = 0;
    entry->unk_4 = 0;
}

inline void LockOnSelection::reset_state() {
    target.reset_target();
    cursor_target.reset_target();
    unk_8.init();
    unk_0 = 0xffff;
    unk_2 = 0;
    unk_4 = cursor_float_zero;
}

inline ActionListBase::~ActionListBase() {}

inline LockOnTasks::~LockOnTasks() {}

inline LockOnActionSlot::~LockOnActionSlot() {}

inline LockOnTargetRecordList::~LockOnTargetRecordList() {}

inline LockOnTargetRecord::~LockOnTargetRecord() {}

inline LockOnSelection::~LockOnSelection() {}

inline ActionListBase::ActionListBase() {
    count = 0;
    entries = NULL;
}

inline void ActionListBase::set_count(s32 v) {
    count = v;
}

inline void ActionListBase::set_entries(ActionPriorityEntry *v) {
    entries = v;
}

inline ActionPriorityList::ActionPriorityList() {
    set_count(4);
    set_entries(slots);
}

inline LockOnTasks::LockOnTasks() {
    start_task = NULL;
    end_task = NULL;
    list_clear_task = NULL;
}

inline LockOnTargetRecord::LockOnTargetRecord() {}

inline LockOnTargetRecordList::LockOnTargetRecordList() {
    clear();
}

inline LockOnActionSlot::LockOnActionSlot() {
    reset_state();
}

inline LockOnSelection::LockOnSelection() {
    reset_state();
}

inline LockOnTargetPart::LockOnTargetPart() {
    reset_target_part_entry(this);
}

inline LockOnNearestTarget::LockOnNearestTarget() {
    reset();
}

inline LockOnPaletteOverride::LockOnPaletteOverride() {
    active = 0;
}

inline void TLockOnCursor::set_target_id(u16 target_id) {
    this->target_id = target_id;
}

inline LockOnPaletteOverride::~LockOnPaletteOverride() {}

#endif

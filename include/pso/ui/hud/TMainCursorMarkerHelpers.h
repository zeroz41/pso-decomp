#ifndef PSO_UI_HUD_TMAINCURSORMARKERHELPERS_H
#define PSO_UI_HUD_TMAINCURSORMARKERHELPERS_H

#ifndef TMAINCURSOR_CPP
#error "TMainCursorMarkerHelpers.h holds definitions of TMainCursor.cpp; include it only there"
#endif

// MarkerColor's methods and the TargetCursorList/TargetCursorRecord accessors; TMainCursor.cpp includes this
// after TMainCursor's destructor.

SHARED_INLINE MarkerColor::MarkerColor() {
    clear_marker_color();
}

SHARED_INLINE MarkerColor::~MarkerColor() {}

void MarkerColor::set_color(NJS_ARGB *src) {
    copy_argb(&color, src);
}

void MarkerColor::set_alpha(f32 alpha) {
    color.a = alpha;
}

f32 MarkerColor::get_alpha() {
    return color.a;
}

void TargetCursorList::set_count(s32 count) {
    this->count = count;
}

s32 TargetCursorList::get_count() {
    return count;
}

TargetCursorRecord *TargetCursorList::get_record(int index) {
    return &records[index];
}

f32 TargetCursorRecord::get_value() {
    return value;
}

void TargetCursorList::increment_count() {
    count += 1;
}

void TargetCursorRecord::set_value(f32 value) {
    this->value = value;
}

void TargetCursorRecord::set_flag(s16 flag) {
    this->flag = flag;
}

void TargetCursorRecord::set_id(u16 id) {
    this->id = id;
}

#endif

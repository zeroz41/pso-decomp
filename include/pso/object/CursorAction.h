#ifndef PSO_OBJECT_CURSORACTION_H
#define PSO_OBJECT_CURSORACTION_H

#include "types.h"

// What the action button does on an object the cursor targets.
enum {
    CURSOR_ACTION_NONE = 0,
    CURSOR_ACTION_TALK = 1,     // quest consoles and monuments (TOInfo)
    CURSOR_ACTION_NPC_TALK = 2, // town and quest NPCs (TObjNpcBase)
    CURSOR_ACTION_USE = 3,      // keys, consoles, monuments
    CURSOR_ACTION_PICK_UP = 4,  // items
    CURSOR_ACTION_TELEPIPE = 6,
};

struct CursorAction {
    s32 kind; // CURSOR_ACTION_*

    CursorAction();
    void set_talk();
    void set_npc_talk();
    void set_use();
    void set_pick_up();

    void set_telepipe() {
        kind = CURSOR_ACTION_TELEPIPE;
    }

    s32 get();
};

inline s32 CursorAction::get() {
    return kind;
}

inline void CursorAction::set_use() {
    kind = CURSOR_ACTION_USE;
}

#endif

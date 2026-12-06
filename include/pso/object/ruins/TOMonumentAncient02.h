#ifndef PSO_OBJECT_RUINS_TOMONUMENTANCIENT02_H
#define PSO_OBJECT_RUINS_TOMONUMENTANCIENT02_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"
#include "pso/system/NinjaTypes.h"

struct QuestObjectEntry;

class TParticleCtrl;

// TOMonumentAncient02's object_state, also kept in its saved object state's flags.
enum TOMonumentAncient02_state {
    MONUMENT_ANCIENT02_START = 0,     // run_task enables the effect and moves on
    MONUMENT_ANCIENT02_WAITING = 1,   // waiting for a player to use it
    MONUMENT_ANCIENT02_ACTIVATED = 2, // used: its story flag is set and it loops sound_id
};

struct TOMonumentAncient02 : public TObjMapObject {
    TOMonumentAncient02(TObject *parent, ObjectSetData *set_data);
    virtual ~TOMonumentAncient02();
    virtual void apply_saved_state(QuestObjectEntry *, s32);
    virtual void interact(u16 client);
    s32 activated;         // 1 once its story flag is set: it shakes and its light pulses
    s32 brightening;       // 1 while the light brightens
    u32 story_flag;        // the story flag it waits for
    u32 sound_id;          // the sound it loops once active
    NJS_ARGB light_color;  // the light's constant material colour
    TParticleCtrl *effect; // its particle effect
    s32 in_view;           // 1 while update_object_view_visibility sees it
    virtual void run_task();
    virtual void render();
    static void *create(ObjectSetData *set_data);
    static void free_shared_data();
    static void load_resources();
};

LAYOUT_ASSERT(TOMonumentAncient02_size, sizeof(TOMonumentAncient02) == 0xF0);

#endif

#ifndef PSO_OBJECT_CONTAINER_TOBJCONTAINERNOITEM_H
#define PSO_OBJECT_CONTAINER_TOBJCONTAINERNOITEM_H

#include "types.h"
#include "pso/object/container/TContainer.h"
#include "pso/object/container/TObjContainerBase.h"

struct QuestObjectEntry;

struct TObjContainerNoItem : public TObjContainerBase, public TContainer {
    TObjContainerNoItem(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjContainerNoItem();
    virtual void draw_model();
    virtual void update_state();
    virtual void spawn_break_effects() const;
    virtual void apply_saved_state(QuestObjectEntry *, s32);
    virtual f32 receive_physical_attack(TObjAction *, f32);
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjContainerNoItem_size, sizeof(TObjContainerNoItem) == 0x368);

#endif

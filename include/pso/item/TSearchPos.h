#ifndef PSO_ITEM_TSEARCHPOS_H
#define PSO_ITEM_TSEARCHPOS_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"

class TObjBase;
class TPutCtrl;
class TPutPosCtrl;
class TPutItemCtrl;
struct CollisionBodySet;
struct PendingItemDrop;

// Base of the two item placement searches: walks rings of candidate positions
// around origin until one has ground below and no player body in the way.
class TSearchPos : public TObject {
public:
    TSearchPos(TObject *parent, TObjBase *source, const Vec *pos, s32 slot);
    virtual ~TSearchPos();
    void set_ring(u8 index);
    void reset_placement_search_ring();
    CollisionBody *find_obstruction(CollisionBodySet *probe);
    s32 step_placement_search();
    Vec *get_candidate();
    u8 get_slot();
    void set_slot_placed(TPutCtrl *queue);
    void set_slot_failed(TPutCtrl *queue);
    void clear_slot(TPutCtrl *queue);
    void finish(TPutCtrl *queue);
    s8 slot; // the queue slot this search places
    s8 ring;
    s8 sample;
    s8 count;
    u16 client_id; // get_entity_id(source), NO_ENTITY_ID without one
    s32 room;
    s32 heading;
    s32 step;
    s32 angle;
    f32 radius;
    Vec origin;
    Vec candidate;
    s32 online;
};

// Finds the spot for a position queue entry (the telepipe) and stores it.
class TSearchPutPos : public TSearchPos {
public:
    TSearchPutPos(TObject *parent, TPutPosCtrl *queue, TObjBase *source, const Vec *pos, s32 slot);
    virtual ~TSearchPutPos();
    virtual void run_task();
    static TSearchPutPos *create(TPutPosCtrl *queue, TObjBase *source, const Vec *pos, s32 slot);
    void store_position();
    TPutPosCtrl *queue;
};

LAYOUT_ASSERT(TSearchPutPos_size, sizeof(TSearchPutPos) == 0x58);

// Finds the spot for a pending item drop, then drops the item there.
class TSearchItemPutPos : public TSearchPos {
public:
    TSearchItemPutPos(TObject *parent, TPutItemCtrl *queue, TObjBase *source, const Vec *pos, s32 slot);
    virtual ~TSearchItemPutPos();
    virtual void run_task();
    static TSearchItemPutPos *create(TPutItemCtrl *queue, TObjBase *source, const Vec *pos, s32 slot);
    void store_position();
    u16 get_client_id();
    PendingItemDrop *get_record();
    TPutItemCtrl *queue;
};

LAYOUT_ASSERT(TSearchItemPutPos_size, sizeof(TSearchItemPutPos) == 0x58);

#endif

#ifndef PSO_OBJECT_TOBJCONTROL_H
#define PSO_OBJECT_TOBJCONTROL_H

#include "pso/system/task/TObject.h"
#include "types.h"
#include <dolphin/mtx/GeoTypes.h>

extern s32 area_random_seed;

class TObjChara;

// TObjControl::m_decision_mode: how run_task picks the controlled enemy's next action. 1 is never set (it shares AI's
// case).
enum TObjControl_decision_mode {
    CONTROL_DECISION_MODE_CONTROLLER_INPUT = 0, // the enemy's controller_input: A attacks, the stick moves
    CONTROL_DECISION_MODE_UNUSED = 1,
    CONTROL_DECISION_MODE_AI = 2, // refresh_target, then attack in range or move
};

class TObjControl : public TObject {
public:
    TObjControl(TObject *parent);
    s16 m_decision_mode;
    u16 m_reserved;

    virtual ~TObjControl();
    virtual void run_task();
};

TObjChara *get_enemy_entity(u16 entity_id);

void object_control_on_floor_free_stub(void);

void clear_area_seed_if_offline();

#endif

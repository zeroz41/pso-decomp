#ifndef PSO_UI_CITY_TMEDICALCENTERMES_H
#define PSO_UI_CITY_TMEDICALCENTERMES_H

#include "pso/system/task/TObject.h"
#include "pso/ui/window/TMessageWindowController.h"
#include "types.h"

struct TObjPlayer;

// TMedicalCenterMes::state
enum medical_center_mes_state_id {
    MEDICAL_CENTER_MES_OPEN = 0,         // opens the window with the "rough time" message
    MEDICAL_CENTER_MES_WAIT_CONFIRM = 1, // waits for the A button
    MEDICAL_CENTER_MES_CLOSE = 2,
};

class TMedicalCenterMes : public TObject, public TMessageWindowController {
public:
    static s32 slot_flags[4];
    TObjPlayer *player;
    medical_center_mes_state_id state;

    TMedicalCenterMes(TObject *parent, TObjPlayer *player);
    virtual ~TMedicalCenterMes();
    virtual void run_task();

    static s32 get_slot_flag(u16 client);
    static void clear_slot_flags();
    static void init_slot_flags();
};

LAYOUT_ASSERT(TMedicalCenterMes_size_check, sizeof(TMedicalCenterMes) == 0x234);

#endif

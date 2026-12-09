#ifndef PSO_NETWORK_TDIALCUT_H
#define PSO_NETWORK_TDIALCUT_H
#include "types.h"
#include "pso/system/task/TObject.h"

// Cuts the line when the player stays idle: run_task warns near the idle limit and ends the session at it.
class TDialCut : public TObject {
public:
    // state: WARNING once the "(No.121) Your controller was inactive" window is shown, 30 seconds before
    // the limit; any input goes back to COUNTING.
    enum state_id {
        STATE_COUNTING = 0,
        STATE_WARNING = 1,
    };

    TDialCut(TObject *parent);
    virtual ~TDialCut();
    virtual void run_task();
    virtual void render();

    int now;   // DateToSeconds of the current date, every frame
    s32 start; // the time of the last key or pad input
    u32 limit; // the idle time allowed
    u8 state;  // a state_id
    u8 pad_29[0x3];
};

LAYOUT_ASSERT(TDialCut_size, sizeof(TDialCut) == 0x2C);

// The idle time allowed for the client, from its character's idle timeout setting.
s32 get_idle_timeout_limit(u32 client_id);

// CodeWarrior: TLobby.cpp lays out the vtable and the destructor by hand, so the class's methods are
// also declared by their linker names for the table.
#ifdef __MWERKS__
extern "C" {
void *__dt__8TDialCutFv(void *object, s16 dtor_flags);
void run_task__8TDialCutFv();
void render__8TDialCutFv();
}
#endif

#endif

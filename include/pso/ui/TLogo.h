#ifndef PSO_UI_TLOGO_H
#define PSO_UI_TLOGO_H
#include "pso/system/task/TObject.h"
#include "types.h"

class TAdADXlogo;
class TAdSEGAlogo;
class TAdSoniclogo;
struct TAdTrialModemChkGC;
struct TAdVIConfigGC;

// TLogo::state. The modem check that LOGO_SEQUENCE_CHECK_MODEM_UNUSED starts (LOGO_SEQUENCE_TRIAL_MODEM_CHECK)
// has no case in run_task.
enum logo_sequence_state_id {
    LOGO_SEQUENCE_CHECK_VIDEO_MODE = 0, // check_progressive_ready
    LOGO_SEQUENCE_VI_CONFIG = 1,        // waits for the TAdVIConfigGC answer
    LOGO_SEQUENCE_CHECK_MODEM_UNUSED = 2,
    LOGO_SEQUENCE_TRIAL_MODEM_CHECK = 3, // TAdTrialModemChkGC
    LOGO_SEQUENCE_SEGA_LOGO = 4,
    LOGO_SEQUENCE_SONIC_LOGO = 5,
    LOGO_SEQUENCE_ADX_LOGO = 6,
    LOGO_SEQUENCE_EXIT = 7, // requests the next main phase
};

// Boot logo sequence: video-mode check, modem check, then the SEGA, Sonic Team and ADX logos.
class TLogo : public TObject {
public:
    static int exit_requested_flag;
    TLogo(TObject *parent);
    // render is declared first: it is the class's key function, so the vtable is emitted
    // with it (ahead of run_task's switch table), as in the original data.
    virtual void render();
    virtual ~TLogo();
    virtual void run_task();

public:
    static void request_exit(TObject *fade);
    static s32 check_progressive_ready();
    static void run_frame();
    static void init_logo_scene();
    static void exit_logo_scene();

    u8 pad_1C[4];
    u32 state;
    TAdVIConfigGC *vi_config;
    TAdTrialModemChkGC *modem_check;
    TAdSEGAlogo *sega_logo;
    TAdSoniclogo *sonic_logo;
    TAdADXlogo *adx_logo;
};

LAYOUT_ASSERT(TLogoExtent, sizeof(TLogo) == 0x38);

int is_adx_logo_done(TAdADXlogo *logo);
int is_logo_clear_flag_set(void);

#endif

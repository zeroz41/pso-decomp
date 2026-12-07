#ifndef PSO_UI_FRONTEND_LOGOSTATE_H
#define PSO_UI_FRONTEND_LOGOSTATE_H

// The run_task states of the ADX, SEGA and Sonic Team logos (TAdADXlogo, TAdSEGAlogo, TAdSoniclogo): the fade-in
// callback moves to LOGO_STATE_SHOW, which waits 60 frames and starts the fade-out.
enum logo_state {
    LOGO_STATE_FADE_IN = 0,
    LOGO_STATE_SHOW = 1,
    LOGO_STATE_FADE_OUT = 2,
};

#endif

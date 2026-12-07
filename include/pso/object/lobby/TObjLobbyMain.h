#ifndef PSO_OBJECT_LOBBY_TOBJLOBBYMAIN_H
#define PSO_OBJECT_LOBBY_TOBJLOBBYMAIN_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

class TParticleCtrl;
struct BmlResource;
struct GinjaModel;
struct NJS_CNK_MODEL;

// The lobby's centre piece: one model per event theme (the set data picks the
// one shown with no event), faded out and back in when the theme changes,
// with two bubble emitters for the fish tank and the computer screens'
// scrolling UVs.
struct TObjLobbyMain : public TObjMapObject {
    // The fade states, named after the handlers run_task calls for them.
    enum fade_state_id {
        FADE_STATE_FADE_OUT = 0, // update_fade
        FADE_STATE_FADE_IN = 1,  // update_fade_in
        FADE_STATE_SHOWN = 2,    // check_event_theme
    };

    TObjLobbyMain(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjLobbyMain();
    void demo_step();
    void resolve_theme_index();
    void set_mode_index_from_state();
    void update_emitter_positions();
    void update_particles();
    void update_computer_machines();
    void advance_motion_frame();
    void update_fade_in();
    void update_fade();
    void check_event_theme();
    s32 fade_state;      // fade_state_id
    s32 event_theme;     // the theme resolve_theme_index last read
    s16 model_index;     // the model (and motion) shown
    s16 set_model_index; // the model the set data picks with no event
    f32 fade_scale;      // 0..1, the xz scale it fades out and in with
    TParticleCtrl *emitter0;
    TParticleCtrl *emitter1;
    virtual void render();
    virtual void run_task();
    static TObjBase *create(ObjectSetData *set_data);
    static void free_resources();
    static void load_resources();

    static BmlResource *model_resource;
    static NJS_TEXLIST *lobby_texlist; // the lobby's shared texture list
    // The two computer-screen meshes whose UVs scroll once per frame.
    static GinjaModel *computer_screen_model;
    static GinjaModel *computer_screen_model_b;
    static s32 computer_last_frame_tick;
};

LAYOUT_ASSERT(TObjLobbyMain_size, sizeof(TObjLobbyMain) == 0xE0);
#endif

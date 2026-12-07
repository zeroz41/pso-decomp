#ifndef PSO_OBJECT_LOBBY_TOBJBUTTERFLYLOBBY_H
#define PSO_OBJECT_LOBBY_TOBJBUTTERFLYLOBBY_H

#include <stddef.h>
#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct NJS_TEXLIST;
struct ObjectSetData;

struct TObjButterflyLobby : public TObjBase {
    enum flight_state_id {
        FLIGHT_STATE_HOVER = 0,
        FLIGHT_STATE_DRIFT = 1,
        FLIGHT_STATE_TURN = 2,
    };

    TObjButterflyLobby(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjButterflyLobby();
    // lobby_theme_fade_state: hidden while a lobby event runs.
    s32 appear_state;
    f32 appear_scale;
    Vec hover_origin; // its start position; y is the height it bobs around
    Vec velocity;
    f32 animation_frame;
    f32 animation_speed;
    f32 lift; // vertical push toward the bobbing height
    s16 state_timer;
    s16 bob_phase;
    u8 flight_state; // flight_state_id
    u8 rising;
    u8 turn_dir;
    NJS_OBJECT *lobby_model;
    NJS_TEXLIST *model_textures;
    void init_params();
    void draw_butterfly();
    virtual void render();
    void update_fade();
    virtual void run_task();
    static void destroy_instance();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjButterflyLobby_hover_origin, offsetof(TObjButterflyLobby, hover_origin) == 0x98);
LAYOUT_ASSERT(TObjButterflyLobby_turn_dir, offsetof(TObjButterflyLobby, turn_dir) == 0xC2);
LAYOUT_ASSERT(TObjButterflyLobby_size, sizeof(TObjButterflyLobby) == 0xCC);

void load_lobby_butterfly_bml_resource(void);

#endif

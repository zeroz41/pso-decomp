#ifndef PSO_BOSS_DEROLLE_TBOSS2BREAKPARTS_BASE_H
#define PSO_BOSS_DEROLLE_TBOSS2BREAKPARTS_BASE_H

#include "types.h"
#include <dolphin/mtx.h>
#include "dolphin/mtx/GeoTypes.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/derolle/TBoss2DeRolLe_Define.h"

class TBreakUpMdlInfo;

// One flying piece of the De Rol Le breakup effects (TBoss2BreakParts_Mask, TBoss2BreakParts_Shell).
// TBoss2BreakParts_Base::move_piece moves it; a falling piece drops (vel.y -= 0.2) with its angles spinning.
struct BreakupPiece {
    // Values of state.
    enum state_id {
        STATE_FALLING = 0,
        STATE_SINKING = 1,
        STATE_FADING = 2,
        STATE_DONE = 3,
    };

    Vec pos;
    Vec vel;
    s32 ang_x;
    s32 spin; // added to ang_x, twice to ang_z, each frame
    s32 ang_z;
    f32 alpha;
    state_id state;
};

class TBoss2BreakParts_Base : public TObject, public TBoss2DeRolLe_Define {
public:
    TBoss2BreakParts_Base(TObject *parent);
    virtual ~TBoss2BreakParts_Base();
    // Returns 1 on the frame the piece misses the platform and starts sinking.
    static s32 move_piece(BreakupPiece *piece);
    // Scales the first n piece positions of model by boss2_model_scale.
    static void scale_piece_positions(TBreakUpMdlInfo *model, s32 n);
    // Scales the first n piece velocities of model by 1.1 in x and z and flattens y.
    static void spread_piece_velocities(TBreakUpMdlInfo *model, s32 n);
    s32 m_frames; // the subclasses' run_task destroy the effect after 160 frames
};

// The 28 pieces TBoss2DeRolLe::run_task spawns from body_breakup_model.
class TBoss2BreakParts_Mask : public TBoss2BreakParts_Base {
public:
    TBoss2BreakParts_Mask(TObject *parent, const f32 (*matrix)[4]);
    virtual ~TBoss2BreakParts_Mask();
    virtual void render();
    virtual void run_task();
    static void create_model();
    static void free_model();
    BreakupPiece m_pieces[28];
    const f32 (*m_matrix)[4]; // concatenated before each piece is drawn
    Vec m_origin;             // m_matrix applied to the origin
};

LAYOUT_ASSERT(TBoss2BreakParts_Mask_size, sizeof(TBoss2BreakParts_Mask) == 0x500);

// The 19 pieces TBoss2Joint spawns from joint_breakup_model.
class TBoss2BreakParts_Shell : public TBoss2BreakParts_Base {
public:
    TBoss2BreakParts_Shell(TObject *parent, const Vec *pos);
    virtual ~TBoss2BreakParts_Shell();
    virtual void run_task();
    virtual void render();
    static void create_model();
    static void free_model();
    BreakupPiece m_pieces[19];
};

LAYOUT_ASSERT(TBoss2BreakParts_Shell_size, sizeof(TBoss2BreakParts_Shell) == 0x364);

// Breakup debris that misses the platform starts sinking below this height.
extern const f32 boss2_water_level;
extern const f32 boss2_tunnel_splash_y;
extern const f32 boss2_model_scale;
// Debris bounces and photon bullets hit inside [boss2_platform_min, boss2_platform_max].
extern const f32 boss2_platform_max;
extern const f32 boss2_platform_min;
extern const f32 boss2_platform_max_z;
extern const f32 boss2_platform_min_z;
// Breakup debris lands on the platform below this height.
extern const f32 breakup_floor_height;

#endif

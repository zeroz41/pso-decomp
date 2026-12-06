#ifndef PSO_EFFECT_PHOTON_TPHOTONMAGICSQUARE_H
#define PSO_EFFECT_PHOTON_TPHOTONMAGICSQUARE_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/NinjaTypes.h"

struct NJS_MOTION;

// TPhotonMagicSquare::state: it fades out once age passes duration.
enum TPhotonMagicSquare_state {
    PHOTON_MAGIC_SQUARE_GROW_IN,
    PHOTON_MAGIC_SQUARE_FADE_OUT,
};

// The magic circle drawn under a photon blast: model 2 of the shared photon
// blast resource, played through its motion while it grows in and fades out.
struct TPhotonMagicSquare : public TObjBase {
    TPhotonMagicSquare(TObject *parent, s32 palette_index, const Vec *pos, s32 duration, f32 fade_rate);
    TPhotonMagicSquare(TObject *parent, s32 palette_index, const Vec *pos, s32 duration);
    TPhotonMagicSquare(TObject *parent, s32 palette_index, u16 owner_id);
    virtual ~TPhotonMagicSquare();
    virtual void render();
    virtual void run_task();

    NJS_MOTION *motion;
    f32 last_frame;
    f32 frame_step;
    f32 frame;
    NJS_ARGB color;
    u32 age;          // frames since it appeared
    u32 state;        // TPhotonMagicSquare_state
    Vec pos;          // where it is drawn
    u32 duration;     // frames before it starts to fade
    f32 fade_rate;    // scale and alpha change per frame
    u32 flash_period; // every this many frames it draws grey

    static NJS_ARGB color_palette[6];
};

LAYOUT_ASSERT(TPhotonMagicSquare_color_offset, offsetof(TPhotonMagicSquare, color) == 0xA0);
LAYOUT_ASSERT(TPhotonMagicSquare_origin_offset, offsetof(TPhotonMagicSquare, pos) == 0xB8);
LAYOUT_ASSERT(TPhotonMagicSquare_size, sizeof(TPhotonMagicSquare) == 0xD0);

void destroy_magic_square_photon_blast_model(void);
void create_magic_square_photon_blast_model(void);
#endif

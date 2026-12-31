#ifndef PSO_BOSS_GALGRYPHON_TBOSS5GRYPHONLIGHTNINGEFF_H
#define PSO_BOSS_GALGRYPHON_TBOSS5GRYPHONLIGHTNINGEFF_H

#include "pso/technique/TTecZondeEff.h"
#include "pso/ui/window/WindowVertexBufferAbi.h"
#include "pso/boss/galgryphon/TBoss5GryphonLightning.h"
#include "types.h"

class TBoss5GryphonLightningEff : public TTecZondeEff {
public:
    TBoss5GryphonLightningEff(TObject *parent, CurvePathPoint *segments, int segment_count, f32 from, f32 to,
                              f32 scale);
    virtual ~TBoss5GryphonLightningEff();
    void set_two_sided();
    virtual void run_task();
    virtual void render();

public:
    // The strip holds two vertices per bolt point, upper and lower: build_lightning_strip fills the positions, this
    // the texture coordinates.
    s32 calc_segment_uvs(NJS_TEXTURE_VTX *strip);
    // The f512_inazuma.gvm bolt textures: load_boss5_gryphon_resources loads them, TBoss5Gryphon::cleanup frees them.
    static void load_texture();
    static void release_texture();

    u8 two_sided; // render draws the strip a second time with its sides swapped
};

#endif

#ifndef PSO_OBJECT_TSCENEAMBIENTLIGHT_H
#define PSO_OBJECT_TSCENEAMBIENTLIGHT_H
#include "types.h"
#include "pso/object/TSceneLight.h"

class TLightCnkSimpleMulti : public TLight {
public:
    TLightCnkSimpleMulti(TObject *parent);
    virtual void render();
    virtual ~TLightCnkSimpleMulti();
    void update_stub();
    void submit_scene_ambient_color();
    void init_stub();
};

LAYOUT_ASSERT(TLightCnkSimpleMulti_size, sizeof(TLightCnkSimpleMulti) == 0x1C);

#endif

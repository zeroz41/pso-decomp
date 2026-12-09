#ifndef PSO_OBJECT_CITY_TOBJCITY_SEASON_VALENTINEHEART_H
#define PSO_OBJECT_CITY_TOBJCITY_SEASON_VALENTINEHEART_H

#include "types.h"
#include "pso/object/city/TObjCity_Season_Base.h"

class TParticleCtrl;

struct TObjCity_Season_ValentineHeart : public TObjCity_Season_Base {
    static const char *class_name;
    TObjCity_Season_ValentineHeart(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjCity_Season_ValentineHeart();
    virtual void render();
    virtual void run_task();

    // Particle emitter created at the decoration (create_particle_emitter id
    // 0x90) and queued for destruction by the destructor (name inferred).
    TParticleCtrl *emitter;
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjCity_Season_ValentineHeart_size, sizeof(TObjCity_Season_ValentineHeart) == 0xB8);
#endif

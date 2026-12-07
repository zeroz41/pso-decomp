#ifndef PSO_OBJECT_DOOR_TODOORFOURLIGHTSEABEDU_H
#define PSO_OBJECT_DOOR_TODOORFOURLIGHTSEABEDU_H

#include "types.h"
#include "pso/object/door/TODoorFourLightBase.h"

struct TODoorFourLightSeabedU : public TODoorFourLightBase {
    TODoorFourLightSeabedU(TObject *parent, ObjectSetData *set_data);
    virtual ~TODoorFourLightSeabedU();
    static TObjBase *create(ObjectSetData *set_data);
    virtual NJS_TEXLIST *get_unlit_textures();
    virtual NJS_TEXLIST *get_lit_textures();
};

LAYOUT_ASSERT(TODoorFourLightSeabedU_size, sizeof(TODoorFourLightSeabedU) == 0xFC);

#endif

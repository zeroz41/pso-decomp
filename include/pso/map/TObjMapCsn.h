#ifndef PSO_MAP_TOBJMAPCSN_H
#define PSO_MAP_TOBJMAPCSN_H

#include "types.h"
#include "pso/map/MapCollisionSetup.h"
#include "pso/map/CsnGeometry.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/vector.h"

class TMapCsnCtrl;

// object set data passed (as an address) to TObjMapCsn::create
struct MapCsnSetData {
    u8 pad_0[0xC];
    Vec position;
    s32 rotation_x;
    s32 rotation_y;
    s32 rotation_z;
    Vec scale;
    s32 params[2];
};

struct TObjMapCsn : public TObjColli {
    TObjMapCsn(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjMapCsn();
    CsnGroup collision_group;
    CsnModel collision_model;
    CsnFace collision_faces[8];
    Vec collision_vertices[8];
    virtual void render();
    void update_state();
    s32 build_box_triangles();
    static TObjBase *create(ObjectSetData *set_data);
    static TMapCsnCtrl *get_collision_controller();
    // Defined by TMapCsnCtrl.cpp, whose .sdata and .rodata it opens.
    static const char *class_name;
};

LAYOUT_ASSERT(TObjMapCsnGroupOffset, offsetof(TObjMapCsn, collision_group) == 0xAC);
LAYOUT_ASSERT(TObjMapCsnModelOffset, offsetof(TObjMapCsn, collision_model) == 0xC4);
LAYOUT_ASSERT(TObjMapCsnFacesOffset, offsetof(TObjMapCsn, collision_faces) == 0xD4);
LAYOUT_ASSERT(TObjMapCsnVerticesOffset, offsetof(TObjMapCsn, collision_vertices) == 0x1F4);

LAYOUT_ASSERT(TObjMapCsn_size, sizeof(TObjMapCsn) == 0x254);

inline TMapCsnCtrl *TObjMapCsn::get_collision_controller() {
    return map_csn_ctrl_instance;
}

#endif

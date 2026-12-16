#ifndef PSO_OBJECT_TOBJPATHEBI_H
#define PSO_OBJECT_TOBJPATHEBI_H
#include "types.h"
#include "pso/object/lobby/TObjPathObj.h"

struct NJS_OBJECT;
struct NJS_MOTION;

class TObjPathEbi : public TObjPathObj {
public:
    TObjPathEbi(TObject *parent, ObjectSetData *set_data);
    static TObjBase *create(ObjectSetData *set_data);
    static void load_static_resource();
    static void destroy_instance();
    virtual ~TObjPathEbi();
    s32 initialize_path();
    s32 update_path_follow_rotation(const EbiPathProfile *profile, f32 frame);
    virtual void update();
    virtual void draw();
    NJS_OBJECT *model;
    NJS_MOTION *motion; // the model's own motion
    NJS_MOTION *path;   // the path motion of the profile
    f32 path_frame;
    f32 motion_frame;
    Vec path_position; // the path's root node at path_frame, from position
    s32 path_yaw;
    s32 path_pitch;
    s32 path_roll; // banks into turns, up to 45 degrees
    s32 roll_speed;
    s32 profile; // index into the path profiles, set_params[0] clamped
};

LAYOUT_ASSERT(TObjPathEbi_size, sizeof(TObjPathEbi) == 0xCC);

#endif

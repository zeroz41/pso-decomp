#ifndef PSO_ENEMY_GYARANZO_TOBJENEGYARANZOMINE_H
#define PSO_ENEMY_GYARANZO_TOBJENEGYARANZOMINE_H
#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct NJS_OBJECT;

enum TObjEneGyaranzoMine_state {
    GYARANZO_MINE_STATE_FALLING = 0,
    GYARANZO_MINE_STATE_ROLLING = 1,
    GYARANZO_MINE_STATE_STOPPED = 2,
};

class TObjEneGyaranzoMine : public TObjCollidable {
public:
    // TObjEneGyaranzo::spawn_missile's mine (me4_y_mine.nj): owner's room and id, launch
    // position, yaw and turn rate.
    TObjEneGyaranzoMine(TObjBase *owner, Vec *pos, s32 angle, s32 spin);
    virtual ~TObjEneGyaranzoMine();
    // Hits every hittable character but the owner, then goes off.
    void explode();
    // Falls onto the ground below (height above it); ground receives the ground point.
    void update_ground_fall(Vec *ground, f32 height);
    virtual void render();
    virtual void run_task();
    Vec velocity;
    s32 pad_B8;
    s32 yaw;
    s32 pitch; // tips from -90 degrees up to 0 while it falls
    NJS_OBJECT *mine_model;
    NJS_TEXLIST *mine_textures;
    TObjEneGyaranzoMine_state state;
    s32 timer;         // goes off at 150 frames
    f32 roll_distance; // stops rolling at 50
    u16 owner_id;      // get_entity_id of the owner, find_entity_by_id'd on impact
    u8 pad_DA[0x2];
    s32 spin;           // added to yaw when it lands
    Vec probe_position; // 5 above the position, where the wall test starts
    s32 arm_delay;      // frames before collisions set it off
};

LAYOUT_ASSERT(TObjEneGyaranzoMine_size, sizeof(TObjEneGyaranzoMine) == 0xF0);

#endif

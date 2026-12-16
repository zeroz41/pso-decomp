#ifndef PSO_ENEMY_ENEMYMOVEMENT_H
#define PSO_ENEMY_ENEMYMOVEMENT_H

#include "types.h"

struct Vec;
struct TObjEnemy;
class TObjAction;

extern "C" {
f32 enemy_move_toward(TObjEnemy *enemy, s32 turn_speed, Vec dest, s32 flags, f32 speed);
f32 enemy_pursue_point(TObjEnemy *enemy, s32 turn_speed, Vec point, f32 speed, f32 step);
}

#endif

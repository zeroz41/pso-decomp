#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixOps.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/barbaray/TObjBoss7Tunnel.h"
#include "pso/effect/particle/TParticleBehaiv.h"

// Barba Ray's twin of TObjBoss2Tunnel_ParticleParent.cpp: the parent the tunnel's particles are handed
// over to, created by create_parent_object.
TObject *TObjBoss7Tunnel::particle_parent;

void TObjBoss7Tunnel::create_parent_object() {
    particle_parent = new TObject(tl_07);
}

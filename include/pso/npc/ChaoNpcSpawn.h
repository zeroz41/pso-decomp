#ifndef PSO_NPC_CHAONPCSPAWN_H
#define PSO_NPC_CHAONPCSPAWN_H

#include "types.h"

struct BmlResource;

void load_and_spawn_chao_npc(void);
void free_chao_npc_resource(void);
extern BmlResource *chao_npc_instance_handle;

#endif

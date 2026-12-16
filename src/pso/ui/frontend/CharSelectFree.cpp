#include "pso/system/memory.h"
#include "pso/system/BmlResource.h"
#include "pso/boss/dragon/TObjBoss1Common.h"
#include "pso/boss/dragon/TObjBoss1Crater.h"
#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/render/GinjaTexture.h"

void TObjBoss1Common::free_resources() {
    if (texture_list != NULL) {
        release_texture_list(texture_list);
        safe_free(texture_list);
        texture_list = NULL;
    }
    delete model_archive;
    model_archive = 0;
}

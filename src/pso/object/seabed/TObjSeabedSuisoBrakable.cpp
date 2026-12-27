#include "pso/system/memory.h"
#include "pso/system/BmlAccessors.h"
#include "pso/render/GinjaTexture.h"
// The seabed tanks' shared resources: the archive and texture loader, the
// scrolled-texture and model-node tables TObjSeabedSuiso_CH and
// TObjSeabedSuisoBrakable read.
#include "types.h"
#include "pso/object/seabed/TObjSuisoChip.h"
#include "pso/object/seabed/TObjSeabedSuisoBrakable.h"
#include "pso/object/seabed/TObjSeabedSuiso_CH.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/NinjaTypes.h"
#include "pso/map/FloorArea.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/GinjaUvScroll.h"
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/vector.h"
#include "pso/render/NinjaUtil.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include "ArrayCount.h"

s32 TObjSeabedSuisoBrakable::texture_entries[5];
NJS_OBJECT *TObjSeabedSuisoBrakable::model12_nodes[3];
NJS_OBJECT *TObjSeabedSuisoBrakable::model13_nodes[3];

void TObjSeabedSuisoBrakable::run_demo_task() {}

NJS_OBJECT *TObjSeabedSuisoBrakable::get_model13_node(int index) {
    return model13_nodes[index];
}

NJS_OBJECT *TObjSeabedSuisoBrakable::get_model12_node(int index) {
    return model12_nodes[index];
}

s32 TObjSeabedSuisoBrakable::get_texture_entry(int index) {
    return texture_entries[index];
}

void TObjSeabedSuisoBrakable::load_resources() {
    s32 i;
    void *loaded;
    NJS_OBJECT *model;

    switch (get_current_floor_area()) {
    case AREA_SEABED_LOWER: {
        loaded = new BmlResource(1, &bm_obj_seabed_suiso_2_resource_descriptor, 0, 0, NULL);
        bml_resource = static_cast<BmlResource *>(loaded);
        if ((texture_list = LoadPvmFileTls("obj_seabed_suiso_2.GVM")) != NULL) {
            SeabedSuisoTextureNames names = seabed_suiso_2_texture_names;
            for (i = 0; i < ARRAY_COUNT(texture_entries); i++) {
                texture_entries[i] = find_texture_entry_by_name(texture_list, names.name[i]);
            }
        }
        break;
    }
    case AREA_SEABED_UPPER:
    default: {
        loaded = new BmlResource(1, &bm_obj_seabed_suiso_resource_descriptor, 0, 0, NULL);
        bml_resource = static_cast<BmlResource *>(loaded);
        if ((texture_list = LoadPvmFileTls("obj_seabed_suiso.GVM")) != NULL) {
            SeabedSuisoTextureNames names = seabed_suiso_texture_names;
            for (i = 0; i < ARRAY_COUNT(texture_entries); i++) {
                texture_entries[i] = find_texture_entry_by_name(texture_list, names.name[i]);
            }
        }
        break;
    }
    }
    if ((model = get_bml_model(bml_resource, 12)) != NULL) {
        model12_nodes[0] = find_object_node(model, 1);
        model12_nodes[1] = find_object_node(model, 2);
        model12_nodes[2] = find_object_node(model, 4);
    }
    if ((loaded = get_bml_model(bml_resource, 13)) != NULL) {
        model13_nodes[0] = find_object_node(static_cast<NJS_OBJECT *>(loaded), 1);
        model13_nodes[1] = find_object_node(static_cast<NJS_OBJECT *>(loaded), 2);
        model13_nodes[2] = find_object_node(static_cast<NJS_OBJECT *>(loaded), 3);
        for (i = 0; i < ARRAY_COUNT(model13_nodes); i++) {
            if (model13_nodes[i] != NULL) {
                model13_nodes[i]->evalflags |= 0x100000;
            }
        }
    }
}

void TObjSeabedSuisoBrakable::free_static_resources() {
    if (texture_list != NULL) {
        release_texture_list(texture_list);
        safe_free(texture_list);
        texture_list = NULL;
    }
    if (bml_resource != NULL) {
        delete bml_resource;
        bml_resource = NULL;
    }
}

NJS_OBJECT *TObjSeabedSuisoBrakable::get_model(int index) {
    if (bml_resource != NULL) {
        return get_bml_model(bml_resource, index);
    }
    return NULL;
}

NJS_TEXLIST *TObjSeabedSuisoBrakable::get_texlist(int index) {
    return texture_list;
}

NJS_MOTION *TObjSeabedSuisoBrakable::get_bml_motion_by_index(s32 index) {
    if (bml_resource != NULL) {
        return get_bml_motion(bml_resource, index);
    }
    return NULL;
}

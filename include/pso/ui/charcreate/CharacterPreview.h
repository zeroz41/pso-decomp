#ifndef PSO_UI_CHARCREATE_CHARACTERPREVIEW_H
#define PSO_UI_CHARCREATE_CHARACTERPREVIEW_H

#include "types.h"
#include <stddef.h>
#include <ginja/GinjaMaterialState.h>
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/ui/charcreate/CharacterCreationTextureCache.h"

class TObject;
class TChCrLoadReq;

// The models and textures of one character appearance, loaded through a
// TChCrLoadReq for the character select screens.
class CharacterPreview {
public:
    CharacterPreview(TObject *parent, const disp_data_part2 *visual, s32 load_slot);
    ~CharacterPreview();
    // Nonzero once no part is still pending (completion_flags all clear).
    int is_unloaded();

    NJS_OBJECT *get_hair_model() {
        return part_models[0];
    }

    NJS_TEXLIST *get_chara_making_data() {
        return &head_textures.list;
    }

    NJS_OBJECT *get_head_model() {
        return part_models[1];
    }

    NJS_OBJECT *get_attachment_model() {
        return part_models[2];
    }

    NJS_TEXLIST *get_status_data() {
        return &other_textures.list;
    }

    NJS_OBJECT *get_body_model() {
        return body_model;
    }

    NJS_TEXLIST *get_status_sub() {
        return &body_textures.list;
    }

    TChCrLoadReq *request;
    disp_data_part2 appearance;
    CharacterTextureLoadSet head_textures;
    CharacterTextureLoadSet other_textures;
    CharacterTextureLoadSet body_textures;
    NJS_OBJECT *part_models[3]; // hair, head, attachment (TChCrLoadReq fills them)
    NJS_OBJECT *body_model;
    s32 completion_flags;
};

LAYOUT_ASSERT(CharacterPreview_head_textures, offsetof(CharacterPreview, head_textures) == 0x54);
LAYOUT_ASSERT(CharacterPreview_body_model, offsetof(CharacterPreview, body_model) == 0x4A4);
LAYOUT_ASSERT(CharacterPreview_size, sizeof(CharacterPreview) == 0x4AC);

#endif

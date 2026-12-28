#ifndef PSO_UI_CHARCREATE_TCMCHARACTER_H
#define PSO_UI_CHARCREATE_TCMCHARACTER_H
#include "pso/object/base/TObjMotion.h"
#include <stddef.h>
#include "types.h"
#include "pso/ui/charcreate/CharacterAppearance.h"

struct BmlResource;

struct CreationModelPart {
    u32 present;
    NJS_OBJECT *model;
};

extern CreationModelPart creation_hair_model_parts[10];
extern CreationModelPart creation_cap_model_parts[10];
extern CreationModelPart creation_head_model_parts[5];
extern u32 creation_models_ready;
extern NJS_OBJECT *chara_select_hair_node_a;
extern NJS_OBJECT *chara_select_hair_node_b;
extern NJS_OBJECT *chara_select_head_node;
extern BmlResource *chara_select_preview_resource;

class TCMCharacter;
// The character creation figure, while one exists.
extern TCMCharacter *creation_figure_object;
// Its turn about Y.
extern u32 creation_figure_rotation_y;

inline void reset_character_creation_figure_rotation(void) {
    creation_figure_rotation_y = 0;
}

// 1 once the figure is drawn, 0 while its resources are loading.
extern int char_creation_figure_draw_flag;

// What scan_creation_resources found in the texture cache for the character being made.
enum creation_resource_ready_state_id {
    CREATION_RESOURCES_LOADING = 0,          // no complete entry, and none from before
    CREATION_RESOURCES_LOADING_PREVIOUS = 1, // no complete entry yet; the entry found before stays current
    CREATION_RESOURCES_READY = 2,            // a complete entry: now the current one
};

extern creation_resource_ready_state_id creation_resource_ready_state;
int get_char_creation_figure_draw_flag(void);

// The motions of the character creation figure (request_creation_motion): TObjCMMainMenu picks them by how long
// the pad has been idle. The figure's action is the motion times three plus creation_motion_group.
enum creation_motion_id {
    CREATION_MOTION_DEFAULT,    // after any stick or direction input
    CREATION_MOTION_IDLE_SHORT, // after 900 idle frames
    CREATION_MOTION_IDLE_LONG,  // after 1350 idle frames
};

// Plays creation motion `motion` on the figure.
void request_creation_motion(creation_motion_id motion);

class TCMCharacter : public TObjMotion {
public:
    static const char *name;
    TCMCharacter(TObject *parent);
    virtual ~TCMCharacter();
    virtual void run_task();
    virtual void render();
    void free_shape_rel();
    void draw_player_model();
    void draw_creation_figure();
    void apply_character_appearance();
    void update_chara_preview();
    void reset_model_parts();
    s32 bind_model_parts(NJS_OBJECT **selected, const char **names, CreationModelPart *parts, s32 part,
                         s32 model_index);
    void load_model_parts();
    // Clears the hair, cap and head part tables, then binds the parts again.
    void update_pair();
    static void init_entry_tables();
    void load_creation_shape_rel();

    // The class's shape file loads into a buffer of SHAPE_REL_BUFFER_SIZE bytes; a larger one is not used.
    enum ShapeRelBufferSize { SHAPE_REL_BUFFER_SIZE = 0x44000 };

    void *shape_rel;
    s32 shape_rel_size;
    s32 shape_rel_ready;
    u32 pad_108;
};

LAYOUT_ASSERT(TCMCharacterSize, sizeof(TCMCharacter) == 0x10C);
LAYOUT_ASSERT(CreationShapeRelOffset, offsetof(TCMCharacter, shape_rel) == 0xFC);
LAYOUT_ASSERT(CreationShapeRelSizeOffset, offsetof(TCMCharacter, shape_rel_size) == 0x100);
LAYOUT_ASSERT(CreationShapeReadyOffset, offsetof(TCMCharacter, shape_rel_ready) == 0x104);
// Blends the character-creation proportion morph shapes for one point.
void blend_creation_proportion_shapes(f32 *point);
void prefetch_creation_textures(s32 part);

struct CharacterAppearanceFields;
struct NJS_OBJECT;

struct CharacterPreviewModels {
    CharacterAppearanceFields *appearance;
    NJS_OBJECT *head;
    NJS_OBJECT *body;
    s32 sample_indices[3];
    NJS_OBJECT *head_samples[3];
    NJS_OBJECT *body_samples[3];
};

LAYOUT_ASSERT(CharacterPreviewModels_size, sizeof(CharacterPreviewModels) == 0x30);
LAYOUT_ASSERT(CharacterPreviewModels_head_offset, offsetof(CharacterPreviewModels, head) == 0x4);
LAYOUT_ASSERT(CharacterPreviewModels_indices_offset, offsetof(CharacterPreviewModels, sample_indices) == 0xC);
LAYOUT_ASSERT(CharacterPreviewModels_head_samples_offset, offsetof(CharacterPreviewModels, head_samples) == 0x18);
LAYOUT_ASSERT(CharacterPreviewModels_body_samples_offset, offsetof(CharacterPreviewModels, body_samples) == 0x24);

void bind_character_preview_models(const CharacterPreviewModels *models);
void get_sorted_character_proportion_samples(f32 *point, s32 *samples);

// The model node tables make_node_flag_table fills for the shown model and for each shape sample.
struct CreationHeadModelStates {
    NodeFlagEntry nodes[5];
};

struct CreationBodyModelStates {
    NodeFlagEntry nodes[65];
};

LAYOUT_ASSERT(CreationHeadModelStates_size, sizeof(CreationHeadModelStates) == 0x28);
LAYOUT_ASSERT(CreationBodyModelStates_size, sizeof(CreationBodyModelStates) == 0x208);

struct CreationShapePoint {
    f32 width, height;
};

struct CreationShapeTriangle {
    s32 sample[3];
};

struct CreationShapeBlend {
    s32 region;
    f32 weights[3];
    NodeFlagEntry *destination, *sources[3];
};

void reset_creation_body_shapes();
void reset_creation_head_shapes();

extern CreationHeadModelStates creation_head_shape_destination;
extern CreationHeadModelStates creation_head_shape_samples[7];
extern CreationBodyModelStates creation_body_shape_destination;
extern CreationBodyModelStates creation_body_shape_samples[7];
extern CreationShapeBlend creation_shape_blend;

s32 is_char_select_active();

void *relocate_data_block_pointers(void *data, u32 size);
// The motion group of the character being made. Its callers pass the character; the group is read from
// creation_player_character.
s32 creation_motion_group(CharacterAppearanceFields *character);

#endif

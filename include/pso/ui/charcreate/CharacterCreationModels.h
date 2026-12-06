#ifndef PSO_UI_CHARCREATE_CHARACTERCREATIONMODELS_H
#define PSO_UI_CHARCREATE_CHARACTERCREATIONMODELS_H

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
extern CharacterAppearanceFields *creation_player_character;

class TCMCharacter;
// The character creation figure, while one exists.
extern TCMCharacter *creation_figure_object;
// Its turn about Y.
extern u32 creation_figure_rotation_y;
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

#endif

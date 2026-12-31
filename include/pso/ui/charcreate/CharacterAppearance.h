#ifndef PSO_UI_CHARCREATE_CHARACTERAPPEARANCE_H
#define PSO_UI_CHARCREATE_CHARACTERAPPEARANCE_H
#include "types.h"
#include <stddef.h>
#include "pso/player/TPlyDispData.h"

struct NJS_OBJECT;

// One of the appearance choices of character creation: the index of its field counted from
// disp_data_part2::appearance_data and of its number of choices in CharacterClassAppearance::counts.
// The kind of a creation main menu row and of the TObjCMAssignMenu it opens.
enum cm_appearance_kind_id {
    CM_APPEARANCE_KIND_NONE = -1, // a menu row that sets no appearance field
    CM_APPEARANCE_KIND_COSTUME = 0,
    CM_APPEARANCE_KIND_SKIN = 1,
    CM_APPEARANCE_KIND_FACE = 2,
    CM_APPEARANCE_KIND_HEAD = 3,
    CM_APPEARANCE_KIND_HAIR = 4,
};

f32 calc_character_height(disp_data_part2 *appearance);

// The appearance may come from a live record or a serialized player save.
s32 character_display_index(disp_data_part2 *appearance);
void draw_colored_hair(f32 alpha, NJS_OBJECT *model, disp_data_part2 *appearance, s32 specialColor);
void bind_head_shape_nodes(disp_data_part2 *appearance, NJS_OBJECT *model);
void bind_body_shape_nodes(disp_data_part2 *appearance, NJS_OBJECT *model);
#endif

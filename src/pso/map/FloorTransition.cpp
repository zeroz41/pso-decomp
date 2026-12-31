#include "types.h"
#include "pso/map/FloorTransition.h"
#include "pso/map/Episode.h"
#include "pso/object/TObjChallenge4PRetry.h"
#include "pso/network/TLobby.h"
#include "pso/map/FloorArea.h"
#include "pso/map/FloorMapSelection.h"
#include <stddef.h>
#include "pso/system/scene/TScene.h"
#include <ginja/TextureState.h>
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/ScreenQuadDraw.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/system/NinjaTypes.h"
#include "pso/map/area/AreaScene.h"
#include "pso/object/base/TObjAction.h"
#include <ginja/MatrixStack.h>
#include "pso/map/area/Delo2Scene.h"
#include "pso/map/area/Dragon2Scene.h"
#include "pso/map/area/JungleScene.h"
#include "pso/map/area/SeabedScene.h"

AreaInitializer area_initializer_dispatch_table[] = {
    { "CITY", init_city_area, cleanup_city_area },
    { "FOREST01", init_forest1_area, cleanup_forest1_area },
    { "FOREST02", init_forest2_area, cleanup_forest2_area },
    { "CAVE01", init_cave1_area, cleanup_cave1_area },
    { "CAVE02", init_cave2_area, cleanup_cave2_area },
    { "CAVE03", init_cave3_area, cleanup_cave3_area },
    { "MACHINE01", init_machine1_area, cleanup_machine1_area },
    { "MACHINE02", init_machine2_area, cleanup_machine2_area },
    { "ANCIENT01", init_ancient1_area, cleanup_ancient1_area },
    { "ANCIENT02", init_ancient2_area, cleanup_ancient2_area },
    { "ANCIENT03", init_ancient3_area, cleanup_ancient3_area },
    { "BOSS01", init_dragon_area_scene, cleanup_dragon_area_scene },
    { "BOSS02", init_boss2_area, cleanup_boss2_area },
    { "BOSS03", init_boss3_area, cleanup_boss3_area },
    { "BOSS04", init_boss4_area, cleanup_boss4_area },
    { "LOBBY", init_lobby_area, cleanup_lobby_area },
    { "VERSUS01", init_spaceship_area, cleanup_spaceship_area },
    { "VERSUS02", init_temple_area, cleanup_temple_area },
    { "LABO", init_city_area, cleanup_city_area },
    { "RUINS01", init_temple_area, cleanup_temple_area },
    { "RUINS02", init_temple_area, cleanup_temple_area },
    { "SPACE01", init_spaceship_area, cleanup_spaceship_area },
    { "SPACE02", init_spaceship_area, cleanup_spaceship_area },
    { "JUNGLE01", init_jungle_area, cleanup_jungle_area },
    { "JUNGLE02", init_jungle_area, cleanup_jungle_area },
    { "JUNGLE03", init_jungle_area, cleanup_jungle_area },
    { "JUNGLE04", init_jungle_area, cleanup_jungle_area },
    { "JUNGLE05", init_jungle_area, cleanup_jungle_area },
    { "SEABED01", init_seabed_area, cleanup_seabed_area },
    { "SEABED02", init_seabed_area, cleanup_seabed_area },
    { "BOSS05", init_gryphon_area, cleanup_gryphon_area },
    { "BOSS06", init_particle_model, refresh_lobby_state },
    { "BOSS07", init_scene_delo2, update_subsystems },
    { "BOSS08", load_dragon2_scene, update_field_state },
    { "JUNGLE06", init_jungle_area, cleanup_jungle_area },
    { "JUNGLE07", init_jungle_area, cleanup_jungle_area },
};

void promote_area_floor(FloorTransition *transition) {
    FloorMapSelection selection;
    FloorMapSelection *selection_ptr = &selection;
    FloorTransition *trans = transition;
    if (lookup_floor_map_selection(transition->current_floor, selection_ptr) != 0) {
        area_initializer_dispatch_table[selection.area].cleanup();
    } else {
        area_initializer_dispatch_table[trans->current_floor].cleanup();
    }
    trans->previous_floor = trans->current_floor;
    trans->current_floor = trans->next_floor;
    trans->current_map = trans->next_map;
    apply_pending_story_episode();
}

s32 load_area_scene_and_init(FloorTransition *transition) {
    FloorMapSelection selection;
    FloorMapSelection *selection_ptr;
    FloorTransition *trans = transition;
    set_current_floor_area(transition->current_floor);
    TScene::set_scene(trans->current_map);
    selection_ptr = &selection;
    if (lookup_floor_map_selection(trans->current_floor, selection_ptr) != 0) {
        return area_initializer_dispatch_table[selection.area].init();
    }
    return area_initializer_dispatch_table[trans->current_floor].init();
}

void run_area_scene_cleanup(FloorTransition *transition) {
    FloorMapSelection selection;
    FloorMapSelection *selection_ptr = &selection;
    FloorTransition *trans = transition;
    if (lookup_floor_map_selection(transition->current_floor, selection_ptr) != 0) {
        area_initializer_dispatch_table[selection.area].cleanup();
    } else {
        area_initializer_dispatch_table[trans->current_floor].cleanup();
    }
    trans->current_floor = 0;
    trans->f8 = 0;
    trans->next_floor = 0;
}

s32 select_area_entrance(FloorTransition *transition) {
    s32 floor_delta;
    if (transition->previous_floor > FLOOR_COUNT - 1) {
        return 4;
    }
    if (transition->state_flags & 1) {
        return 2;
    }
    if ((get_episode() == EPISODE_1) && (get_floor_area(transition->previous_floor) == AREA_VOL_OPT)) {
        switch (get_floor_area(transition->current_floor)) {
        case AREA_RUINS1:
        case AREA_RUINS2:
        case AREA_RUINS3:
            return 1;
        default:
            return 0;
        }
    }
    floor_delta = transition->current_floor - transition->previous_floor;
    if (floor_delta >= 0) {
        return 1;
    }
    return (floor_delta < 0) ? 0 : 4;
}

// Callers supply an existing terrain hint. The transition recomputes its map from the selected floor.
void FloorTransition::set_next_floor(s32 floor, s32) {
    next_floor = floor;
    next_map = get_floor_map_terrain(next_floor);
}

void FloorTransition::clear_ready_flag_unless_locked() {
    if (get_current_floor_area() != AREA_LOBBY) {
        state_flags &= ~1;
    }
}

FloorTransition floor_transition_state;

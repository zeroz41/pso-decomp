#include "pso/system/memory.h"
#include "pso/player/PrsTextureLoad.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/GinjaMaterialTextureSlot.h"
#include "pso/render/GinjaUvScroll.h"
#include "pso/map/TMapCsnCtrl.h"
#include "pso/map/CsnQuery.h"
#include "pso/system/ResourceFile.h"
#include "types.h"
#include <ginja/MatrixReflect.h>
#include "pso/map/FloorArea.h"
#include "pso/object/container/TContainerAncient01.h"
#include "pso/system/scene/TScene.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/render/reflection.h"
#include "pso/object/door/TObjDoorJung.h"
#include "pso/system/scene/TSceneMaterial.h"
#include "pso/system/scene/UvScrollBuffer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/TEffIndirectCtrl.h"
#include "pso/effect/TIndirectEffectDrawTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/system/MallocLoadFilePrc.h"
#include <ginja/DebugFont.h>
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/object/lobby/TObjButterflyLobby.h"
#include "pso/map/TObjMapCsn.h"
#include "pso/network/TLobby.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/vector.h"
#include "pso/render/NinjaUtil.h"
#include <string.h>
#include <ginja/MatrixStack.h>
#include "pso/camera/TCameraCtrl.h"
#include "pso/effect/TEF_PvrWave.h"
#include "pso/player/PlayerSlots.h"
#include "pso/render/CameraCapture.h"
#include <ginja/BoxCollision.h>
#include <dolphin/base/PPCArch.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixVector.h>
#include "pso/render/GinjaTexture.h"
#include <ginja/MaterialAlphaCompare.h>
#include <ginja/ModelDrawContext.h>
#include "pso/render/model_render_state.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/FileExtension.h"
#include "pso/ui/hud/SplitScreenQuery.h"

const char *current_floor_name = "SCENE";
s32 area_total = 10;
SceneNameIndex scene_format_dispatch_tables[] = {
    { "fmt1", 0 },
    { "fmt2", 1 },
    { NULL, -1 },
};
__declspec(section ".rodata") u32 indirect_sampler_table[3] = { 0, 1, 2 };
__declspec(section ".rodata") u8 indirect_scale_table[8] = { 0, 1, 2, 3, 4, 0, 0, 0 };
__declspec(section ".rodata") s32 boss_area_id_table[] = {
    AREA_DRAGON,    AREA_DE_ROL_LE,  AREA_VOL_OPT, AREA_DARK_FALZ, AREA_GAL_GRYPHON, AREA_OLGA_FLOW,
    AREA_BARBA_RAY, AREA_GOL_DRAGON, -1,
};
const char *TScene::class_name = "TScene";
// The unrotated view axis of each culling pass; the camera yaw turns it into the view direction.
__declspec(section ".rodata") Vec map_radius_cull_view_axis = { 0.0f, 0.0f, -1.0f };
__declspec(section ".rodata") Vec section_cull_view_axis = { 0.0f, 0.0f, -1.0f };
__declspec(section ".rodata") Vec room_visibility_view_axis = { 0.0f, 0.0f, -1.0f };
__declspec(section ".rodata") s32 item_disabled_area_table[] = { AREA_PIONEER2_EP1, AREA_LOBBY, AREA_PIONEER2_EP2, -1 };
__declspec(section ".rodata") GroupSelectionAreaList group_selection_area_id_table = { {
    AREA_CENTRAL_CONTROL_AREA,
    AREA_JUNGLE_NORTH,
    AREA_JUNGLE_EAST,
    AREA_MOUNTAIN,
    AREA_SEASIDE,
    AREA_SEASIDE_NIGHT,
    AREA_TOWER,
    -1,
} };
__declspec(section ".rodata") SurfaceAreaTable player_auxiliary_surface_flag_table = { {
    0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
} };

s32 current_floor_index;
floor_area current_floor_area_type;
s32 scene_resource_index;
SceneMaterialRoot *scene_material_root;
// The forest t.rel module: its first word points to the texture-wave table.
TextureWaveEntry **texture_wave_resource;
s8 floor_scene_ready_flag;
s32 current_lobby_id;
s32 ult_map_flag;
s32 reflection_pass_active;
f32 visibility_radius_margin;
s32 scene_format_index;
void (*map_section_render_callback)(Vec *, Angle3 *, u32);
void (*active_scene_callback)(s32);
void (*render_callback)(void);
s32 lbl_805D5FF8;
void *map_rel_load_buffer;
void *collision_file_buffer;
void *texture_animation_buffer;
void *supplementary_rel_buffer;
s32 lbl_805D600C;
s32 map_rel_load_size_limit;
s32 collision_file_size_limit;
s32 texture_animation_size_limit;
s32 loaded_floor_rel_file_index;
void *floor_bin_buffer;
s32 floor_bin_file_size;
void *material_info_buffer;
s32 scene_file_buffer_size;

// In the lobby the floor's files go into buffers of a fixed size, when they fit: the collision file
// (c.rel), the map (n.rel) and the small texture animation, floor and material files.
enum LobbyCollisionBufferSize { LOBBY_COLLISION_BUFFER_SIZE = 0x10000 };

enum LobbyMapBufferSize { LOBBY_MAP_BUFFER_SIZE = 0x80000 };

enum LobbySmallFileBufferSize { LOBBY_SMALL_FILE_BUFFER_SIZE = 256 };

void TScene::load_current_floor() {
    FloorSceneFiles *tbl;
    const char *ent;
    s32 found;
    FloorMapSelection res;
    char path[44];
    lbl_805D5FF8 = 0;
    map_rel_load_buffer = NULL;
    collision_file_buffer = NULL;
    supplementary_rel_buffer = NULL;
    texture_animation_buffer = NULL;
    floor_bin_buffer = NULL;
    material_info_buffer = NULL;
    lbl_805D600C = 0;
    map_rel_load_size_limit = 0;
    collision_file_size_limit = 0;
    loaded_floor_rel_file_index = 0;
    texture_animation_size_limit = 0;
    floor_bin_file_size = 0;
    scene_file_buffer_size = 0;
    scene_format_index = -1;
    if (get_floor_map_selection(current_floor_index, &res) == 1) {
        tbl = get_floor_scene_table(res.area);
        scene_resource_index = res.terrain;
        ent = tbl[res.terrain].map_name;
    }
    copy_name((char *)current_floor_name);
    TScene::load_scene_rel_file(ent);
    if (scene_material_root != NULL && scene_material_root->texlist != NULL) {
        found = 0;
        if (is_split_screen_active() == 1) {
            replace_file_extension(path, (char *)tbl[scene_resource_index].area_name, "m.gvm");
            found = get_resource_file_size(path);
        }
        if (found <= 0) {
            replace_file_extension(path, (char *)tbl[scene_resource_index].area_name, ".gvm");
        }
        bind_gvm_texture_list(path, scene_material_root->texlist);
    }
    TScene::load_scene_data(ent);
    TScene::load_supplementary_t_rel(ent);
    TScene::load_map_texture_archive(ent);
    TScene::load_floor_bin_file(ent);
    TScene::load_file_to_buffer(ent);
    floor_scene_ready_flag = 1;
    reflection_pass_active = 0;
    map_section_render_callback = 0;
    active_scene_callback = 0;
    render_callback = 0;
    visibility_radius_margin = 0.0f;
}

void TScene::load_scene_data(const char *name) {
    char filename[32];
    s32 size;
    void *lobby_buffer;
    void *buffer;

    alloc_wall_query_buffer();
    scene_collision_data = NULL;
    collision_file_buffer = NULL;
    collision_file_size_limit = 0;
    replace_file_extension(filename, (char *)name, "c.rel");
    size = get_resource_file_size(filename);
    if (get_current_floor_area() == AREA_LOBBY) {
        if ((size > 0) && ((u32)size <= LOBBY_COLLISION_BUFFER_SIZE)) {
            lobby_buffer = alloc(LOBBY_COLLISION_BUFFER_SIZE);
            collision_file_buffer = lobby_buffer;
            if (lobby_buffer != NULL) {
                scene_collision_data = (CsnGroup **)load_relocatable_file(filename, lobby_buffer);
                collision_file_size_limit = 0x10000;
            }
        }
    } else if (size > 0) {
        buffer = alloc(size);
        collision_file_buffer = buffer;
        if (buffer != NULL) {
            scene_collision_data = (CsnGroup **)load_relocatable_file(filename, buffer);
            collision_file_size_limit = size;
        }
    }
    if ((scene_collision_data != NULL) && (TObjMapCsn::get_collision_controller() != NULL)) {
        TMapCsnCtrl *csn = TObjMapCsn::get_collision_controller();
        csn->set_groups(*scene_collision_data);
        return;
    }
    file_debug_printf("TScene : CANNOT LOAD COLLISION DATA");
}

void TScene::load_scene_rel_file(const char *name) {
    char id[40];
    s32 area;
    s32 size;
    area = get_current_floor_area();
    scene_material_root = NULL;
    size = 0;
    map_rel_load_buffer = NULL;
    map_rel_load_size_limit = 0;
    scene_format_index = -1;
    if (is_split_screen_active() == 1) {
        replace_file_extension(id, (char *)name, "nm.rel");
        size = get_resource_file_size(id);
    }
    if (size <= 0) {
        replace_file_extension(id, (char *)name, "n.rel");
        size = get_resource_file_size(id);
    }
    if (area == AREA_LOBBY) {
        if (size > 0 && (u32)size <= LOBBY_MAP_BUFFER_SIZE) {
            map_rel_load_buffer = alloc(LOBBY_MAP_BUFFER_SIZE);
            if (map_rel_load_buffer != NULL) {
                scene_material_root = (SceneMaterialRoot *)load_relocatable_file(id, map_rel_load_buffer);
                map_rel_load_size_limit = 0x80000;
            }
        }
    } else if (size > 0) {
        map_rel_load_buffer = alloc(size);
        if (map_rel_load_buffer != NULL) {
            scene_material_root = (SceneMaterialRoot *)load_relocatable_file(id, map_rel_load_buffer);
            map_rel_load_size_limit = size;
        }
    }
    if (scene_material_root != NULL) {
        SceneNameIndex *e;
        for (e = scene_format_dispatch_tables; e->name != NULL; e++) {
            if (strncmp(scene_material_root->format, e->name, 4) == 0) {
                scene_format_index = e->idx;
                return;
            }
        }
    }
}

void TScene::load_supplementary_t_rel(const char *name) {
    char id[32];
    s32 n;
    texture_wave_resource = NULL;
    supplementary_rel_buffer = NULL;
    loaded_floor_rel_file_index = 0;
    replace_file_extension(id, (char *)name, "t.rel");
    n = get_resource_file_size(id);
    if (n > 0) {
        supplementary_rel_buffer = alloc(n);
        if (supplementary_rel_buffer != NULL) {
            texture_wave_resource = (TextureWaveEntry **)load_relocatable_file(id, supplementary_rel_buffer);
            loaded_floor_rel_file_index = n;
        }
    }
}

void TScene::load_map_texture_archive(const char *name) {
    char filename[32];
    s32 area;
    s32 size;
    void *lobby_buffer;
    void *buffer;

    area = get_current_floor_area();
    texture_animation_buffer = NULL;
    size = 0;
    texture_animation_size_limit = 0;
    if (is_split_screen_active() == 1) {
        replace_file_extension(filename, (char *)name, "m.tam");
        size = get_resource_file_size(filename);
    }
    if (size <= 0) {
        replace_file_extension(filename, (char *)name, ".tam");
        size = get_resource_file_size(filename);
    }
    if (area == AREA_LOBBY) {
        if ((size > 0) && ((u32)size <= LOBBY_SMALL_FILE_BUFFER_SIZE)) {
            lobby_buffer = alloc(LOBBY_SMALL_FILE_BUFFER_SIZE);
            texture_animation_buffer = lobby_buffer;
            if (lobby_buffer != NULL) {
                read_disc_file(filename, lobby_buffer);
                texture_animation_size_limit = 256;
            }
        }
    } else if (size > 0) {
        buffer = alloc(size);
        texture_animation_buffer = buffer;
        if (buffer != NULL) {
            read_disc_file(filename, buffer);
            texture_animation_size_limit = size;
        }
    }
}

void TScene::load_floor_bin_file(const char *name) {
    char filename[32];
    s32 size;
    floor_bin_buffer = NULL;
    floor_bin_file_size = 0;
    if (is_split_screen_active() == 1) {
        replace_file_extension(filename, (char *)name, "bm.bin");
    } else {
        replace_file_extension(filename, (char *)name, "b.bin");
    }
    size = get_resource_file_size(filename);
    if (get_current_floor_area() == AREA_LOBBY) {
        if (size > 0 && (u32)size <= LOBBY_SMALL_FILE_BUFFER_SIZE) {
            floor_bin_buffer = alloc(LOBBY_SMALL_FILE_BUFFER_SIZE);
            if (floor_bin_buffer != NULL) {
                read_disc_file(filename, floor_bin_buffer);
                floor_bin_file_size = 256;
            }
        }
    } else if (size > 0) {
        floor_bin_buffer = alloc(size);
        if (floor_bin_buffer != NULL) {
            read_disc_file(filename, floor_bin_buffer);
            floor_bin_file_size = size;
        }
    }
}

void TScene::load_file_to_buffer(const char *name) {
    char filename[32];
    s32 size;
    void *lobby_buffer;
    void *buffer;

    material_info_buffer = NULL;
    scene_file_buffer_size = 0;
    replace_file_extension(filename, (char *)name, "i.bin");
    size = get_resource_file_size(filename);
    if (get_current_floor_area() == AREA_LOBBY) {
        if ((size > 0) && ((u32)size <= LOBBY_SMALL_FILE_BUFFER_SIZE)) {
            lobby_buffer = alloc(LOBBY_SMALL_FILE_BUFFER_SIZE);
            material_info_buffer = lobby_buffer;
            if (lobby_buffer != NULL) {
                read_disc_file(filename, lobby_buffer);
                scene_file_buffer_size = 256;
            }
        }
    } else if (size > 0) {
        buffer = alloc(size);
        material_info_buffer = buffer;
        if (buffer != NULL) {
            read_disc_file(filename, buffer);
            scene_file_buffer_size = size;
        }
    }
}

void TScene::free_scene_resources() {
    void *buffer;
    buffer = material_info_buffer;
    if (buffer != NULL) {
        safe_free(buffer);
        material_info_buffer = NULL;
    }
    buffer = floor_bin_buffer;
    if (buffer != NULL) {
        safe_free(buffer);
        floor_bin_buffer = NULL;
    }
    buffer = texture_animation_buffer;
    if (buffer != NULL) {
        safe_free(buffer);
        texture_animation_buffer = NULL;
    }
    buffer = supplementary_rel_buffer;
    if (buffer != NULL) {
        safe_free(buffer);
        supplementary_rel_buffer = NULL;
    }
    if (scene_material_root != NULL) {
        NJS_TEXLIST *texlist = scene_material_root->texlist;
        if (texlist != NULL) {
            release_texture_list(texlist);
            scene_material_root->texlist = NULL;
        }
    }
    buffer = collision_file_buffer;
    if (buffer != NULL) {
        safe_free(buffer);
        collision_file_buffer = NULL;
    }
    free_wall_query_buffer();
    buffer = map_rel_load_buffer;
    if (buffer != NULL) {
        safe_free(buffer);
        map_rel_load_buffer = NULL;
    }
    scene_collision_data = NULL;
    scene_material_root = NULL;
    if (strncmp(get_player_name_copy_buffer(), current_floor_name, 16) == 0) {
        copy_name("..");
    }
}

void load_floor_scene(void) {
    FloorSceneFiles *tbl;
    const char *ent;
    s32 found;
    FloorMapSelection res;
    char path[44];
    if (scene_material_root != NULL && scene_material_root->texlist != NULL) {
        release_texture_list(scene_material_root->texlist);
        scene_material_root->texlist = NULL;
    }
    if (get_floor_map_selection(current_floor_index, &res) == 1) {
        tbl = get_floor_scene_table(res.area);
        scene_resource_index = res.terrain;
        ent = tbl[res.terrain].map_name;
    }
    copy_name((char *)current_floor_name);
    load_scene_map_file(ent);
    load_scene_collision_file(ent);
    if (scene_material_root != NULL && scene_material_root->texlist != NULL) {
        found = 0;
        if (is_split_screen_active() == 1) {
            replace_file_extension(path, (char *)tbl[scene_resource_index].area_name, "m.gvm");
            found = get_resource_file_size(path);
        }
        if (found <= 0) {
            replace_file_extension(path, (char *)tbl[scene_resource_index].area_name, ".gvm");
        }
        bind_gvm_texture_list(path, scene_material_root->texlist);
    }
    TScene::load_floor_rel_file(ent);
    TScene::load_tam_file(ent);
    TScene::empty_floor_loader_1(ent);
    TScene::empty_floor_loader_2(ent);
    copy_name("..");
    floor_scene_ready_flag = 1;
    reflection_pass_active = 0;
    map_section_render_callback = 0;
    active_scene_callback = 0;
    render_callback = 0;
    visibility_radius_margin = 0.0f;
}

void load_scene_collision_file(const char *name) {
    char filename[32];
    replace_file_extension(filename, (char *)name, "c.rel");
    if (get_resource_file_size(filename) <= collision_file_size_limit) {
        if (collision_file_buffer != NULL) {
            scene_collision_data = (CsnGroup **)load_relocatable_file(filename, collision_file_buffer);
            if (scene_collision_data != NULL && TObjMapCsn::get_collision_controller() != NULL) {
                TMapCsnCtrl *csn = TObjMapCsn::get_collision_controller();
                csn->set_groups(*scene_collision_data);
                return;
            }
            file_debug_printf("TScene : CANNOT LOAD COLLISION DATA");
            return;
        }
        scene_collision_data = NULL;
    }
}

void load_scene_map_file(const char *name) {
    char id[32];
    SceneNameIndex *e;
    scene_material_root = NULL;
    scene_format_index = -1;
    replace_file_extension(id, (char *)name, "n.rel");
    if (get_resource_file_size(id) <= map_rel_load_size_limit && map_rel_load_buffer != NULL) {
        scene_material_root = (SceneMaterialRoot *)load_relocatable_file(id, map_rel_load_buffer);
    }
    if (scene_material_root != NULL) {
        for (e = scene_format_dispatch_tables; e->name != NULL; e++) {
            if (strncmp(scene_material_root->format, e->name, 4) == 0) {
                scene_format_index = e->idx;
                break;
            }
        }
    }
}

void TScene::load_tam_file(const char *name) {
    char filename[32];
    replace_file_extension(filename, (char *)name, ".tam");
    if (get_resource_file_size(filename) <= texture_animation_size_limit) {
        if (texture_animation_buffer != NULL) {
            read_disc_file(filename, texture_animation_buffer);
        } else {
            texture_animation_buffer = NULL;
        }
    }
}

void TScene::load_floor_rel_file(const char *name) {
    char id[32];
    replace_file_extension(id, (char *)name, "t.rel");
    if (get_resource_file_size(id) <= loaded_floor_rel_file_index) {
        if (supplementary_rel_buffer != NULL) {
            texture_wave_resource = (TextureWaveEntry **)load_relocatable_file(id, supplementary_rel_buffer);
        } else {
            texture_wave_resource = NULL;
        }
    }
}

void TScene::empty_floor_loader_1(const char *) {}

void TScene::empty_floor_loader_2(const char *) {}

void TScene::create() {
    new TScene(tl_02);
}

TScene::TScene(TObject *parent) : TObject(parent) {
    m_name = class_name;
    visible_section_count = 0;
    pad_30 = 0;
    pad_34 = 0;
    pad_38 = 0x32;
    pad_3C = 0;
    initialize_materials();
    if ((get_current_floor_area() == AREA_FOREST1) && (texture_wave_resource != NULL) &&
        (scene_material_root != NULL) && (scene_material_root->texlist != NULL)) {
        create_texture_wave_tasks();
    }
    init_material_nodes();
}

TScene::~TScene() {
    release_material_nodes();
    cleanup_materials();
    map_section_render_callback = 0;
    active_scene_callback = 0;
    render_callback = 0;
}

void TScene::initialize_materials() {
    typedef void (TScene::*MaterialInitializer)();
    static MaterialInitializer fns[2] = {
        &TScene::initialize_fmt1_materials,
        &TScene::initialize_fmt2_materials,
    };
    (this->*fns[scene_format_index])();
}

void TScene::initialize_fmt1_materials() {
    SceneMaterialSection *room;
    s32 section;
    SceneMaterialStatic *object;
    s32 i;
    SceneMaterialAnimated *anim;
    s32 j;
    if (!texture_animation_buffer || !scene_material_root)
        return;
    room = scene_material_root->sections;
    for (section = 0; section < scene_material_root->count; section++, room++) {
        object = room->objects;
        for (i = 0; i < room->count; i++, object++) {
            if ((object->flags & 0x20) && !find_uv_animation((TextureUvAnimation *)object->uv))
                object->flags &= ~0x20;
            if ((object->flags & 0x40) && !load_texture_sequence_frame(this, object->cycle))
                object->flags &= ~0x40;
        }
        anim = room->animated;
        for (j = 0; j < room->animatedCount; j++, anim++) {
            if ((anim->flags & 0x20) && !find_uv_animation((TextureUvAnimation *)anim->uv))
                anim->flags &= ~0x20;
            if ((anim->flags & 0x40) && !load_texture_sequence_frame(this, anim->cycle))
                anim->flags &= ~0x40;
        }
    }
}

void TScene::initialize_fmt2_materials() {
    SceneMaterialSection *room;
    s32 section;
    SceneMaterialStatic *object;
    s32 i;
    void *task = this;
    SceneMaterialAnimated *anim;
    s32 j;
    if (!texture_animation_buffer || !scene_material_root)
        return;
    room = scene_material_root->sections;
    for (section = 0; section < scene_material_root->count; section++, room++) {
        object = room->objects;
        for (i = 0; i < room->count; i++, object++) {
            if (object->flags & 0x20) {
                SceneMaterialUv *uv = object->uv;
                if (uv->buffer)
                    continue;
                TextureUvAnimation def;
                def.id = uv->id;
                if (find_uv_animation(&def) == 1) {
                    uv->id = def.id;
                    uv->texture = def.texture;
                    uv->u = def.u;
                    uv->v = def.v;
                    uv->du = def.du;
                    uv->dv = def.dv;
                    NJS_OBJECT *node = resolve_indirect_node_record(task, object);
                    uv->buffer = new UvScrollBuffer(node, uv->texture);
                } else {
                    object->flags &= ~0x20;
                }
            }
            if ((object->flags & 0x40) && !load_texture_sequence_frame(task, object->cycle))
                object->flags &= ~0x40;
        }
        anim = room->animated;
        for (j = 0; j < room->animatedCount; j++, anim++) {
            if (anim->flags & 0x20) {
                SceneMaterialUv *uv2 = anim->uv;
                if (uv2->buffer)
                    continue;
                TextureUvAnimation def2;
                def2.id = uv2->id;
                if (find_uv_animation(&def2) == 1) {
                    uv2->id = def2.id;
                    uv2->texture = def2.texture;
                    uv2->u = def2.u;
                    uv2->v = def2.v;
                    uv2->du = def2.du;
                    uv2->dv = def2.dv;
                    NJS_OBJECT *node2 = resolve_indirect_object_record(task, anim);
                    uv2->buffer = new UvScrollBuffer(node2, uv2->texture);
                } else {
                    anim->flags &= ~0x20;
                }
            }
            if ((anim->flags & 0x40) && !load_texture_sequence_frame(task, anim->cycle))
                anim->flags &= ~0x40;
        }
    }
}

void TScene::cleanup_materials() {
    typedef void (TScene::*MaterialCleanup)();
    static MaterialCleanup fns[2] = {
        &TScene::cleanup_fmt1_materials,
        &TScene::cleanup_fmt2_materials,
    };
    (this->*fns[scene_format_index])();
}

void TScene::cleanup_fmt1_materials() {}

void TScene::cleanup_fmt2_materials() {
    s32 i;
    s32 j;
    SceneMaterialUv *uv;
    s32 k;
    SceneMaterialUv *uv2;
    if (scene_material_root != NULL) {
        for (i = 0; i < scene_material_root->count; i++) {
            SceneMaterialSection *sections = scene_material_root->sections;
            for (j = 0; j < sections[i].count; j++) {
                if (sections[i].objects[j].flags & 0x20) {
                    uv = sections[i].objects[j].uv;
                    if (uv->buffer != NULL) {
                        delete uv->buffer;
                        uv->buffer = NULL;
                    }
                }
            }
            for (k = 0; k < sections[i].animatedCount; k++) {
                if (sections[i].animated[k].flags & 0x20) {
                    uv2 = sections[i].animated[k].uv;
                    if (uv2->buffer != NULL) {
                        delete uv2->buffer;
                        uv2->buffer = NULL;
                    }
                }
            }
        }
    }
}

void TextureUvAnimation::copy_from(TextureUvAnimation *src) {
    id = src->id;
    texture = src->texture;
    u = src->u;
    v = src->v;
    du = src->du;
    dv = src->dv;
}

s32 TScene::find_uv_animation(TextureUvAnimation *uv) {
    s16 *p;
    s16 n = 0;
    TextureUvAnimation *rec = NULL;
    p = static_cast<s16 *>(texture_animation_buffer);
    while (p[0] != -1) {
        if (p[0] & 1) {
            n = p[2];
            rec = (TextureUvAnimation *)(p + 4);
            break;
        }
        if (p[0] & 2) {
            p += p[1] / 2 + 2;
        } else {
            return 0;
        }
    }
    while (n > 0) {
        if (rec->id == uv->id) {
            uv->copy_from(rec);
            return 1;
        }
        rec++;
        n--;
    }
    return 0;
}

s32 load_texture_sequence_frame(void *task, SceneMaterialCycle *c) {
    s16 *p = static_cast<s16 *>(texture_animation_buffer);
    while (p[0] != -1) {
        if (p[0] & 1) {
            p += p[1] / 2 + 2;
            continue;
        }
        if (p[0] & 2) {
            if (c->id == p[2]) {
                if (c->index >= p[3]) {
                    c->index = 0;
                }
                p += c->index * 2 + 4;
                c->texture = p[0];
                c->timer = p[1];
                return 1;
            }
            p += p[1] / 2 + 2;
            continue;
        }
        return 0;
    }
    return 0;
}

void TScene::create_texture_wave_tasks() {
    TextureWaveEntry *e = *texture_wave_resource;
    do {
        new TEF_PvrWave(this, e->image, e->displacement_map, e->texture_index);
        e++;
    } while (e->texture_index >= 0);
}

void TScene::init_material_nodes() {
    SceneMaterialSection *sec;
    s32 i;
    SceneMaterialStatic *st;
    s32 j;
    SceneIndirectRecord *node;
    SceneMaterialInfo *info;
    SceneMaterialAnimated *an;
    s32 j2;
    SceneIndirectRecord *node2;
    SceneMaterialInfo *info2;
    if (scene_material_root != NULL) {
        for (i = 0, sec = scene_material_root->sections; i < scene_material_root->count; i++, sec++) {
            for (j = 0, st = sec->objects; j < sec->count; j++, st++) {
                if (st->flags & 0x200) {
                    node = st->indirect;
                    if (node->effect == NULL) {
                        info = find_material_entry_by_id(node->material_id);
                        if (info != NULL) {
                            node->effect = new TEffIndirect(info->effect_id, this);
                            node->sampler = indirect_sampler_table[info->texture_index];
                            node->scale = indirect_scale_table[info->scale_index];
                            node->effect_id = info->effect_id;
                        } else {
                            node->effect = 0;
                            node->sampler = 0;
                            node->scale = 0;
                            node->effect_id = 0;
                        }
                    }
                }
            }
            for (j2 = 0, an = sec->animated; j2 < sec->animatedCount; j2++, an++) {
                if (an->flags & 0x200) {
                    node2 = an->indirect;
                    if (node2->effect == NULL) {
                        info2 = find_material_entry_by_id(node2->material_id);
                        if (info2 != NULL) {
                            node2->effect = new TEffIndirect(info2->effect_id, this);
                            node2->sampler = indirect_sampler_table[info2->texture_index];
                            node2->scale = indirect_scale_table[info2->scale_index];
                            node2->effect_id = info2->effect_id;
                        } else {
                            node2->effect = 0;
                            node2->sampler = 0;
                            node2->scale = 0;
                            node2->effect_id = 0;
                        }
                    }
                }
            }
        }
    }
}

void TScene::release_material_nodes() {}

SceneMaterialInfo *TScene::find_material_entry_by_id(u16 id) {
    SceneMaterialInfoFile *t = static_cast<SceneMaterialInfoFile *>(material_info_buffer);
    if (t != 0) {
        SceneMaterialInfo *p = t->entries;
        s32 i;
        for (i = 0; i < t->count; i++, p++) {
            if (p->id == id)
                return p;
        }
    }
    return 0;
}

void TScene::run_task() {
    reset_root_flags();
    advance_scene_object_animations();
    dispatch_material_animation();
}

void TScene::reset_root_flags() {
    if (scene_material_root != NULL) {
        scene_material_root->flags = 0x8F;
    }
}

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

void TScene::render() {
    static void (TScene::*tbl[4])() = {
        &TScene::cull_sections_within_map_radius,
        &TScene::cull_sections,
        &TScene::update_room_visibility_from_camera,
        &TScene::update_records_in_range,
    };
    s32 i;

    if (floor_scene_ready_flag != 0 && scene_material_root != NULL) {
        if (TMainTask::get_render_pass() == 0) {
            for (i = 0; i < scene_material_root->count; i++) {
                scene_material_root->sections[i].flags &= ~0x10000;
            }
            (this->*tbl[get_cull_mode()])();
        }
        render_map_sections();
        set_material_alpha_compare_reference(0xBF);
    }
}

#pragma pop

s32 TScene::get_cull_mode() {
    if (floor_bin_buffer != NULL) {
        return 2;
    }
    if (reflection_pass_active == 1) {
        return 3;
    }
    s32 phase = get_main_phase();
    if (phase == MAIN_PHASE_OFFLINE_GAME) {
        if (is_split_screen() == 1 && get_current_floor_area() == AREA_FOREST1) {
            return 1;
        }
        return 0;
    } else if (phase == MAIN_PHASE_ONLINE) {
        switch (get_current_floor_area()) {
        case AREA_FOREST1:
        case AREA_FOREST2:
            return 1;
        }
        return 0;
    }
    return 0;
}

void TScene::render_map_sections() {
    SceneMaterialSection *sec;
    s32 i;
    if (scene_material_root != NULL) {
        bind_shadow_map_texture();
        if (render_callback != NULL) {
            render_callback();
        }
        if (scene_material_root->texlist != NULL) {
            set_texture_list(scene_material_root->texlist);
        }
        sec = scene_material_root->sections;
        prepare_ginja_model();
        saved_model_render_flags = model_render_flags;
        for (i = 0; i < scene_material_root->count; i++, sec++) {
            if (sec->flags & 0x10000) {
                if (sec->flags & 0x80000) {
                    push_matrix();
                    switch (get_current_floor_area()) {
                    case AREA_PIONEER2_EP1:
                    case AREA_LOBBY:
                    case AREA_PIONEER2_EP2:
                        render_static_map_section(sec, 0);
                        render_animated_map_section(sec, 0);
                        break;
                    default:
                        render_static_map_section(sec, 1);
                        render_animated_map_section(sec, 1);
                        break;
                    }
                    pop_matrix();
                } else if (sec->flags & 0x100000) {
                    push_matrix();
                    post_translate_matrix(&sec->position.x);
                    rotate_matrix_by_node_angles(sec->angles, 1);
                    render_static_map_section(sec, 1);
                    render_animated_map_section(sec, 1);
                    pop_matrix();
                } else {
                    push_matrix();
                    post_translate_matrix(&sec->position.x);
                    rotate_matrix_by_node_angles(sec->angles, 1);
                    render_static_map_section(sec, 0);
                    render_animated_map_section(sec, 0);
                    pop_matrix();
                }
            }
        }
        model_render_flags = saved_model_render_flags;
        end_ginja_model_draw();
    }
}

void TScene::render_static_map_section(SceneMaterialSection *scene_material_section, s32 flagged_only) {
    SceneMaterialStatic *e;
    s32 i;
    NJS_OBJECT *node;
    TEffIndirect *tex;

    for (i = 0, e = scene_material_section->objects; i < scene_material_section->count; i++, e++) {
        if (flagged_only != 0 && !(e->flags & 0x10000)) {
            continue;
        }
        if (e->node == NULL) {
            continue;
        }
        if (reflection_pass_active == 1 && !(e->flags & 0x100)) {
            continue;
        }
        if (reflection_pass_active == 0 && (e->flags & 0x100)) {
            continue;
        }
        if (e->flags & 1) {
            begin_effect_render();
        }
        if (e->flags & 2) {
            model_render_flags |= 1;
        }
        if (e->flags & 0x10) {
            NJS_OBJECT *sh = resolve_indirect_node_record(this, e);
            if (sh != NULL) {
                Vec v;
                Angle3 a;
                v.x = sh->pos[0];
                v.y = sh->pos[1];
                v.z = sh->pos[2];
                vec3_add_to(&v, &scene_material_section->position);
                a.x = sh->ang[0] + scene_material_section->angles[0];
                a.y = sh->ang[1] + scene_material_section->angles[1];
                a.z = sh->ang[2] + scene_material_section->angles[2];
                render_projected_shadow_receiver(&v.x, &a.x);
            }
        }
        node = resolve_indirect_node_record(this, e);
        if (map_section_render_callback != NULL) {
            Vec v;
            Angle3 a;
            v.x = node->pos[0];
            v.y = node->pos[1];
            v.z = node->pos[2];
            vec3_add_to(&v, &scene_material_section->position);
            a.x = node->ang[0] + scene_material_section->angles[0];
            a.y = node->ang[1] + scene_material_section->angles[1];
            a.z = node->ang[2] + scene_material_section->angles[2];
            map_section_render_callback(&v, &a, e->flags);
        }
        if (e->flags & 0x200) {
            if (e->flags & 0x80) {
                SceneIndirectRecord *m = e->indirect;
                if (m != NULL) {
                    play_reflection_particles(m->effect_id);
                } else {
                    play_reflection_particles(-1);
                }
                set_texture_list(scene_material_root->texlist);
                set_material_alpha_compare_reference(scene_material_root->flags);
                draw_ginja_object(node);
                reset_reflection_tev_stages();
            } else if (e->flags & 0x400) {
                SceneIndirectRecord *m = e->indirect;
                if (m != NULL && TMainTask::get_render_pass() == 1) {
                    IndirectDrawRecord l;
                    l.placement.position.x = node->pos[0];
                    l.placement.position.y = node->pos[1];
                    l.placement.position.z = node->pos[2];
                    vec3_add_to(&l.placement.position, &scene_material_section->position);
                    l.placement.angles.x = node->ang[0] + scene_material_section->angles[0];
                    l.placement.angles.y = node->ang[1] + scene_material_section->angles[1];
                    l.placement.angles.z = node->ang[2] + scene_material_section->angles[2];
                    l.texlist = scene_material_root->texlist;
                    l.model = node;
                    l.scene = scene_material_root->flags;
                    l.effect_kind = m->effect_id;
                    TIndirectEffectDrawTask::queue_record(&l);
                }
            } else {
                SceneIndirectRecord *m = e->indirect;
                if (m != NULL) {
                    if (m->effect != NULL) {
                        enable_indirect_tev(tex = m->effect, m->sampler, m->scale, 0);
                        set_texture_list(scene_material_root->texlist);
                        set_material_alpha_compare_reference(scene_material_root->flags);
                        draw_ginja_object(node);
                        disable_indirect_tev(tex, 0);
                    }
                }
            }
        } else {
            set_material_alpha_compare_reference(scene_material_root->flags);
            draw_ginja_object(node);
        }
        if (e->flags & 0x10) {
            TScene::apply_single_screen_state();
        }
        if (e->flags & 2) {
            model_render_flags &= ~1;
        }
        if (e->flags & 1) {
            end_effect_render();
        }
        if (active_scene_callback != NULL) {
            active_scene_callback(e->flags);
        }
    }
}

void TScene::render_animated_map_section(SceneMaterialSection *scene_material_section, s32 flagged_only) {
    TEffIndirect *texture;
    SceneMaterialAnimated *e;
    s32 i;
    NJS_OBJECT *node;
    for (i = 0, e = scene_material_section->animated; i < scene_material_section->animatedCount; i++, e++) {
        if ((flagged_only != 0) && (!(e->flags & 0x10000))) {
            continue;
        }
        if (e->node == 0) {
            continue;
        }
        if (e->motion == 0) {
            continue;
        }
        if ((reflection_pass_active == 1) && (!(e->flags & 0x100))) {
            continue;
        }
        if ((reflection_pass_active == 0) && (e->flags & 0x100)) {
            continue;
        }
        if (e->flags & 1) {
            begin_effect_render();
        }
        if (e->flags & 2) {
            model_render_flags |= 1;
        }
        node = resolve_indirect_object_record(this, e);
        if (e->flags & 0x10) {
            Vec v;
            Angle3 a;
            v.x = node->pos[0];
            v.y = node->pos[1];
            v.z = node->pos[2];
            vec3_add_to(&v, &scene_material_section->position);
            a.x = node->ang[0] + scene_material_section->angles[0];
            a.y = node->ang[1] + scene_material_section->angles[1];
            a.z = node->ang[2] + scene_material_section->angles[2];
            render_projected_shadow_receiver(&v.x, &a.x);
        }
        if (map_section_render_callback != 0) {
            Vec v;
            Angle3 a;
            v.x = node->pos[0];
            v.y = node->pos[1];
            v.z = node->pos[2];
            vec3_add_to(&v, &scene_material_section->position);
            a.x = node->ang[0] + scene_material_section->angles[0];
            a.y = node->ang[1] + scene_material_section->angles[1];
            a.z = node->ang[2] + scene_material_section->angles[2];
            map_section_render_callback(&v, &a, e->flags);
        }
        if (e->flags & 0x200) {
            SceneIndirectRecord *m = e->indirect;
            if (m != 0) {
                TEffIndirect *tex = m->effect;
                if (tex != 0) {
                    enable_indirect_tev(texture = tex, m->sampler, m->scale, 0);
                    set_texture_list(scene_material_root->texlist);
                    set_material_alpha_compare_reference(scene_material_root->flags);
                    draw_ginja_model_with_motion(node, e->motion, e->frame);
                    disable_indirect_tev(texture, 0);
                }
            }
        } else if (is_split_screen_active() == 1) {
            set_material_alpha_compare_reference(scene_material_root->flags);
            draw_ginja_object(node);
        } else {
            set_material_alpha_compare_reference(scene_material_root->flags);
            draw_ginja_model_with_motion(node, e->motion, e->frame);
        }
        if (e->flags & 0x10) {
            TScene::apply_single_screen_state();
        }
        if (e->flags & 2) {
            model_render_flags &= ~1;
        }
        if (e->flags & 1) {
            end_effect_render();
        }
        if (active_scene_callback != 0) {
            active_scene_callback(e->flags);
        }
    }
}

void TScene::cull_sections_within_map_radius() {
    Vec dir;
    Vec d;
    Vec up = map_radius_cull_view_axis;
    Vec p;
    f32 far2;
    SceneMaterialSection *sec;
    s32 i;

    if (scene_material_root == NULL) {
        return;
    }
    visible_section_count = 0;
    far2 = scene_material_root->radius * scene_material_root->radius;
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, camera_ctrl_instance->yaw);
    rotate_vector_by_matrix(0, &up, &dir);
    normalize_vector(&dir);
    pop_matrices(1);

    sec = scene_material_root->sections;
    for (i = 0; i < scene_material_root->count; i++) {
        if (sec->flags & 0x80000) {
            update_room_object_visibility(sec);
            sec++;
        } else {
            f32 dist;
            f32 dot;
            p.x = sec->position.x;
            p.y = 0.0f;
            p.z = sec->position.z;
            d.x = p.x - camera_ctrl_instance->pos.x;
            d.y = 0.0f;
            d.z = p.z - camera_ctrl_instance->pos.z;
            dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist < sec->radius * sec->radius) {
                sec->flags |= 0x10000;
                sec++;
                visible_section_count++;
            } else if (dist > far2) {
                sec->flags &= ~0x10000;
                sec++;
            } else {
                normalize_vector(&d);
                dot = vec3_dot(&dir, &d);
                if (dot < 0.0f) {
                    sec->flags &= ~0x10000;
                    sec++;
                } else if (dot >= 0.0f && dot < 0.5f) {
                    push_matrix_from(identity_matrix);
                    rotate_matrix_y(0, camera_ctrl_instance->fov);
                    rotate_vector_by_matrix(0, &dir, &up);
                    normalize_vector(&up);
                    pop_matrices(1);
                    if (is_within_view_edge(&p, &d, &up, sec->radius)) {
                        sec->flags |= 0x10000;
                        sec++;
                        visible_section_count++;
                    } else {
                        push_matrix_from(identity_matrix);
                        rotate_matrix_y(0, -camera_ctrl_instance->fov);
                        rotate_vector_by_matrix(0, &dir, &up);
                        normalize_vector(&up);
                        pop_matrices(1);
                        if (is_within_view_edge(&p, &d, &up, sec->radius)) {
                            sec->flags |= 0x10000;
                            sec++;
                            visible_section_count++;
                        } else {
                            goto clear;
                        }
                    }
                } else {
                    sec->flags |= 0x10000;
                    sec++;
                    visible_section_count++;
                }
            }
        }
        continue;
    clear:
        sec->flags &= ~0x10000;
        sec++;
    }
}

s32 TScene::check_object_in_view_cone(SceneMaterialSection *section, Vec *pos, Vec *dir, s32 angle) {
    Vec c;
    Vec a;
    Vec b;
    f32 r2;
    f32 g2;
    f32 k;
    f32 z;
    f32 x;
    f32 dist2;
    f32 d;
    k = 0.0f;
    x = section->position.x;
    a.x = x;
    a.y = k;
    z = section->position.z;
    a.z = z;
    b.x = x - pos->x;
    b.y = k;
    b.z = z - pos->z;
    dist2 = b.x * b.x + b.y * b.y + b.z * b.z;
    r2 = section->radius * section->radius;
    g2 = scene_material_root->radius * scene_material_root->radius;
    if (dist2 < r2) {
        section->flags |= 0x10000;
        return 1;
    }
    if (dist2 > g2) {
        section->flags &= ~0x10000;
        return 0;
    }
    normalize_vector(&b);
    d = vec3_dot(dir, &b);
    if (d < 0.0f) {
        section->flags &= ~0x10000;
        return 0;
    }
    if (d >= 0.0f && d < 0.5f) {
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, angle);
        rotate_vector_by_matrix(0, dir, &c);
        normalize_vector(&c);
        pop_matrix();
        if (is_within_view_edge(&a, &b, &c, section->radius)) {
            section->flags |= 0x10000;
            return 1;
        }
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, -angle);
        rotate_vector_by_matrix(0, dir, &c);
        normalize_vector(&c);
        pop_matrix();
        if (is_within_view_edge(&a, &b, &c, section->radius)) {
            section->flags |= 0x10000;
            return 1;
        }
    } else {
        section->flags |= 0x10000;
        return 1;
    }
    section->flags &= ~0x10000;
    return 0;
}

void TScene::cull_sections() {
    static f32 s_near = 520.0f;
    static f32 s_far = 800.0f;
    static f32 s_pad = 80.0f;
    Vec dir;
    Vec d;
    Vec up = section_cull_view_axis;
    Vec p;
    Vec v;
    s32 i;
    SceneMaterialSection *sec;

    if (scene_material_root == NULL) {
        return;
    }
    if (is_split_screen()) {
        s_near = 480.0f;
        s_far = 500.0f;
    } else {
        s_near = 600.0f;
        s_far = scene_material_root->radius;
    }
    visible_section_count = 0;
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, camera_ctrl_instance->yaw);
    rotate_vector_by_matrix(0, &up, &dir);
    normalize_vector(&dir);
    pop_matrix();

    sec = scene_material_root->sections;
    for (i = 0; i < scene_material_root->count; i++) {
        if (sec->flags & 0x80000) {
            update_room_object_visibility(sec);
            sec++;
        } else {
            f32 dist;
            f32 dot;
            p.x = sec->position.x;
            p.y = 0.0f;
            p.z = sec->position.z;
            d.x = p.x - camera_ctrl_instance->pos.x;
            d.y = 0.0f;
            d.z = p.z - camera_ctrl_instance->pos.z;
            dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist < sec->radius * sec->radius) {
                sec->flags |= 0x10000;
                sec++;
                visible_section_count++;
            } else if (dist > s_far * s_far) {
                sec->flags &= ~0x10000;
                sec++;
            } else {
                normalize_vector(&d);
                dot = vec3_dot(&dir, &d);
                if (dot < 0.0f) {
                    sec->flags &= ~0x10000;
                    sec++;
                } else if (dot >= 0.0f && dot < 0.5f) {
                    push_matrix_from(identity_matrix);
                    rotate_matrix_y(0, camera_ctrl_instance->fov);
                    rotate_vector_by_matrix(0, &dir, &up);
                    normalize_vector(&up);
                    pop_matrices(1);
                    if (is_within_view_edge(&p, &d, &up, sec->radius)) {
                        sec->flags |= 0x10000;
                        sec++;
                        visible_section_count++;
                    } else {
                        push_matrix_from(identity_matrix);
                        rotate_matrix_y(0, -camera_ctrl_instance->fov);
                        rotate_vector_by_matrix(0, &dir, &up);
                        normalize_vector(&up);
                        pop_matrices(1);
                        if (is_within_view_edge(&p, &d, &up, sec->radius)) {
                            sec->flags |= 0x10000;
                            sec++;
                            visible_section_count++;
                        } else {
                            goto clear;
                        }
                    }
                } else {
                    sec->flags |= 0x10000;
                    sec++;
                    visible_section_count++;
                }
            }
        }
        continue;
    clear:
        sec->flags &= ~0x10000;
        sec++;
    }

    sec = scene_material_root->sections;
    for (i = 0; i < scene_material_root->count; i++, sec++) {
        if (sec->flags & 0x100000) {
            SceneMaterialStatic *st = sec->objects;
            s32 j;
            for (j = 0; j < sec->count; j++, st++) {
                NJS_OBJECT *n = resolve_indirect_node_record(this, st);
                f32 *center = static_cast<SceneModel *>(n->model)->center;
                v.x = center[0] + (sec->position.x + n->pos[0]);
                v.y = center[1] + (sec->position.y + n->pos[1]);
                v.z = center[2] + (sec->position.z + n->pos[2]);
                if (is_in_view_depth(&v, s_near + s_pad, 100.0f)) {
                    st->flags |= 0x10000;
                } else {
                    st->flags &= ~0x10000;
                }
            }
            {
                SceneMaterialAnimated *an = sec->animated;
                for (j = 0; j < sec->animatedCount; j++, an++) {
                    NJS_OBJECT *n = resolve_indirect_object_record(this, an);
                    v.x = sec->position.x + n->pos[0];
                    v.y = sec->position.y + n->pos[1];
                    v.z = sec->position.z + n->pos[2];
                    if (is_in_view_depth(&v, s_near + s_pad, 100.0f)) {
                        an->flags |= 0x10000;
                    } else {
                        an->flags &= ~0x10000;
                    }
                }
            }
        }
    }
}

#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off

void TScene::update_room_visibility_from_camera() {
    Vec dir;
    Vec fwd;
    Vec out;
    RoomVisibilityTable *tbl;
    s32 j;
    RoomVisibilityEntry *e;
    s16 *ids;
    SceneMaterialSection *room;
    s32 sec;
    s32 i;
    f32 d;
    sec = find_section_at_position(&camera_ctrl_instance->pos);
    if (sec < 0) {
        cull_sections_within_map_radius();
        return;
    }
    tbl = static_cast<RoomVisibilityTable *>(floor_bin_buffer);
    for (i = 0, e = tbl->entries; i < tbl->count; e++, i++) {
        if (e->id == sec) {
            break;
        }
    }
    if (i >= tbl->count) {
        cull_sections_within_map_radius();
        return;
    }
    room = find_scene_room_by_id(sec);
    if (room != NULL) {
        room->flags |= 0x10000;
    }
    tbl = (RoomVisibilityTable *)((u8 *)tbl + tbl->count * sizeof(RoomVisibilityEntry));
    ids = (s16 *)tbl->entries;
    for (j = 0; j < e->count; j++) {
        room = find_scene_room_by_id(ids[e->start + j]);
        if (room != NULL) {
            d = xz_distance_squared(&room->position, &camera_ctrl_instance->pos);
            if (d < room->radius * room->radius) {
                room->flags |= 0x10000;
            } else {
                VecCopy(&dir, &room->position);
                subtract_vector(&dir, &camera_ctrl_instance->pos);
                normalize_vector(&dir);
                fwd.x = 0.0f;
                fwd.y = 0.0f;
                fwd.z = -1.0f;
                push_matrix_from(identity_matrix);
                rotate_matrix_y(0, camera_ctrl_instance->yaw);
                rotate_vector_by_matrix(0, &fwd, &out);
                pop_matrix();
                normalize_vector(&out);
                if (vec3_dot(&dir, &out) < 0.0f) {
                    room->flags &= ~0x10000;
                } else if (d < scene_material_root->radius * scene_material_root->radius) {
                    room->flags |= 0x10000;
                } else {
                    room->flags &= ~0x10000;
                }
            }
        }
    }
    {
        Vec w = room_visibility_view_axis;
        Vec out2;
        SceneMaterialSection *s;
        s32 k;
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, camera_ctrl_instance->yaw);
        rotate_vector_by_matrix(0, &w, &out2);
        normalize_vector(&out2);
        pop_matrix();
        s = scene_material_root->sections;
        for (k = 0; k < scene_material_root->count; k++, s++) {
            if (s->flags & 0x80000) {
                update_room_object_visibility(s);
            } else if (s->id < 0) {
                check_object_in_view_cone(s, &camera_ctrl_instance->pos, &out2, camera_ctrl_instance->fov);
            }
        }
    }
}

#pragma pop

void TScene::update_records_in_range() {
    f32 r;
    f32 r2;
    s32 i;
    Vec v = camera_ctrl_instance->pos;
    r = scene_material_root->radius + visibility_radius_margin;
    r2 = r * r;
    for (i = 0; i < scene_material_root->count; i++) {
        SceneMaterialSection *rec = &scene_material_root->sections[i];
        if (xz_distance_squared(&v, &rec->position) < r2) {
            rec->flags |= 0x10000;
        } else {
            rec->flags &= ~0x10000;
        }
    }
}

void TScene::update_room_object_visibility(SceneMaterialSection *room) {
    SceneMaterialStatic *object;
    s32 i;
    SceneMaterialAnimated *anim;
    i = 0;
    room->flags |= 0x10000;
    for (object = room->objects; i < room->count; i++, object++) {
        if (object->node != NULL) {
            if (is_node_visible(resolve_indirect_node_record(this, object), 10000.0f, 100.0f)) {
                object->flags |= 0x10000;
            } else {
                object->flags &= ~0x10000;
            }
        }
    }
    for (anim = room->animated, i = 0; i < room->animatedCount; i++, anim++) {
        if (anim->node != NULL) {
            if (is_node_visible(resolve_indirect_object_record(this, anim), 10000.0f, 100.0f)) {
                anim->flags |= 0x10000;
            } else {
                anim->flags &= ~0x10000;
            }
        }
    }
}

BOOL TScene::is_in_view_depth(Vec *pos, f32 depth, f32) {
    Vec view;
    matrix_mult_vec(NULL, pos, &view);
    if (view.z > 0.0f) {
        return FALSE;
    }
    if (view.z < -depth) {
        return FALSE;
    }
    return TRUE;
}

s32 TScene::is_node_visible(NJS_OBJECT *node, f32 depth, f32 near_depth) {
    if (node->model != NULL && camera_ctrl_instance != NULL) {
        Vec *pos = (Vec *)node->pos;
        f32 distance = xz_distance_squared(&camera_ctrl_instance->pos, pos);
        f32 radius = static_cast<SceneModel *>(node->model)->radius;
        if (distance < radius * radius) {
            return 1;
        }
        return is_in_view_depth(pos, depth, near_depth);
    }
    return 0;
}

s32 TScene::is_within_view_edge(Vec *pos, Vec *dir, Vec *edge, f32 radius) {
    Line line;
    Vec closest;
    if (vec3_dot(dir, edge) < 0.0f) {
        return 0;
    }
    line.origin.x = camera_ctrl_instance->pos.x;
    line.origin.y = 0.0f;
    line.origin.z = camera_ctrl_instance->pos.z;
    line.direction.x = edge->x;
    line.direction.y = edge->y;
    line.direction.z = edge->z;
    return project_point_onto_line(pos, &line, &closest) <= radius;
}

void TScene::advance_scene_object_animations() {
    SceneMaterialSection *g;
    s32 i;
    SceneMaterialAnimated *a;
    s32 j;
    if (scene_material_root == NULL) {
        return;
    }
    g = scene_material_root->sections;
    for (i = 0; i < scene_material_root->count; i++, g++) {
        a = g->animated;
        for (j = 0; j < g->animatedCount; j++, a++) {
            a->flags &= ~0x40000;
        }
    }
    g = scene_material_root->sections;
    for (i = 0; i < scene_material_root->count; i++, g++) {
        a = g->animated;
        for (j = 0; j < g->animatedCount; j++, a++) {
            if (!(a->flags & 0x40000)) {
                a->frame += a->speed;
                if (a->motion != NULL && a->frame > (a->motion->nbFrame - 1)) {
                    a->frame = 0.0f;
                }
                a->flags |= 0x40000;
            }
        }
    }
}

void TScene::dispatch_material_animation() {
    typedef void (TScene::*MaterialTicker)();
    static MaterialTicker fns[2] = {
        &TScene::tick_material_fmt1,
        &TScene::tick_material_fmt2,
    };
    (this->*fns[scene_format_index])();
}

void TScene::tick_material_fmt1() {
    SceneMaterialSection *room;
    s32 section;
    SceneMaterialStatic *object;
    s32 i;
    SceneMaterialAnimated *anim;
    NJS_OBJECT *node;
    SceneMaterialUv *uv;
    if (texture_animation_buffer == NULL || scene_material_root == NULL) {
        return;
    }
    room = scene_material_root->sections;
    for (section = 0; section < scene_material_root->count; section++, room++) {
        SceneMaterialStatic *o2;
        s32 k;
        o2 = room->objects;
        for (k = 0; k < room->count; k++, o2++) {
            o2->flags &= ~0x20000;
        }
        {
            SceneMaterialAnimated *a2;
            s32 k2;
            a2 = room->animated;
            for (k2 = 0; k2 < room->animatedCount; k2++, a2++) {
                a2->flags &= ~0x20000;
            }
        }
    }
    room = scene_material_root->sections;
    for (section = 0; section < scene_material_root->count; section++, room++) {
        object = room->objects;
        for (i = 0; i < room->count; i++, object++) {
            if (object->flags & 0x20000) {
                continue;
            }
            if (object->flags & 0x04000000) {
                continue;
            }
            node = resolve_indirect_node_record(this, object);
            if (object->flags & 0x20) {
                uv = object->uv;
                uv->u += uv->du;
                uv->v += uv->dv;
                if (fabs_float(uv->u) >= 1.0f || fabs_float(uv->v) >= 1.0f) {
                    GinjaModel *model = node->ginja_model;
                    scroll_ginja_mesh_uvs(model, (s32)uv->u, (s32)uv->v, uv->texture, 1);
                    uv->u -= (f32)(s32)uv->u;
                    uv->v -= (f32)(s32)uv->v;
                }
            }
            if (object->flags & 0x40) {
                object->cycle->timer--;
                if (object->cycle->timer < 0) {
                    object->cycle->index++;
                    load_texture_sequence_frame(this, object->cycle);
                    set_ginja_model_texture_slot(node->ginja_model, object->cycle->texture);
                    if (object->flags & 0x20) {
                        object->uv->texture = object->cycle->texture;
                    }
                }
            }
            object->flags |= 0x20000;
        }
        anim = room->animated;
        for (i = 0; i < room->animatedCount; i++, anim++) {
            if (anim->flags & 0x20000) {
                continue;
            }
            if (anim->flags & 0x04000000) {
                continue;
            }
            node = resolve_indirect_object_record(this, anim);
            if (anim->flags & 0x20) {
                uv = anim->uv;
                uv->u += uv->du;
                uv->v += uv->dv;
                if (uv->u >= 1.0f || uv->v >= 1.0f) {
                    GinjaModel *model = node->ginja_model;
                    scroll_ginja_mesh_uvs(model, (s32)uv->u, (s32)uv->v, uv->texture, 1);
                    uv->u -= (f32)(s32)uv->u;
                    uv->v -= (f32)(s32)uv->v;
                }
            }
            if (anim->flags & 0x40) {
                anim->cycle->timer--;
                if (anim->cycle->timer < 0) {
                    anim->cycle->index++;
                    load_texture_sequence_frame(this, anim->cycle);
                    set_ginja_model_texture_slot(node->ginja_model, anim->cycle->texture);
                }
            }
            anim->flags |= 0x20000;
        }
    }
    PPCSync();
}

void TScene::tick_material_fmt2() {
    SceneMaterialSection *room;
    s32 section;
    SceneMaterialStatic *object;
    s32 i;
    SceneMaterialAnimated *anim;
    NJS_OBJECT *node;
    SceneMaterialUv *uv;
    if (texture_animation_buffer == NULL || scene_material_root == NULL) {
        return;
    }
    room = scene_material_root->sections;
    for (section = 0; section < scene_material_root->count; section++, room++) {
        SceneMaterialStatic *o2;
        s32 k;
        o2 = room->objects;
        for (k = 0; k < room->count; k++, o2++) {
            o2->flags &= ~0x20000;
        }
        {
            SceneMaterialAnimated *a2;
            s32 k2;
            a2 = room->animated;
            for (k2 = 0; k2 < room->animatedCount; k2++, a2++) {
                a2->flags &= ~0x20000;
            }
        }
    }
    room = scene_material_root->sections;
    for (section = 0; section < scene_material_root->count; section++, room++) {
        object = room->objects;
        for (i = 0; i < room->count; i++, object++) {
            if (object->flags & 0x20000) {
                continue;
            }
            if (object->flags & 0x04000000) {
                continue;
            }
            node = resolve_indirect_node_record(this, object);
            if (object->flags & 0x20) {
                uv = object->uv;
                uv->u += uv->du;
                uv->v += uv->dv;
                if (fabs_float(uv->u) >= 1.0f || fabs_float(uv->v) >= 1.0f) {
                    if (uv->buffer != NULL) {
                        uv->buffer->offset_position((s32)((s32)uv->u), (s32)((s32)uv->v));
                    }
                    uv->u -= (f32)(s32)uv->u;
                    uv->v -= (f32)(s32)uv->v;
                }
            }
            if (object->flags & 0x40) {
                object->cycle->timer--;
                if (object->cycle->timer < 0) {
                    object->cycle->index++;
                    load_texture_sequence_frame(this, object->cycle);
                    set_ginja_model_texture_slot(node->ginja_model, object->cycle->texture);
                    if (object->flags & 0x20) {
                        object->uv->texture = object->cycle->texture;
                    }
                }
            }
            object->flags |= 0x20000;
        }
        anim = room->animated;
        for (i = 0; i < room->animatedCount; i++, anim++) {
            if (anim->flags & 0x20000) {
                continue;
            }
            if (anim->flags & 0x04000000) {
                continue;
            }
            node = resolve_indirect_object_record(this, anim);
            if (anim->flags & 0x20) {
                uv = anim->uv;
                uv->u += uv->du;
                uv->v += uv->dv;
                if (uv->u >= 1.0f || uv->v >= 1.0f) {
                    if (uv->buffer != NULL) {
                        uv->buffer->offset_position((s32)((s32)uv->u), (s32)((s32)uv->v));
                    }
                    uv->u -= (f32)(s32)uv->u;
                    uv->v -= (f32)(s32)uv->v;
                }
            }
            if (anim->flags & 0x40) {
                anim->cycle->timer--;
                if (anim->cycle->timer < 0) {
                    anim->cycle->index++;
                    load_texture_sequence_frame(this, anim->cycle);
                    set_ginja_model_texture_slot(node->ginja_model, anim->cycle->texture);
                }
            }
            anim->flags |= 0x20000;
        }
    }
    PPCSync();
}

SceneMaterialSection *find_scene_room_by_id(s32 id) {
    s32 i;
    s16 count = scene_material_root->count;
    for (i = 0; i < count; i++) {
        if (scene_material_root->sections[i].id == id) {
            return &scene_material_root->sections[i];
        }
    }
    return NULL;
}

s32 TScene::find_player_section(u16 client_id) {
    TObjPlayer *player;

    player = get_player_by_client_id(client_id);
    if (player != NULL) {
        return find_section_at_position(&player->position);
    }
    return -1;
}

s32 find_section_at_position(Vec *pos) {
    SceneMaterialSection *r;
    s32 best = -1;
    s32 i;
    f32 bestd;
    if (scene_material_root == NULL) {
        return -1;
    }
    bestd = 1000000000.0f;
    r = scene_material_root->sections;
    for (i = 0; i < scene_material_root->count; i++, r++) {
        if (r->id >= 0) {
            f32 d = xyz_distance_squared(pos, &r->position);
            if (!(d > r->radius * r->radius) && d < bestd) {
                bestd = d;
                best = r->id;
            }
        }
    }
    return best;
}

s32 is_current_area_item_enabled() {
    return is_item_area_enabled(get_current_floor_area());
}

s32 is_item_area_enabled(s32 area) {
    s32 i = 0;
    while (item_disabled_area_table[i] != -1) {
        if (area == item_disabled_area_table[i++])
            return 0;
    }
    return 1;
}

floor_area get_current_floor_area() {
    return current_floor_area_type;
}

void set_current_floor_area(s32 floor) {
    FloorMapSelection selection;
    current_floor_index = floor;
    if (get_floor_map_selection(floor, &selection) == 1) {
        current_floor_area_type = (floor_area)selection.area;
    }
}

s32 is_boss_area() {
    s32 area = get_current_floor_area();
    s32 i = 0;
    while (boss_area_id_table[i] != -1) {
        if (area == boss_area_id_table[i++])
            return 1;
    }
    return 0;
}

s32 is_warp_excluded_area(s32 area) {
    s32 i = 0;
    while (boss_area_id_table[i] != -1) {
        if (area == boss_area_id_table[i++])
            return 1;
    }
    return 0;
}

s32 TContainerAncient01::is_global_state_in_table() {
    GroupSelectionAreaList t = group_selection_area_id_table;
    s32 area = get_current_floor_area();
    s32 i;
    for (i = 0; t.areas[i] != -1;) {
        if (area == t.areas[i++]) {
            return 1;
        }
    }
    return 0;
}

void TScene::set_id(void (*callback)(Vec *pos, Angle3 *angles, u32 flags)) {
    map_section_render_callback = callback;
}

void TScene::set_active_scene(void (*callback)(s32 flags)) {
    active_scene_callback = callback;
}

void TScene::set_instance(void (*callback)(void)) {
    render_callback = callback;
}

NJS_OBJECT *resolve_indirect_node_record(void *, SceneMaterialStatic *record) {
    if (record->flags & 0x200) {
        return record->indirect->node;
    }
    return record->node;
}

NJS_OBJECT *resolve_indirect_object_record(void *, SceneMaterialAnimated *record) {
    if (record->flags & 0x200) {
        return record->indirect->node;
    }
    return record->node;
}

s32 player_auxiliary_surfaces_enabled() {
    SurfaceAreaTable table = player_auxiliary_surface_flag_table;
    return table.enabled[get_current_floor_area()];
}

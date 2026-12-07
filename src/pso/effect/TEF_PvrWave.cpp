#include "types.h"
#include "pso/effect/TEF_PvrWave.h"
#include "pso/render/TTextureWave.h"
#include "pso/system/scene/TSceneMaterial.h"

const char *TEF_PvrWave::class_name = "TEF_PvrWave";

SceneMaterialRoot *get_scene_material_root() {
    return scene_material_root;
}

TEF_PvrWave::TEF_PvrWave(TObject *parent, u8 *image, u8 *displacement_map, s32 index) : TObject(parent) {
    NJS_TEXLIST *list;
    m_name = class_name;
    texture_index = index;
    wave = new TTextureWave(&texture_list);
    wave->init_image_buffer(image, displacement_map);
    list = get_scene_material_root()->texlist;
    saved_entry.texture = list->textures[index].texture;
    saved_entry.attr = list->textures[index].attr;
    saved_entry.filename = list->textures[index].filename;
    list->textures[index].texture = texture_list.textures->texture;
    list->textures[index].attr = texture_list.textures->attr;
    list->textures[index].filename = texture_list.textures->filename;
}

TEF_PvrWave::~TEF_PvrWave() {
    NJS_TEXLIST *list;
    list = get_scene_material_root()->texlist;
    list->textures[texture_index].texture = saved_entry.texture;
    list->textures[texture_index].attr = saved_entry.attr;
    list->textures[texture_index].filename = saved_entry.filename;
    delete wave;
}

void TEF_PvrWave::run_task() {
    wave->update_texture_wave_image();
}

void TEF_PvrWave::render() {}

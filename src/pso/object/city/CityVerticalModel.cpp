#include <ginja/GinjaMaterial.h>
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixStack.h>
#include "pso/object/city/CityVerticalModel.h"
#include "pso/object/city/CityTraffic.h"
#include <ginja/MatrixStack.h>
#include "pso/object/TObjCityVerticalModel.h"
#include <ginja/TextureState.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/task/TMainTask.h"

TObjCityVerticalModel::TObjCityVerticalModel(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    apply_object_set_data(set_data);
    state = CITY_VERTICAL_MODEL_RISE;
    last_state = CITY_VERTICAL_MODEL_SINK;
    wait_timer = 0;
    y_offset = 0.0f;
}

TObjCityVerticalModel::~TObjCityVerticalModel() {}

TObjBase *create_city_vertical_model(ObjectSetData *set_data) {
    return new TObjCityVerticalModel(tl_05, set_data);
}

void TObjCityVerticalModel::run_task() {
    switch (state) {
    case CITY_VERTICAL_MODEL_WAIT:
        wait_timer--;
        if (wait_timer <= 0) {
            wait_timer = 300;
            if (last_state == CITY_VERTICAL_MODEL_SINK) {
                state = CITY_VERTICAL_MODEL_RISE;
                y_offset = -200.0f;
                return;
            }
            state = CITY_VERTICAL_MODEL_SINK;
            y_offset = 200.0f;
        }
        break;
    case CITY_VERTICAL_MODEL_RISE:
        y_offset += 2.0f;
        if (y_offset >= 200.0f) {
            last_state = CITY_VERTICAL_MODEL_RISE;
            state = CITY_VERTICAL_MODEL_WAIT;
        }
        break;
    case CITY_VERTICAL_MODEL_SINK:
        y_offset -= 2.0f;
        if (y_offset <= -200.0f) {
            last_state = CITY_VERTICAL_MODEL_SINK;
            state = CITY_VERTICAL_MODEL_WAIT;
        }
        break;
    }
}

void TObjCityVerticalModel::render() {
    if (state != CITY_VERTICAL_MODEL_WAIT) {
        if (!update_object_view_visibility(600.0f, 50.0f)) {
            y_offset = y_offset;
            return;
        }
        set_texture_list(city_common_texture_list);
        push_matrix();
        post_translate_matrix(&position.x);
        translate_matrix(0, 0.0f, y_offset, 0.0f);
        rotate_matrix_y(0, rotation.y);
        draw_ginja_object(get_city_common_model(8));
        pop_matrix();
    }
}

void TObjCityVerticalModel::start_rising(s32) {
    y_offset = 0.0f;
    state = CITY_VERTICAL_MODEL_RISE;
}

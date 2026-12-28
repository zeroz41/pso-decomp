#include "types.h"
#include "pso/macros.h"
#include "pso/player/PhotonChairSeat.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/player/TPlyPhotonChair.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "pso/object/base/EntityId.h"

void PhotonChairSeat::reset() {
    animation = get_no_action();
    owner_id = NO_ENTITY_ID;
    delay_6xB0 = delay_6xAF = pad_4 = 0;
}

PhotonChairSeat::~PhotonChairSeat() {}

int PhotonChairSeat::create_chair() {
    TPlyPhotonChair *chair;

    for (TPlyPhotonChair *node = (TPlyPhotonChair *)tl_05->m_down; node != NULL;
         node = (TPlyPhotonChair *)node->m_next) {
        if (node->has_name(TPlyPhotonChair::class_name) && owner_id == node->get_owner_id() &&
            node->is_owner_seated()) {
            return 0;
        }
    }
    chair = new TPlyPhotonChair(owner_id, tl_05);
    if (chair == NULL) {
        return 0;
    }
    return 1;
}

void PhotonChairSeat::update() {}

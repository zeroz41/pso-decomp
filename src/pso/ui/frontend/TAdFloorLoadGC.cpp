#include "pso/ui/frontend/TAdFloorLoadGC.h"
#include "pso/ui/frontend/TAdFloorLoadCamGC.h"
#include "pso/ui/frontend/TAdFloorLoadPrtGC.h"

#include "types.h"
#include "pso/system/task/TObject.h"

const char *TAdFloorLoadGC_class_name = "TAdFloorLoadGC";
void TAdFloorLoadGC::setup() {  }

void TAdFloorLoadGC::cleanup() {  }

TAdFloorLoadGC::TAdFloorLoadGC(TObject *parent, s32 mode) : TObject(parent) {
    this->m_name = TAdFloorLoadGC_class_name;
    new TAdFloorLoadCamGC(this, mode);
    new TAdFloorLoadPrtGC(this);
}

TAdFloorLoadGC::~TAdFloorLoadGC() {}
void TAdFloorLoadGC::run_task() {  }

void TAdFloorLoadGC::render() {  }

#ifndef PSO_UI_CHARCREATE_TCHCREFFWALL_H
#define PSO_UI_CHARCREATE_TCHCREFFWALL_H

#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/system/NinjaTypes.h"

class TChCrEffWall : public TObject {
public:
    static const char *name;
    TChCrEffWall(TObject *_w1);
    virtual ~TChCrEffWall();
    virtual void render();
};

TChCrEffWall *create_TChCrEffWall(TObject *parent);

#endif

#ifndef PSO_BOSS_DARKFALZ_TBOSS4ZAKODRAWCREATE_H
#define PSO_BOSS_DARKFALZ_TBOSS4ZAKODRAWCREATE_H

#include "types.h"

class TObject;
class TBoss4ZakoDraw;

TBoss4ZakoDraw *create_boss4_zako_draw(TObject *parent);

// The flag behind is_ult_map (GameModeQueries.h), set by set_ult_map and cleared by clear_ult_map.
int get_ult_map_flag();

#endif

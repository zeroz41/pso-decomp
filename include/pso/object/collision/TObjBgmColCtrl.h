#ifndef PSO_OBJECT_COLLISION_TOBJBGMCOLCTRL_H
#define PSO_OBJECT_COLLISION_TOBJBGMCOLCTRL_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx.h>

// Pioneer 2 music zones, in the order of area_music_filename_table (BGM_ZONE_CITY plays the lobby theme).
enum bgm_zone_category_id {
    BGM_ZONE_SHOP = 0,
    BGM_ZONE_GUILD = 1,
    BGM_ZONE_MEDICAL = 2,
    BGM_ZONE_SOUTOKU = 3,
    BGM_ZONE_CITY = 4,
    BGM_ZONE_LABO = 5,
    BGM_ZONE_COUNT = 6,
};

// A row of the Pioneer 2 music zone tables: a TObjBgmCol at pos with trigger radius radius playing
// area_music_filename_table[category].
struct BgmZoneRow {
    Vec pos;
    f32 radius;
    s32 category;
};

struct TObjBgmColCtrl : public TObject {
    TObjBgmColCtrl(TObject *parent);
    virtual ~TObjBgmColCtrl();
    u32 start_delay; // frames run_task waits before it picks the music (3)
    static void play_lobby_theme_music();
    virtual void render();
    virtual void run_task();
    static void create_controller();
    static s32 is_active();
};

LAYOUT_ASSERT(TObjBgmColCtrl_size, sizeof(TObjBgmColCtrl) == 0x20);

int get_quest_bgm_issued_flag(void);

void create_bgm_col_zones(void);

#endif

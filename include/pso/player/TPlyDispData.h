#ifndef PSO_PLAYER_TPLYDISPDATA_H
#define PSO_PLAYER_TPLYDISPDATA_H

#include "types.h"
#include "pso/macros.h"
#include "pso/network/protocol/protocol.h"
#include "pso/system/NinjaTypes.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/player/PlayerStats.h"
#include "pso/player/TPlyDispConfig.h"

// The player's visual record, 0x50 bytes: the second part of the display data the server sends and the save file
// holds (TPlyDispData), TObjPlayer::appearance, and what character creation edits.
struct disp_data_part2 {
    void bswap();
    void clear();

    bool is_valid() {
        return false;
    };

    char name[16];
    u8 smth[8];
    u32 name_colour;
    u8 extra_model;
    u8 padding[15];
    u32 name_colour_checksum;
    s8 section_id;
    s8 char_class;
    s8 v2_flags;
    u8 version;
    u32 class_flags; // CLASS_FLAG_*

    // The appearance choices: fields by name, or by cm_appearance_kind_id through appearance_data.
    union {
        struct {
            s16 costume;
            s16 skin; // an android's body colour
            s16 face;
            s16 head;
            s16 hair;
            s16 hair_r;
            s16 hair_g;
            s16 hair_b;
        } parts;

        s16 appearance_data[8];
    };

    NJS_POINT2 proportions; // x the width; y the body height the mag scales its follow height by
};

LAYOUT_ASSERT(disp_data_part2_size, sizeof(disp_data_part2) == 0x50);

class TPlyDispData {
public:
    player_stats m_stats;
    disp_data_part2 m_disp_part2;
    TPlyDispConfig m_config;
    u8 m_tech_levels[20];
};

#endif

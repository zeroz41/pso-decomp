#ifndef PSO_OBJECT_ENDING_TOBJONLINEENDINGHEXLINE_H
#define PSO_OBJECT_ENDING_TOBJONLINEENDINGHEXLINE_H
#include "pso/system/task/TObject.h"
#include <stddef.h>
#include "types.h"

struct game_subcommand;
struct NJS_POINT2;

struct EndingHexPoint {
    s16 x;
    s16 y;
};

// The speed, scale, angle and point count of the ending's hex lines.
struct EndingHexLineParams {
    f32 speed;
    f32 scale;
    s32 angle;
    f32 count;
};

// The EndingHexLineParams field a 6x92 command sets: the sender's client id modulo 4.
enum ending_hex_line_param_id {
    ENDING_HEX_PARAM_SPEED = 0,
    ENDING_HEX_PARAM_SCALE = 1,
    ENDING_HEX_PARAM_ANGLE = 2,
    ENDING_HEX_PARAM_POINTS = 3,
};

class TObjOnlineEndingHexLine : public TObject {
public:
    TObjOnlineEndingHexLine(TObject *parent, EndingHexPoint *start);
    virtual ~TObjOnlineEndingHexLine();
    virtual void render();
    virtual void run_task();

public:
    EndingHexPoint points[32];
    f32 progress;

    void step_line();
    static s32 calc_rotated_hex_point(NJS_POINT2 *out, EndingHexPoint *point);
    static TObjOnlineEndingHexLine *create(TObject *parent, EndingHexPoint *start);

    // The live line parameters; TObjOnlineEndingHexMove eases them toward
    // online_ending_hex_line_param.
    static EndingHexLineParams hex_line_params;
};

LAYOUT_ASSERT(EndingHexLineSize, sizeof(TObjOnlineEndingHexLine) == 0xA0);
LAYOUT_ASSERT(EndingHexProgressOffset, offsetof(TObjOnlineEndingHexLine, progress) == 0x9C);

void copy_ending_hex_point(EndingHexPoint *point, const EndingHexPoint *source);
extern EndingHexLineParams online_ending_hex_line_state;
void reset_hex_line_params(void);

struct NJS_TEXLIST;
// The f512_multiplay texture list register_texture_f512_multiplay loads for the
// game start screens; release_texture_f512_multiplay releases it.
extern NJS_TEXLIST *multiplay_texture_f512_handle;
// Returns multiplay_texture_f512_handle.
NJS_TEXLIST *get_multiplay_texture_list();

void handle_6x92(game_subcommand *subcommand);

#endif

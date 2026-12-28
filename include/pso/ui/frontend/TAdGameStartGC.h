#ifndef PSO_UI_FRONTEND_TADGAMESTARTGC_H
#define PSO_UI_FRONTEND_TADGAMESTARTGC_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/TAdGameStartSubGC.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/byteswap.h"

class TAdGameStartShadowGC;
class TAdGameStartBackGC;
class TAdGameStartLineGC;
class TAdGameStartShineGC;

// The multiplayer GAME START banner: drops in one TAdGameStartSubGC letter per
// frame and, once create_effects() runs, its shadow, back, line and shine
// effects; any button press or the 60th frame tears it all down.
class TAdGameStartGC : public TObject {
public:
    TAdGameStartGC(TObject *parent);
    virtual ~TAdGameStartGC();
    virtual void run_task();
    virtual void render();

    void destroy_windows();
    void create_effects();
    s32 is_active();

    static void bswap_6x92(G_SetEndingHexLineParam_6x92 *cmd) {
        ((G_ClientIDHeader *)&cmd->header)->bswap();
        bswap_32(&cmd->client_id);
        bswap_32((u32 *)&cmd->value);
    }

    static void send_6x92(G_SetEndingHexLineParam_6x92 *cmd) {
        bswap_6x92(cmd);
        send_subcommand(cmd);
    }

    static void init_6x92(G_SetEndingHexLineParam_6x92 *p) {
        p->header.subcommand = SUBCMD_6x92_SET_ENDING_HEX_LINE_PARAM;
        p->header.size = 3;
    }

    GameStartLetterLayout m_letters[8];
    s32 m_frame;
    s32 m_active;
    TAdGameStartSubGC *m_letter_tasks[8];
    TAdGameStartShadowGC *m_shadow;
    TAdGameStartBackGC *m_back;
    TAdGameStartLineGC *m_line;
    TAdGameStartShineGC *m_shine;
};

LAYOUT_ASSERT(TAdGameStartGC_size, sizeof(TAdGameStartGC) == 0xD4);

void register_texture_f512_multiplay(void);
void release_texture_f512_multiplay();

#endif

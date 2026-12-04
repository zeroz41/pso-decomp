#ifndef PSO_PLAYER_TPLAYERLOBBYMARKER_H
#define PSO_PLAYER_TPLAYERLOBBYMARKER_H
#include "pso/system/task/TObject.h"
struct TObjPlayer;

class TPlayerLobbyMarker : public TObject {
public:
    TPlayerLobbyMarker(TObject *parent, u16 player_id, u8 material_index);
    // Creates the marker under player `client`'s object; NULL when that player does not exist.
    static TPlayerLobbyMarker *create(u16 client, u8 material_index);
    virtual void run_task();
    virtual void render();
    virtual ~TPlayerLobbyMarker();
    u8 get_material_index();
    u8 material_index;
    u8 flags;
    u16 player_id;
    s32 rotation;

public:
    void set_material_index(u8 v);
};

LAYOUT_ASSERT(LobbyMarker_size, sizeof(TPlayerLobbyMarker) == 0x24);
#endif

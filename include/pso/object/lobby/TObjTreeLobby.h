#ifndef PSO_OBJECT_LOBBY_TOBJTREELOBBY_H
#define PSO_OBJECT_LOBBY_TOBJTREELOBBY_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

struct BmlResource;

// The lobby potted snow-branch tree: shown while a lobby event runs, it
// fades in when the lobby connects and out when a lobby object takes over.
struct TObjTreeLobby : public TObjMapObject {
    TObjTreeLobby(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjTreeLobby();
    s32 fade_state; // 0 hidden, 2 fading in, 3 shown, 1 fading out
    virtual void render();
    virtual void run_task();
    static TObjBase *create(ObjectSetData *set_data);
    static void free_resources();
    static void load_resources();
    f32 fade_scale; // 0..1, the xz scale it fades in and out with

    static BmlResource *model_resource;
    static NJS_TEXLIST *lobby_texlist; // the lobby's shared texture list
};

LAYOUT_ASSERT(TObjTreeLobby_size, sizeof(TObjTreeLobby) == 0xD0);

#endif

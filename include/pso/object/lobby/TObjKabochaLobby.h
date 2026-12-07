#ifndef PSO_OBJECT_LOBBY_TOBJKABOCHALOBBY_H
#define PSO_OBJECT_LOBBY_TOBJKABOCHALOBBY_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

struct BmlResource;

// The lobby pumpkin: grows in while the LOBBY_EVENT_HALLOWEEN theme runs and
// shrinks away when it ends.
struct TObjKabochaLobby : public TObjMapObject {
    TObjKabochaLobby(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjKabochaLobby();
    s32 state; // 0 hidden, 2 growing, 3 shown, 1 shrinking
    virtual void render();
    virtual void run_task();
    static TObjBase *create(ObjectSetData *set_data);
    static void free_resources();
    static void load_resources();
    f32 scale; // the scale it grows and shrinks by

    static BmlResource *model_resource;
    static NJS_TEXLIST *lobby_texlist; // the lobby's shared texture list
};

LAYOUT_ASSERT(TObjKabochaLobby_size, sizeof(TObjKabochaLobby) == 0xD0);

#endif

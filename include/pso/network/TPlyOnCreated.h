#ifndef PSO_NETWORK_TPLYONCREATED_H
#define PSO_NETWORK_TPLYONCREATED_H
#include "pso/system/task/TObject.h"
#include "types.h"

struct TObjPlayer;

class TPlyOnCreated : public TObject {
public:
    TPlyOnCreated(s32 client, int (*callback)(TObjPlayer *));
    virtual void run_task();
    virtual ~TPlyOnCreated();
    u16 player_id;
    int (*callback)(TObjPlayer *);

public:
    static TPlyOnCreated *create(s32 client, int (*callback)(TObjPlayer *));
    static const char *class_name;
};

LAYOUT_ASSERT(TPlyOnCreated_size, sizeof(TPlyOnCreated) == 0x24);

#endif

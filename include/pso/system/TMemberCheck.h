#ifndef PSO_SYSTEM_TMEMBERCHECK_H
#define PSO_SYSTEM_TMEMBERCHECK_H

#include "pso/system/task/TObject.h"
#include "types.h"

class TWindowCheckBox;

enum party_gathered_id {
    PARTY_NOT_GATHERED = 0,  // a player is off Pioneer 2 or too far from the designated client
    PARTY_GATHERED = 1,      // every player is near the designated client
    PARTY_SINGLE_MEMBER = 2, // a one-member party
};

party_gathered_id check_party_gathered();

class TMemberCheck : public TObject {
public:
    static s32 previous_member_count;
    TMemberCheck(TObject *parent);
    virtual ~TMemberCheck();
    void update_member_proximity();
    void open_member_name_window();
    virtual void run_task();

    TWindowCheckBox *member_window;
    char names[4][24];
};

#endif

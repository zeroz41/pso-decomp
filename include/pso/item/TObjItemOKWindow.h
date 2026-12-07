#ifndef PSO_ITEM_TOBJITEMOKWINDOW_H
#define PSO_ITEM_TOBJITEMOKWINDOW_H

#include "pso/system/task/TObject.h"
#include "types.h"

struct TWindowMenu;
struct TWindowMessage;

class TObjItemOKWindow : public TObject {
public:
    char m_text[64];
    TWindowMenu *name_menu;    // shows the entered item name
    TWindowMenu *confirm_menu; // the yes/no choice get_result reads
    TWindowMessage *message_window;

    TObjItemOKWindow(TObject *parent);
    virtual ~TObjItemOKWindow();

    static TObjItemOKWindow *create(TObject *parent);
    s32 get_result();
    s32 is_done();
};

#endif

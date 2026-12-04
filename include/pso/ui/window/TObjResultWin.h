#ifndef PSO_UI_WINDOW_TOBJRESULTWIN_H
#define PSO_UI_WINDOW_TOBJRESULTWIN_H
#include "pso/system/task/TObject.h"
#include "types.h"

struct TWindowMessage;

struct ChallengeResultSummary {
    s32 stage_index;
    s32 reserved;
    s32 total_time;
};

struct ChallengeResultEntry {
    s32 time;
    char award_name[12];
    s32 rank;
};

struct ChallengeResultRecord {
    ChallengeResultSummary summary;
    ChallengeResultEntry previous;
    ChallengeResultEntry current;
};

class TObjResultWin : public TObject {
public:
    static const char *class_name;
    TWindowMessage *m_window;
    s32 m_close_requested;
    s32 m_countdown;
    char m_text[256];
    ChallengeResultRecord m_result;

    TObjResultWin(TObject *parent, const ChallengeResultRecord *result);
    virtual ~TObjResultWin();
    virtual void run_task();
    void build_result_text();
    void create_window();
    static TObjResultWin *create(const ChallengeResultRecord *result);
};

#include <stddef.h>
LAYOUT_ASSERT(ResultSummarySize, sizeof(ChallengeResultSummary) == 12);
LAYOUT_ASSERT(ResultEntrySize, sizeof(ChallengeResultEntry) == 20);
LAYOUT_ASSERT(ResultRecordSize, sizeof(ChallengeResultRecord) == 52);
LAYOUT_ASSERT(ResultBaseSize, sizeof(TObject) == 0x1C);
LAYOUT_ASSERT(ResultWindowSize, sizeof(TObjResultWin) == 0x15C);
LAYOUT_ASSERT(ResultWindowField, offsetof(TObjResultWin, m_window) == 0x1C);
LAYOUT_ASSERT(ResultCloseField, offsetof(TObjResultWin, m_close_requested) == 0x20);
LAYOUT_ASSERT(ResultTimerField, offsetof(TObjResultWin, m_countdown) == 0x24);
LAYOUT_ASSERT(ResultTextField, offsetof(TObjResultWin, m_text) == 0x28);
LAYOUT_ASSERT(ResultRecordField, offsetof(TObjResultWin, m_result) == 0x128);

int get_current_lobby_id(void);
ChallengeResultRecord *copy_challenge_result_record(ChallengeResultRecord *destination,
                                                    const ChallengeResultRecord *source);

struct ResultCopySummary {
    s32 stage_index, reserved, total_time;
};

struct ResultCopyEntry {
    s32 words[5];
};

struct ResultCopyRecord {
    ResultCopySummary summary;
    ResultCopyEntry previous, current;
};

#endif

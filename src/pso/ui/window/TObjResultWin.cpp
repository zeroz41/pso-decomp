#pragma defer_codegen off
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/system/TextGroup.h"
#include "pso/ui/window/TObjResultWin.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/scene/TScene.h"
#include "pso/system/ControllerInput.h"
#include <stdio.h>
#include <string.h>
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "ArrayCount.h"
#include "pso/system/ControllerInputState.h"
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

extern "C" {
__declspec(section ".rodata") extern const char TObjResultWin_class_name[];
__declspec(section ".rodata") extern const char challenge_result_time_format[];
__declspec(section ".rodata") extern const char challenge_result_total_time_format[];
__declspec(section ".rodata") extern const char challenge_result_indent[];
__declspec(section ".rodata") extern const char challenge_result_equal_time_text[];
__declspec(section ".rodata") extern const char challenge_result_slower_time_format[];
__declspec(section ".rodata") extern const char challenge_result_faster_time_format[];
__declspec(section ".rodata") extern const char challenge_result_value_format[];
__declspec(section ".rodata") extern const char challenge_result_changed_value_format[];
__declspec(section ".data") f32 challenge_result_window_extent[2] = { 270.0f, 256.0f };
__declspec(section ".sdata2") extern const char challenge_result_rank_none[] = "";
__declspec(section ".sdata2") extern const char challenge_result_rank_b[] = "B";
__declspec(section ".sdata2") extern const char challenge_result_rank_a[] = "A";
__declspec(section ".sdata2") extern const char challenge_result_rank_s[] = "S";
__declspec(section ".data")
const char *challenge_result_rank_labels[4] = { challenge_result_rank_none, challenge_result_rank_b,
                                                challenge_result_rank_a, challenge_result_rank_s };
__declspec(section ".sdata2") extern const char challenge_result_newline[] = "\n";

void TWindowMenu::disable_input() {
    menu_flags |= 0x40;
}
}
const char *TObjResultWin::class_name = TObjResultWin_class_name;

int get_current_lobby_id(void) {
    return current_lobby_id;
}

void TObjResultWin::build_result_text() {
    char tmp[40];
    s32 h;
    s32 m;
    s32 sec;
    s32 h2;
    s32 m2;
    s32 s2;
    s32 h3;
    s32 m3;
    s32 s3;
    s32 i;
    s32 d;
    char c;
    const char *n;
    for (i = 0; i < ARRAY_COUNT(m_text); i++) {
        m_text[i] = 0;
    }
    c = m_result.summary.stage_index + '1';
    split_challenge_time(m_result.current.time, &h, &m, &sec);
    sprintf(tmp, challenge_result_time_format, get_message_text(TEXT_GAME_MESSAGES_CLEAR_TIME),
            get_message_text(TEXT_GAME_MESSAGES_STAGE), c, h, m, sec);
    strncat(m_text, tmp, 48);
    if (m_result.summary.total_time != 0) {
        split_challenge_time(m_result.summary.total_time, &h2, &m2, &s2);
        sprintf(tmp, challenge_result_total_time_format, get_message_text(TEXT_GAME_MESSAGES_TOTAL_TIME), h2, m2, s2);
        strncat(m_text, tmp, 48);
    }
    if (m_result.previous.time == 0) {
        strncat(m_text, challenge_result_indent, 48);
        strncat(m_text, get_message_text(TEXT_GAME_MESSAGES_NEW_RECORD), 48);
    } else {
        d = m_result.current.time - m_result.previous.time;
        if (d == 0) {
            sprintf(tmp, challenge_result_equal_time_text);
        } else if (d >= 0) {
            split_challenge_time(d, &h3, &m3, &s3);
            sprintf(tmp, challenge_result_slower_time_format, h3, m3, s3);
        } else {
            split_challenge_time(-d, &h3, &m3, &s3);
            sprintf(tmp, challenge_result_faster_time_format, h3, m3, s3,
                    get_message_text(TEXT_GAME_MESSAGES_NEW_RECORD));
        }
        strncat(m_text, tmp, 48);
    }
    strncat(m_text, challenge_result_newline, 2);
    if (resolve_challenge_record_set(RECORD_SET_CURRENT) == RECORD_SET_EP1) {
        n = get_message_text(TEXT_GAME_MESSAGES_TITLE);
        if (m_result.previous.award_name[0] == 0 || strncmp(m_result.previous.award_name, m_result.current.award_name,
                                                            sizeof(m_result.previous.award_name)) == 0) {
            sprintf(tmp, challenge_result_value_format, n, m_result.current.award_name);
        } else {
            sprintf(tmp, challenge_result_changed_value_format, n, m_result.previous.award_name,
                    m_result.current.award_name);
        }
        strncat(m_text, tmp, 48);
        strncat(m_text, challenge_result_newline, 2);
    }
    if (m_result.current.rank != 0) {
        n = get_message_text(TEXT_GAME_MESSAGES_RANK);
        if (m_result.previous.rank == 0 || m_result.previous.rank == m_result.current.rank) {
            sprintf(tmp, challenge_result_value_format, n, challenge_result_rank_labels[m_result.current.rank]);
        } else {
            sprintf(tmp, challenge_result_changed_value_format, n, challenge_result_rank_labels[m_result.previous.rank],
                    challenge_result_rank_labels[m_result.current.rank]);
        }
        strncat(m_text, tmp, 48);
    }
}

void TObjResultWin::run_task() {
    s32 countdown;
    if (m_window == NULL) {
        if (has_window_task_root()) {
            create_window();
        }
    } else {
        countdown = m_countdown - 1;
        m_countdown = countdown;
        if (countdown < 0) {
            m_countdown = 0;
        }
        if ((s32)m_close_requested != 0) {
            if ((s32)m_countdown == 0) {
                m_window->close();
                queue_destruction();
            }
        } else if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_A)) {
            m_close_requested = 1;
        }
    }
}

void TObjResultWin::create_window() {
    m_window = TWindowMessage::create((const NJS_POINT2 *)(get_window_layout_position(65)),
                                      (const f32 *)challenge_result_window_extent, 1);
    if (m_window != NULL) {
        if (TCameraCtrl::get_camera_id() == 4) {
            m_window->set_position_xy(0.75f, 0.75f);
        }
        m_window->append_line(m_text, (int)0);
        m_window->set_depth(36999.0f);
    }
}

TObjResultWin::~TObjResultWin() {}

TObjResultWin::TObjResultWin(TObject *parent, const ChallengeResultRecord *result) : TObject(parent) {
    m_name = class_name;
    m_window = 0;
    copy_challenge_result_record(&m_result, result);
    m_countdown = 60;
    m_close_requested = 0;
    build_result_text();
}

ChallengeResultRecord *copy_challenge_result_record(ChallengeResultRecord *destination,
                                                    const ChallengeResultRecord *source) {
    ResultCopyRecord *d = (ResultCopyRecord *)destination;
    const ResultCopyRecord *s = (const ResultCopyRecord *)source;
    d->summary = s->summary;
    d->previous = s->previous;
    d->current = s->current;
    return destination;
}

TObjResultWin *TObjResultWin::create(const ChallengeResultRecord *result) {
    return new TObjResultWin(tl_07, result);
}

__declspec(section ".rodata") extern const char TObjResultWin_class_name[] = "TObjResultWin";
__declspec(section ".rodata") extern const char challenge_result_time_format[] = "%s < %s%c >\n   %1d'%02d\"%02d\n";
__declspec(section ".rodata") extern const char challenge_result_total_time_format[] = "%s\n  %02d'%02d\"%02d\n";
__declspec(section ".rodata") extern const char challenge_result_indent[] = "    ";
__declspec(section ".rodata") extern const char challenge_result_equal_time_text[] = "   0'00\"00\n";
__declspec(section ".rodata") extern const char challenge_result_slower_time_format[] = "  +%1d'%02d\"%02d\n";
__declspec(section ".rodata") extern const char challenge_result_faster_time_format[] = "  -%1d'%02d\"%02d  %s\n";
__declspec(section ".rodata") extern const char challenge_result_value_format[] = "%s\n  %s\n";
__declspec(section ".rodata") extern const char challenge_result_changed_value_format[] = "%s\n  %s -> %s\n";

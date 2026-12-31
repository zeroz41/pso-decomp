#include "types.h"
#include "pso/ui/window/ChatBalloonOverlap.h"
#include "pso/ui/window/TWindowMenuInfomation.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/window/TWindowFukidasi.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowCtrlMain.h"

void resolve_chat_balloon_overlaps(void) {
    TObject *node;
    s32 i;
    TWindowFukidasi *p;
    TWindowFukidasi *q;
    for (i = 0; i < 6; i++) {
        node = get_viewport_window_root(i)->m_down;
        if (node != NULL) {
            while (node != NULL) {
                static_cast<TWindowFukidasi *>(node)->clear_overlapped();
                node = node->m_next;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        p = (TWindowFukidasi *)get_viewport_window_root(i)->m_down;
        if (p != NULL) {
            while (p->m_next != NULL) {
                q = p->find_balloon_overlap_for(p->m_next);
                while (q != NULL) {
                    if (p->is_placed_in_slot() != 0) {
                        q->mark_overlapped();
                    } else if (q->is_placed_in_slot() != 0) {
                        p->mark_overlapped();
                    } else if (p->display_age > q->display_age) {
                        p->mark_overlapped();
                    } else {
                        q->mark_overlapped();
                    }
                    q = p->find_balloon_overlap_for(q->m_next);
                }
                p = static_cast<TWindowFukidasi *>(p->m_next);
            }
        }
    }
}

TWindowFukidasi *TWindowFukidasi::find_overlapping_balloon_in_viewport(const NJS_POINT2 *position,
                                                                       const NJS_POINT2 *size, s32 viewport) {
    TObject *root = get_viewport_window_root(viewport);
    return find_overlapping_balloon(position, size, root->m_down);
}

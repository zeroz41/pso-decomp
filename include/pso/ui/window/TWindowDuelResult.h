#ifndef PSO_UI_WINDOW_TWINDOWDUELRESULT_H
#define PSO_UI_WINDOW_TWINDOWDUELRESULT_H

#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowLayoutRecord.h"

struct PageIndicator;
class TWindowItemString;

struct TWindowDuelResult : public TWindowBase {
    static const char *class_name;

    // The ranking page (build_ranking_page): the title, a line per rank, an icon and the text beside it.
    struct RankingLayout {
        u32 cols;
        u32 rows;
        TextLayoutRecord title;
        // Per rank: the left column, the ':' separator, and the texts at x 85 and 380 (columns inferred).
        TextLayoutRecord ranks[4][4];
        SpritePartLayoutRecord icon;
        TextLayoutRecord icon_text;
    };

    // One count of the stats page: its label, the ':' separator and the number.
    struct StatsRow {
        TextLayoutRecord label;
        TextLayoutRecord separator;
        ValueLayoutRecord value;
    };

    // The stats page (build_stats_page): the title, the player's name, the kills, deaths, damage given and
    // damage taken counts, an icon and the text beside it.
    struct StatsLayout {
        u32 cols;
        u32 rows;
        TextLayoutRecord title;
        TextLayoutRecord name;
        StatsRow counts[4];
        SpritePartLayoutRecord icon;
        TextLayoutRecord icon_text;
    };

    static RankingLayout layout_entries;
    TWindowDuelResult(s32 client);
    virtual ~TWindowDuelResult();
    virtual void run_task();
    virtual void render();
    void build_ranking_page();
    void build_stats_page();
    void update_ranking_page();
    void update_stats_page();
    void build_page();
    void update_page();

    f32 scale_x;
    f32 scale_y;
    PageIndicator *page_indicator;
    static void set_default_status(TWindowItemString *entry, const char *text);
};

LAYOUT_ASSERT(TWindowDuelResult_size, sizeof(TWindowDuelResult) == 0x6C);
#endif

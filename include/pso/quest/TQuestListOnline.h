#ifndef PSO_QUEST_TQUESTLISTONLINE_H
#define PSO_QUEST_TQUESTLISTONLINE_H
#include <stddef.h>
#include "types.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/network/protocol/packet_classes.h"

class TWindowMenuIconLine;
struct TWindowMenu;
struct TWindowMessage;
class TRecvDownloadHead;
template <size_t size> struct TPlyText;
typedef TPlyText<288> OnlineQuestInfo;
class QuestListEntry;
template <typename T, int entries, int pad_entries> class TMenuList;
typedef TMenuList<QuestListEntry, 30, 0> OnlineQuestMenu;

// TQuestListOnline::state, named after update_state's handlers. 10 has a handler
// (invoke_callback_2c_and_queue_destruction) but nothing sets it, so it has no name.
enum quest_list_online_state_id {
    QUEST_LIST_ONLINE_REQUEST_MENU = 0,
    QUEST_LIST_ONLINE_BUILD_LIST = 1,
    QUEST_LIST_ONLINE_SHOW_INFO = 2,
    QUEST_LIST_ONLINE_SELECT = 3,
    QUEST_LIST_ONLINE_BEGIN_DOWNLOAD = 4,
    QUEST_LIST_ONLINE_REQUEST_DOWNLOAD = 5,
    QUEST_LIST_ONLINE_DECOMPRESS = 6,
    QUEST_LIST_ONLINE_DOWNLOADED = 7,
    QUEST_LIST_ONLINE_CONFIRM = 8,
    QUEST_LIST_ONLINE_CANCELLED = 9,
    QUEST_LIST_ONLINE_DOWNLOAD_FAILED = 11,
    QUEST_LIST_ONLINE_WAIT = 12,
};

// TQuestListOnline::get_list_state: which list the leader has open at the counter.
enum quest_list_online_open_list_id {
    QUEST_LIST_ONLINE_OPEN_NONE = 0,
    QUEST_LIST_ONLINE_OPEN_CATEGORIES = 1, // the first list
    QUEST_LIST_ONLINE_OPEN_EPISODE_1 = 2,  // the quests of the chosen entry: Episode 1 (challenge stages 1-9)
    QUEST_LIST_ONLINE_OPEN_EPISODE_2 = 3,  // Episode 2 (challenge stages 1-5)
};

struct TQuestListOnline : public TShopWindowBase {
    TQuestListOnline(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player);
    virtual ~TQuestListOnline();
    void update_state();
    void (*cancelled_callback)();
    void (*callback2c)();
    void (*downloaded_callback)();
    void (*download_failed_callback)();
    TWindowMenuIconLine *list_window;
    TWindowMessage *description_window;
    TWindowMessage *info_window;
    TWindowMenu *confirm_window;
    s32 selected_index;
    GameListEntry selected_entry;
    s32 selection_stage;
    TShopWindowBase *sequence;
    void close_windows();
    void finish_cancelled();
    void invoke_callback_2c_and_queue_destruction();
    void finish_downloaded();
    void finish_download_failed();
    void handle_quest_confirm();
    void decompress_quest_list_buffers();
    void request_download_buffer();
    void begin_buffer_request();
    void handle_list_selection();
    void show_info_window();
    void build_list_window();
    void request_menu();
    s32 get_selection_stage();
    static int get_quest_size();
    static u8 *get_quest_data();
    static quest_list_online_open_list_id get_list_state();
    static const char *get_selected_entry();
    static int get_selected_quest_id();
    u8 get_unlocked_tier();
    static void decompress_quest_buffer(const u8 *data, s32 size);
    static s32 init();
    static void ensure_online_quests_loaded();
    static u8 *get_quest_list_flag();
};

LAYOUT_ASSERT(QuestListOnlineSize, (sizeof(TQuestListOnline) == 0x70));
LAYOUT_ASSERT(QuestListOnline_state, (offsetof(TQuestListOnline, state) == 0x20));
LAYOUT_ASSERT(QuestListOnline_player, (offsetof(TQuestListOnline, player) == 0x24));
LAYOUT_ASSERT(QuestListOnline_cancelled_callback, (offsetof(TQuestListOnline, cancelled_callback) == 0x28));
LAYOUT_ASSERT(QuestListOnline_callback2c, (offsetof(TQuestListOnline, callback2c) == 0x2C));
LAYOUT_ASSERT(QuestListOnline_downloaded_callback, (offsetof(TQuestListOnline, downloaded_callback) == 0x30));
LAYOUT_ASSERT(QuestListOnline_download_failed_callback, (offsetof(TQuestListOnline, download_failed_callback) == 0x34));
LAYOUT_ASSERT(QuestListOnline_list_window, (offsetof(TQuestListOnline, list_window) == 0x38));
LAYOUT_ASSERT(QuestListOnline_description_window, (offsetof(TQuestListOnline, description_window) == 0x3C));
LAYOUT_ASSERT(QuestListOnline_info_window, (offsetof(TQuestListOnline, info_window) == 0x40));
LAYOUT_ASSERT(QuestListOnline_confirm_window, (offsetof(TQuestListOnline, confirm_window) == 0x44));
LAYOUT_ASSERT(QuestListOnline_selected_index, (offsetof(TQuestListOnline, selected_index) == 0x48));
LAYOUT_ASSERT(QuestListOnline_selected_entry, (offsetof(TQuestListOnline, selected_entry) == 0x4C));
LAYOUT_ASSERT(QuestListOnline_selection_stage, (offsetof(TQuestListOnline, selection_stage) == 0x68));
LAYOUT_ASSERT(QuestListOnline_sequence, (offsetof(TQuestListOnline, sequence) == 0x6C));
extern TQuestListOnline *quest_list_online_instance;
// The downloaded quest list's .bin once decompressed, and its size.
extern u8 *online_quest_bin_data;
extern s32 quest_bin_decompressed_size;

void copy_quest_list_data(OnlineQuestMenu &menu);

extern u8 *online_quest_dat_buffer;
#endif

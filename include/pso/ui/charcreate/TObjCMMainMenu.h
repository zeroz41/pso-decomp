#ifndef PSO_UI_CHARCREATE_TOBJCMMAINMENU_H
#define PSO_UI_CHARCREATE_TOBJCMMAINMENU_H
#include "pso/system/task/TObject.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include <stddef.h>

// TObjCMMainMenu::state: the index of run_task's handler table.
enum cm_main_menu_state_id {
    CM_MAIN_MENU_ROOT = 0,                // handle_creation_input
    CM_MAIN_MENU_SUBMENU = 1,             // a submenu task runs; it ends with clear_task_state
    CM_MAIN_MENU_CONFIRMATION = 2,        // update_confirmation
    CM_MAIN_MENU_CONFIRMED = 3,           // is_confirmed
    CM_MAIN_MENU_CANCELLED = 4,           // is_cancelled
    CM_MAIN_MENU_FINISH_CONFIRMATION = 5, // finish_confirmation
    CM_MAIN_MENU_FINISH_CANCEL = 6,       // finish_cancel
};

// The entries of the character creation main menu: the index of TObjCMMainMenu::menu_entries.
enum cm_main_menu_entry_id {
    CM_MAIN_MENU_ENTRY_HEAD = 0,         // open_assign_menu, CM_APPEARANCE_KIND_HEAD
    CM_MAIN_MENU_ENTRY_FACE = 1,         // open_assign_menu, CM_APPEARANCE_KIND_FACE
    CM_MAIN_MENU_ENTRY_HAIR = 2,         // open_hair_menu
    CM_MAIN_MENU_ENTRY_COSTUME = 3,      // open_assign_menu, CM_APPEARANCE_KIND_COSTUME
    CM_MAIN_MENU_ENTRY_SKIN = 4,         // open_assign_menu, CM_APPEARANCE_KIND_SKIN
    CM_MAIN_MENU_ENTRY_ANDROID_SKIN = 5, // the same, in the android lists
    CM_MAIN_MENU_ENTRY_PROPORTION = 6,   // open_proportion_menu
    CM_MAIN_MENU_ENTRY_NAME = 7,         // open_name_menu
    CM_MAIN_MENU_ENTRY_AUTO = 8,         // open_auto_mk_menu
    CM_MAIN_MENU_ENTRY_CONFIRM = 9,      // confirm_selection
    CM_MAIN_MENU_ENTRY_COUNT,
};

// TObjCMMainMenu::mode: which list of entries the menu offers (creation_menu_mode_lists). The constructor picks
// the full lists for a character without a section ID and the limited ones for a character that has one. It
// clears character flags 0xA before it tests them, so it never picks the name-only and confirm-only lists.
enum cm_main_menu_mode_id {
    CM_MAIN_MENU_MODE_FULL_HUMAN = 0,      // face, hair, costume, skin, proportion, name, auto, confirm
    CM_MAIN_MENU_MODE_FULL_ANDROID = 1,    // head, skin, proportion, name, auto, confirm
    CM_MAIN_MENU_MODE_NAME_ONLY = 2,       // name, confirm
    CM_MAIN_MENU_MODE_LIMITED_HUMAN = 3,   // hair, costume, confirm
    CM_MAIN_MENU_MODE_LIMITED_ANDROID = 4, // head, skin, confirm
    CM_MAIN_MENU_MODE_CONFIRM_ONLY = 5,    // confirm
    CM_MAIN_MENU_MODE_COUNT,
};

// The cm_main_menu_entry_id of the entry selected in the character creation main menu.
extern s32 creation_menu_selected_entry;
u32 get_character_creation_selected_entry_id();
// The appearance being built in character creation.
extern CharacterAppearanceFields character_creation_visual_record;

class TObjCMMainMenu;
class TChCrEffFade;

// The action and optional assign-menu kind for one character creation choice.
struct CreationMenuEntry {
    cm_appearance_kind_id kind;
    void (TObjCMMainMenu::*select)();
};

LAYOUT_ASSERT(CreationMenuEntrySize, sizeof(CreationMenuEntry) == 0x10);
LAYOUT_ASSERT(CreationMenuEntrySelectOffset, offsetof(CreationMenuEntry, select) == 4);

class TObjCMMainMenu : public TObject {
public:
    TObjCMMainMenu(TObject *parent);
    virtual ~TObjCMMainMenu();
    void update_menu_reveal(s32 ticks);
    void draw_name_warning_and_icons();
    void draw_character_name();
    virtual void run_task();
    virtual void render();
    void handle_creation_input();
    void empty_state();
    // CM_MAIN_MENU_CONFIRMATION, after confirm_selection: waits for the figure, then fades out on the decide button.
    void update_confirmation();
    // Counts the delay down, then moves to CM_MAIN_MENU_CONFIRMED.
    void finish_confirmation();
    // Counts the delay down, then moves to CM_MAIN_MENU_CANCELLED.
    void finish_cancel();
    void draw_nothing();
    // Draws the class, name and section id being confirmed.
    void draw_confirmation();
    // Empty hooks at the end of the constructor, run_task and render, and after the state handler.
    void after_construct();
    void after_run_task();
    void after_render();
    void after_state_update();
    CharacterAppearanceFields *character;
    cm_main_menu_mode_id mode;
    s32 *entries;
    s32 entry_count;
    s32 selected_entry;
    s32 delay;
    s32 reveal_ticks;
    f32 reveal;
    f32 submenu_fade;
    f32 slide_offset;
    f32 name_fade; // 0-1 alpha of the character name draw_character_name shows under the menu
    f32 progress;
    s32 idle_ticks;
    TObject *nodes;
    f32 preview;

public:
    static s32 validate_character_name(char *name);
    s32 is_cancelled();
    // Kind of the menu_entries row the cursor is on.
    cm_appearance_kind_id get_selected_menu_entry_kind();
    s32 is_confirmed();
    static TChCrEffFade *create_fade(s32 duration, s32 mode);
    static s32 try_pay_fee();
    void confirm_selection();
    void open_name_menu();
    void open_proportion_menu();
    void open_auto_mk_menu();
    void open_hair_menu();
    void open_assign_menu();
    void draw_root_menu();
    void draw_footer_divider();
    void update_submenu_fade();
    void update_slide_offset();
    void update_random_proportion_action();
    static TObjCMMainMenu *create(TObject *parent);
    static void clear_task_state();
    static f32 get_scale();
    static f32 get_proportion();
    static void set_selection(int selection);
    static void set_speed(f32 x);
    static s32 get_creation_sprite_id(s32 sprite_id);
    static s32 is_not_dressing_room_mode();
    // Turns the creation figure by delta.
    static void rotate_figure(s32 delta);
    static s32 *get_name_buffer();

    static const char *class_name;
    // Which run_task handler runs.
    static cm_main_menu_state_id state;
    // What each main menu entry opens.
    static CreationMenuEntry menu_entries[CM_MAIN_MENU_ENTRY_COUNT];
};

LAYOUT_ASSERT(CreationMainMenuSize, sizeof(TObjCMMainMenu) == 0x58);
LAYOUT_ASSERT(CreationMainMenu_character_offset, offsetof(TObjCMMainMenu, character) == 0x1C);
LAYOUT_ASSERT(CreationMainMenu_mode_offset, offsetof(TObjCMMainMenu, mode) == 0x20);
LAYOUT_ASSERT(CreationMainMenu_entries_offset, offsetof(TObjCMMainMenu, entries) == 0x24);
LAYOUT_ASSERT(CreationMainMenu_entry_count_offset, offsetof(TObjCMMainMenu, entry_count) == 0x28);
LAYOUT_ASSERT(CreationMainMenu_selected_entry_offset, offsetof(TObjCMMainMenu, selected_entry) == 0x2C);
LAYOUT_ASSERT(CreationMainMenu_delay_offset, offsetof(TObjCMMainMenu, delay) == 0x30);
LAYOUT_ASSERT(CreationMainMenu_reveal_ticks_offset, offsetof(TObjCMMainMenu, reveal_ticks) == 0x34);
LAYOUT_ASSERT(CreationMainMenu_reveal_offset, offsetof(TObjCMMainMenu, reveal) == 0x38);
LAYOUT_ASSERT(CreationMainMenu_submenu_fade_offset, offsetof(TObjCMMainMenu, submenu_fade) == 0x3C);
LAYOUT_ASSERT(CreationMainMenu_slide_offset_offset, offsetof(TObjCMMainMenu, slide_offset) == 0x40);
LAYOUT_ASSERT(CreationMainMenu_name_fade_offset, offsetof(TObjCMMainMenu, name_fade) == 0x44);
LAYOUT_ASSERT(CreationMainMenu_progress_offset, offsetof(TObjCMMainMenu, progress) == 0x48);
LAYOUT_ASSERT(CreationMainMenu_idle_ticks_offset, offsetof(TObjCMMainMenu, idle_ticks) == 0x4C);
LAYOUT_ASSERT(CreationMainMenu_nodes_offset, offsetof(TObjCMMainMenu, nodes) == 0x50);
LAYOUT_ASSERT(CreationMainMenu_preview_offset, offsetof(TObjCMMainMenu, preview) == 0x54);

struct BmlResource;

extern BmlResource *creation_menu_main_obj;
void enable_dressing_room_mode(void);
void clear_creation_name_buffer(void);
void disable_dressing_room_mode(void);
void init_creation_menu_scene(void);

// A character's name: up to 12 characters (the creation name screen's keyboard limit).
enum CharacterNameLength { CHARACTER_NAME_LENGTH = 12 };

// The name typed on the creation name screen.
extern char character_creation_name_buffer[24];
// Set while character creation runs as the dressing room.
extern int creation_dressing_room_mode_flag;

#endif

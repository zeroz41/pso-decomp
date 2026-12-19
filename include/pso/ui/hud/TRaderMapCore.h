#ifndef PSO_UI_HUD_TRADERMAPCORE_H
#define PSO_UI_HUD_TRADERMAPCORE_H

#include "types.h"
#include <stddef.h>
#include "pso/object/base/TObjMotion.h"
#include "pso/system/NinjaTypes.h"
#include "pso/map/Episode.h"

struct RadarRegionMap;

// Where configure_viewport puts the radar on screen; begin_map_view fills one from
// radar_map_view_rect_table and clears the rest.
struct RadarViewportParameters {
    u8 pad_00[0x8];
    f32 center_x;
    f32 center_y;
    u8 pad_10[0x8];
    f32 depth;
    u8 pad_1C[0xC];
    f32 screen_width;
    f32 screen_height;
};

// One player marker on the radar. draw_player_markers translates it to (position.x, position.z),
// turns it by rot_y, scales it by scale and tints it with color; id -1 marks an empty slot.
struct RadarPlayerMarker {
    Vec position;
    s32 rot_y;
    f32 scale;
    s16 unused_14;
    s16 id;
    NJS_ARGB color;

    void reset();
};

struct TObjPlayer;
struct ControllerInputContext;

// One radar camera per map mode (radar_map_view_state[3]); copy_transform copies every camera
// field of the source.
struct RadarMapViewState {
    NJS_CAMERA camera;

    void copy_transform(const RadarMapViewState *source);
};

LAYOUT_ASSERT(RadarMapViewState_size, sizeof(RadarMapViewState) == 0x28);

struct RadarScissorRect {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

LAYOUT_ASSERT(RadarScissorRect_size, sizeof(RadarScissorRect) == 0x10);

struct RadarViewportRect {
    f32 center_x;
    f32 center_y;
    f32 screen_width;
    f32 screen_height;
    f32 depth;
};

LAYOUT_ASSERT(RadarViewportRect_size, sizeof(RadarViewportRect) == 0x14);

extern RadarMapViewState radar_map_view_state[3];

// TRaderMapCore::view_mode.
enum radar_view_mode_id {
    RADAR_VIEW_FOLLOW = 0,       // the radar: follows the target player
    RADAR_VIEW_FREE_MAP = 1,     // open_free_map_view: the area map
    RADAR_VIEW_SPLIT_SCREEN = 2, // set by the constructor in split screen; update_pan_zoom_input
};

// TRaderMapCore::zoom_state: which radar camera height update_follow_projection moves to. Only the
// constructor sets it.
enum radar_zoom_state_id {
    RADAR_ZOOM_DEFAULT_HEIGHT = 0, // rises to radar_camera_height_default
    RADAR_ZOOM_MAX_HEIGHT = 1,     // rises to radar_camera_height_max
    RADAR_ZOOM_MIN_HEIGHT = 2,     // descends to radar_camera_height_min
};

struct TRaderMapCore : public TObjBase {
    static void create_heap();
    static THeap *map_heap;
    static s32 render_mode;
    static TRaderMapCore *instance;
    static RadarRegionMap *floor_map_resource;
    static s16 *floor_discovery_table[FLOOR_COUNT];
    static radar_view_mode_id view_mode;
    TRaderMapCore(TObject *parent);
    virtual ~TRaderMapCore();
    void update_follow_projection(radar_view_mode_id mode);
    virtual void run_task();
    s32 countdown;
    RadarPlayerMarker player_marker_records[4];
    s32 follow_marker;
    // The radar's own viewport; the constructor and set_default_view_size give its defaults.
    RadarViewportParameters viewport;
    s32 view_flags;
    radar_zoom_state_id zoom_state;
    f32 zoom_step;
    s32 map_angle;
    NJS_OBJECT *player_marker_model;
    NJS_OBJECT *square_marker_model;
    NJS_OBJECT *wide_marker_model;
    TObjPlayer *target_player;
    f32 pan_x_speed;
    f32 pan_z_speed;
    f32 zoom_speed;
    u32 radar_render_flags;
    s32 angle;
    f32 pulse_alpha;
    f32 alpha_limit;

    void configure_viewport(const RadarViewportParameters *view);
    s32 is_render_admitted_default();
    static s32 is_active();
    void reset_counter();
    static void hide_radar();
    static void show_radar();
    void set_view_scissor(int mode, const RadarScissorRect *rect);
    static s32 save_floor_discovery(int floor, RadarRegionMap *map);
    static void free_map_data();
    static void free_heap();
    static void set_piece_flags(s32 piece_flags);
    static void add_zoom_distance(f32 delta);
    static void open_free_map_view();
    static void pan_vertical(f32 delta);
    static void pan_horizontal(f32 delta);
    void reset_marker_scale();
    static s32 block_region_by_id(s16 id);
    static s32 reveal_region_by_id(s16 id);
    void set_marker_shown(s32 slot, s32 shown);
    void set_target_flag();
    void draw_player_markers();
    void setup_overhead_projection(RadarMapViewState *view);
    void begin_map_view(radar_view_mode_id mode);
    void setup_view(radar_view_mode_id mode);
    void render_region_records(radar_view_mode_id mode);
    void set_default_view_size();
    virtual void render();
    s32 is_render_admitted(radar_view_mode_id mode);
    void update_pan_zoom_input();
    void update_target();
    static void set_mode(int mode);
    void advance_scroll();
    static void create();
    static void unload_floor_map();
    static void load_map_resources();
    static s32 apply_compass_param(const s32 *counter);
    void draw_compass(radar_view_mode_id mode);
    static void free_statics();
    static void load_frame_texture();
    static NJS_OBJECT *init_map_ptr(const s32 *counter, s32 index);
    static void clear();
    void gather_player_markers();
    void draw_enemy_gate_markers();
    static void draw_backdrop(TRaderMapCore *unused, radar_view_mode_id mode);
    s32 should_show_map();
    void update_radar_auto_discovery(s32 unused, Vec *pos);
    void set_radar_marker_color(u32 color);
};

// A TObject subclass of this unit: its destructor is the unit's last function and its
// vtable follows TRaderMapCore's. Nothing in the DOL constructs it.
class TRaderPlayer : public TObject {
public:
    virtual ~TRaderPlayer();
};

LAYOUT_ASSERT(RadarPlayerMarkerSize, sizeof(RadarPlayerMarker) == 0x28);
LAYOUT_ASSERT(RadarViewportSize, sizeof(RadarViewportParameters) == 0x30);
LAYOUT_ASSERT(RadarViewportCenterX, offsetof(RadarViewportParameters, center_x) == 0x8);
LAYOUT_ASSERT(RadarViewportCenterY, offsetof(RadarViewportParameters, center_y) == 0xC);
LAYOUT_ASSERT(RadarViewportDepth, offsetof(RadarViewportParameters, depth) == 0x18);
LAYOUT_ASSERT(RadarViewportWidth, offsetof(RadarViewportParameters, screen_width) == 0x28);
LAYOUT_ASSERT(RadarViewportHeight, offsetof(RadarViewportParameters, screen_height) == 0x2C);
LAYOUT_ASSERT(TRaderMapCore_viewport, offsetof(TRaderMapCore, viewport) == 0x138);
LAYOUT_ASSERT(RaderMapCoreSize, sizeof(TRaderMapCore) == 0x1A4);
LAYOUT_ASSERT(RaderMapCoreDelay, offsetof(TRaderMapCore, countdown) == 0x90);
LAYOUT_ASSERT(RaderMapCoreMarkers, offsetof(TRaderMapCore, player_marker_records) == 0x94);
LAYOUT_ASSERT(RaderMapCoreSelectedPlayer, offsetof(TRaderMapCore, follow_marker) == 0x134);
LAYOUT_ASSERT(RaderMapCoreTarget, offsetof(TRaderMapCore, target_player) == 0x184);
LAYOUT_ASSERT(RaderMapCoreTail, offsetof(TRaderMapCore, alpha_limit) == 0x1A0);

// Draws a door or gate marker on the radar: green when it is open to the
// player, red when it is locked.
s32 minimap_render_gate(Vec *pos, u32 color, u16 rot, s16 kind, s32 flags);
s32 add_radar_scaled_gate(Vec *pos, u32 color, u16 rot, s16 kind, s32 flags, f32 scale);

// Radar dot colour of enemies and bosses.
#define RADAR_ENEMY_COLOR 0xFFFFA24C

// Queues a radar dot of the given colour and kind at pos, drawn at scale. Unless bit 0 of flags is
// set, a dot more than 300 units from the radar's view centre is dropped. Returns 0 when dropped or
// when all 128 marker slots are taken.
s32 minimap_render_dot(Vec *pos, s32 color, s16 kind, s32 flags);
s32 add_radar_scaled_marker(Vec *pos, s32 color, s16 kind, s32 flags, f32 scale);

#endif

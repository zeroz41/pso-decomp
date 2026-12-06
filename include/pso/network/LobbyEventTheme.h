#ifndef PSO_NETWORK_LOBBYEVENTTHEME_H
#define PSO_NETWORK_LOBBYEVENTTHEME_H

// TLobby::event_theme_id: the seasonal event the server sets for the lobby (join_data.event). Named after what the
// game loads for each: the lobby music of TObjBgmColCtrl::play_lobby_theme_music, the lobby centre piece of
// TObjLobbyMain::resolve_theme_index and the Pioneer 2 decorations of city_season_resource_descriptors.
enum lobby_event_theme_id {
    LOBBY_EVENT_NONE = 0,
    LOBBY_EVENT_CHRISTMAS = 1,       // Jinglebell.adx, lobby_ivent_christmas.gj, bm_obj_city_xmas.bml
    LOBBY_EVENT_CITY_21 = 2,         // bm_obj_city_21.bml; no lobby change
    LOBBY_EVENT_VALENTINE = 3,       // Valentine.adx, lobby_obj_vday_main.gj
    LOBBY_EVENT_EASTER = 4,          // Easter.adx, lobby_egg_kago.gj
    LOBBY_EVENT_HALLOWEEN = 5,       // HALLOWEEN.adx, lobby_kabocya_l.gj
    LOBBY_EVENT_SONIC = 6,           // open.adx, bm_obj_city_sonic.bml; no lobby change
    LOBBY_EVENT_NEW_YEAR = 7,        // Zarathustra.adx, lobby_obj_kadomatu_waku.gj
    LOBBY_EVENT_SAKURA = 8,          // lobby_tree_sakura_waku.gj
    LOBBY_EVENT_WHITE_DAY = 9,       // Valentine.adx, lobby_obj_wday_main.gj
    LOBBY_EVENT_WEDDING = 10,        // WEDDING.adx, the wedding bell
    LOBBY_EVENT_MOMIJI = 11,         // lobby_momiji_waku.gj
    LOBBY_EVENT_KOUHAKU = 12,        // Event.adx, lobby_kouhaku_hashira.gj (red-and-white curtain pillars)
    LOBBY_EVENT_SAKURA_KOUHAKU = 13, // the LOBBY_EVENT_SAKURA lobby with the LOBBY_EVENT_KOUHAKU pillars
    LOBBY_EVENT_MUSIC_ONLY = 14,     // Event.adx; no lobby change (get_filtered_event_theme drops it)
};

#endif

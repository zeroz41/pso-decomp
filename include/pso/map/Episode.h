#ifndef PSO_MAP_EPISODE_H
#define PSO_MAP_EPISODE_H

// The episode select_episode picks: episode 1 loads area ids 0..17, episode 2 ids 18..35.
enum episode_id {
    EPISODE_NONE = -1,
    EPISODE_1 = 0,
    EPISODE_2 = 1,
    EPISODE_COUNT = 2,
};

// Floors per episode: the entries of floor_map_registry.
enum floor_count { FLOOR_COUNT = 18 };

#endif

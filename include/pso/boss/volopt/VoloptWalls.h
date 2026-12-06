#ifndef PSO_BOSS_VOLOPT_VOLOPTWALLS_H
#define PSO_BOSS_VOLOPT_VOLOPTWALLS_H

// Vol Opt's room has six walls, one per 60 degrees: each has a P01 pillar behind a shutter and four monitors
// (monitor slot = wall * 4 + position).
enum volopt_wall_count { VOLOPT_WALL_COUNT = 6 };

enum volopt_wall_monitor_count { VOLOPT_WALL_MONITOR_COUNT = 4 };

#define VOLOPT_MONITOR_SLOTS (VOLOPT_WALL_COUNT * VOLOPT_WALL_MONITOR_COUNT)

#endif

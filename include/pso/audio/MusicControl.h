#ifndef PSO_AUDIO_MUSICCONTROL_H
#define PSO_AUDIO_MUSICCONTROL_H

#include "types.h"

// The MusyX allocation hook and the retrace and stream callbacks the sound
// setup installs.
void *musyx_malloc_hook(u32 size);
void musyx_free_hook(void *p);
void pre_retrace_callback(u32 retrace_count);
void post_retrace_callback(u32 retrace_count);
void adxt_error_callback_stub(s32, const char *);

// Loading music streams, in the order of bgm_stream_files.
enum loading_music_stream_id {
    LOADING_MUSIC_BASS = 0, // bass.acx
    LOADING_MUSIC_MAP1 = 1,
    LOADING_MUSIC_MAP2 = 2,
    LOADING_MUSIC_QUEST = 3,
    LOADING_MUSIC_COUNT = 4,
};

// Starts the loading music stream of the given index.
void start_bgm_stream(s32 index);

// Area music programs of music_programs, the sequenced .afs music init_music_sequencer plays (named after their
// files).
enum music_program_id {
    MUSIC_PROGRAM_FOREST = 0,
    MUSIC_PROGRAM_CAVE = 1,
    MUSIC_PROGRAM_MACHINE = 2, // Mines
    MUSIC_PROGRAM_ANCIENT = 3, // Ruins
    MUSIC_PROGRAM_DARK = 4,    // Dark Falz
    MUSIC_PROGRAM_JUNGLE = 5,
    MUSIC_PROGRAM_SEABED = 6,
    MUSIC_PROGRAM_RUIN = 7,  // VR Temple (init_temple_area), not the Ruins
    MUSIC_PROGRAM_SPACE = 8, // VR Spaceship
    MUSIC_PROGRAM_COUNT = 9,
};

struct UpdateMusicSequencerPassage {
    s16 first, repeat, count, transition, next;
};

// The two passage lists of an area music program: BattleMusicState::start_music asks for the battle one and
// stop_music for the normal one (set_target_id).
enum music_mode_id { MUSIC_MODE_NORMAL = 0, MUSIC_MODE_BATTLE = 1, MUSIC_MODE_COUNT = 2 };

// The Dark Falz program (slbgm_dark.afs) holds two pieces in its two lists instead, named after their jukebox
// tracks: the fight starts on the first (cues 0-1, then 2-11 looped) and TBoss4DarkFalz::start_demo asks for the
// second (cues 13-20 looped) while it unlocks MUSIC_DARK_B2 (set_dark_falz_music_request).
enum dark_falz_music_id { DARK_FALZ_MUSIC_B1 = 0, DARK_FALZ_MUSIC_B2 = 1 };

struct TLoadCtrlProgram {
    char archive[32];
    s32 count, ntsc, pal;
    UpdateMusicSequencerPassage *modes[MUSIC_MODE_COUNT];
};

void start_music_crossfade(s32 frames);
void play_area_music(const char *name);
void update_music_fade(void);

// The music streams' playback (music_state).
enum music_state_id {
    MUSIC_STATE_STOPPED,
    MUSIC_STATE_PLAYING,
    // turn_off_bgm_p2 paused it.
    MUSIC_STATE_PAUSED,
};

extern music_state_id music_state;

// What update_music_sequencer queues next (music_sequencer_fade_state).
enum music_sequencer_state {
    // The current mode's passages in turn.
    MUSIC_SEQUENCER_PASSAGES,
    // A mode change is due: move to the other mode's list, through the passage's transition cue when it has one.
    MUSIC_SEQUENCER_SWITCH_MODE,
    // The transition cue is queued: the new mode's passage follows.
    MUSIC_SEQUENCER_TRANSITION,
};

// The two music slots' state (cue, progress, sample count, fade volume, file name).
extern s32 music_slot_cues[];
extern s32 music_slot_progress[];
extern s32 music_slot_sample_counts[];
extern f32 music_fade_volumes[];
extern char music_slot_entries[][32];

const char *get_current_slot_entry();
void set_and_notify_default();
void send_neg30();
void release_bgm_resource();
void set_target_id(s32 target_id);
void stop_audio_streams();
void set_pre_retrace_callback();
void shutdown_buffers();

void turn_on_bgm_p2(void);
void turn_off_bgm_p2(void);
// Plays an ADX file on the cue stream.
void play_cue_stream_file(const char *name);
void set_cue_stream_gain(s32 gain);
void init_music_sequencer(s32 program);
void set_dark_falz_music_request(s32 request);
void set_music_streams_volume(s32 total);
void stop_cue_stream(void);
void update_music_sequencer(void);

void stop_all_audio_streams();

extern const char *bgm_stream_files[];
extern TLoadCtrlProgram *music_programs[];

#endif

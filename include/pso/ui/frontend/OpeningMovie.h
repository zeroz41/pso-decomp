#ifndef PSO_UI_FRONTEND_OPENINGMOVIE_H
#define PSO_UI_FRONTEND_OPENINGMOVIE_H

#include "types.h"

struct TMovie;

// Set by verify_game_file_integrity when a disc file's size or CRC differs from file_integrity_table.
extern s32 game_files_modified_flag;
extern s32 opening_movie_selector;

s32 verify_game_file_integrity(void);
// Whether the disc files failed verify_game_file_integrity; recorded in saved characters.
int game_files_modified();

// Also the TMovie end callback of the opening movie: takes the callback's argument.
void set_movie_finished_flag(TMovie *);

// MAIN_PHASE_OPENING_MOVIE: init, per-frame update and exit slots of main_phase_table.
void init_movie_phase(void);
void update_movie_phase(void);
void exit_movie_phase(void);

// Why MAIN_PHASE_OPENING_MOVIE plays a movie (opening_movie_purpose).
enum opening_movie_purpose_id {
    OPENING_MOVIE_PURPOSE_ATTRACT = 0,       // the title screen's attract loop: the two opening movies in turn
    OPENING_MOVIE_PURPOSE_NEW_CHARACTER = 1, // before character creation
};

s8 get_opening_movie_purpose(void);
void set_opening_movie_purpose(opening_movie_purpose_id purpose);

typedef struct FileIntegrityEntry {
    const char *file;
    u32 size;
    u32 crc;
} FileIntegrityEntry;

// The expected size and CRC of each disc file verify_game_file_integrity checks.
extern FileIntegrityEntry file_integrity_table[11];

#endif

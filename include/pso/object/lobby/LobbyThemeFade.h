#ifndef PSO_OBJECT_LOBBY_LOBBYTHEMEFADE_H
#define PSO_OBJECT_LOBBY_LOBBYTHEMEFADE_H

// The fade of a lobby decoration tied to an event theme: it scales in by 0.1 a frame when its theme starts, is drawn
// unscaled while shown, scales out when the theme ends and is not drawn while hidden.
enum lobby_theme_fade_state {
    LOBBY_FADE_HIDDEN = 0,
    LOBBY_FADE_OUT = 1,
    LOBBY_FADE_IN = 2,
    LOBBY_FADE_SHOWN = 3,
};

#endif

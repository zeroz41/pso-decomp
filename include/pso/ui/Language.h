#ifndef PSO_UI_LANGUAGE_H
#define PSO_UI_LANGUAGE_H

enum language {
    LANGUAGE_JAPANESE = 0,
    LANGUAGE_ENGLISH = 1,
    LANGUAGE_GERMAN = 2,
    LANGUAGE_FRENCH = 3,
    LANGUAGE_SPANISH = 4,
    LANGUAGE_COUNT = 5,
    // A guild card made from a short mail: shown as "??????" (the last entry of com_card_status_text_table).
    LANGUAGE_UNKNOWN = 5,
};

extern language current_language;

#endif

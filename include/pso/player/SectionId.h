#ifndef PSO_PLAYER_SECTIONID_H
#define PSO_PLAYER_SECTIONID_H

// A character's section ID, in the order of the section ID name table (get_section_id_name).
enum section_id_value {
    SECTION_ID_VIRIDIA = 0,
    SECTION_ID_GREENILL = 1,
    SECTION_ID_SKYLY = 2,
    SECTION_ID_BLUEFULL = 3,
    SECTION_ID_PURPLENUM = 4,
    SECTION_ID_PINKAL = 5,
    SECTION_ID_REDRIA = 6,
    SECTION_ID_ORAN = 7,
    SECTION_ID_YELLOWBOZE = 8,
    SECTION_ID_WHITILL = 9,
    SECTION_ID_COUNT = 10,
    // Shown as "???????": a guild card made from a short mail has no section ID.
    SECTION_ID_UNKNOWN = 10,
};

#endif

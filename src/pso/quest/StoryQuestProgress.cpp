#include "types.h"
#include "pso/quest/StoryQuestProgress.h"
#include "pso/map/Episode.h"
#include "pso/quest/QuestStoryFlags.h"

#include <stddef.h>

extern const StoryQuestFlagPair episode1_story_quest_flag_pairs[];
extern const StoryQuestFlagPair episode2_story_quest_flag_pairs[];

void refresh_story_quest_availability(void *p) {
    clear_episode1_quest_availability(p);
    apply_story_quest_unlock_rules(p);
}

void apply_story_quest_unlock_rules(void *unusedDifficulty) {
    set_story_flag_or_send_quest_flag(0x64);
    set_story_flag_or_send_quest_flag(0x66);
    set_story_flag_or_send_quest_flag(0x6A);
    if ((get_story_flag(0x65) != 0) && (get_story_flag(0x67) != 0) && (get_story_flag(0x6B) != 0)) {
        set_story_flag_or_send_quest_flag(0x6C);
        set_story_flag_or_send_quest_flag(0x6E);
        set_story_flag_or_send_quest_flag(0x70);
        set_story_flag_or_send_quest_flag(0x74);
    }
    if ((get_story_flag(0x65) != 0) && (get_story_flag(0x67) != 0) && (get_story_flag(0x6B) != 0) &&
        (get_story_flag(0x18) != 0)) {
        set_story_flag_or_send_quest_flag(0x68);
        set_story_flag_or_send_quest_flag(0x76);
        set_story_flag_or_send_quest_flag(0x78);
        set_story_flag_or_send_quest_flag(0x7E);
        set_story_flag_or_send_quest_flag(0x84);
    }
    if ((get_story_flag(0x77) != 0) && (get_story_flag(0x79) != 0) && (get_story_flag(0x7F) != 0) &&
        (get_story_flag(0x85) != 0)) {
        set_story_flag_or_send_quest_flag(0x7A);
        set_story_flag_or_send_quest_flag(0x80);
    }
    if ((get_story_flag(0x65) != 0) && (get_story_flag(0x67) != 0) && (get_story_flag(0x6B) != 0) &&
        (get_story_flag(0x21) != 0)) {
        set_story_flag_or_send_quest_flag(0x82);
        set_story_flag_or_send_quest_flag(0x86);
        set_story_flag_or_send_quest_flag(0x8A);
    }
    if ((get_story_flag(0x65) != 0) && (get_story_flag(0x67) != 0) && (get_story_flag(0x6B) != 0) &&
        (get_story_flag(STORY_FLAG_RUINS_REACHED) != 0)) {
        set_story_flag_or_send_quest_flag(0x92);
        set_story_flag_or_send_quest_flag(0x88);
    }
    if (get_story_flag(0x71) != 0) {
        set_story_flag_or_send_quest_flag(0x72);
    }
    if (get_story_flag(0x7B) != 0) {
        set_story_flag_or_send_quest_flag(0x7C);
    }
    if ((get_story_flag(0x8B) != 0) && (get_story_flag(0x7F) != 0) && (get_story_flag(0x21) != 0)) {
        set_story_flag_or_send_quest_flag(0x8C);
    }
    if ((get_story_flag(0x7F) != 0) && (get_story_flag(STORY_FLAG_RUINS_REACHED) != 0)) {
        set_story_flag_or_send_quest_flag(0x90);
    }
    if ((get_story_flag(0x8D) != 0) && (get_story_flag(STORY_FLAG_RUINS_REACHED) != 0) && (get_story_flag(0x91) != 0)) {
        set_story_flag_or_send_quest_flag(0x8E);
        set_story_flag_or_send_quest_flag(0x94);
    }
    set_story_flag_or_send_quest_flag(-1);
    if (get_story_flag(0x95) != 0) {
        set_story_flag_or_send_quest_flag(0x9F);
    }
    if (get_story_flag(0xA1) != 0) {
        set_story_flag_or_send_quest_flag(0xA2);
    }
    if (get_story_flag(0xA3) != 0) {
        set_story_flag_or_send_quest_flag(0xA4);
    }
}

void clear_episode1_quest_availability(void *unusedDifficulty) {
    s32 i;
    i = 0;
    do {
        clear_story_flag(episode1_story_quest_flag_pairs[i].available_flag);
        i += 1;
    } while (i < 26);
}

s32 are_all_story_quests_complete(void) {
    s32 n;
    s32 i;
    s32 episode = get_episode();
    n = 3;
    if (episode == EPISODE_1) {
        n = 26;
    }
    for (i = 0; i < n; i++) {
        if (get_episode() == EPISODE_1) {
            if (get_story_flag(episode1_story_quest_flag_pairs[i].cleared_flag) == 0) {
                return 0;
            }
        } else {
            if (get_story_flag(episode2_story_quest_flag_pairs[i].cleared_flag) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

s32 should_record_episode1_quest_completion(void) {
    s32 all_complete;
    s32 i;
    if (get_story_flag(STORY_FLAG_EPISODE1_SECRET_ENDING_SEEN) == 1) {
        return 0;
    }
    all_complete = 1;
    i = 0;
    do {
        if (get_story_flag(episode1_story_quest_flag_pairs[i].cleared_flag) == 0) {
            all_complete = 0;
        }
        i += 1;
    } while (i < 26);
    return all_complete;
}

// clang-format off
__declspec(section ".rodata") extern const StoryQuestFlagPair episode1_story_quest_flag_pairs[26] = {
    {0x64, 0x65}, {0x66, 0x67}, {0x68, 0x69}, {0x6A, 0x6B}, {0x6C, 0x6D}, {0x6E, 0x6F}, {0x70, 0x71}, {0x72, 0x73}, {0x74, 0x75},
    {0x76, 0x77}, {0x78, 0x79}, {0x7A, 0x7B}, {0x7C, 0x7D}, {0x7E, 0x7F}, {0x80, 0x81}, {0x82, 0x83}, {0x84, 0x85}, {0x86, 0x87},
    {0x88, 0x89}, {0x8A, 0x8B}, {0x8C, 0x8D}, {0x8E, 0x8F}, {0x90, 0x91}, {0x92, 0x93}, {0x94, 0x95}, {0x9F, 0xA0},
};
// clang-format on
__declspec(section ".rodata") extern const StoryQuestFlagPair episode2_story_quest_flag_pairs[3] = { { -1, 0xA1 },
                                                                                                     { 0xA2, 0xA3 },
                                                                                                     { 0xA4, 0xA5 } };

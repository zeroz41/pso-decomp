#ifndef PSO_QUEST_ONLINEQUESTINFO_H
#define PSO_QUEST_ONLINEQUESTINFO_H

#include <stddef.h>

template <size_t size> struct TPlyText;
// The description text the server sends for the selected online quest.
typedef TPlyText<288> OnlineQuestInfo;

#endif

#ifndef ASK_ASKDICLOOKUP_H
#define ASK_ASKDICLOOKUP_H

#include "types.h"

struct AskEntryNode;

AskEntryNode *insert_ask_entry(AskEntryNode *head, AskEntryNode *entry);

struct AskWorkspaceAddress {
    size_t address;
    AskWorkspaceAddress(size_t base) : address(base) {}
};

#endif

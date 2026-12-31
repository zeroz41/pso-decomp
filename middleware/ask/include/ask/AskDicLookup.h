#ifndef ASK_ASKDICLOOKUP_H
#define ASK_ASKDICLOOKUP_H

#include "types.h"

struct AskEntryNode;
struct AskWorkspace;

AskEntryNode *insert_ask_entry(AskEntryNode *head, AskEntryNode *entry);

struct AskWorkspaceAddress {
    AskWorkspace *address;
    AskWorkspaceAddress(AskWorkspace *base) : address(base) {}
};

#endif

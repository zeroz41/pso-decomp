#include "types.h"
#include "pso/ui/chat/TSymbolChatCapture.h"
#include "pso/ui/chat/SymbolChatCommand.h"
#include "pso/network/TLobby.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "ArrayCount.h"

TSymbolChatCapture *slot_entity_dispatcher_instance;

void symbol_chat_capture_on_floor_load(void) {}

void symbol_chat_capture_on_floor_free(void) {}

void TSymbolChatCapture::create_singleton(TObject *parent) {
    if (slot_entity_dispatcher_instance == NULL) {
        new TSymbolChatCapture(parent);
    }
}

TSymbolChatCapture::TSymbolChatCapture(TObject *parent) : TObject(parent) {
    s32 i;
    entries = new SymbolChatPayload[4];
    if (entries != NULL) {
        for (i = 0; i != 4; i++) {
            entries[i].clear();
            timers[i] = 0;
        }
    } else {
        queue_destruction();
    }
    slot_entity_dispatcher_instance = this;
}

TSymbolChatCapture::~TSymbolChatCapture() {
    delete[] entries;
    slot_entity_dispatcher_instance = NULL;
}

void TSymbolChatCapture::run_task() {
    s32 i;
    for (i = 0; i != ARRAY_COUNT(timers); i++) {
        if (timers[i] != 0) {
            timers[i]--;
            if (timers[i] == 0) {
                entries[i].clear();
            }
        }
    }
}

void TSymbolChatCapture::capture_symbol_chat(u16 slot, SymbolChatPayload *chat) {
    if (entries != NULL) {
        s32 i = slot;
        TLobby::copy_symbol_chat_entry(&entries[i], chat);
        timers[i] = 120;
    }
}

void TSymbolChatCapture::get_recent_symbol_chat(u16 slot, SymbolChatPayload *buf) {
    if (entries != NULL) {
        TLobby::copy_symbol_chat_entry(buf, &entries[slot]);
        return;
    }
    buf->clear();
}

void capture_slot_symbol_chat(u16 slot, SymbolChatPayload *chat) {
    if (slot_entity_dispatcher_instance != NULL && slot < 4) {
        slot_entity_dispatcher_instance->capture_symbol_chat(slot, chat);
    }
}

void send_slot_entity_or_local(u16 slot, SymbolChatPayload *buf) {
    if (slot_entity_dispatcher_instance != NULL && slot < 4) {
        slot_entity_dispatcher_instance->get_recent_symbol_chat(slot, buf);
        return;
    }
    buf->clear();
}

void SymbolChatPayload::clear() {
    s32 i;
    appearance = 0;
    for (i = 0; i < ARRAY_COUNT(object_parts); i++) {
        object_parts[i] = 0xFF;
    }
    for (i = 0; i < ARRAY_COUNT(parts); i++) {
        parts[i].id = -1;
        parts[i].x = 0;
        parts[i].y = 0;
        parts[i].flags = 0;
    }
}

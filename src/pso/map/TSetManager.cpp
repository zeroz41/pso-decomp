#pragma defer_codegen off
#include "pso/map/MapSetArchive.h"
#include <stddef.h>
#include "pso/map/FloorPopulation.h"

#include "pso/map/ChallengeEnemySet.h"
#include "pso/system/ResourceFile.h"
#include "types.h"
#include "pso/map/MapSetData.h"
#include "pso/enemy/EnemyFactoryTables.h"
#include "pso/system/memory.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/network/TLobby.h"
#include "pso/map/AreaEventSet.h"
#include "pso/map/TSetManager.h"
#include "pso/system/byteswap.h"
#include "pso/item/drop/TItemDrop.h"
#include "pso/system/SubtractiveRng.h"
#include "pso/system/EventShuffleTable.h"
#include "string.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/GameModeQueries.h"
#include "pso/system/TGStream.h"
#include <ginja/MemoryMove.h>
#include <stdlib.h>
#include "pso/map/TSetEvtDestroy.h"
#include "pso/system/FileExtension.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "pso/system/ByteBlocks.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/EntityId.h"
#include "pso/player/TPlayerBattleCtrl.h"
#include <ginja/gjSystem.h>
#include <string.h>
#include "pso/system/THeap.h"
#include "pso/network/protocol/protocol.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/quest/TQuestThread.h"
#include "pso/system/task/TObject.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/protocol/SubcommandHandlers.h"
#include "pso/network/EntitySetFlagsCmd.h"
#include "pso/object/base/ObjectFactoryTables.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <dolphin/ar.h>
#include "pso/system/scene/TScene.h"
#include "pso/system/scene/TSceneMaterial.h"
#include "pso/system/task/TMainTask.h"
#include "pso/quest/GlobalNewDelete.h"
#include "pso/render/NinjaUtil.h"
#include <ginja/MatrixStack.h>
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixOps.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixReflect.h>

#pragma push
#pragma pool_data off

struct DestroyEventShuffleTableEntry;

SubtractiveRng *item_drop_rng;
EventShuffleTable *challenge_event_shuffle;
u8 *challenge_event_source;
u8 *destroy_event_data;
u8 *item_data_table_buffer;
u8 *challenge_enemy_buffer;
DestroyEventShuffleTableEntry *destroy_event_entries;
ChallengeFixedEvent *challenge_event_buffer;
s32 challenge_event_count;
u8 *challenge_action_buffer;
s32 challenge_action_size;
s32 challenge_event_source_size;

struct AppendRecord;

extern const s32 lobby_random_slot_id_table[42] = {
    ENEMY_TYPE_BOOMA,
    ENEMY_TYPE_SAVAGE_WOLF,
    ENEMY_TYPE_RAG_RAPPY,
    ENEMY_TYPE_MONEST,
    ENEMY_TYPE_HILDEBEAR,
    ENEMY_TYPE_GRASS_ASSASSIN,
    ENEMY_TYPE_POISON_LILY,
    ENEMY_TYPE_NANO_DRAGON,
    ENEMY_TYPE_EVIL_SHARK,
    ENEMY_TYPE_POFUILLY_SLIME,
    ENEMY_TYPE_PAN_ARMS,
    ENEMY_TYPE_DUBCHIC,
    ENEMY_TYPE_GARANZ,
    ENEMY_TYPE_SINOW_BEAT,
    ENEMY_TYPE_CANADINE,
    ENEMY_TYPE_CANANE,
    ENEMY_TYPE_DUBCHIC_CONTROL,
    ENEMY_TYPE_DELSABER,
    ENEMY_TYPE_CHAOS_SORCERER,
    ENEMY_TYPE_DARK_GUNNER,
    ENEMY_TYPE_DARK_GUN_CENTER,
    ENEMY_TYPE_CHAOS_BRINGER,
    ENEMY_TYPE_DARK_BELRA,
    ENEMY_TYPE_DIMENIAN,
    ENEMY_TYPE_BULCLAW,
    ENEMY_TYPE_CLAW,
    ENEMY_TYPE_SINOW_BERILL,
    ENEMY_TYPE_MERILLIA,
    ENEMY_TYPE_MERICAROL,
    ENEMY_TYPE_UL_GIBBON,
    ENEMY_TYPE_GIBBLES,
    ENEMY_TYPE_GEE,
    ENEMY_TYPE_GI_GUE,
    ENEMY_TYPE_DELDEPTH,
    ENEMY_TYPE_DELBITER,
    ENEMY_TYPE_DOLMOLM,
    ENEMY_TYPE_MORFOS,
    ENEMY_TYPE_RECOBOX,
    0xE0,
    0xE0,
    ENEMY_TYPE_ILL_GILL,
    0,
};

LAYOUT_ASSERT(ChallengeEventHeaderSize, sizeof(ChallengeEventHeader) == 0x10);
LAYOUT_ASSERT(ChallengeRandomEventSize, sizeof(ChallengeRandomEvent) == 0x18);
LAYOUT_ASSERT(ChallengeFixedEventSize, sizeof(ChallengeFixedEvent) == 0x14);

u32 item_drop_server_seed;
s32 lbl_805D60D4;
s32 map_set_data_handle_a;
s32 map_set_data_handle_b;
s32 map_set_object_id_counter;
s32 next_enemy_set_actor_id;
s32 map_object_id_counter;
s32 map_set_enemy_id_counter;
u8 *map_set_file_buffer;
s32 map_set_file_buffer_size;

static inline FloorObjectSetRow *object_set_rows() {
    return (FloorObjectSetRow *)map_set_file_buffer;
}

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off
EventShuffleTable *destroy_event_shuffle_table(EventShuffleTable *table, s16 delete_storage);
void lookup_item_data_record(EnemySetRecord *out, s32 key);

EventShuffleTable *destroy_event_shuffle_table(EventShuffleTable *table, s16 delete_storage) {
    if (table != NULL) {
        delete[] table->entries;
        ::operator delete(table->rngState);
        table->cursor = 0;
        table->count = 0;
        if (delete_storage > 0) {
            ::operator delete(table);
        }
    }
    return table;
}

EventShuffleTable *construct_event_shuffle_table(EventShuffleTable *table, s32 capacity) {
    table->rngState = new SubtractiveRng;
    table->entries = new s32[capacity];
    table->cursor = 0;
    table->count = capacity;
    table->capacity = capacity;
    return table;
}

QuestChunkHeader *find_type5_header(QuestChunkHeader *chunks, s32 id) {
    QuestChunkHeader *p;
    if ((p = chunks) != NULL) {
        for (;;) {
            QuestChunkHeader h = *p;
            h.bswap();
            if (h.type == 5) {
                if (h.id == id) {
                    return p + 1;
                }
            }
            if (h.type == 0) {
                break;
            }
            p = (QuestChunkHeader *)((u8 *)p + h.size);
        }
    }
    return NULL;
}

QuestChunkHeader *find_chunk_by_id(QuestChunkHeader *chunks, s32 id) {
    QuestChunkHeader *p;
    if ((p = chunks) != NULL) {
        for (;;) {
            QuestChunkHeader h = *p;
            h.bswap();
            if (h.type == 4) {
                if (h.id == id) {
                    return p + 1;
                }
            }
            if (h.type == 0) {
                break;
            }
            p = (QuestChunkHeader *)((u8 *)p + h.size);
        }
    }
    return NULL;
}

void append_swapped_u32(s32 *value) {
    s32 src;

    if (challenge_action_buffer != NULL) {
        src = *value;
        bswap_32((u32 *)&src);
        move_data(challenge_action_buffer + challenge_action_size, &src, sizeof(src));
        challenge_action_size += sizeof(src);
    }
}

void ChallengeEventCommand::append() const {
    if (challenge_action_buffer != NULL) {
        move_data(challenge_action_buffer + challenge_action_size, &opcode, 1);
        challenge_action_size += 1;
    }
}

void select_event_shuffle_table(s16 id) {
    EventShuffleTableIndexEntry e;
    TLobbyHdr2 hdr = *(TLobbyHdr2 *)destroy_event_data;
    u8 *table;
    s32 lo;
    s32 hi;
    s32 mid;

    ((TLobby *)(&hdr))->bswap_vec3();
    table = destroy_event_data + hdr.table;
    lo = 0;
    hi = hdr.count - 1;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        copy_event_table_entry(&e, table + mid * 8);
        bswap_event_table_entry(&e);
        if (e.id < id) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    copy_event_table_entry(&e, table + lo * 8);
    bswap_event_table_entry(&e);
    if (e.id == id) {
        destroy_event_entries = (DestroyEventShuffleTableEntry *)((uaddr)destroy_event_data + hdr.data + e.offset);
        init_event_shuffle_table(challenge_event_shuffle, e.count);
    }
}

void pick_random_entry(EnemySetRecord *out) {
    s32 i = next_event_shuffle_entry(challenge_event_shuffle);
    DestroyEventShuffleTableEntry e = destroy_event_entries[i];
    e.bswap();
    out->placement.position.x = e.a;
    out->placement.position.y = e.b;
    out->placement.position.z = e.c;
    out->placement.rotation[0] = e.d;
    out->placement.rotation[1] = e.e;
    out->placement.rotation[2] = e.f;
}

AppendRecord *bsearch_record(AppendRecord *records, int n, int key) {
    AppendRecord *e;
    AppendRecord t;
    s32 lo;
    s32 hi;
    s32 mid;
    hi = n - 1;
    lo = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        t.copy_record_entry(&records[mid]);
        bswap_item_data_record(&t);
        if (t.h[2] < key) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    e = &records[lo];
    t.copy_record_entry(e);
    bswap_item_data_record(&t);
    if (t.h[2] == key) {
        return e;
    }
    return NULL;
}

void lookup_item_data_record(EnemySetRecord *out, s32 key) {
    ItemDataTableHeader hdr = *(ItemDataTableHeader *)item_data_table_buffer;
    AppendRecord *p;
    bswap_table_header(&hdr);
    p = bsearch_record((AppendRecord *)(item_data_table_buffer + hdr.record_offset), hdr.record_count, key);
    if (p != NULL) {
        AppendRecord r = *p;
        bswap_item_data_record(&r);
        out->placement.parameters[0] = r.f[0];
        out->placement.parameters[1] = r.f[1];
        out->placement.parameters[2] = r.f[2];
        out->placement.parameters[3] = r.f[3];
        out->placement.parameters[4] = r.f[4];
        out->placement.variant = r.h[1];
        out->placement.state = r.h[0];
        out->placement.child_count = TLobby::clamp_min_drop(r.h[4], r.h[5] + 1);
    }
}

void pick_weighted_entry(s32 *key, s32 *slot) {
    ItemDataTableHeader hdr = *(ItemDataTableHeader *)item_data_table_buffer;
    PickWeightedEntryEntry *tbl;
    u32 total;
    u32 r;
    s32 i;
    s32 n;
    bswap_table_header(&hdr);
    tbl = (PickWeightedEntryEntry *)(item_data_table_buffer + hdr.weighted_offset);
    n = hdr.weighted_count;
    total = 0;
    for (i = 0; i < n; i++) {
        total += tbl[i].weight;
    }
    r = item_drop_rng_below(item_drop_rng, total);
    for (i = 0; i < n; i++) {
        if (tbl[i].weight != 0) {
            if (r < tbl[i].weight) {
                *key = tbl[i].record_key;
                *slot = tbl[i].slot_index;
                return;
            }
            r -= tbl[i].weight;
        }
    }
    *slot = -1;
    *key = -1;
}

s32 pick_random_slot(EnemySetRecord *record) {
    s32 key;
    s32 entry;

    pick_weighted_entry(&key, &entry);
    if ((key != -1) && (entry != -1)) {
        record->type = (s16)lobby_random_slot_id_table[entry];
        lookup_item_data_record(record, key);
        pick_random_entry(record);
        return 0;
    }
    return 1;
}

QuestChunkHeader *find_header_by_id(QuestChunkHeader *chunks, s32 id) {
    QuestChunkHeader *p;
    if ((p = chunks) != NULL) {
        for (;;) {
            QuestChunkHeader h = *p;
            h.bswap();
            if (h.type == 3) {
                if (h.id == id) {
                    challenge_event_source_size = h.data_size;
                    return p + 1;
                }
            }
            if (h.type == 0) {
                break;
            }
            p = (QuestChunkHeader *)((u8 *)p + h.size);
        }
    }
    challenge_event_source_size = -1;
    return NULL;
}

// A random value in [0, max) from the item drop RNG, raised to at least min.
u32 TLobby::clamp_min_drop(u32 min, u32 max) {
    u32 value;

    value = item_drop_rng_below(item_drop_rng, max);
    if (value < min) {
        value = min;
    }
    return value;
}

void build_challenge_enemy_set(s32 floor) {
    s32 enemyOffset;
    ChallengeRandomEvent *nextEvent;
    u32 commandSize;
    s32 enemyCount;
    s16 wave;
    s16 id;
    s32 eventIndex;
    s32 waves;
    s32 enemies;
    u32 addedSize;
    u8 *output;
    s32 area;
    s32 nextId;

    ChallengeEventHeader input = *reinterpret_cast<const ChallengeEventHeader *>(challenge_event_source);
    input.swap_endian();
    nextEvent = reinterpret_cast<ChallengeRandomEvent *>(challenge_event_source + input.eventOffset);
    commandSize =
        challenge_event_source_size - (input.eventCount * sizeof(ChallengeRandomEvent) + sizeof(ChallengeEventHeader));

    memset(challenge_enemy_buffer, 0, ChallengeEnemyBufferSize);
    memset(challenge_event_buffer, 0, ChallengeEventBufferSize);
    challenge_event_count = 0;
    memset(challenge_action_buffer, 0, ChallengeCommandBufferSize);
    challenge_action_size = enemyOffset = 0;
    enemyCount = 0;
    ChallengeRandomEvent event;
    for (eventIndex = 0; eventIndex < input.eventCount; ++eventIndex) {
        copy_challenge_random_event(&event, nextEvent);
        event.swap_endian();
        waves = TLobby::clamp_min_drop(1, event.maxWaves + 1);
        wave = event.wave;
        id = event.id;
        while (waves-- > 0) {
            enemies = TLobby::clamp_min_drop(event.minEnemies, event.maxEnemies + 1);
            select_event_shuffle_table(event.room);
            while (enemies-- > 0) {
                u8 *placement = challenge_enemy_buffer + enemyOffset;
                if (pick_random_slot(reinterpret_cast<EnemySetRecord *>(placement)) == 0) {
                    reinterpret_cast<EnemySetRecord *>(challenge_enemy_buffer + enemyOffset)->placement.wave = wave;
                    reinterpret_cast<EnemySetRecord *>(challenge_enemy_buffer + enemyOffset)->placement.room =
                        event.room;
                    ++enemyCount;
                    enemyOffset += sizeof(EnemySetRecord);
                }
            }

            if (waves > 0) {
                challenge_event_buffer[challenge_event_count].id = id;
                challenge_event_buffer[challenge_event_count].flags = event.flags;
                challenge_event_buffer[challenge_event_count].eventType = event.eventType;
                challenge_event_buffer[challenge_event_count].room = event.room;
                challenge_event_buffer[challenge_event_count].wave = wave;
                challenge_event_buffer[challenge_event_count].delay =
                    TLobby::clamp_min_drop(event.minDelay, event.maxDelay + 1);
                challenge_event_buffer[challenge_event_count].commandOffset = commandSize + challenge_action_size;

                // When this wave ends, its action stream triggers the next event.
                id = event.id + 10000 + wave;
                ChallengeEventCommand command;
                command.opcode = ChallengeEventCommand::TriggerEvent;
                command.append();
                nextId = static_cast<u16>(id);
                append_swapped_u32(&nextId);
                command.opcode = ChallengeEventCommand::Stop;
                command.append();
                ++challenge_event_count;
                ++wave;
            }
        }

        // The final wave uses the original event's action stream.
        copy_challenge_random_event(&event, nextEvent);
        event.swap_endian();
        challenge_event_buffer[challenge_event_count].id = id;
        challenge_event_buffer[challenge_event_count].flags = event.flags;
        challenge_event_buffer[challenge_event_count].eventType = event.eventType;
        challenge_event_buffer[challenge_event_count].room = event.room;
        challenge_event_buffer[challenge_event_count].wave = wave;
        challenge_event_buffer[challenge_event_count].delay =
            TLobby::clamp_min_drop(event.minDelay, event.maxDelay + 1);
        ++nextEvent;
        challenge_event_buffer[challenge_event_count].commandOffset = event.commandOffset;
        ++challenge_event_count;
    }

    if (enemyCount > 0) {
        area = get_floor_area(floor);
        reserve_enemy_set_actor_ids(challenge_enemy_buffer, enemyCount, area);
        TLobby::init_floor_enemy_count(floor, challenge_enemy_buffer, enemyCount * sizeof(EnemySetRecord));
    }

    if (challenge_event_count > 0) {
        addedSize = (challenge_action_size + 3) & ~3;
        output = alloc_floor_event_set(floor, sizeof(ChallengeEventHeader) +
                                                  challenge_event_count * sizeof(ChallengeFixedEvent) + commandSize +
                                                  addedSize);
        if (output != NULL) {
            // The original copies all 16 bytes and leaves the format word unwritten.
            ChallengeEventHeader header;
            header.eventOffset = sizeof(ChallengeEventHeader);
            header.eventCount = challenge_event_count;
            header.commandOffset = challenge_event_count * sizeof(ChallengeFixedEvent) + sizeof(ChallengeEventHeader);
            move_data(output, &header, sizeof(header));
            if (challenge_event_count > 0) {
                output += sizeof(header);
                move_data(output, challenge_event_buffer, challenge_event_count * sizeof(ChallengeFixedEvent));
            }
            if (static_cast<s32>(commandSize) > 0) {
                output += challenge_event_count * sizeof(ChallengeFixedEvent);
                move_data(output, challenge_event_source + input.commandOffset, commandSize);
            }
            if (static_cast<s32>(addedSize) > 0) {
                u8 *tail = output;
                tail += commandSize;
                move_data(tail, challenge_action_buffer, addedSize);
            }
        }
    }
}

void TLobby::init_buffers(int id, u8 *quest) {
    QuestChunkHeader *chunks = (QuestChunkHeader *)quest;
    QuestChunkHeader *items;

    challenge_event_source = (u8 *)find_header_by_id(chunks, id);
    destroy_event_data = (u8 *)find_chunk_by_id(chunks, id);
    items = find_type5_header(chunks, id);
    item_data_table_buffer = (u8 *)items;
    if (challenge_event_source != NULL && destroy_event_data != NULL && items != NULL) {
        challenge_enemy_buffer = static_cast<u8 *>(alloc(ChallengeEnemyBufferSize));
        challenge_event_buffer = static_cast<ChallengeFixedEvent *>(alloc(ChallengeEventBufferSize));
        challenge_event_count = 0;
        challenge_action_buffer = static_cast<u8 *>(alloc(ChallengeCommandBufferSize));
        challenge_action_size = 0;
        build_challenge_enemy_set(id);
        safe_free(challenge_action_buffer);
        safe_free(challenge_event_buffer);
        challenge_event_buffer = NULL;
        safe_free(challenge_enemy_buffer);
        challenge_enemy_buffer = NULL;
    }
}

void TLobby::free_boss4rock() {
    destroy_event_shuffle_table(challenge_event_shuffle, 1);
    challenge_event_shuffle = NULL;
    delete item_drop_rng;
    item_drop_rng = 0;
}

void init_item_drop_rng(void) {
    static const f32 seed_scale = 4294967296.0f;
    static const f32 rand_reciprocal = (1.0f / 32768.0f);
    if (is_split_screen_active() == 1) {
        item_drop_server_seed = (u32)(seed_scale * (rand_reciprocal * (f32)rand()));
    }
    item_drop_rng = new SubtractiveRng(item_drop_server_seed);
    EventShuffleTable *table = static_cast<EventShuffleTable *>(::operator new(sizeof(EventShuffleTable)));
    if (table != NULL) {
        table = construct_event_shuffle_table(table, 32);
    }
    challenge_event_shuffle = table;
}

void QuestChunkHeader::bswap() {
    bswap_32((u32 *)&type);
    bswap_32((u32 *)&size);
    bswap_32((u32 *)&id);
    bswap_32((u32 *)&data_size);
}

void bswap_event_table_entry(EventShuffleTableIndexEntry *entry) {
    bswap_16((u16 *)&entry->id);
    bswap_16((u16 *)&entry->count);
    bswap_32((u32 *)&entry->offset);
}

void copy_event_table_entry(void *dst, void *src) {
    EventShuffleTableIndexEntry *to = (EventShuffleTableIndexEntry *)dst;
    EventShuffleTableIndexEntry *from = (EventShuffleTableIndexEntry *)src;
    to->id = from->id;
    to->count = from->count;
    to->offset = from->offset;
}

void TLobby::bswap_vec3() {
    Vec *vec = (Vec *)this;
    bswap_32((u32 *)&vec->x);
    bswap_32((u32 *)&vec->y);
    bswap_32((u32 *)&vec->z);
}

void DestroyEventShuffleTableEntry::bswap() {
    bswap_32((u32 *)&a);
    bswap_32((u32 *)&b);
    bswap_32((u32 *)&c);
    bswap_32(&d);
    bswap_32(&e);
    bswap_32(&f);
    bswap_16(&g);
    bswap_16(&h);
}

void bswap_item_data_record(AppendRecord *record) {
    bswap_32((u32 *)&record->f[0]);
    bswap_32((u32 *)&record->f[1]);
    bswap_32((u32 *)&record->f[2]);
    bswap_32((u32 *)&record->f[3]);
    bswap_32((u32 *)&record->f[4]);
    bswap_16((u16 *)&record->h[0]);
    bswap_16((u16 *)&record->h[1]);
    bswap_16((u16 *)&record->h[2]);
    bswap_16((u16 *)&record->h[3]);
    bswap_16((u16 *)&record->h[4]);
    bswap_16((u16 *)&record->h[5]);
}

void AppendRecord::copy_record_entry(const AppendRecord *src) {
    __memcpy(f, src->f, sizeof(f));
    h[0] = src->h[0];
    h[1] = src->h[1];
    h[2] = src->h[2];
    h[3] = src->h[3];
    h[4] = src->h[4];
    h[5] = src->h[5];
}

void bswap_table_header(ItemDataTableHeader *header) {
    bswap_32((u32 *)&header->record_offset);
    bswap_32((u32 *)&header->weighted_offset);
    bswap_32((u32 *)&header->record_count);
    bswap_32((u32 *)&header->weighted_count);
}

void ChallengeRandomEvent::swap_endian() {
    bswap_32(reinterpret_cast<u32 *>(&id));
    bswap_16(reinterpret_cast<u16 *>(&flags));
    bswap_16(reinterpret_cast<u16 *>(&eventType));
    bswap_16(reinterpret_cast<u16 *>(&room));
    bswap_16(reinterpret_cast<u16 *>(&wave));
    bswap_16(reinterpret_cast<u16 *>(&minDelay));
    bswap_16(reinterpret_cast<u16 *>(&maxDelay));
    bswap_16(reinterpret_cast<u16 *>(&maxWaves));
    bswap_32(reinterpret_cast<u32 *>(&commandOffset));
}

void copy_challenge_random_event(ChallengeRandomEvent *dst, ChallengeRandomEvent *src) {
    dst->id = src->id;
    dst->flags = src->flags;
    dst->eventType = src->eventType;
    dst->room = src->room;
    dst->wave = src->wave;
    dst->minDelay = src->minDelay;
    dst->maxDelay = src->maxDelay;
    dst->minEnemies = src->minEnemies;
    dst->maxEnemies = src->maxEnemies;
    dst->maxWaves = src->maxWaves;
    dst->commandOffset = src->commandOffset;
}

void ChallengeEventHeader::swap_endian() {
    bswap_32(reinterpret_cast<u32 *>(&commandOffset));
    bswap_32(reinterpret_cast<u32 *>(&eventOffset));
    bswap_32(reinterpret_cast<u32 *>(&eventCount));
}

void load_floor_object_set(s32 player) {
    s32 area = get_floor_area(player);
    s32 terrain = get_floor_map_terrain(player);
    MapSetVariant *variants;
    MapSetEntry *entries;

    variants = map_set_areas[area].variants;
    if (variants == NULL || map_set_areas[area].count - 1 < terrain) {
        return;
    }
    entries = variants[terrain].entries;
    if (entries == NULL || variants[terrain].count - 1 < 0) {
        return;
    }
    load_map_set_data(player, entries[0].object_set_name);
}

void init_sub_objects() {
    TLobby::init_sub_state();
    TLobby::rebuild_entry();
}

s32 load_enemy_set_file(s32 idx, const char *filename) {
    LoadEnemySetFileName name;
    s32 size;
    EnemySetRecord *p;
    s32 n;
    s32 i;
    s32 floor;
    replace_file_extension((char *)&name, (char *)filename, "e.dat");
    size = read_disc_file(name.s, map_set_file_buffer);
    if (size < 0) {
        return 0;
    }
    if (size > map_set_file_buffer_size) {
        return 0;
    }
    p = (EnemySetRecord *)map_set_file_buffer;
    n = size / sizeof(EnemySetRecord);
    for (i = 0; i < n; i++, p++) {
        bswap_enemy_set_row(p);
        p->flags = 0;
    }
    floor = get_floor_area(idx);
    reserve_enemy_set_actor_ids(map_set_file_buffer, n, floor);
    TLobby::init_floor_enemy_count(idx, map_set_file_buffer, size);
    return 1;
}

s32 load_object_set_file(s32 idx, const char *filename) {
    LoadObjectSetFileName name;
    s32 size;
    FloorObjectSetRow *p;
    s32 n;
    s32 i;
    s32 area;
    replace_file_extension(name.s, (char *)filename, "o.dat");
    size = read_disc_file(name.s, map_set_file_buffer);
    if (size < 0) {
        return 0;
    }
    if (size > map_set_file_buffer_size) {
        return 0;
    }
    p = object_set_rows();
    n = size / sizeof(FloorObjectSetRow);
    for (i = 0; i < n; i++, p++) {
        swap_object_row_endian(p);
        p->flags = 0;
    }
    area = get_floor_area(idx);
    assign_object_ids(object_set_rows(), n, area);
    TLobby::load_object_set_entries(idx, map_set_file_buffer, size);
    return 1;
}

void load_map_set_data(s32 idx, const char *filename) {
    map_set_data_handle_a = 0;
    map_set_data_handle_b = 0;
    map_set_object_id_counter = 0;
    next_enemy_set_actor_id = 0;
    map_object_id_counter = 0;
    map_set_enemy_id_counter = 0;
    copy_name("SET");
    floor_set_flags = 0;
    if (init_handle(0x8000) != 0) {
        load_object_set_file(idx, filename);
        load_enemy_set_file(idx, filename);
        advance_object_id_counter((u16)map_object_id_counter);
        object_condition_count = map_set_object_id_counter;
        advance_enemy_id_counter((u16)map_set_enemy_id_counter);
        enemy_condition_count = next_enemy_set_actor_id;
        free_map_set_file();
        floor_set_flags |= 1;
    }
    copy_name("..");
}

void reserve_enemy_set_actor_ids(u8 *source, s32 count, s32 floor) {
    EnemySetRecord *records = (EnemySetRecord *)source;
    EnemySetRecord *r;
    s32 i;
    s32 n;
    for (i = 0; i < count; i++) {
        r = &records[i];
        r->placement.id = map_set_enemy_id_counter++ + FIRST_ENEMY_ID;
        r->placement.enemy_index = next_enemy_set_actor_id++;
        if (r->placement.child_count > 0) {
            next_enemy_set_actor_id += r->placement.child_count;
            map_set_enemy_id_counter += r->placement.child_count;
        } else {
            n = get_enemy_factory_child_count(floor, &r->type);
            if (n > 0) {
                next_enemy_set_actor_id += n;
                map_set_enemy_id_counter += n;
                r->placement.child_count = n;
            }
        }
    }
}

void assign_object_ids(FloorObjectSetRow *rows, s32 count, s32 area) {
    s32 i;
    s32 r;
    for (i = 0; i < count; i++) {
        rows[i].placement.entity_id = map_object_id_counter++ + FIRST_OBJECT_ID;
        rows[i].placement.set_index = map_set_object_id_counter++;
        r = find_floor_object_factory(area, &rows[i].type);
        if (r >= 0) {
            map_set_object_id_counter += r;
            map_object_id_counter += r;
        }
    }
}

int TLobby::rebuild_entry() {
    return clear_record_flags_a();
}

s32 load_area_enemy_set(s32 floor, s32 area, s32 terrain, s32 entities) {
    char buf[40];
    const char *filename;
    s32 size;
    EnemySetRecord *p;
    s32 count;
    s32 i;
    MapSetVariant *t2;
    MapSetEntry *t3;
    t2 = map_set_areas[area].variants;
    if (t2 == NULL || map_set_areas[area].count - 1 < terrain) {
        file_debug_printf("NOT FOUND SET");
        return 0;
    }
    t3 = t2[terrain].entries;
    if (t3 == NULL || t2[terrain].count - 1 < entities) {
        file_debug_printf("NOT FOUND SET");
        return 0;
    }
    filename = t3[entities].enemy_set_name;
    if (area == AREA_PIONEER2_EP1 || area == AREA_PIONEER2_EP2) {
        switch (get_game_play_mode()) {
        case GAME_PLAY_MODE_NORMAL:
            replace_file_extension(buf, (char *)filename, "e.dat");
            break;
        case GAME_PLAY_MODE_CHALLENGE:
            replace_file_extension(buf, (char *)filename, "e_c1.dat");
            break;
        case GAME_PLAY_MODE_BATTLE:
            replace_file_extension(buf, (char *)filename, "e_d.dat");
            break;
        }
    } else {
        replace_file_extension(buf, (char *)filename, "e.dat");
    }
    size = read_disc_file(buf, map_set_file_buffer);
    if (size < 0) {
        return 0;
    }
    if (size > map_set_file_buffer_size) {
        return 0;
    }
    p = (EnemySetRecord *)map_set_file_buffer;
    count = (u32)size / sizeof(EnemySetRecord);
    for (i = 0; i < count; i++, p++) {
        bswap_enemy_set_row(p);
        p->flags = 0;
    }
    reserve_enemy_set_actor_ids(map_set_file_buffer, count, area);
    TLobby::init_floor_enemy_count(floor, map_set_file_buffer, size);
    return 1;
}

int TLobby::init_sub_state() {
    return clear_record_flags_b();
}

s32 load_area_object_set(s32 floor, s32 area, s32 terrain, s32 entities) {
    char name[32];
    MapSetVariant *subs;
    MapSetEntry *items;
    const char *filename;
    s32 len;
    FloorObjectSetRow *r;
    s32 n;
    s32 i;
    subs = map_set_areas[area].variants;
    if (subs == NULL || map_set_areas[area].count - 1 < terrain) {
        file_debug_printf("NOT FOUND SET");
        return 0;
    }
    items = subs[terrain].entries;
    if (items == NULL || subs[terrain].count - 1 < entities) {
        file_debug_printf("NOT FOUND SET");
        return 0;
    }
    filename = items[entities].object_set_name;
    if (area == AREA_PIONEER2_EP1 || area == AREA_PIONEER2_EP2) {
        switch (get_game_play_mode()) {
        case GAME_PLAY_MODE_NORMAL:
            replace_file_extension(name, (char *)filename, "o.dat");
            break;
        case GAME_PLAY_MODE_CHALLENGE:
            replace_file_extension(name, (char *)filename, "o_c1.dat");
            break;
        case GAME_PLAY_MODE_BATTLE:
            replace_file_extension(name, (char *)filename, "o_d.dat");
            break;
        }
    } else {
        replace_file_extension(name, (char *)filename, "o.dat");
    }
    len = read_disc_file(name, map_set_file_buffer);
    if (len < 0) {
        return 0;
    }
    if (len > map_set_file_buffer_size) {
        return 0;
    }
    r = object_set_rows();
    n = len / sizeof(FloorObjectSetRow);
    for (i = 0; i < n; i++, r++) {
        swap_object_row_endian(r);
        r->flags = 0;
    }
    assign_object_ids(object_set_rows(), n, area);
    TLobby::load_object_set_entries(floor, map_set_file_buffer, len);
    return 1;
}

s32 load_all_floor_enemy_sets() {
    FloorMapSelection stack;
    s32 floor;
    floor = 0;
    do {
        if ((get_floor_map_selection(floor, &stack) == 1) && (stack.area >= 0)) {
            if (is_area_transfer_pending()) {
                return 0;
            }
            load_area_enemy_set(floor, stack.area, stack.terrain, stack.entities);
        }
        floor += 1;
    } while (floor < FLOOR_COUNT);
    advance_enemy_id_counter(((u16)map_set_enemy_id_counter));
    enemy_condition_count = next_enemy_set_actor_id;
    sum_floor_enemy_counts();
    return 1;
}

s32 load_all_floor_object_sets() {
    FloorMapSelection stack;
    s32 floor;
    floor = 0;
    do {
        if ((get_floor_map_selection(floor, &stack) == 1) && (stack.area >= 0)) {
            if (is_area_transfer_pending()) {
                return 0;
            }
            load_area_object_set(floor, stack.area, stack.terrain, stack.entities);
        }
        floor += 1;
    } while (floor < FLOOR_COUNT);
    advance_object_id_counter(((u16)map_object_id_counter));
    object_condition_count = map_set_object_id_counter;
    get_total_object_set_count();
    return 1;
}

void free_map_set_file() {
    if (map_set_file_buffer != NULL) {
        safe_free(map_set_file_buffer);
        map_set_file_buffer = NULL;
        map_set_file_buffer_size = 0;
    }
}

s32 init_handle(s32 size) {
    u8 *buffer = static_cast<u8 *>(alloc(size));
    map_set_file_buffer = buffer;
    if (buffer != NULL) {
        map_set_file_buffer_size = size;
        return 1;
    }
    map_set_file_buffer = NULL;
    return 0;
}

void clear_map_set_data(void) {
    map_set_object_id_counter = 0;
    next_enemy_set_actor_id = 0;
    map_object_id_counter = 0;
    map_set_enemy_id_counter = 0;
    map_set_file_buffer_size = 0;
    const char *name = get_player_name_copy_buffer();
    if (strncmp(name, "SET", 16) == 0) {
        copy_name("..");
    }
}

void load_set_gsl_files() {
    map_set_data_handle_a = 0;
    map_set_data_handle_b = 0;
    map_set_object_id_counter = 0;
    next_enemy_set_actor_id = 0;
    map_object_id_counter = 0;
    map_set_enemy_id_counter = 0;
    map_set_file_buffer_size = 0;
    floor_set_flags = 0;
    if (init_handle(0x8000) != 0) {
        open_gsl_archive("gsl_set_object.gsl");
        if (load_all_floor_object_sets() == 0) {
            close_gsl_archive();
            free_map_set_file();
            floor_set_flags |= 1;
            return;
        }
        close_gsl_archive();
        open_gsl_archive("gsl_set_enemy.gsl");
        if (load_all_floor_enemy_sets() == 0) {
            close_gsl_archive();
            free_map_set_file();
            floor_set_flags |= 1;
            return;
        }
        close_gsl_archive();
        free_map_set_file();
        floor_set_flags |= 1;
    }
}

s32 set_flags_on_matching_entries(s32 floor, s16 room, s16 wave, s32 flags) {
    LobbyFloorRows *g = &floor_enemy_group_table[floor];
    FloorSavedSetRow *e;
    s32 n = 0;
    s32 i;
    if (g->enemy_count > 0) {
        e = g->enemy_rows;
        if (e != 0) {
            for (i = 0; i < g->enemy_count; i++, e++) {
                if (e->room == room && e->wave == wave) {
                    n++;
                    e->flags |= flags;
                }
            }
        }
    }
    return n;
}

s32 set_room_group_flags(s32 floor, s16 room, s16 group, s32 bits) {
    LobbyFloorRows *t = &floor_enemy_group_table[floor];
    s32 n = 0;
    FloorSavedSetRow *e;
    s32 i;
    if (t->object_count > 0) {
        e = t->object_rows;
        if (e != NULL) {
            for (i = 0; i < t->object_count; i++, e++) {
                if (e->room == room && e->wave == group) {
                    e->flags |= bits;
                    n++;
                }
            }
        }
    }
    return n;
}

s32 sum_floor_enemy_counts() {
    s32 sum = 0;
    s32 i;
    for (i = 0; i < FLOOR_COUNT; i++)
        sum += floor_enemy_set_counts[i];
    return sum;
}

s32 get_total_object_set_count(void) {
    s32 sum = 0;
    s32 i;
    for (i = 0; i < FLOOR_COUNT; i++)
        sum += floor_object_set_counts[i];
    return sum;
}

EnemySetRecord *get_active_floor_enemy_rows(s32) {
    return get_loaded_enemy_set_rows();
}

FloorObjectSetRow *get_active_floor_object_rows(s32) {
    return get_loaded_object_set_rows();
}

s32 TLobby::init_floor_enemy_count(s32 floor, u8 *source, s32 size) {
    if (init_quest_floor_enemies(floor, (EnemySetRecord *)source, size) == 1) {
        floor_enemy_set_counts[floor] = size / sizeof(EnemySetRecord);
        return 1;
    }
    floor_enemy_set_counts[floor] = -1;
    return 0;
}

s32 TLobby::load_object_set_entries(s32 floor, u8 *rows, s32 byte_size) {
    if (TLobby::load_floor_enemy_group_entries(floor, (FloorObjectSetRow *)rows, byte_size) == 1) {
        floor_object_set_counts[floor] = byte_size / sizeof(FloorObjectSetRow);
        return 1;
    }
    floor_object_set_counts[floor] = -1;
    return 0;
}

int get_object_type(int a0) {
    return floor_enemy_set_counts[a0];
}

int get_obj_table_entry(int a0) {
    return floor_object_set_counts[a0];
}

// Copies the received object and enemy set flags of every floor into the floor tables.
void unpack_floor_set_flags(FloorSetFlagsHeader *block) {
    s32 j;
    FloorSavedSetRow *row;
    s32 i;
    s16 *src;
    s32 count;

    swap_floor_set_flags_header(block);
    src = (s16 *)((u8 *)block + block->object_offset);
    for (i = 0; i < FLOOR_COUNT; i++) {
        if (floor_enemy_group_table[i].object_count > 0) {
            count = floor_enemy_group_table[i].object_count;
            row = floor_enemy_group_table[i].object_rows;
            for (j = 0; j < count; j++) {
                s16 flags = *src;
                bswap_16((u16 *)&flags);
                row->flags = flags;
                src++;
                row++;
            }
        }
    }
    src = (s16 *)((u8 *)block + block->enemy_offset);
    for (j = 0; j < FLOOR_COUNT; j++) {
        if (floor_enemy_group_table[j].enemy_count > 0) {
            row = floor_enemy_group_table[j].enemy_rows;
            count = floor_enemy_group_table[j].enemy_count;
            for (i = 0; i < count; i++) {
                s16 flags = *src;
                bswap_16((u16 *)&flags);
                row->flags = flags;
                src++;
                row++;
            }
        }
    }
}

void swap_floor_set_flags_header(FloorSetFlagsHeader *header) {
    bswap_32(&header->object_offset);
    bswap_32(reinterpret_cast<u32 *>(&header->object_count));
    bswap_32(&header->enemy_offset);
    bswap_32(reinterpret_cast<u32 *>(&header->enemy_count));
}

#pragma pop

s32 active_set_floor_area;
s32 active_set_floor;
s32 lbl_805D6100;
AramPool *floor_set_archive_pool;
THeap *floor_saved_row_heap;
FloorObjectSetRow *current_floor_object_set_rows;
s32 current_floor_object_set_count;
EnemySetRecord *current_floor_enemy_set_rows;
s32 current_floor_enemy_set_count;
FloorObjectSetRow *floor_decoration_rows;
s32 floor_decoration_row_count;
void *floor_decoration_rows_b;
s32 floor_decoration_row_count_b;
s32 item_drop_memory_pool_ar_addr;
s32 item_drop_memory_pool_size;
s16 floor_set_flags;
FloorObjectSetRow *object_set_row_buffer;
EnemySetRecord *enemy_set_row_buffer;
QuestObjectEntry *quest_object_entries;
EnemyStateRecord *enemy_state_records;
s32 object_condition_count;
s32 enemy_condition_count;

void apply_room_transform_to_enemy_rows(EnemySetRecord *rows, s32 count);
void apply_room_transform_to_object_rows(FloorObjectSetRow *arr, s32 n);
void apply_room_transform(Vec *position, s32 *angles, SceneMaterialSection *room);
void resolve_set_row_factory_indices(void *unused, FloorObjectSetRow *rows, int count);
s32 is_within_camera_distance(void *unused, Vec *pos, f32 max_dist_sq);
void spawn_decorations_in_range(TSetManager *manager);

const char *TSetManager::class_name = "TSetManager";

LobbyPoolEntry floor_set_archives[FLOOR_COUNT];
LobbyFloorRows floor_enemy_group_table[FLOOR_COUNT];
s32 floor_object_set_counts[FLOOR_COUNT];
s32 floor_enemy_set_counts[FLOOR_COUNT];
u32 TLobby__data_80513D10[9];
#pragma push
#pragma force_active on
u8 lbl_80513D34[36];
#pragma pop
extern const char decoration_file_suffix_ult[7] = "ad.dat";
extern const char decoration_file_suffix_normal[6] = "d.dat";

s32 load_map_decoration_rows(s32 map, s32 grp, s32 room);

// The header is followed by the s16 flags of every object set, then of every enemy set.
int pack_floor_set_flags(FloorSetFlagsPayload *buf) {
    s32 enemies;
    FloorSetFlagsHeader *out = buf;
    s32 objects = 0;
    s16 *p = buf->flags;
    out->object_offset = sizeof(FloorSetFlagsHeader);
    for (s32 i = 0; i < FLOOR_COUNT; i++) {
        if (floor_enemy_group_table[i].object_count > 0) {
            FloorSavedSetRow *e = floor_enemy_group_table[i].object_rows;
            s32 n = floor_enemy_group_table[i].object_count;
            if (get_current_floor() == i) {
                FloorObjectSetRow *s = current_floor_object_set_rows;
                if (s != NULL) {
                    for (s32 j = 0; j < n; j++) {
                        s16 flags = s->flags & ~2;
                        bswap_16((u16 *)&flags);
                        *p++ = flags;
                        s++;
                        objects++;
                    }
                }
            } else {
                for (s32 j = 0; j < n; j++) {
                    s16 flags = e->flags & ~2;
                    bswap_16((u16 *)&flags);
                    *p++ = flags;
                    e++;
                    objects++;
                }
            }
        }
    }
    enemies = 0;
    out->object_count = objects;
    out->enemy_offset = out->object_count * 2 + 16;
    for (s32 i = 0; i < FLOOR_COUNT; i++) {
        if (floor_enemy_group_table[i].enemy_count > 0) {
            FloorSavedSetRow *e = floor_enemy_group_table[i].enemy_rows;
            s32 n = floor_enemy_group_table[i].enemy_count;
            if (get_current_floor() == i) {
                EnemySetRecord *s = current_floor_enemy_set_rows;
                if (s != NULL) {
                    for (s32 j = 0; j < n; j++) {
                        s16 flags = s->flags & ~2;
                        bswap_16((u16 *)&flags);
                        *p++ = flags;
                        s++;
                        enemies++;
                    }
                }
            } else {
                for (s32 j = 0; j < n; j++) {
                    s16 flags = e->flags & ~2;
                    bswap_16((u16 *)&flags);
                    *p++ = flags;
                    e++;
                    enemies++;
                }
            }
        }
    }
    out->enemy_count = enemies;
    swap_floor_set_flags_header(out);
    return get_floor_set_flags_size();
}

#pragma push
#pragma opt_propagation off

s32 init_quest_floor_enemies(s32 idx, EnemySetRecord *src, u32 size) {
    if (floor_saved_row_heap != 0 && floor_set_archive_pool != 0) {
        u32 sz = size;
        s32 n = (0, sz / sizeof(EnemySetRecord));
        LobbyFloorRows *t = &floor_enemy_group_table[idx];
        EnemySetRecord *s;
        FloorSavedSetRow *d;
        s32 i;
        void *buf;
        t->enemy_count = 0;
        s = src;
        for (i = 0; i < n; i++) {
            if (s->type != -1) {
                t->enemy_count++;
            }
            s++;
        }
        t->enemy_rows = (FloorSavedSetRow *)floor_saved_row_heap->heap_alloc(t->enemy_count * sizeof(FloorSavedSetRow));
        memset(t->enemy_rows, 0, t->enemy_count * 8);
        s = src;
        d = t->enemy_rows;
        for (i = 0; i < n; i++) {
            if (s->type != -1) {
                d->id = s->placement.id;
                d->room = s->placement.room;
                d->wave = s->placement.wave;
                d++;
            }
            s++;
        }
        if (floor_set_archives[idx].enemies != NULL) {
            floor_set_archive_pool->free(floor_set_archives[idx].enemies);
        }
        floor_set_archives[idx].enemies = floor_set_archive_pool->alloc(sz);
        if ((uaddr)src & 0x1F) {
            buf = alloc(sz);
            memcpy(buf, src, sz);
            if (floor_set_archives[idx].enemies != NULL) {
                floor_set_archive_pool->transfer(buf, floor_set_archives[idx].enemies, sz, 0);
            }
            safe_free(buf);
        } else if (floor_set_archives[idx].enemies != NULL) {
            floor_set_archive_pool->transfer(src, floor_set_archives[idx].enemies, sz, 0);
        }
        return 1;
    }
    return 0;
}

#pragma pop

#pragma push
#pragma opt_propagation off

s32 TLobby::load_floor_enemy_group_entries(s32 idx, FloorObjectSetRow *src, u32 size) {
    if (floor_saved_row_heap != 0 && floor_set_archive_pool != 0) {
        u32 sz = size;
        s32 n = sz / sizeof(FloorObjectSetRow);
        LobbyFloorRows *t = &floor_enemy_group_table[idx];
        FloorObjectSetRow *s;
        FloorSavedSetRow *d;
        s32 i;
        void *buf;
        t->object_count = 0;
        s = src;
        for (i = 0; i < n; i++) {
            if (s->type != -1) {
                t->object_count++;
            }
            s++;
        }
        t->object_rows =
            (FloorSavedSetRow *)floor_saved_row_heap->heap_alloc(t->object_count * sizeof(FloorSavedSetRow));
        memset(t->object_rows, 0, t->object_count * 8);
        s = src;
        d = t->object_rows;
        for (i = 0; i < n; i++) {
            if (s->type != -1) {
                d->id = s->placement.entity_id;
                d->room = s->placement.room;
                d->wave = s->placement.wave;
                d++;
            }
            s++;
        }
        if (floor_set_archives[idx].objects != NULL) {
            floor_set_archive_pool->free(floor_set_archives[idx].objects);
        }
        floor_set_archives[idx].objects = floor_set_archive_pool->alloc(sz);
        if ((uaddr)src & 0x1F) {
            buf = alloc(sz);
            memcpy(buf, src, sz);
            if (floor_set_archives[idx].objects != NULL) {
                floor_set_archive_pool->transfer(buf, floor_set_archives[idx].objects, sz, 0);
            }
            safe_free(buf);
        } else if (floor_set_archives[idx].objects != NULL) {
            floor_set_archive_pool->transfer(src, floor_set_archives[idx].objects, sz, 0);
        }
        return 1;
    }
    return 0;
}

#pragma pop

void destroy_floor_decoration_objects(void) {
    FloorObjectSetRow *p = floor_decoration_rows;
    s32 i;
    for (i = 0; i < floor_decoration_row_count; i++, p++) {
        if (p->object != 0) {
            TLobby::destroy_child_recursive(tl_02, p->object);
            TLobby::destroy_child_recursive(tl_05, p->object);
            TLobby::destroy_child_recursive(tl_06, p->object);
            TLobby::destroy_child_recursive(tl_07, p->object);
            p->flags = 0;
            p->object = 0;
        }
    }
}

void TLobby::destroy_child_recursive(TObject *task, TObject *object) {
    TObject *p = task->m_down;
    TObject *cur;
    while (task->m_down != 0 && p != 0) {
        cur = p;
        p = p->m_next;
        if (cur == object) {
            cur->queue_destruction();
        } else {
            destroy_child_recursive(cur, object);
        }
    }
}

void init_scene_objects() {
    init_sub_objects();
    reset_id_tables();
    clear_floor_event_flags();
    init_switch_table();
    TRaderMapCore::set_piece_flags(1);
    attach_objects_by_id((s32)get_current_floor());
    create_objects((s32)get_current_floor());
    TQuestThread::create_for_floor();
}

void destroy_current_floor_objects(void) {
    s32 n;
    FloorObjectSetRow *p;
    s32 i;
    p = get_active_floor_object_rows(get_current_floor());
    n = get_obj_table_entry(get_current_floor());
    for (i = 0; i < n; i++, p++) {
        if (p->object != 0) {
            TLobby::destroy_child_recursive(tl_02, p->object);
            TLobby::destroy_child_recursive(tl_05, p->object);
            TLobby::destroy_child_recursive(tl_06, p->object);
            TLobby::destroy_child_recursive(tl_07, p->object);
            p->object = 0;
        }
    }
}

void mark_floor_enemies_dead(void) {
    EnemySetRecord *p;
    s32 n;
    s32 i;
    p = get_active_floor_enemy_rows(get_current_floor());
    n = get_object_type(get_current_floor());
    for (i = 0; i < n; i++, p++) {
        TObjCollidable *r = find_entity_by_id(p->placement.id);
        if (r != NULL) {
            r->set_actor_flags(ACTOR_FLAG_DEAD);
        }
    }
}

void handle_6x76_set_entity_set_flags(game_subcommand *subcommand) {
    G_SetEntitySetFlags_6x76 *command = static_cast<G_SetEntitySetFlags_6x76 *>(subcommand);
    FloorSavedSetRow *e;
    LobbyFloorRows *a;
    FloorSavedSetRow *e2;
    LobbyFloorRows *a2;
    s32 i;
    u16 id;
    command->bswap();
    id = command->header.entity_id;
    if (id >= FIRST_ENEMY_ID && id < FIRST_OBJECT_ID) {
        a = &floor_enemy_group_table[command->floor];
        if (a->enemy_rows != NULL) {
            e = a->enemy_rows;
            for (i = 0; i < a->enemy_count; i++, e++) {
                if (e->id == id) {
                    e->flags |= command->flags;
                    break;
                }
            }
        }
        if (command->floor == get_current_floor()) {
            for (i = 0; i < current_floor_enemy_set_count; i++) {
                if (command->header.entity_id == current_floor_enemy_set_rows[i].placement.id) {
                    current_floor_enemy_set_rows[i].flags |= command->flags;
                    break;
                }
            }
        }
    }
    id = command->header.entity_id;
    if (id >= FIRST_OBJECT_ID && id < NO_ENTITY_ID) {
        a2 = &floor_enemy_group_table[command->floor];
        if (a2->object_rows != NULL) {
            e2 = a2->object_rows;
            for (i = 0; i < a2->object_count; i++, e2++) {
                if (e2->id == id) {
                    e2->flags |= command->flags;
                    break;
                }
            }
        }
        if (command->floor == get_current_floor()) {
            for (i = 0; i < current_floor_object_set_count; i++) {
                if (command->header.entity_id == current_floor_object_set_rows[i].placement.entity_id) {
                    current_floor_object_set_rows[i].flags |= command->flags;
                    break;
                }
            }
        }
    }
}

void send_6x76_set_entity_set_flags(TObjBase *object, s16 flags) {
    G_SetEntitySetFlags_6x76 pkt;
    build_6x76_set_entity_set_flags(&pkt);
    pkt.header.entity_id = object->get_entity_id();
    pkt.floor = (s16)get_current_floor();
    pkt.flags = flags;
    pkt.send();
}

void apply_floor_set_flags_packet(FloorSetFlagsHeader *buffer, u16) {
    unpack_floor_set_flags(buffer);
}

int get_floor_set_flags_size(void) {
    s32 count = 0;
    count += get_total_object_set_count();
    count += sum_floor_enemy_counts();
    return count * 2 + 16;
}

int serialize_area_set_flags(FloorSetFlagsPayload *buffer) {
    return pack_floor_set_flags(buffer);
}

s32 get_enemy_factory_child_count(s32 area, s16 *enemy_type) {
    EnemyFactoryEntry *base = enemy_factory_area_table[area];
    EnemyFactoryEntry *p = base;
    for (; base != 0 && p->type != -1; p++) {
        if (p->type == *enemy_type) {
            return p->child_count;
        }
    }
    return 0;
}

s32 find_floor_object_factory(s32 area, s16 *object_type) {
    ObjectFactoryEntry *base = floor_object_factory_tables[area];
    ObjectFactoryEntry *p = base;
    for (; base != 0 && p->type != -1; p++) {
        if (p->type == *object_type) {
            return p->extra_object_ids;
        }
    }
    return 0;
}

void set_wave_object_flags(s32 pl, s16 b, s16 a, s32 mask, s32 set) {
    if (pl == get_current_floor()) {
        FloorObjectSetRow *p = current_floor_object_set_rows;
        s32 i;
        for (i = 0; i < current_floor_object_set_count; i++, p++) {
            if (p->placement.room == b && p->placement.wave == a) {
                p->flags &= mask;
                p->flags |= set;
            }
        }
    }
}

s32 count_quest_enemies_flag8() {
    s32 n = 0;
    s32 i;
    s32 j;
    if (current_floor_enemy_set_rows != NULL) {
        for (j = 0; j < current_floor_enemy_set_count; j++) {
            EnemySetRecord *a = &current_floor_enemy_set_rows[j];
            if (a->type != -1 && (a->flags & 8)) {
                n++;
            }
        }
    }
    for (i = 0; i < FLOOR_COUNT; i++) {
        if (i != get_current_floor()) {
            LobbyFloorRows *t = &floor_enemy_group_table[i];
            FloorSavedSetRow *b = t->enemy_rows;
            if (b != NULL) {
                for (j = 0; j < t->enemy_count; j++) {
                    if (b->flags & 8) {
                        n++;
                    }
                    b++;
                }
            }
        }
    }
    return n;
}

s32 is_room_enemy_set_cleared(s32 floor, s16 room) {
    s32 i;
    if (floor == get_current_floor()) {
        if (current_floor_enemy_set_rows != NULL) {
            for (i = 0; i < current_floor_enemy_set_count; i++) {
                EnemySetRecord *row = &current_floor_enemy_set_rows[i];
                if (room == row->placement.room && !(row->flags & 8)) {
                    return 0;
                }
            }
        }
        return 1;
    } else {
        LobbyFloorRows *saved = &floor_enemy_group_table[floor];
        FloorSavedSetRow *row = saved->enemy_rows;
        if (row != NULL) {
            for (i = 0; i < saved->enemy_count; i++, row++) {
                if (row->room == room && !(row->flags & 8)) {
                    return 0;
                }
            }
        }
        return 1;
    }
}

s32 TWindowDD::check_all_ready(s32 floor) {
    s16 flags;
    s32 object_type;
    s32 i;
    EnemySetRecord *active_floor_enemy_rows;

    active_floor_enemy_rows = get_active_floor_enemy_rows(floor);
    object_type = get_object_type(floor);
    if (active_floor_enemy_rows != NULL) {
        for (i = 0; i < object_type; i++) {
            flags = active_floor_enemy_rows->flags;
            if (!(flags & 8) && (flags & 2)) {
                return 0;
            }
            active_floor_enemy_rows++;
        }
    }
    return 1;
}

s32 is_room_free_of_active_enemies(s32 floor, s16 room) {
    EnemySetRecord *rows = get_active_floor_enemy_rows(floor);
    s32 count = get_object_type(floor);
    if (rows != NULL) {
        for (; count > 0; count--, rows++) {
            if (rows[0].placement.room == room && !(rows[0].flags & 8) && (rows[0].flags & 2)) {
                return 0;
            }
        }
    }
    return 1;
}

s32 TObjEnemy::mask_sub_flags(s32 mask) {
    EnemySetRecord *set_entry;

    set_entry = (EnemySetRecord *)this->set_entry;
    if (set_entry != NULL) {
        set_entry->flags &= mask;
        return 1;
    }
    return 0;
}

s32 TObjBase::set_event_source_flag(s32 event_source_flag) {
    FloorObjectSetRow *set_entry;

    set_entry = (FloorObjectSetRow *)this->set_entry;
    if (set_entry != NULL) {
        set_entry->flags |= event_source_flag;
        return 1;
    }
    return 0;
}

s32 TObjBase::mask_object_set_row_flags(s32 mask) {
    FloorObjectSetRow *set_entry;

    set_entry = (FloorObjectSetRow *)this->set_entry;
    if (set_entry != NULL) {
        set_entry->flags &= mask;
        return 1;
    }
    return 0;
}

s32 TLobby::clear_record_flags_a() {
    s32 i;
    s32 j;
    s32 k;
    if (current_floor_enemy_set_rows != NULL) {
        for (i = 0; i < current_floor_enemy_set_count; i++) {
            current_floor_enemy_set_rows[i].flags = 0;
        }
    }
    for (k = 0; k < FLOOR_COUNT; k++) {
        if (floor_enemy_group_table[k].enemy_rows != NULL) {
            for (j = 0; j < floor_enemy_group_table[k].enemy_count; j++) {
                floor_enemy_group_table[k].enemy_rows[j].flags = 0;
            }
        }
    }
    return 1;
}

s32 TLobby::clear_record_flags_b() {
    s32 i;
    s32 j;
    s32 k;
    if (current_floor_object_set_rows != NULL) {
        for (i = 0; i < current_floor_object_set_count; i++) {
            current_floor_object_set_rows[i].flags = 0;
        }
    }
    for (k = 0; k < FLOOR_COUNT; k++) {
        if (floor_enemy_group_table[k].object_rows != NULL) {
            for (j = 0; j < floor_enemy_group_table[k].object_count; j++) {
                floor_enemy_group_table[k].object_rows[j].flags = 0;
            }
        }
    }
    return 1;
}

s32 TObjEnemy::send_entity_set_flags() {
    if (this->set_entry != NULL) {
        send_6x76_set_entity_set_flags(this, 8);
        return 1;
    }
    return 0;
}

s32 TObjCollidable::set_flag8() {
    FloorObjectSetRow *set_entry;

    set_entry = (FloorObjectSetRow *)this->set_entry;
    if (set_entry != NULL) {
        set_entry->flags |= 8;
        return 1;
    }
    return 0;
}

s32 spawn_matching_objects(s16 room, s16 wave, TEnemyTaskList *wave_members) {
    s16 set_index;
    s16 flags;
    s32 row_count;
    s32 spawned;
    EnemySetRecord *row;
    s32 row_index;
    TObjEnemy *enemy;

    spawned = 0;
    if (active_set_floor < 0) {
        return 0;
    }
    row = get_active_floor_enemy_rows(active_set_floor);
    row_count = get_object_type(active_set_floor);
    for (row_index = 0; row_index < row_count; row_index += 1, row++) {
        flags = row->flags;
        if (!(flags & 8) && !(flags & 2) && (row->placement.room == room) && (row->placement.wave == wave)) {
            enemy = construct_enemy_from_set_row(row);
            if (enemy != NULL) {
                row->enemy = enemy;
                row->flags |= 2;
                enemy->room = row->placement.room;
                enemy->set_group = row->placement.wave;
                enemy->set_index = row->placement.enemy_index;
                enemy->set_entry = row;
                set_index = enemy->set_index;
                if (set_index != -1) {
                    enemy->apply_enemy_state(&enemy_state_records[set_index]);
                }
                append_wave_member(wave_members, enemy);
                spawned += 1;
            } else {
                row->enemy = NULL;
            }
        }
    }
    return spawned;
}

s32 unhide_enemies_at(s32 floor, s16 room, s16 wave) {
    s32 n;
    s32 count;
    s32 local;
    EnemySetRecord *set;
    s32 i;
    TObjEnemy *obj;
    count = 0;
    local = 0;
    if (floor == get_current_floor()) {
        local = 1;
    }
    if (local == 0) {
        return set_flags_on_matching_entries(floor, room, wave, 1);
    }
    set = get_active_floor_enemy_rows(floor);
    n = get_object_type(floor);
    for (i = 0; i < n; i++, set++) {
        if (set->flags & 8)
            continue;
        if (set->flags & 2)
            continue;
        if (set->flags & 1)
            continue;
        if (set->placement.room != room)
            continue;
        if (set->placement.wave != wave)
            continue;
        if (local != 0) {
            obj = construct_enemy_from_set_row(set);
            if (obj != NULL) {
                set->enemy = obj;
                set->flags |= 2;
                obj->room = set->placement.room;
                obj->set_group = set->placement.wave;
                obj->set_index = set->placement.enemy_index;
                obj->set_entry = set;
                if (obj->set_index != -1) {
                    obj->apply_enemy_state(&enemy_state_records[obj->set_index]);
                }
                count++;
            } else {
                set->enemy = NULL;
            }
        } else {
            set->flags |= 1;
            count++;
        }
    }
    return count;
}

s32 link_matching_objects(s16 room, s16 wave) {
    s16 set_index;
    s16 flags;
    s32 row_count;
    s32 spawned;
    EnemySetRecord *row;
    s32 row_index;
    TObjEnemy *enemy;

    spawned = 0;
    if (active_set_floor < 0) {
        return 0;
    }
    row = get_active_floor_enemy_rows(active_set_floor);
    row_count = get_object_type(active_set_floor);
    for (row_index = 0; row_index < row_count; row_index += 1, row++) {
        flags = row->flags;
        if (!(flags & 8) && !(flags & 2) && (row->placement.room == room) && (row->placement.wave == wave)) {
            enemy = construct_enemy_from_set_row(row);
            if (enemy != NULL) {
                row->enemy = enemy;
                row->flags |= 2;
                enemy->room = row->placement.room;
                enemy->set_group = row->placement.wave;
                enemy->set_index = row->placement.enemy_index;
                enemy->set_entry = row;
                set_index = enemy->set_index;
                if (set_index != -1) {
                    enemy->apply_enemy_state(&enemy_state_records[set_index]);
                }
                spawned += 1;
            } else {
                row->enemy = NULL;
            }
        }
    }
    return spawned;
}

s32 unhide_room_set_objects(s32 floor, s16 room, s16 group) {
    s32 n;
    s32 count;
    s32 local;
    FloorObjectSetRow *set;
    s32 i;
    TObjBase *obj;
    count = 0;
    local = 0;
    if (floor == get_current_floor()) {
        local = 1;
    }
    if (local == 0) {
        return set_room_group_flags(floor, room, group, 1);
    }
    set = get_active_floor_object_rows(floor);
    n = get_obj_table_entry(floor);
    for (i = 0; i < n; i++, set++) {
        if (set->flags & 8)
            continue;
        if (set->flags & 2)
            continue;
        if (set->flags & 1)
            continue;
        if (set->placement.room != room)
            continue;
        if (set->placement.wave != group)
            continue;
        if (local != 0) {
            obj = create_set_object_from_row(set);
            if (obj != NULL) {
                set->object = obj;
                set->flags |= 0x12;
                obj->room = set->placement.room;
                obj->set_group = set->placement.wave;
                obj->set_index = set->placement.set_index;
                obj->set_entry = set;
                if (obj->set_index != -1) {
                    obj->apply_saved_state(&quest_object_entries[obj->set_index], 0);
                }
                count++;
            } else {
                set->object = NULL;
            }
        } else {
            set->flags |= 1;
            count++;
        }
    }
    return count;
}

s32 spawn_objects_at_pos(s16 room, s16 wave) {
    s16 set_index;
    s16 flags;
    s32 obj_table_entry;
    s32 spawned;
    FloorObjectSetRow *row;
    s32 k;
    TObjBase *set_object;

    spawned = 0;
    row = get_active_floor_object_rows(active_set_floor);
    obj_table_entry = get_obj_table_entry(active_set_floor);
    for (k = 0; k < obj_table_entry; k++, row++) {
        flags = row->flags;
        if (!(flags & 8) && !(flags & 2) && (row->placement.room == room) && (row->placement.wave == wave)) {
            set_object = create_set_object_from_row(row);
            if (set_object != NULL) {
                row->object = set_object;
                row->flags = (s16)(row->flags | 0x12);
                set_object->room = row->placement.room;
                set_object->set_group = row->placement.wave;
                set_object->set_index = row->placement.set_index;
                set_object->set_entry = row;
                set_index = set_object->set_index;
                if (set_index != -1) {
                    set_object->apply_saved_state(&quest_object_entries[set_index], 0);
                }
                spawned += 1;
            } else {
                row->object = NULL;
            }
        }
    }
    return spawned;
}

s32 find_enemy_factory_entry(const volatile EnemySetRecord *row, EnemyFactoryEntry *out) {
    s32 index = 0;
    EnemyFactoryEntry *table = enemy_factory_area_table[get_current_floor_area()];
    EnemyFactoryEntry *entry = table;
    while (table != NULL && entry->type != -1) {
        if (entry->type == row->type) {
            copy_enemy_factory_entry(out, entry);
            return index;
        }
        entry++;
        index++;
    }
    return -1;
}

void copy_enemy_factory_entry(EnemyFactoryEntry *out, EnemyFactoryEntry *entry) {
    out->type = entry->type;
    out->create = entry->create;
    out->creation_distance_squared = entry->creation_distance_squared;
    out->child_count = entry->child_count;
}

TObjEnemy *construct_enemy_from_set_row(EnemySetRecord *row) {
    EnemyFactoryEntry entry;
    if (find_enemy_factory_entry(row, &entry) >= 0) {
        return static_cast<TObjEnemy *>(entry.create(&row->placement));
    }
    return NULL;
}

void create_objects(s32 floor) {
    s16 flags;
    s16 set_index;
    s32 row_count;
    EnemySetRecord *row;
    s32 row_index;
    TObjEnemy *enemy;

    row = get_active_floor_enemy_rows(floor);
    row_count = get_object_type(floor);
    for (row_index = 0; row_index < row_count; row_index++, row++) {
        flags = row->flags;
        if (!(flags & 8) && !(flags & 2) && (row->type != -1) && ((flags & 1) || (row->placement.wave == 0))) {
            enemy = construct_enemy_from_set_row(row);
            if (enemy != NULL) {
                row->enemy = enemy;
                row->flags |= 2;
                enemy->room = row->placement.room;
                enemy->set_group = row->placement.wave;
                enemy->set_index = row->placement.enemy_index;
                enemy->set_entry = row;
                set_index = enemy->set_index;
                if (set_index != -1) {
                    enemy->apply_enemy_state(&enemy_state_records[set_index]);
                }
            } else {
                row->enemy = NULL;
            }
            row->flags &= ~1;
        }
    }
}

void assign_display_objects(EnemySetRecord *rows, s32 enemy_count) {
    s16 flags;
    s16 set_index;
    EnemySetRecord *row;
    s32 row_index;
    TObjEnemy *enemy;

    row = rows;
    for (row_index = 0; row_index < enemy_count; row_index++, row++) {
        flags = row->flags;
        if (!(flags & 8) && !(flags & 2) && (row->type != -1) && ((flags & 1) || (row->placement.wave == 0))) {
            enemy = construct_enemy_from_set_row(row);
            if (enemy != NULL) {
                row->enemy = enemy;
                row->flags |= 2;
                enemy->room = row->placement.room;
                enemy->set_group = row->placement.wave;
                enemy->set_index = row->placement.enemy_index;
                enemy->set_entry = row;
                set_index = enemy->set_index;
                if (set_index != -1) {
                    enemy->apply_enemy_state(&enemy_state_records[set_index]);
                }
            } else {
                row->enemy = NULL;
            }
            row->flags &= ~1;
        }
    }
}

s32 find_set_factory_index(FloorObjectSetRow *row, ObjectFactoryEntry *out) {
    s32 index = 0;
    ObjectFactoryEntry *table = floor_object_factory_tables[get_current_floor_area()];
    ObjectFactoryEntry *entry = table;
    while (table != NULL && entry->type != -1) {
        if (entry->type == row->type) {
            copy_object_factory_entry(out, entry);
            return index;
        }
        entry++;
        index++;
    }
    return -1;
}

void copy_object_factory_entry(ObjectFactoryEntry *out, ObjectFactoryEntry *entry) {
    out->type = entry->type;
    out->create = entry->create;
    out->creation_distance_squared = entry->creation_distance_squared;
    out->extra_object_ids = entry->extra_object_ids;
}

TObjBase *call_area_set_factory(TSetManager *, FloorObjectSetRow *row) {
    ObjectFactoryFunction factory = floor_object_factory_tables[get_current_floor_area()][row->type].create;
    if (factory != NULL) {
        return static_cast<TObjBase *>(factory(&row->placement));
    }
    return NULL;
}

TObjBase *create_set_object_from_row(FloorObjectSetRow *row) {
    ObjectFactoryEntry entry;
    if (row->type != -1 && find_set_factory_index(row, &entry) >= 0) {
        return static_cast<TObjBase *>(entry.create(&row->placement));
    }
    return NULL;
}

void attach_objects_by_id(s32 floor) {
    s16 flags;
    s16 set_index;
    s32 count;
    FloorObjectSetRow *row;
    s32 i;
    TObjBase *set_object;

    row = get_active_floor_object_rows(floor);
    count = get_obj_table_entry(floor);
    for (i = 0; i < count; i++, row++) {
        flags = row->flags;
        if (!(flags & 8) && !(flags & 2) && (row->type != -1) &&
            ((flags & 0x10) || (flags & 1) || (row->placement.wave == 0))) {
            set_object = create_set_object_from_row(row);
            if (set_object != NULL) {
                row->object = set_object;
                row->flags = (s16)(row->flags | 2);
                set_object->room = row->placement.room;
                set_object->set_index = row->placement.set_index;
                set_object->set_entry = row;
                set_index = set_object->set_index;
                if (set_index != -1) {
                    set_object->apply_saved_state(&quest_object_entries[set_index], 0);
                }
            } else {
                row->object = NULL;
            }
            row->flags = (s16)(row->flags & 0xFFFFFFFE);
        }
    }
}

void assign_objects_to_slots(FloorObjectSetRow *rows, s32 object_count) {
    s16 flags;
    s16 set_index;
    FloorObjectSetRow *row;
    s32 i;
    TObjBase *set_object;

    row = rows;
    for (i = 0; i < object_count; i++, row++) {
        flags = row->flags;
        if (!(flags & 8) && !(flags & 2) && (row->type != -1) &&
            ((flags & 0x10) || (flags & 1) || (row->placement.wave == 0))) {
            set_object = create_set_object_from_row(row);
            if (set_object != NULL) {
                row->object = set_object;
                row->flags = (s16)(row->flags | 2);
                set_object->room = row->placement.room;
                set_object->set_index = row->placement.set_index;
                set_object->set_entry = row;
                set_index = set_object->set_index;
                if (set_index != -1) {
                    set_object->apply_saved_state(&quest_object_entries[set_index], 0);
                }
            } else {
                row->object = NULL;
            }
            row->flags = (s16)(row->flags & 0xFFFFFFFE);
        }
    }
}

void apply_room_transform(Vec *position, s32 *angles, SceneMaterialSection *room) {
    push_matrix_from(identity_matrix);
    translate_matrix(0, room->position.x, room->position.y, room->position.z);
    rotate_matrix_z(0, room->angles[2]);
    rotate_matrix_x(0, room->angles[0]);
    rotate_matrix_y(0, room->angles[1]);
    matrix_mult_vec(NULL, position, position);
    pop_matrix();
    angles[0] = angles[0] + room->angles[0];
    angles[1] = angles[1] + room->angles[1];
    angles[2] = angles[2] + room->angles[2];
}

void apply_room_transform_to_enemy_rows(EnemySetRecord *rows, s32 count) {
    EnemySetRecord *row;
    SceneMaterialSection *cached_room;
    s16 cached_id = -1;
    s32 i;
    for (i = 0; i < count; i++) {
        row = &rows[i];
        if (cached_id != row->placement.room) {
            cached_room = find_scene_room_by_id(row->placement.room);
            cached_id = row->placement.room;
        }
        if (cached_room) {
            apply_room_transform(&row->placement.position, (s32 *)row->placement.rotation, cached_room);
        }
    }
}

void apply_room_transform_to_object_rows(FloorObjectSetRow *arr, s32 n) {
    FloorObjectSetRow *p;
    SceneMaterialSection *sec;
    s16 key;
    s32 i;
    key = -1;
    i = 0;
    for (; i < n; i++) {
        p = &arr[i];
        if (key != p->placement.room) {
            sec = find_scene_room_by_id(p->placement.room);
            key = p->placement.room;
        }
        if (sec != NULL) {
            apply_room_transform(&p->placement.position, (s32 *)p->placement.rotation, sec);
        }
    }
}

void resolve_set_row_factory_indices(void *unused, FloorObjectSetRow *rows, int count) {
    ObjectFactoryEntry entry;
    FloorObjectSetRow *p;
    s32 i;
    s32 r;
    p = rows;
    for (i = 0; i < count; i++, p++) {
        if (p->type != -1) {
            r = find_set_factory_index(p, &entry);
            if (r >= 0) {
                p->type = r;
            } else {
                p->type = -1;
            }
        }
    }
}

s32 is_within_camera_distance(void *unused, Vec *pos, f32 max_dist_sq) {
    s32 n;
    s32 i;
    if (is_split_screen_active() == 1) {
        if (camera_ctrl_instance != NULL) {
            n = TCameraCtrl::get_view_count();
            for (i = 0; i < n; i++) {
                if (xyz_distance_squared(pos, &camera_ctrl_instance->split_pos[i]) < max_dist_sq) {
                    return 1;
                }
            }
        }
    } else if (camera_ctrl_instance != NULL && xyz_distance_squared(pos, &camera_ctrl_instance->pos) < max_dist_sq) {
        return 1;
    }
    return 0;
}

void spawn_decorations_in_range(TSetManager *manager) {
    ObjectFactoryEntry *tbl;
    FloorObjectSetRow *p;
    s32 i;
    TObjBase *obj;
    tbl = floor_object_factory_tables[get_current_floor_area()];
    if (tbl == NULL) {
        return;
    }
    if (TObjPlayer::get_player_count() != 0 && is_quest_active() && !is_battle_mode_running()) {
        return;
    }
    p = floor_decoration_rows;
    for (i = 0; i < floor_decoration_row_count; i++, p++) {
        if (p->type != -1 && !(p->flags & 2) && !(p->flags & 8) &&
            is_within_camera_distance(manager, &p->placement.position, tbl[p->type].creation_distance_squared) == 1) {
            p->placement.entity_id = NO_ENTITY_ID;
            p->placement.set_index = -1;
            obj = call_area_set_factory(manager, p);
            if (obj != NULL) {
                p->object = obj;
                obj->room = p->placement.room;
                obj->set_entry = p;
                p->flags |= 2;
            } else {
                p->object = NULL;
                p->flags |= 8;
            }
        }
    }
}

void TSetManager::update_decoration_spawning() {
    spawn_decorations_in_range(this);
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

void TSetManager::apply_floor_set_rows() {
    s32 current_floor;
    LobbyFloorRows *floor;
    current_floor = get_current_floor();
    active_set_floor = current_floor;
    floor = &floor_enemy_group_table[current_floor];
    if (!(floor->object_placement & 2)) {
        apply_room_transform_to_object_rows(current_floor_object_set_rows, floor->object_count);
        floor->object_placement |= 2U;
    }
    if (!(floor->enemy_placement & 4)) {
        apply_room_transform_to_enemy_rows(current_floor_enemy_set_rows, floor->enemy_count);
        floor->enemy_placement |= 4U;
    }
    if (floor->object_placement & 2) {
        assign_objects_to_slots(current_floor_object_set_rows, floor->object_count);
    }
    if (floor->enemy_placement & 4) {
        assign_display_objects(current_floor_enemy_set_rows, floor->enemy_count);
    }
    if (floor_decoration_row_count > 0) {
        apply_room_transform_to_object_rows(floor_decoration_rows, floor_decoration_row_count);
        resolve_set_row_factory_indices(this, floor_decoration_rows, floor_decoration_row_count);
    }
    this->step = 1;
}

#pragma pop

void TSetManager::post_step() {}

void TSetManager::run_task() {
    static void (TSetManager::*steps[])() = {
        &TSetManager::apply_floor_set_rows,
        &TSetManager::update_decoration_spawning,
    };
    (this->*steps[step])();
    post_step();
}

TSetManager::~TSetManager() {}

TSetManager::TSetManager(TObject *parent) : TObject(parent) {
    m_name = class_name;
    step = 0;
}

void TSetManager::create() {
    new TSetManager(tl_02);
}

void free_floor_decorations() {
    if (floor_decoration_rows != NULL) {
        delete[] floor_decoration_rows;
        floor_decoration_rows = NULL;
        floor_decoration_row_count = 0;
    }
    if (floor_decoration_rows_b != NULL) {
        ::operator delete[](floor_decoration_rows_b);
        floor_decoration_rows_b = NULL;
        floor_decoration_row_count_b = 0;
    }
}

s32 load_map_decoration_rows(s32 map, s32 grp, s32 room) {
    MapSetEntry *r;
    s32 i;
    s32 size;
    char path[32];
    if (map_set_areas[map].variants == NULL || map_set_areas[map].count - 1 < grp) {
        return 0;
    }
    r = map_set_areas[map].variants[grp].entries;
    if (r == NULL || map_set_areas[map].variants[grp].count - 1 < room) {
        return 0;
    }
    if (is_ult_map()) {
        replace_file_extension(path, (char *)r->decoration_set_name, decoration_file_suffix_ult);
    } else {
        replace_file_extension(path, (char *)r->decoration_set_name, decoration_file_suffix_normal);
    }
    size = get_resource_file_size(path);
    if (size < 0) {
        return 0;
    }
    floor_decoration_row_count = (u32)size / sizeof(FloorObjectSetRow);
    if ((floor_decoration_rows = new FloorObjectSetRow[floor_decoration_row_count]) == 0) {
        return 0;
    }
    read_disc_file(path, floor_decoration_rows);
    for (i = 0; i < floor_decoration_row_count; i++) {
        swap_object_row_endian(&floor_decoration_rows[i]);
        floor_decoration_rows[i].flags = 0;
        floor_decoration_rows[i].placement.entity_id = NO_ENTITY_ID;
        floor_decoration_rows[i].placement.set_index = -1;
    }
    return 1;
}

void clear_floor_flags_and_depart() {
    free_floor_decorations();
    floor_set_flags &= ~8;
    floor_set_flags &= ~16;
    depart_floor_population();
}

void setup_floor_decorations() {
    FloorMapSelection v;
    s32 r;
    arrive_floor_population();
    floor_decoration_rows = NULL;
    floor_set_flags &= ~8;
    floor_decoration_rows_b = NULL;
    floor_decoration_row_count = 0;
    floor_decoration_row_count_b = 0;
    floor_set_flags &= ~16;
    active_set_floor_area = get_current_floor_area();
    r = get_current_floor();
    active_set_floor = r;
    if (lookup_floor_map_selection(r, &v) != 0) {
        load_map_decoration_rows(v.area, v.terrain, v.entities);
        return;
    }
    active_set_floor_area = -1;
}

void reset_id_tables() {
    s32 i;
    s32 n = 0;
    if (quest_object_entries != 0) {
        memset(quest_object_entries, 0, SET_OBJECT_ROW_COUNT * sizeof(QuestObjectEntry));
        for (i = 0; i < SET_OBJECT_ROW_COUNT; i++) {
            s16 t = n + 256;
            n++;
            quest_object_entries[i].drop_id_base = t;
        }
    }
    if (enemy_state_records != 0) {
        memset(enemy_state_records, 0, ENEMY_STATE_RECORD_COUNT * sizeof(EnemyStateRecord));
        for (i = 0; i < ENEMY_STATE_RECORD_COUNT; i++) {
            s16 t = n + 256;
            n++;
            enemy_state_records[i].drop_id = t;
        }
    }
}

// inferred: clears the set object and enemy rows and frees every floor's enemy and object arrays; a lobby area reload callback
void clear_floor_population(void) {
    s32 n;
    s32 i;
    floor_set_flags = 0;
    if (object_set_row_buffer != NULL) {
        memset(object_set_row_buffer, 0, SET_OBJECT_ROW_COUNT * sizeof(FloorObjectSetRow));
        for (i = 0; i < SET_OBJECT_ROW_COUNT; i++) {
            object_set_row_buffer[i].type = -1;
        }
    }
    if (enemy_set_row_buffer != NULL) {
        memset(enemy_set_row_buffer, 0, SET_ENEMY_ROW_COUNT * sizeof(EnemySetRecord));
        for (i = 0; i < SET_ENEMY_ROW_COUNT; i++) {
            enemy_set_row_buffer[i].type = -1;
        }
    }
    memset(floor_object_set_counts, 0, sizeof(floor_object_set_counts));
    memset(floor_enemy_set_counts, 0, sizeof(floor_enemy_set_counts));
    memset(TLobby__data_80513D10, 0, sizeof(TLobby__data_80513D10));
    n = 0;
    if (quest_object_entries != 0) {
        memset(quest_object_entries, 0, SET_OBJECT_ROW_COUNT * sizeof(QuestObjectEntry));
        for (i = 0; i < SET_OBJECT_ROW_COUNT; i++) {
            quest_object_entries[i].drop_id_base = n++ + 256;
        }
    }
    if (enemy_state_records != 0) {
        memset(enemy_state_records, 0, ENEMY_STATE_RECORD_COUNT * sizeof(EnemyStateRecord));
        for (i = 0; i < ENEMY_STATE_RECORD_COUNT; i++) {
            enemy_state_records[i].drop_id = n++ + 256;
        }
    }
    object_condition_count = 0;
    enemy_condition_count = 0;
    floor_decoration_rows = 0;
    floor_decoration_rows_b = NULL;
    floor_decoration_row_count = 0;
    floor_decoration_row_count_b = 0;
    lbl_805D6100 = 0;
    for (s32 i = 17; i >= 0; i--) {
        if (floor_set_archives[i].enemies != NULL) {
            floor_set_archive_pool->free(floor_set_archives[i].enemies);
            floor_set_archives[i].enemies = NULL;
        }
    }
    for (s32 i = 17; i >= 0; i--) {
        if (floor_set_archives[i].objects != NULL) {
            floor_set_archive_pool->free(floor_set_archives[i].objects);
            floor_set_archives[i].objects = NULL;
        }
    }
    for (s32 i = 17; i >= 0; i--) {
        if (floor_enemy_group_table[i].enemy_rows != NULL) {
            floor_saved_row_heap->heap_free(floor_enemy_group_table[i].enemy_rows);
            floor_enemy_group_table[i].enemy_rows = NULL;
        }
    }
    for (s32 i = 17; i >= 0; i--) {
        if (floor_enemy_group_table[i].object_rows != NULL) {
            floor_saved_row_heap->heap_free(floor_enemy_group_table[i].object_rows);
            floor_enemy_group_table[i].object_rows = NULL;
        }
    }
    memset(floor_enemy_group_table, 0, sizeof(floor_enemy_group_table));
}

void depart_floor_population() {
    LobbyFloorRows *area = &floor_enemy_group_table[get_current_floor()];
    if (current_floor_object_set_rows != 0) {
        FloorObjectSetRow *s = current_floor_object_set_rows;
        FloorSavedSetRow *d = area->object_rows;
        s32 i;
        for (i = 0; i < area->object_count; i++, s++, d++) {
            if (s->placement.entity_id == d->id) {
                d->flags = s->flags;
            }
        }
    }
    if (current_floor_enemy_set_rows != 0) {
        EnemySetRecord *s = current_floor_enemy_set_rows;
        FloorSavedSetRow *d = area->enemy_rows;
        s32 i;
        for (i = 0; i < area->enemy_count; i++, s++, d++) {
            if (s->placement.id == d->id) {
                d->flags = s->flags;
            }
        }
    }
    if (current_floor_enemy_set_rows != 0) {
        safe_free(current_floor_enemy_set_rows);
        current_floor_enemy_set_rows = 0;
    }
    if (current_floor_object_set_rows != 0) {
        safe_free(current_floor_object_set_rows);
        current_floor_object_set_rows = 0;
    }
}

void free_item_drop_tables() {
    if (enemy_state_records != NULL) {
        safe_free(enemy_state_records);
        enemy_state_records = NULL;
    }
    if (quest_object_entries != NULL) {
        safe_free(quest_object_entries);
        quest_object_entries = NULL;
    }
    if (floor_saved_row_heap != NULL) {
        delete floor_saved_row_heap;
        floor_saved_row_heap = NULL;
    }
    if (floor_set_archive_pool != NULL) {
        delete floor_set_archive_pool;
        floor_set_archive_pool = NULL;
    }
    if (enemy_set_row_buffer != NULL) {
        safe_free(enemy_set_row_buffer);
        enemy_set_row_buffer = NULL;
    }
    if (object_set_row_buffer != NULL) {
        safe_free(object_set_row_buffer);
        object_set_row_buffer = NULL;
    }
}

void arrive_floor_population() {
    s32 index;
    LobbyFloorRows *floor;
    s32 bytes;
    FloorObjectSetRow *o;
    FloorSavedSetRow *r;
    s32 i;
    EnemySetRecord *e;
    FloorSavedSetRow *r2;
    s32 j;
    current_floor_object_set_rows = 0;
    current_floor_enemy_set_rows = 0;
    current_floor_object_set_count = 0;
    current_floor_enemy_set_count = 0;
    index = get_current_floor();
    floor = &floor_enemy_group_table[index];
    bytes = floor->object_count * sizeof(FloorObjectSetRow);
    if (bytes > 0) {
        bytes = (bytes + 0x1F) & ~0x1F;
        current_floor_object_set_rows = (FloorObjectSetRow *)alloc(bytes);
    }
    if (current_floor_object_set_rows != NULL) {
        floor_set_archive_pool->transfer(floor_set_archives[index].objects, current_floor_object_set_rows, bytes, 1);
        o = current_floor_object_set_rows;
        r = floor->object_rows;
        for (i = 0; i < floor->object_count; i++, o++, r++) {
            if (o->placement.entity_id == r->id) {
                o->flags = r->flags;
            }
        }
        floor->object_placement &= ~2U;
        current_floor_object_set_count = floor->object_count;
    }
    bytes = floor->enemy_count * sizeof(EnemySetRecord);
    if (bytes > 0) {
        bytes = (bytes + 0x1F) & ~0x1F;
        current_floor_enemy_set_rows = (EnemySetRecord *)alloc(bytes);
    }
    if (current_floor_enemy_set_rows != NULL) {
        floor_set_archive_pool->transfer(floor_set_archives[index].enemies, current_floor_enemy_set_rows, bytes, 1);
        e = current_floor_enemy_set_rows;
        r2 = floor->enemy_rows;
        for (j = 0; j < floor->enemy_count; j++, e++, r2++) {
            if (e->placement.id == r2->id) {
                e->flags = r2->flags;
            }
        }
        floor->enemy_placement &= ~4U;
        current_floor_enemy_set_count = floor->enemy_count;
    }
}

void init_item_drop_tables(void) {
    s32 i;
    s32 k;

    floor_set_flags = 0;
    object_set_row_buffer = 0;
    enemy_set_row_buffer = 0;
    floor_set_archive_pool = 0;
    floor_saved_row_heap = 0;
    floor_set_archive_pool = new AramPool(item_drop_memory_pool_ar_addr, item_drop_memory_pool_size, 0x40);
    for (i = 0; i < FLOOR_COUNT; i++) {
        floor_set_archives[i].objects = NULL;
        floor_set_archives[i].enemies = NULL;
    }
    floor_saved_row_heap = new THeap(0xA000, 0x20);
    memset(floor_enemy_group_table, 0, sizeof(floor_enemy_group_table));
    memset(floor_object_set_counts, 0, sizeof(floor_object_set_counts));
    memset(floor_enemy_set_counts, 0, sizeof(floor_enemy_set_counts));
    memset(TLobby__data_80513D10, 0, sizeof(TLobby__data_80513D10));
    quest_object_entries = (QuestObjectEntry *)alloc_zeroed_array(SET_OBJECT_ROW_COUNT, sizeof(QuestObjectEntry));
    enemy_state_records = (EnemyStateRecord *)alloc_zeroed_array(ENEMY_STATE_RECORD_COUNT, sizeof(EnemyStateRecord));
    k = 0;
    for (i = 0; i < SET_OBJECT_ROW_COUNT; i++) {
        quest_object_entries[i].drop_id_base = k++ + 256;
    }
    for (i = 0; i < ENEMY_STATE_RECORD_COUNT; i++) {
        enemy_state_records[i].drop_id = k++ + 256;
    }
    object_condition_count = 0;
    enemy_condition_count = 0;
    floor_decoration_rows = 0;
    floor_decoration_rows_b = NULL;
    floor_decoration_row_count = 0;
    floor_decoration_row_count_b = 0;
    lbl_805D6100 = 0;
}

void free_item_drop_memory_pool() {}

void alloc_item_drop_memory_pool() {
    item_drop_memory_pool_size = 0x100000;
    item_drop_memory_pool_ar_addr = ARAlloc(0x100000);
}

EnemySetRecord *get_loaded_enemy_set_rows() {
    return current_floor_enemy_set_rows;
}

FloorObjectSetRow *get_loaded_object_set_rows() {
    return current_floor_object_set_rows;
}

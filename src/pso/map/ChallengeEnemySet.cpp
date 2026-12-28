#define TOBJECT_OUT_OF_LINE_HELPERS
#include <stddef.h>
#include "pso/map/FloorPopulation.h"

#include "types.h"
#include "pso/map/MapSetData.h"
#include "pso/map/MapSetDataInline.h"
#include "pso/enemy/EnemyFactoryTables.h"
#include "pso/system/memory.h"
#include "pso/network/TLobby.h"
#include "pso/map/AreaEventSet.h"
#include "pso/map/TSetManager.h"
#include "pso/system/byteswap.h"
#include "pso/item/drop/TItemDrop.h"
#include "pso/system/SubtractiveRng.h"
#include "pso/system/EventShuffleTable.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/map/FloorWaveEvents.h"
#include <stdlib.h>
#include "pso/map/TSetEvtDestroy.h"
#include "pso/system/GameModeQueries.h"
#include <string.h>
#include <dolphin/ar.h>

struct DestroyEventShuffleTableEntry;

SubtractiveRng *item_drop_rng;
EventShuffleTable *challenge_event_shuffle;
u8 *challenge_event_source;
u8 *destroy_event_data;
u8 *item_data_table_buffer;
u8 *challenge_enemy_buffer;
DestroyEventShuffleTableEntry *destroy_event_entries;
SetDestroyEventRecord *challenge_event_buffer;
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

u32 item_drop_server_seed;

EventShuffleTable *destroy_event_shuffle_table(EventShuffleTable *table, s16 delete_storage);
void lookup_item_data_record(EnemySetRecord *out, s32 key);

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

void free_challenge_event_shuffle() {
    destroy_event_shuffle_table(challenge_event_shuffle, 1);
    challenge_event_shuffle = NULL;
    delete item_drop_rng;
    item_drop_rng = 0;
}

void init_challenge_enemy_set_buffers(int id, QuestChunkHeader *chunks) {
    QuestChunkHeader *items;

    challenge_event_source = (u8 *)find_header_by_id(chunks, id);
    destroy_event_data = (u8 *)find_chunk_by_id(chunks, id);
    items = find_type5_header(chunks, id);
    item_data_table_buffer = (u8 *)items;
    if (challenge_event_source == NULL) {
        return;
    }
    if (destroy_event_data == NULL) {
        return;
    }
    if (items == NULL) {
        return;
    }
    challenge_enemy_buffer = static_cast<u8 *>(alloc(ChallengeEnemyBufferSize));
    challenge_event_buffer = static_cast<SetDestroyEventRecord *>(alloc(ChallengeEventBufferSize));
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
        event = *nextEvent;
        event.swap_endian();
        waves = item_drop_rng_at_least(1, event.maxWaves + 1);
        wave = event.wave;
        id = event.id;
        while (waves-- > 0) {
            enemies = item_drop_rng_at_least(event.minEnemies, event.maxEnemies + 1);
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
                challenge_event_buffer[challenge_event_count].create_type = event.eventType;
                challenge_event_buffer[challenge_event_count].room = event.room;
                challenge_event_buffer[challenge_event_count].wave = wave;
                challenge_event_buffer[challenge_event_count].delay_ticks =
                    item_drop_rng_at_least(event.minDelay, event.maxDelay + 1);
                challenge_event_buffer[challenge_event_count].action_offset = commandSize + challenge_action_size;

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
        event = *nextEvent;
        event.swap_endian();
        challenge_event_buffer[challenge_event_count].id = id;
        challenge_event_buffer[challenge_event_count].flags = event.flags;
        challenge_event_buffer[challenge_event_count].create_type = event.eventType;
        challenge_event_buffer[challenge_event_count].room = event.room;
        challenge_event_buffer[challenge_event_count].wave = wave;
        challenge_event_buffer[challenge_event_count].delay_ticks =
            item_drop_rng_at_least(event.minDelay, event.maxDelay + 1);
        ++nextEvent;
        challenge_event_buffer[challenge_event_count].action_offset = event.commandOffset;
        ++challenge_event_count;
    }

    if (enemyCount > 0) {
        area = get_floor_area(floor);
        reserve_enemy_set_actor_ids((EnemySetRecord *)challenge_enemy_buffer, enemyCount, area);
        init_floor_enemy_count(floor, (EnemySetRecord *)challenge_enemy_buffer, enemyCount * sizeof(EnemySetRecord));
    }

    if (challenge_event_count > 0) {
        addedSize = (challenge_action_size + 3) & ~3;
        output = alloc_floor_event_set(floor, sizeof(ChallengeEventHeader) +
                                                  challenge_event_count * sizeof(SetDestroyEventRecord) + commandSize +
                                                  addedSize);
        if (output != NULL) {
            // The original copies all 16 bytes and leaves the format word unwritten.
            ChallengeEventHeader header;
            header.eventOffset = sizeof(ChallengeEventHeader);
            header.eventCount = challenge_event_count;
            header.commandOffset = challenge_event_count * sizeof(SetDestroyEventRecord) + sizeof(ChallengeEventHeader);
            move_data(output, &header, sizeof(header));
            if (challenge_event_count > 0) {
                output += sizeof(header);
                move_data(output, challenge_event_buffer, challenge_event_count * sizeof(SetDestroyEventRecord));
            }
            if (static_cast<s32>(commandSize) > 0) {
                output += challenge_event_count * sizeof(SetDestroyEventRecord);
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

// A random value in [0, max) from the item drop RNG, raised to at least min.
u32 item_drop_rng_at_least(u32 min, u32 max) {
    u32 value;

    value = item_drop_rng_below(item_drop_rng, max);
    if (value < min) {
        value = min;
    }
    return value;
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
        out->placement.variant = r.variant;
        out->placement.state = r.state;
        out->placement.child_count = item_drop_rng_at_least(r.child_count_min, r.child_count_max + 1);
    }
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
        t = records[mid];
        bswap_item_data_record(&t);
        if (t.key < key) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    e = &records[lo];
    t = *e;
    bswap_item_data_record(&t);
    if (t.key == key) {
        return e;
    }
    return NULL;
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

void select_event_shuffle_table(s16 id) {
    EventShuffleTableIndexEntry e;
    EventShuffleTableHeader hdr = *(EventShuffleTableHeader *)destroy_event_data;
    EventShuffleTableIndexEntry *table;
    s32 lo;
    s32 hi;
    s32 mid;

    hdr.bswap();
    table = (EventShuffleTableIndexEntry *)(destroy_event_data + hdr.table);
    lo = 0;
    hi = hdr.count - 1;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        e = table[mid];
        bswap_event_table_entry(&e);
        if (e.id < id) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    e = table[lo];
    bswap_event_table_entry(&e);
    if (e.id == id) {
        destroy_event_entries = (DestroyEventShuffleTableEntry *)((uaddr)destroy_event_data + hdr.data + e.offset);
        init_event_shuffle_table(challenge_event_shuffle, e.count);
    }
}

void ChallengeEventCommand::append() const {
    if (challenge_action_buffer != NULL) {
        move_data(challenge_action_buffer + challenge_action_size, &opcode, 1);
        challenge_action_size += 1;
    }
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

EventShuffleTable *construct_event_shuffle_table(EventShuffleTable *table, s32 capacity) {
    table->rngState = new SubtractiveRng;
    table->entries = new s32[capacity];
    table->cursor = 0;
    table->count = capacity;
    table->capacity = capacity;
    return table;
}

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

void init_event_shuffle_table(EventShuffleTable *event_shuffle_table, s32 count) {
    s32 off;
    s32 i = 0;
    event_shuffle_table->cursor = off = 0;
    event_shuffle_table->count = count;
    while (i < event_shuffle_table->count) {
        *(s32 *)((u8 *)event_shuffle_table->entries + off) = i;
        i++;
        off += 4;
    }
    shuffle_event_entries(event_shuffle_table);
    shuffle_event_entries(event_shuffle_table);
    shuffle_event_entries(event_shuffle_table);
    shuffle_event_entries(event_shuffle_table);
}

void shuffle_event_entries(EventShuffleTable *event_shuffle_table) {
    EventShuffleTable *s = event_shuffle_table;
    s32 i = 0;
    for (; i < s->count; i++) {
        s32 k = item_drop_rng_below(s->rngState, s->count);
        s32 t = s->entries[i];
        s->entries[i] = s->entries[k];
        s->entries[k] = t;
    }
}

s32 next_event_shuffle_entry(EventShuffleTable *s) {
    if (s->count < s->cursor)
        return 0;
    return s->entries[s->cursor++];
}

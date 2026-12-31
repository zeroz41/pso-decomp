/* The network stack's OS layer, first file (a C library, built with GC/1.2.5n): the alarm, mutex and message-queue
 * slot tables over the Dolphin OS, their setup and teardown, the time helpers. The thread helpers, sleeping on an
 * alarm, the string helpers and the IPv6CP option helpers are the next file, NetworkThreadRuntime.c. */
#include "types.h"
#include <avetcp/NetConfig.h>
#include <avetcp/Ppp.h>
#include <avetcp/NetStack.h>
#include <avetcp/PppChap.h>
#include <string.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/os/OSInterrupt.h>
#include <avetcp/NetworkRuntime.h>
#include <avetcp/NetworkRuntimeSlots.h>
#include <avetcp/NetworkPacketPool.h>
#include <avetcp/ModemSession.h>
#include <avetcp/NetPppoe.h>
#include <avetcp/PppApi.h>
#include "ArrayCount.h"

NetworkAlarmSlot lobby_alarm_slot_table[64];
NetworkMutexSlot network_mutex_slot_table[8];
NetworkMessageQueueSlot network_message_queue_slot_table[2];

s32 AT_TerminateRTOS(void) {
    s32 i;
    s32 lvl = OSDisableInterrupts();
    NetworkAlarmSlot *s;
    for (i = 0; i < ARRAY_COUNT(lobby_alarm_slot_table); i++) {
        s = &lobby_alarm_slot_table[i];
        if (s->active != 0) {
            OSCancelAlarm(&s->alarm);
            OSSendMessage(&s->queue, NULL, 0);
        }
    }
    OSRestoreInterrupts(lvl);
    pppoe_term_rtos();
    cancel_alarm_a();
    term_buffer_pool();
    return 0;
}

s16 AT_InitializeRTOS(void)
{
  s32 i;
  NetworkThreadSlot *slot;
  NetworkAlarmSlot *alarm;
  if ((lobby_thread_pool_base == 0) || (lobby_buffer_slots == 0))
  {
    return -1;
  }
  for (i = 0; i < lobby_thread_pool_count; i++)
  {
    lobby_thread_pool_base[i].active = 0;
    slot = &lobby_thread_pool_base[i];
    slot->key = &slot->thread;
  }

  for (i = 0; i < ARRAY_COUNT(lobby_alarm_slot_table); i++)
  {
    alarm = &lobby_alarm_slot_table[i];
    alarm->active = 0;
    OSInitMessageQueue(&alarm->queue, &alarm->message, 1);
  }

  for (i = 0; i < ARRAY_COUNT(network_mutex_slot_table); i++)
  {
    network_mutex_slot_table[i].active = 0;
    network_mutex_slot_table[i].handle = &network_mutex_slot_table[i].mutex;
  }
  for (i = 0; i < ARRAY_COUNT(network_message_queue_slot_table); i++)
  {
    network_message_queue_slot_table[i].active = 0;
    network_message_queue_slot_table[i].handle = &network_message_queue_slot_table[i].queue;
  }
  for (i = 0; i < lobby_buffer_slot_count; i++)
  {
    lobby_buffer_slots[i].active = 0;
  }

  if (init_buffer_pool() < 0)
  {
    return -1;
  }
  if (initialize_network_packet_pool() < 0)
  {
    return -1;
  }
  if (pppoe_init_rtos(0) < 0)
  {
    return -1;
  }
  return 0;
}

void get_time_seconds(s32 *out) {
    s64 t = OSGetTime();
    *out = (s32)OSTicksToSeconds(t);
}

void get_time_ms(s32 *out) {
    s64 t = OSGetTime();
    *out = (s32)OSTicksToMilliseconds(t);
}

void NetStoreTick(s32 *tick) {
    *tick = OSGetTick();
}

void NetReceiveMessage(NetQueueHandle handle, void* destination, s32 size) {
    s32 slotIndex;
    OSMessage message;
    s32 index;
    for (index = 0; index < 2; index++) {
        slotIndex = index;
        if (handle == network_message_queue_slot_table[slotIndex].handle) break;
    }
    if (index < 2) {
        NetworkMessageSlot* slot;
        OSReceiveMessage(&network_message_queue_slot_table[index].queue, &message, OS_MESSAGE_BLOCK);
        slot = (NetworkMessageSlot*)message;
        NetMemcpy(destination, slot->data, size);
        slot->active = 0;
    }
}

void send_message_queue(NetQueueHandle handle, void *source, s32 size)
{
  s32 index;
  s32 i;
  for (index = 0; index < 2; index++)
  {
    if (handle == network_message_queue_slot_table[index].handle)
    {
      break;
    }
  }

  if (index < 2)
  {
    for (i = 0; i < 32; i++)
    {
      if (network_message_queue_slot_table[index].messages[i].active == 0)
      {
        break;
      }
    }

    if (i < 32)
    {
      network_message_queue_slot_table[index].messages[i].active = 1;
      NetMemcpy(network_message_queue_slot_table[index].messages[i].data, source, size);
      OSSendMessage(&network_message_queue_slot_table[index].queue, &network_message_queue_slot_table[index].messages[i], 0);
    }
  }
}

void clear_slot_for_handle(NetQueueHandle handle) {
    s32 index;
    for (index = 0; index < 2; index++) {
        if (handle == network_message_queue_slot_table[index].handle) break;
    }
    if (index < 2) {
        network_message_queue_slot_table[index].active = 0;
    }
}

s16 create_message_queue(NetQueueHandle *out) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(network_message_queue_slot_table); i++) {
        if (network_message_queue_slot_table[i].active == 0) break;
    }
    if (i >= 2) {
        return -1;
    }
    OSInitMessageQueue(&network_message_queue_slot_table[i].queue, network_message_queue_slot_table[i].pending, 32);
    network_message_queue_slot_table[i].active = 1;
    *out = network_message_queue_slot_table[i].handle;
    return 0;
}

void unlock_mutex(NetMutexHandle mutex) {
    OSUnlockMutex(mutex);
}

void lock_mutex(NetMutexHandle mutex) {
    OSLockMutex(mutex);
}

void NetReleaseMutex(NetMutexHandle handle) {
    s32 index;
    for (index = 0; index < ARRAY_COUNT(network_mutex_slot_table); index++) {
        if (handle == network_mutex_slot_table[index].handle) break;
    }
    if (index < ARRAY_COUNT(network_mutex_slot_table)) network_mutex_slot_table[index].active = 0;
}

s16 create_mutex(NetMutexHandle *out) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(network_mutex_slot_table); i++) {
        if (network_mutex_slot_table[i].active == 0) break;
    }
    if (i >= ARRAY_COUNT(network_mutex_slot_table)) {
        return -1;
    }
    OSInitMutex(&network_mutex_slot_table[i].mutex);
    network_mutex_slot_table[i].active = 1;
    *out = network_mutex_slot_table[i].handle;
    return 0;
}

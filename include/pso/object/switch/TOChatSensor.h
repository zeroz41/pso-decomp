#ifndef PSO_OBJECT_SWITCH_TOCHATSENSOR_H
#define PSO_OBJECT_SWITCH_TOCHATSENSOR_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

// TOChatSensor::kind values: what it does when its phrase is said.
enum TOChatSensor_kind {
    CHAT_SENSOR_KIND_SCRIPT = 0,
    CHAT_SENSOR_KIND_SWITCH = 1,
    CHAT_SENSOR_KIND_COUNT = 2,
};

// TOChatSensor::match_mode values.
enum TOChatSensor_match_mode {
    CHAT_SENSOR_MATCH_TRIGGER_TEXT = 0,
    CHAT_SENSOR_MATCH_ANY_MESSAGE = 1,
    CHAT_SENSOR_MATCH_MODE_COUNT = 2,
};

enum TOChatSensor_state {
    CHAT_SENSOR_STATE_LISTENING = 0,
    CHAT_SENSOR_STATE_SCRIPT_RUNNING = 1,
};

struct TOChatSensor : public TObjBase {
    TOChatSensor(TObject *parent, ObjectSetData *set_data);
    virtual ~TOChatSensor();
    u32 kind; // rotation_x: a TOChatSensor_kind

    union {
        s32 script_label; // CHAT_SENSOR_KIND_SCRIPT: set_params[0], the quest label its script thread runs
        u16 switch_id;    // CHAT_SENSOR_KIND_SWITCH: set_params[0], the floor switch it sets (0xFFFF when over 0x100)
    };

    u32 match_mode;         // rotation_y: a TOChatSensor_match_mode
    f32 range_squared;      // scale.x squared: how near the local player must stand
    s32 player_inside;      // 1 while the local player is in range
    char trigger_text[32];  // the phrase (ChatSensor.prs text, first line)
    TObject *script_thread; // the quest script thread it started
    s32 state;              // a TOChatSensor_state
    s32 text_index;         // set_params[1]: which ChatSensor.prs text (1-based), 0 none
    static void dispatch_chat_message_to_children(char *message);
    static void destroy_global();
    void check_player_proximity();
    void set_trigger_text(const char *trigger_text);
    void handle_chat_message(char *message);
    void init_params();
    virtual void render();
    virtual void run_task();
    static void *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TOChatSensor_size, sizeof(TOChatSensor) == 0xD0);

void chat_sensor_on_floor_free(void);
void chat_sensor_on_floor_load(void);

void load_chat_sensor();

// ChatSensor.prs: how many trigger texts there are and the texts (a sensor's text_index picks one, from 1).
struct ChatSensorTable {
    s32 count;
    char **texts;
};

#endif

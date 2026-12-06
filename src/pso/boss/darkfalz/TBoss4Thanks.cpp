#include "pso/system/BmlAccessors.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/system/BmlResource.h"
#include "types.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/quest/QuestStoryFlags.h"
#include <ginja/MatrixStack.h>
#include <ginja/GinjaDrawUtil.h>
#include "pso/boss/darkfalz/TBoss4Thanks.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/darkfalz/TBoss4Uro.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/boss/darkfalz/DarkFalzUtil.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/item/TItem.h"
#include "pso/item/armor/TItemProShield.h"
#include "pso/object/switch/TOSwitchItem.h"
#include <ginja/MatrixStack.h>
#include "pso/ui/TLevelSelect.h"
#include "pso/object/base/TObjBase.h"
#include "pso/system/task/TMainTask.h"
#include "ArrayCount.h"
#include "pso/system/Difficulty.h"

const char *TBoss4Thanks::class_name = "TBoss4Thanks";
extern "C" {
// Position of the emitters and of the proximity check (x, y, z).
__declspec(section ".rodata") Vec boss4_thanks_position = { -9860.0f, 29.0f, -238.9f };
// Equipment any_player_has_listed_item() (text_8035C9E8, this TU's code) looks for: {type, group, index}.
extern const u8 boss4_thanks_listed_item_table[3][3] = { { 0x00, 0x9D, 0x00 },
                                                         { 0x00, 0x9E, 0x00 },
                                                         { 0x00, 0x9F, 0x00 } };
extern const Boss4ThanksEmitter boss4_thanks_emitter_table[4] = {
    { 141, 0, 50 },
    { 167, 30, 110 },
    { 509, 50, 90 },
    { 450, 70, 120 },
};
}

s32 any_player_has_listed_item(void) {
    s32 n = TLobby::get_game_mode();
    s32 i;
    for (i = 0; i < n; i++) {
        TObjPlayer *pl = TObjPlayer::get_player_data(i);
        if (pl != NULL && is_player_in_boss_area(pl->get_entity_id())) {
            s32 j;
            for (j = 0; j < ARRAY_COUNT(boss4_thanks_listed_item_table); j++) {
                const u8 *e = boss4_thanks_listed_item_table[j];
                s32 k;
                for (k = 0; k < EQUIP_SLOT_COUNT; k++) {
                    TItem *it = pl->get_equipped_item(k);
                    if (it != NULL && e[0] == it->get_item_type() && e[1] == it->get_item_group() &&
                        e[2] == it->get_item_index()) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 TBoss4Thanks::check_ready() {
    if (((s32)game_difficulty_selection == DIFFICULTY_NORMAL) ||
        ((get_main_phase() == MAIN_PHASE_OFFLINE_GAME) && !is_split_screen()) || !any_player_has_listed_item()) {
        return 0;
    }
    TBoss4Thanks::dispatch_main_phase();
    return 1;
}

s32 is_boss4_door_open(void) {
    return TBoss4Thanks::is_door_open();
}

s32 TBoss4Thanks::is_door_open_and_ready() {
    if (is_door_open() && !was_thanks_shown()) {
        return 1;
    }
    return 0;
}

void *TBoss4Thanks::create() {
    void *o = new TBoss4Thanks(tl_02);
    return o;
}

TBoss4Thanks::TBoss4Thanks(TObject *parent) : TObject(parent) {
    BmlResource *archive;
    m_name = TBoss4Thanks::class_name;
    archive = TBoss4DarkFalz::get_dat_resource();
    this->model = get_bml_model(archive, 1);
    this->texture_list = get_bml_texlist(archive, 1);
    motions[0] = get_bml_motion(archive, 70);
    motions[1] = get_bml_motion(archive, 71);
    clear_particle_emitters();
    this->state = BOSS4_THANKS_STATE_WAIT_PLAYER;
    this->next_motion = 0;
    this->current_motion = 0;
    this->motion_frame = 0.0f;
    this->fade_amount = 0.99f;
    this->fade_frame = 0;
}

TBoss4Thanks::~TBoss4Thanks() {
    TBoss4Thanks::mark_thanks_shown();
    destroy_effects();
}

void TBoss4Thanks::run_task() {
    f32 len;
    s32 *next_motion_ref;
    switch (state) {
    case BOSS4_THANKS_STATE_WAIT_PLAYER:
        mark_done();
        break;
    case BOSS4_THANKS_STATE_WAIT_MOTION:
        advance_thanks_state();
        break;
    case BOSS4_THANKS_STATE_FADE_OUT:
        update_fade_out();
        break;
    }
    motion_frame += 0.6f;
    len = ((f32)motions[current_motion]->nbFrame) - 1.0f;
    if (motion_frame >= len) {
        motion_frame -= len;
        if ((*(next_motion_ref = &next_motion)) != current_motion) {
            current_motion = *next_motion_ref;
        }
    }
}

void TBoss4Thanks::mark_done() {
    if (is_player_nearby() != 0) {
        this->next_motion = 1;
        this->state = BOSS4_THANKS_STATE_WAIT_MOTION;
    }
}

void TBoss4Thanks::advance_thanks_state() {
    if ((s32)this->current_motion == 1) {
        this->next_motion = 0;
        this->state = BOSS4_THANKS_STATE_FADE_OUT;
    }
}

void TBoss4Thanks::update_fade_out() {
    s32 frame;

    if ((s32)this->current_motion != 1) {
        if ((s32)this->fade_frame == 0) {
            play_sound_effect(0x40033231, 0, 0, 0);
        }
        update_particle_emitters();
        this->fade_amount = (f32)(0.99f * (1.0f - ((f32)this->fade_frame / 120.0f)));
        frame = this->fade_frame;
        if (frame == 120) {
            play_sound_effect(0x40033232, 0, 0, 0);
            queue_destruction();
            return;
        }
        this->fade_frame = (frame + 1);
    }
}

void TBoss4Thanks::render() {
    f32 fade;
    int hidden;
    fade = fade_amount;
    hidden = 0.0f == fade;
    if (hidden) {
        return;
    }
    {
        begin_alpha_blend(fade);
        push_matrix();
        set_motion_packed_rotation();
        post_translate_matrix(&boss4_thanks_position.x);
        set_texture_list(texture_list);
        draw_model_motion(model, motions[current_motion], motion_frame);
        clear_motion_packed_rotation();
        pop_matrix();
        end_alpha_blend();
    }
}

extern "C" {

int TBoss4Thanks::is_player_nearby() {
    s32 n;
    s32 i;
    f32 lim;
    TObjPlayer *p;
    n = TLobby::get_game_mode();
    lim = 30.0f;
    for (i = 0; i < n; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p != NULL && is_player_in_boss_area(p->get_entity_id()) &&
            xyz_distance(&p->position, &boss4_thanks_position) <= lim) {
            return 1;
        }
    }
    return 0;
}

void TBoss4Thanks::clear_particle_emitters() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(particle_emitters); i++) {
        particle_emitters[i] = NULL;
    }
}

void TBoss4Thanks::destroy_effects() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(particle_emitters); i++) {
        if (particle_emitters[i] != NULL) {
            TParticleCtrl::release(particle_emitters[i]);
            particle_emitters[i] = NULL;
        }
    }
}

void TBoss4Thanks::update_particle_emitters() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(boss4_thanks_emitter_table); i++) {
        const Boss4ThanksEmitter *e = &boss4_thanks_emitter_table[i];
        if (this->fade_frame >= e->first_frame && this->fade_frame <= e->last_frame) {
            if (particle_emitters[i] == NULL) {
                particle_emitters[i] = create_particle_emitter(&boss4_thanks_position, e->id);
                if (particle_emitters[i] != NULL) {
                    particle_emitters[i]->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
                }
            }
        } else {
            if (particle_emitters[i] != NULL) {
                TParticleCtrl::release(particle_emitters[i]);
                particle_emitters[i] = NULL;
            }
        }
    }
}

void TBoss4Thanks::dispatch_main_phase() {
    set_story_flag_or_send_quest_flag(STORY_FLAG_DARK_FALZ_THANKS_READY);
}

void TBoss4Thanks::mark_thanks_shown() {
    set_story_flag_or_send_quest_flag(STORY_FLAG_DARK_FALZ_THANKS_SHOWN);
}

s32 TBoss4Thanks::is_door_open() {
    return get_story_flag(STORY_FLAG_DARK_FALZ_THANKS_READY) != 0;
}

s32 TBoss4Thanks::was_thanks_shown() {
    return get_story_flag(STORY_FLAG_DARK_FALZ_THANKS_SHOWN) != 0;
}
}

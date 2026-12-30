#include "f4_common.h"
#include "BSSoundHandle.h"
#include "types/DialogueItem.h"
#include "types/DialogueResponse.h"
#include "TESObjectREFR.h"
typedef uint64_t vfunc_t(...);

enum ACTOR_SOUND_HANDLE {};
class AIProcess;
class Actor;
namespace DialogueMenuUtils { void HideButtons(); }
class AIProcess {
public:
    bool StopCurrentIdle(::Actor &, bool, bool);
    ::DialogueItem * GetGreetingInfo();
    void ClearLipAnim(::Actor *);
    ::BSSoundHandle const & GetSoundHandle(::ACTOR_SOUND_HANDLE) const;
};
class Actor {
public:
    virtual void FadeCurrentDialogue();
};

extern int iAIVoicefileFadeOut_uValue_str;
extern int64_t BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern uint8_t * TESObjectREFR_pPlayerRefr;
extern int64_t pPlayer_2;

int64_t BSAudioManager_QInstance();

inline bool bit_5(uint32_t f) { return (f >> 5) & 1; }

// src: PC_PDB_2019 0x140da9400
void Actor::FadeCurrentDialogue()
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    uint8_t *v2;
    int64_t v3;
    uint8_t *this_00;
    uint64_t handle;

    v2 = ((uint8_t *)&(((::AIProcess *)(*(uint8_t **)(self + 0x300)))->GetSoundHandle((::ACTOR_SOUND_HANDLE)(0))));
    handle = *(uint64_t *)v2;
    v1 = ((::BSSoundHandle *)((uint8_t *)&handle))->IsPlaying();
    if (((v1) || (v1 = ((::BSSoundHandle *)((uint8_t *)&handle))->IsPaused(), v1)) || (v3 = BSAudioManager_QInstance(), bit_5(*(uint32_t *)(v3 + 0x20c)))) {
        this_00 = ((uint8_t *)(((::AIProcess *)(*(uint8_t **)(self + 0x300)))->GetGreetingInfo()));
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->StopCurrentIdle(*(::Actor *)(self), false, false);
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearLipAnim((::Actor *)(self));
        ((::BSSoundHandle *)((uint8_t *)&handle))->FadeOutAndRelease((uint16_t)iAIVoicefileFadeOut_uValue_str);
        if ((float)iAIVoicefileFadeOut_uValue_str * 0.001f < *(float *)(self + 0x38c)) {
            *(float *)(self + 0x38c) = (float)iAIVoicefileFadeOut_uValue_str * 0.001f;
        }
        *(uint32_t *)(self + 0x440) = *(uint32_t *)(self + 0x440) | 0x80;
        if ((this_00 != (uint8_t *)0x0) && (v1 = ((::DialogueItem *)(this_00))->QOnLastResponse(), v1)) {
            ((::DialogueItem *)(this_00))->SetCurrentResponse((::DialogueResponse *)((uint8_t *)0x0));
            v3 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x2e0)))(self);
            if (self == TESObjectREFR_pPlayerRefr) {
                if (v3 != 0) {
                    *(uint32_t *)(v3 + 0xb8) = *(uint32_t *)(v3 + 0xb8) & 0xfffffbff;
                }
                if (*(char *)(BSTSingletonSDMBase_pinstanceS_MenuTopicManager + 0x55) != '\0') {
                    ::DialogueMenuUtils::HideButtons();
                    ((::TESObjectREFR *)(self))->SetSceneDialogueActionsComplete();
                    return;
                }
            }
            else {
                if (v3 != 0) {
                    *(uint32_t *)(v3 + 0xb8) = *(uint32_t *)(v3 + 0xb8) & 0xfffffbff;
                }
                *(uint8_t *)(pPlayer_2 + 0xe00) = *(uint8_t *)(pPlayer_2 + 0xe00) & 0xdf;
                *(uint8_t *)(BSTSingletonSDMBase_pinstanceS_MenuTopicManager + 0x53) = 1;
            }
            ((::TESObjectREFR *)(self))->SetSceneDialogueActionsComplete();
        }
    }
    return;
}

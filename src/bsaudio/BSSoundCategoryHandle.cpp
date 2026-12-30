// Functions of bsaudio/BSSoundCategoryHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "enums/SOUND_MSG.h"

// @f4 0x141aee0e0  bsaudio/BSSoundCategoryHandle.cpp:22
void* BSSoundCategoryHandle_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x141aee0f0  bsaudio/BSSoundCategoryHandle.cpp:31
namespace ns_BSSoundCategoryHandle_Pause {
struct AudioManager;
struct PlayingSound;

enum SoundAction
{
    ResumeSound = 1,
    PauseSound = 4
};

AudioManager* BSAudioManager_QInstance();
void BSAudioManager_CategoryFade(AudioManager* manager, PlayingSound* sound, SoundAction action,
                   uint16_t timeout, uint16_t transitionTime);

inline void ChangePlayback(PlayingSound* sound, SoundAction action,
                           uint16_t timeout, uint16_t transitionTime)
{
    BSAudioManager_CategoryFade(BSAudioManager_QInstance(), sound, action, timeout, transitionTime);
}

struct BSSoundCategoryHandle
{
    PlayingSound* pCategory;

    void BSSoundCategoryHandle_Pause(bool resume, uint16_t transitionTime);
};

void BSSoundCategoryHandle::BSSoundCategoryHandle_Pause(bool abExclusive, uint16_t ausFadeOverMS)
{
    PlayingSound* playing = pCategory;
    if (playing)
        ChangePlayback(playing, abExclusive ? ResumeSound : PauseSound, 4000, ausFadeOverMS);
}
}   // namespace ns_BSSoundCategoryHandle_Pause

// @f4 0x141aee160  bsaudio/BSSoundCategoryHandle.cpp:47
namespace ns_BSSoundCategoryHandle_Unpause {
struct Holder {
    void* obj;
};

extern void* BSAudioManager_QInstance();
extern void BSAudioManager_CategoryFade(void* mgr, void* obj, uint32_t flag, uint16_t zero, uint16_t val);

void send_holder_14(Holder* h, bool abExclusive, uint16_t ausFadeOverMS) {
    void* obj = h->obj;
    if (obj) {
        uint32_t flag = abExclusive ? 1 : 4;
        BSAudioManager_CategoryFade(BSAudioManager_QInstance(), obj, flag, 0, ausFadeOverMS);
    }
}
}   // namespace ns_BSSoundCategoryHandle_Unpause

// @f4 0x141aee1d0  bsaudio/BSSoundCategoryHandle.cpp:63
namespace ns_BSSoundCategoryHandle_Mute {
struct SoundManager;
struct SoundSource;
SoundManager* BSAudioManager_QInstance();
void BSAudioManager_CategoryFade(SoundManager* manager, SoundSource* source, uint32_t priority, uint16_t fadeTime, uint16_t flags);

struct BSSoundCategoryHandle {
    void BSSoundCategoryHandle_Mute(bool important, uint16_t flags);

    SoundSource* pCategory;
};

// Queues the source with a priority depending on importance.
void BSSoundCategoryHandle::BSSoundCategoryHandle_Mute(bool abExclusive, uint16_t ausFadeOverMS) {
    SoundSource* current = pCategory;
    if (current) {
        uint32_t priority = abExclusive ? 2 : 5;
        uint16_t fadeTime = 4000;
        BSAudioManager_CategoryFade(BSAudioManager_QInstance(), current, priority, fadeTime, ausFadeOverMS);
    }
}
}   // namespace ns_BSSoundCategoryHandle_Mute

// @f4 0x141aee240  bsaudio/BSSoundCategoryHandle.cpp:78
namespace ns_BSSoundCategoryHandle_Unmute {
struct Holder {
    void* obj;
};

extern void* BSAudioManager_QInstance();
extern void BSAudioManager_CategoryFade(void* mgr, void* obj, uint32_t flag, uint16_t zero, uint16_t val);

void send_holder(Holder* h, bool abExclusive, uint16_t ausFadeOverMS) {
    void* obj = h->obj;
    if (obj) {
        uint32_t flag = abExclusive ? 2 : 5;
        BSAudioManager_CategoryFade(BSAudioManager_QInstance(), obj, flag, 0, ausFadeOverMS);
    }
}
}   // namespace ns_BSSoundCategoryHandle_Unmute

// @f4 0x141aee2b0  bsaudio/BSSoundCategoryHandle.cpp:94
namespace ns_BSSoundCategoryHandle_FadeTo {
// BSSoundCategoryHandle_FadeTo: asks the global manager to apply the held object with mode 0 (when a_flag is
// set) or 3, passing the two 16-bit parameters.

struct ManagedObject;

struct ObjectManager
{
    void BSAudioManager_CategoryFade(ManagedObject* a_object, unsigned int a_mode, unsigned short a_param1,
                       unsigned short a_param2);
};

ObjectManager* BSAudioManager_QInstance();

struct BSSoundCategoryHandle
{
    void BSSoundCategoryHandle_FadeTo(bool a_flag, unsigned short a_param1, unsigned short a_param2);

    ManagedObject* pCategory;
};

void BSSoundCategoryHandle::BSSoundCategoryHandle_FadeTo(bool abExclusive, unsigned short ausAttenuationLevel, unsigned short ausFadeOverMS)
{
    ManagedObject* held = pCategory;
    if (held) {
        unsigned int mode = abExclusive ? 0 : 3;
        BSAudioManager_QInstance()->BSAudioManager_CategoryFade(held, mode, ausAttenuationLevel, ausFadeOverMS);
    }
}
}   // namespace ns_BSSoundCategoryHandle_FadeTo

// @f4 0x141aee320  bsaudio/BSSoundCategoryHandle.cpp:108
namespace ns_BSSoundCategoryHandle_SetVolume {
class BSISoundCategory
{
public:
    virtual void Unknown00();
    virtual void Matches();
    virtual void GetCategoryVolume();
    virtual void Detach();      // 0x18
};

struct BSSoundCategoryHandle
{
    BSISoundCategory* pCategory;   // 0x00
    void SetVolume();
};

extern char NiPoint3_ZERO;

void* BSAudioManager_QInstance();
void BSAudioManager_ComposeMessage(void* manager, uint32_t type, void* first, void* second, void* third, void* fourth, void* source);

// Detaches the held target and posts event 0x11 from NiPoint3_ZERO to the manager.
void BSSoundCategoryHandle::SetVolume()
{
    if (pCategory)
    {
        pCategory->Detach();
        BSAudioManager_ComposeMessage(BSAudioManager_QInstance(), MVOLUME_LEVELS_CHANGED, 0, 0, 0, 0, &NiPoint3_ZERO);
    }
}
}   // namespace ns_BSSoundCategoryHandle_SetVolume

// @f4 0x141aee370  bsaudio/BSSoundCategoryHandle.cpp:122
namespace ns_BSSoundCategoryHandle_SetFrequency {
// src: PC_PDB_2019 0x141aee370

extern int NiPoint3_ZERO;

class BSISoundCategory {
public:
    virtual void Slot0();
    virtual void Matches();
    virtual void GetCategoryVolume();
    virtual void SetCategoryVolume();
    virtual void GetCategoryFrequency();
    virtual void SetCategoryFrequency();
};

void* BSAudioManager_QInstance();
void BSAudioManager_ComposeMessage(void* a, int b, int c, int d, BSISoundCategory* e, void* f, void* g);

class BSSoundCategoryHandle {
public:
    BSISoundCategory* pCategory;

    void SetFrequency(float afFrequencyCoeffecient);
};

void BSSoundCategoryHandle::SetFrequency(float afFrequencyCoeffecient)
{
    if (pCategory) {
        pCategory->SetCategoryFrequency();
        BSAudioManager_ComposeMessage(BSAudioManager_QInstance(), MCATEGORY_MESSAGE, 4, 0, pCategory, nullptr, &NiPoint3_ZERO);
    }
}
}   // namespace ns_BSSoundCategoryHandle_SetFrequency

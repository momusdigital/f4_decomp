// Functions of bsaudio/BSSoundHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSoundHandle.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSAudioManager.h"
#include "shared/BSIAudioEffectChain.h"

// @f4 0x141ac8040  bsaudio/BSSoundHandle.cpp:27
void* BSAudioManager_QInstance();  // the audio manager


void BSAudioManager_Play(void* manager, int id);

// src: reasoned; marks the handle state 1 and tells the manager (BSAudioManager_Play); false for an empty handle. Name unknown.
bool BSSoundHandle::Play()
{
    int id = iSoundID;
    if (id != -1) {
        eState = 1;
        BSAudioManager_Play(BSAudioManager_QInstance(), id);
        return true;
    }
    return false;
}

// @f4 0x141ac8080  bsaudio/BSSoundHandle.cpp:40
namespace ns_BSSoundHandle_PlayAfter {
extern "C" void* BSAudioManager_QInstance(void* self);
extern "C" void BSAudioManager_PlayAfter(void* self, uint32_t id, void* ptr);


extern "C" bool BSSoundHandle_PlayAfter(BSSoundHandle* self, void* aiDelay)
{
    uint32_t id = self->iSoundID;
    if (id != 0xFFFFFFFF) {
        self->eState = 1;
        void* obj = BSAudioManager_QInstance(self);
        BSAudioManager_PlayAfter(obj, id, aiDelay);
        return true;
    }
    return false;
}
}   // namespace ns_BSSoundHandle_PlayAfter

// @f4 0x141ac80d0  bsaudio/BSSoundHandle.cpp:52
void* BSAudioManager_QInstance();  // the audio manager


void BSAudioManager_Pause(void* manager, int id);

// src: reasoned; marks the handle state 3 and tells the manager (BSAudioManager_Pause); false for an empty handle. Name unknown.
bool BSSoundHandle::Pause()
{
    int id = iSoundID;
    if (id != -1) {
        eState = 3;
        BSAudioManager_Pause(BSAudioManager_QInstance(), id);
        return true;
    }
    return false;
}

// @f4 0x141ac8110  bsaudio/BSSoundHandle.cpp:65
void* BSAudioManager_QInstance();  // the audio manager


void BSAudioManager_Stop(void* manager, int id);

// src: reasoned; marks the handle state 2 and tells the manager (BSAudioManager_Stop); false for an empty handle. Name unknown.
bool BSSoundHandle::Stop()
{
    int id = iSoundID;
    if (id != -1) {
        eState = 2;
        BSAudioManager_Stop(BSAudioManager_QInstance(), id);
        return true;
    }
    return false;
}

// @f4 0x141ac8150  bsaudio/BSSoundHandle.cpp:78
namespace ns_BSSoundHandle_IsPlaying {
struct BSSoundHandle;

struct BSSoundHandle
{
	unsigned int iSoundID;
	unsigned char bAssumeSuccess;
	unsigned char eState;
    unsigned char IsPlaying();
};

unsigned __int64 BSAudioManager_QInstance();
unsigned char BSAudioManager_IsPlaying(unsigned __int64, unsigned int);

unsigned char BSSoundHandle::IsPlaying()
{
	if (iSoundID != 0xffffffff)
	{
	if (bAssumeSuccess)
	{
	return eState == 1;
	}
	unsigned int v0 = iSoundID;
	unsigned __int64 instance = BSAudioManager_QInstance();
	return BSAudioManager_IsPlaying(instance, v0);

	}
	return 0;
}
}   // namespace ns_BSSoundHandle_IsPlaying

// @f4 0x141ac81a0  bsaudio/BSSoundHandle.cpp:91
namespace ns_BSSoundHandle_IsPaused {
struct HandleManager
{
    bool BSAudioManager_IsPaused(uint32_t id);
};

HandleManager* BSAudioManager_QInstance();

struct BSSoundHandle
{
    uint32_t iSoundID;
    bool bAssumeSuccess;
    uint8_t eState;

    bool BSSoundHandle_IsPaused() const;
};

// True when the handle is valid and its state is 3: read from the cached copy when present, otherwise asked
// of the manager.
bool BSSoundHandle::BSSoundHandle_IsPaused() const
{
    uint32_t handle = iSoundID;
    if (handle != 0xFFFFFFFF)
    {
        if (bAssumeSuccess)
            return eState == 3 ? true : false;
        return BSAudioManager_QInstance()->BSAudioManager_IsPaused(handle);
    }
    return false;
}
}   // namespace ns_BSSoundHandle_IsPaused

// @f4 0x141ac81f0  bsaudio/BSSoundHandle.cpp:272
void* BSAudioManager_QInstance();  // the audio manager


bool BSAudioManager_IsValid(void* manager, int id);

// src: reasoned; the manager value for the handle (BSAudioManager_IsValid), or false for an empty handle. Name unknown.
bool BSSoundHandle::IsValid() const
{
    int id = iSoundID;
    if (id != -1) {
        return BSAudioManager_IsValid(BSAudioManager_QInstance(), id);
    }
    return false;
}

// @f4 0x141ac8220  bsaudio/BSSoundHandle.cpp:102
namespace ns_BSSoundHandle_GetSoundType {
struct BSSoundHandle;

struct BSSoundHandle
{
	unsigned int iSoundID;
    unsigned int GetSoundType();
};

unsigned __int64 BSAudioManager_QInstance();
unsigned int BSAudioManager_GetSoundType(unsigned __int64, unsigned int);

unsigned int BSSoundHandle::GetSoundType()
{
	unsigned int v0 = iSoundID;
	if (v0 != 0xffffffff)
	{
	unsigned __int64 instance = BSAudioManager_QInstance();
	unsigned __int64 v1 = instance;
	return BSAudioManager_GetSoundType(instance, v0);

	}
	return 0;
}
}   // namespace ns_BSSoundHandle_GetSoundType

// @f4 0x141ac8250  bsaudio/BSSoundHandle.cpp:462
void* BSAudioManager_QInstance();  // the audio manager


unsigned int BSAudioManager_GetSoundType(void* manager, int id);

// src: reasoned; the handle kind from the manager flags (0x800: 1, 0x1000: 2, 0x2000: 3, otherwise 0). Name unknown.
int BSSoundHandle::GetLoopType() const
{
    int id = iSoundID;
    if (id != -1) {
        switch (BSAudioManager_GetSoundType(BSAudioManager_QInstance(), id) & 0x3800) {
        case 0x800:
            return 1;
        case 0x1000:
            return 2;
        case 0x2000:
            return 3;
        }
    }
    return 0;
}

// @f4 0x141ac82c0  bsaudio/BSSoundHandle.cpp:491
namespace ns_BSSoundHandle_IsEnvelopeLoop {
struct BSSoundHandle
{
    uint32_t iSoundID;
    bool IsEnvelopeLoop();
};

void* BSAudioManager_QInstance();
uint32_t BSAudioManager_GetSoundType(void* mgr, uint32_t id);

bool BSSoundHandle::IsEnvelopeLoop()
{
    uint32_t id = iSoundID;
    if (id != 0xffffffff)
    {
        uint32_t kind = BSAudioManager_GetSoundType(BSAudioManager_QInstance(), id) & 0x3800;
        if (kind == 0x1000 || kind == 0x2000)
            return true;
    }
    return false;
}
}   // namespace ns_BSSoundHandle_IsEnvelopeLoop

// @f4 0x141ac8310  bsaudio/BSSoundHandle.cpp:110
namespace ns_BSSoundHandle_SetSoundCategory {
class BSISoundCategory;
extern "C" void* BSAudioManager_QInstance(void* self);
extern "C" void BSAudioManager_SetSoundCategory(void* a, uint32_t b, void* c, uint16_t d);

extern "C" void BSSoundHandle_SetSoundCategory(BSSoundHandle* self, void* apCategory, uint16_t ausTransitionOver)
{
    uint32_t id = self->iSoundID;
    if (id == 0xFFFFFFFFU || apCategory == nullptr) {
        return;
    }
    void* p = BSAudioManager_QInstance(self);
    BSAudioManager_SetSoundCategory(p, id, apCategory, ausTransitionOver);
}
}   // namespace ns_BSSoundHandle_SetSoundCategory

// @f4 0x141ac8360  bsaudio/BSSoundHandle.cpp:120
namespace ns_BSSoundHandle_SetOutputModel {


// src: PDB 1.10.155  BSAudioManager::QInstance
extern BSAudioManager* BSAudioManager_QInstance(void);
// src: PDB 1.10.155  BSAudioManager::SetSoundOutputModel
extern void BSAudioManager_SetSoundOutputModel(BSAudioManager* instance, unsigned int soundID, const BSISoundOutputModel* model);

void BSSoundHandle_SetOutputModel(BSSoundHandle* handle, const BSISoundOutputModel* apOutputModel) // src: PDB 1.10.155 BSSoundHandle::SetOutputModel
{
    unsigned int iSoundID = handle->iSoundID;
    if (iSoundID != -1 && apOutputModel != nullptr)
    {
        BSAudioManager* manager = BSAudioManager_QInstance();
        BSAudioManager_SetSoundOutputModel(manager, iSoundID, apOutputModel);
    }
}
}   // namespace ns_BSSoundHandle_SetOutputModel

// @f4 0x141ac83a0  bsaudio/BSSoundHandle.cpp:130
namespace ns_BSSoundHandle_SetEffectChain {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    void SetEffectChain(void* value) const;
};

void BSAudioManager_SetEffectChain(void* manager, int id, void* value);

// src: reasoned; passes the value to the manager for the handle (BSAudioManager_SetEffectChain). Name unknown.
void BSSoundHandle::SetEffectChain(void* apEffectChain) const
{
    int id = iSoundID;
    if (id != -1) {
        BSAudioManager_SetEffectChain(BSAudioManager_QInstance(), id, apEffectChain);
    }
}
}   // namespace ns_BSSoundHandle_SetEffectChain

// @f4 0x141ac83e0  bsaudio/BSSoundHandle.cpp:140
namespace ns_BSSoundHandle_SetReverbIndex {
void* BSAudioManager_QInstance();
void BSAudioManager_SetReverbIndex(void* manager, uint32_t id, bool enable);

// Passes the handle's id and the flag to the manager from BSAudioManager_QInstance, unless the id is invalid (-1).
void BSSoundHandle_SetReverbIndex(const uint32_t* handle, bool aucDesiredReverb)
{
    uint32_t id = *handle;
    if (id != 0xffffffff)
        BSAudioManager_SetReverbIndex(BSAudioManager_QInstance(), id, aucDesiredReverb);
}
}   // namespace ns_BSSoundHandle_SetReverbIndex

// @f4 0x141ac8420  bsaudio/BSSoundHandle.cpp:192
void* BSAudioManager_QInstance();  // the audio manager


float BSAudioManager_GetVolume(void* manager, int id);

// src: reasoned; the manager value for the handle (BSAudioManager_GetVolume), or 0.0f for an empty handle. Name unknown.
float BSSoundHandle::GetVolume() const
{
    int id = iSoundID;
    if (id != -1) {
        return BSAudioManager_GetVolume(BSAudioManager_QInstance(), id);
    }
    return 0.0f;
}

// @f4 0x141ac8450  bsaudio/BSSoundHandle.cpp:161
namespace ns_BSSoundHandle_SetVolume {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    bool SetVolume(float value) const;
};

void BSAudioManager_SetVolume(void* manager, int id, float value);

// src: reasoned; passes the float value to the manager for the handle (BSAudioManager_SetVolume); false for an empty handle. Name unknown.
bool BSSoundHandle::SetVolume(float aiNewVolume) const
{
    int id = iSoundID;
    if (id != -1) {
        BSAudioManager_SetVolume(BSAudioManager_QInstance(), id, aiNewVolume);
        return true;
    }
    return false;
}
}   // namespace ns_BSSoundHandle_SetVolume

// @f4 0x141ac84a0  bsaudio/BSSoundHandle.cpp:180
namespace ns_BSSoundHandle_FadeVolume {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    bool FadeVolume(float value, unsigned short a, unsigned short b, unsigned short c) const;
};

void BSAudioManager_FadeVolume(void* manager, int id, float value, unsigned short a, unsigned short b, unsigned short c);

// src: reasoned; passes the value and three 16-bit parameters to the manager for the handle (BSAudioManager_FadeVolume). Name unknown.
bool BSSoundHandle::FadeVolume(float afTargetVolume, unsigned short ausFadeDurMS, unsigned short ausDuckDurMS, unsigned short ausReturnDurMS) const
{
    int id = iSoundID;
    if (id != -1) {
        BSAudioManager_FadeVolume(BSAudioManager_QInstance(), id, afTargetVolume, ausFadeDurMS, ausDuckDurMS, ausReturnDurMS);
        return true;
    }
    return false;
}
}   // namespace ns_BSSoundHandle_FadeVolume

// @f4 0x141ac8510  bsaudio/BSSoundHandle.cpp:198
namespace ns_BSSoundHandle_SetFrequency {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    bool SetFrequency(float value) const;
};

void BSAudioManager_SetFrequency(void* manager, int id, float value);

// src: reasoned; passes the float value to the manager for the handle (BSAudioManager_SetFrequency); false for an empty handle. Name unknown.
bool BSSoundHandle::SetFrequency(float afNewFrequency) const
{
    int id = iSoundID;
    if (id != -1) {
        BSAudioManager_SetFrequency(BSAudioManager_QInstance(), id, afNewFrequency);
        return true;
    }
    return false;
}
}   // namespace ns_BSSoundHandle_SetFrequency

// @f4 0x141ac8560  bsaudio/BSSoundHandle.cpp:211
void* BSAudioManager_QInstance();
void BSAudioManager_SetFrequencyVariance(void* manager, uint32_t id, bool flag);

bool BSSoundHandle_SetFrequencyVariance(const uint32_t* handle, bool flag)
{
    uint32_t id = *handle;
    if (id != 0xffffffff)
    {
        BSAudioManager_SetFrequencyVariance(BSAudioManager_QInstance(), id, flag);
        return true;
    }
    return false;
}

// @f4 0x141ac85b0  bsaudio/BSSoundHandle.cpp:148
namespace ns_BSSoundHandle_SetStaticAttenuation {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    bool SetStaticAttenuation(unsigned short value) const;
};

void BSAudioManager_SetStaticAttenuation(void* manager, int id, unsigned short value);

// src: reasoned; passes the 16-bit value to the manager for the handle (BSAudioManager_SetStaticAttenuation); false for an empty handle. Name unknown.
bool BSSoundHandle::SetStaticAttenuation(unsigned short aiStaticAttenuation) const
{
    int id = iSoundID;
    if (id != -1) {
        BSAudioManager_SetStaticAttenuation(BSAudioManager_QInstance(), id, aiStaticAttenuation);
        return true;
    }
    return false;
}
}   // namespace ns_BSSoundHandle_SetStaticAttenuation

// @f4 0x141ac8600  bsaudio/BSSoundHandle.cpp:228
namespace ns_BSSoundHandle_GetDuration {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    unsigned int GetDuration() const;
};

unsigned int BSAudioManager_GetDuration(void* manager, int id);

// src: reasoned; the manager value for the handle (BSAudioManager_GetDuration), or 0 for an empty handle. Name unknown.
unsigned int BSSoundHandle::GetDuration() const
{
    int id = iSoundID;
    if (id != -1) {
        return BSAudioManager_GetDuration(BSAudioManager_QInstance(), id);
    }
    return 0;
}
}   // namespace ns_BSSoundHandle_GetDuration

// @f4 0x141ac8630  bsaudio/BSSoundHandle.cpp:234
namespace ns_BSSoundHandle_IsReady {
struct BSSoundHandle  // src: PDB 1.10.155
{
    unsigned int iSoundID;      // 0x0
    bool bAssumeSuccess;        // 0x4
    unsigned char eState;       // 0x5

    bool IsReady() const;       // src: PC_PDB_2019 0x141ac8630
};

struct BSAudioManager  // src: PDB 1.10.155
{
    char pad00[0x20c];
    unsigned int uiStateFlags;  // 0x20c

    bool IsGlobalSoundReady() const  // src: reasoned
    {
        return ((uiStateFlags >> 5) & 1) != 0;
    }
};

extern "C" {
BSAudioManager* BSAudioManager_QInstance();
unsigned __int64 BSAudioManager_GetDuration(BSAudioManager* manager, unsigned int soundID);
}

bool BSSoundHandle::IsReady() const  // src: PC_PDB_2019 0x141ac8630
{
    unsigned int soundID = iSoundID;
    return (soundID != 0xffffffff && BSAudioManager_GetDuration(BSAudioManager_QInstance(), soundID) != 0)
        || BSAudioManager_QInstance()->IsGlobalSoundReady();
}
}   // namespace ns_BSSoundHandle_IsReady

// @f4 0x141ac8680  bsaudio/BSSoundHandle.cpp:243
namespace ns_BSSoundHandle_SetPosition {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    bool SetPosition(void* value) const;
};

void BSAudioManager_SetPosition(void* manager, int id, void* value);

// src: reasoned; passes the pointer value to the manager for the handle (BSAudioManager_SetPosition); false for an empty handle. Name unknown.
bool BSSoundHandle::SetPosition(void* arPos) const
{
    int id = iSoundID;
    if (id != -1) {
        BSAudioManager_SetPosition(BSAudioManager_QInstance(), id, arPos);
        return true;
    }
    return false;
}
}   // namespace ns_BSSoundHandle_SetPosition

// @f4 0x141ac86d0  bsaudio/BSSoundHandle.cpp:258
namespace ns_BSSoundHandle_SetBeamEnd {
// HandleHolder::TryRegister: a handle holder registers a valid handle with the manager.
// src: reasoned name (handle validity check followed by manager registration)
extern "C" void* BSAudioManager_QInstance();
extern "C" void BSAudioManager_SetBeamEnd(void* manager, int handle, void* data);

struct HandleHolder {
    int handle;

    bool TryRegister(void* data);
};

bool HandleHolder::TryRegister(void* arPos)
{
    int handle = this->handle;
    if (handle != -1) {
        void* manager = BSAudioManager_QInstance();
        BSAudioManager_SetBeamEnd(manager, handle, arPos);
        return true;
    }
    return false;
}
}   // namespace ns_BSSoundHandle_SetBeamEnd

// @f4 0x141ac8720  bsaudio/BSSoundHandle.cpp:390
namespace ns_BSSoundHandle_SetObjectToFollow {
class NiAVObject;
struct Manager;

typedef void (*PrepareCallback)(void* data);

extern PrepareCallback BSSoundHandle_pfnAddMovingSoundCallback;

Manager* BSAudioManager_QInstance();
void BSAudioManager_SetObjectToFollow(Manager* manager, int32_t id, void* data);

struct BSSoundHandle
{
    int32_t iSoundID;

    void BSSoundHandle_SetObjectToFollow(NiAVObject* data);
};

// For a valid id and data: runs the optional prepare callback, then hands the data to the manager under this id.
void BSSoundHandle::BSSoundHandle_SetObjectToFollow(NiAVObject* apObj)
{
    if (iSoundID != -1 && apObj) {
        if (BSSoundHandle_pfnAddMovingSoundCallback)
            BSSoundHandle_pfnAddMovingSoundCallback(apObj);
        BSAudioManager_SetObjectToFollow(BSAudioManager_QInstance(), iSoundID, apObj);
    }
}
}   // namespace ns_BSSoundHandle_SetObjectToFollow

// @f4 0x141ac8770  bsaudio/BSSoundHandle.cpp:403
namespace ns_BSSoundHandle_ClearFollowedObject {
struct Manager{void BSAudioManager_ClearFollowedObject(unsigned);};Manager* BSAudioManager_QInstance();struct BSSoundHandle{unsigned id;void BSSoundHandle_ClearFollowedObject();};void BSSoundHandle::BSSoundHandle_ClearFollowedObject(){if(id!=0xffffffffu)BSAudioManager_QInstance()->BSAudioManager_ClearFollowedObject(id);}
}   // namespace ns_BSSoundHandle_ClearFollowedObject

// @f4 0x141ac87a0  bsaudio/BSSoundHandle.cpp:413
namespace ns_BSSoundHandle_Seek {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    void Seek(void* value) const;
};

void BSAudioManager_Seek(void* manager, int id, void* value);

// src: reasoned; passes the value to the manager for the handle (BSAudioManager_Seek). Name unknown.
void BSSoundHandle::Seek(void* aiMilliseconds) const
{
    int id = iSoundID;
    if (id != -1) {
        BSAudioManager_Seek(BSAudioManager_QInstance(), id, aiMilliseconds);
    }
}
}   // namespace ns_BSSoundHandle_Seek

// @f4 0x141ac87e0  bsaudio/BSSoundHandle.cpp:423
namespace ns_BSSoundHandle_GetPlaybackPosition {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    unsigned int GetPlaybackPosition() const;
};

unsigned int BSAudioManager_GetPlaybackPosition(void* manager, int id);

// src: reasoned; the manager value for the handle (BSAudioManager_GetPlaybackPosition), or 0 for an empty handle. Name unknown.
unsigned int BSSoundHandle::GetPlaybackPosition() const
{
    int id = iSoundID;
    if (id != -1) {
        return BSAudioManager_GetPlaybackPosition(BSAudioManager_QInstance(), id);
    }
    return 0;
}
}   // namespace ns_BSSoundHandle_GetPlaybackPosition

// @f4 0x141ac8810  bsaudio/BSSoundHandle.cpp:435
namespace ns_BSSoundHandle_SetFollowsListener {
struct Manager
{
    void BSAudioManager_SetAtListener(uint32_t id, bool flag);
};

Manager* BSAudioManager_QInstance();

struct BSSoundHandle
{
    uint32_t iSoundID;

    void BSSoundHandle_SetFollowsListener(bool flag);
};


void BSSoundHandle::BSSoundHandle_SetFollowsListener(bool abFollowsListener)
{
    if (iSoundID != 0xffffffff)
        BSAudioManager_QInstance()->BSAudioManager_SetAtListener(iSoundID, abFollowsListener);
}
}   // namespace ns_BSSoundHandle_SetFollowsListener

// @f4 0x141ac8850  bsaudio/BSSoundHandle.cpp:372
namespace ns_BSSoundHandle_SetCompletionCallback {
typedef void (*NotifyFunction)(void* context, uint32_t state);

// The manager that holds the registered callbacks.
struct CallbackManager {
    enum { Deferring = 1 };

    void BSAudioManager_SetCompletionCallback(uint32_t id, NotifyFunction function, void* context);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint32_t unk208;
    uint8_t flags;
};

CallbackManager* BSAudioManager_QInstance();

// The number of something that callbacks can be attached to; -1 means none.
struct BSSoundHandle {
    void BSSoundHandle_SetCompletionCallback(NotifyFunction function, void* context) const;

    uint32_t iSoundID;
};

// Calls the function at once unless the manager is deferring, then registers it for the target when there is one.
void BSSoundHandle::BSSoundHandle_SetCompletionCallback(NotifyFunction apfnCallback, void* apContext) const
{
    if (!(BSAudioManager_QInstance()->flags & CallbackManager::Deferring) && apfnCallback) {
        apfnCallback(apContext, 0);
    }
    uint32_t target = iSoundID;
    if (target != 0xFFFFFFFF) {
        BSAudioManager_QInstance()->BSAudioManager_SetCompletionCallback(target, apfnCallback, apContext);
    }
}
}   // namespace ns_BSSoundHandle_SetCompletionCallback

// @f4 0x141ac88c0  bsaudio/BSSoundHandle.cpp:284
namespace ns_BSSoundHandle_Release {
struct BSSoundHandle;

struct BSSoundHandle
{
	unsigned int iSoundID;
    unsigned char Release(bool auiArg1);
};

unsigned __int64 BSAudioManager_QInstance();
unsigned __int64 BSAudioManager_Release(unsigned __int64, unsigned int, unsigned int);

unsigned char BSSoundHandle::Release(bool abImmediate)
{
	unsigned int v0 = iSoundID;
	if (v0 != 0xffffffff)
	{
	unsigned __int64 instance = BSAudioManager_QInstance();
	unsigned __int64 release = BSAudioManager_Release(instance, v0, (unsigned char)((unsigned char)abImmediate));
	unsigned __int64 v1 = release;
	iSoundID = 0xffffffff;
	return 1;
	}
	return 0;
}
}   // namespace ns_BSSoundHandle_Release

// @f4 0x141ac8920  bsaudio/BSSoundHandle.cpp:302
namespace ns_BSSoundHandle_NonForwardingRelease {
struct BSSoundHandle;

struct BSSoundHandle
{
	unsigned int iSoundID;
    unsigned char NonForwardingRelease(bool auiArg1);
};

unsigned __int64 BSAudioManager_QInstance();
unsigned __int64 BSAudioManager_NonForwardingRelease(unsigned __int64, unsigned int, unsigned int);

unsigned char BSSoundHandle::NonForwardingRelease(bool abImmediate)
{
	unsigned int v0 = iSoundID;
	if (v0 != 0xffffffff)
	{
	unsigned __int64 instance = BSAudioManager_QInstance();
	unsigned __int64 nonForwardingRelease = BSAudioManager_NonForwardingRelease(instance, v0, (unsigned char)((unsigned char)abImmediate));
	unsigned __int64 v1 = nonForwardingRelease;
	iSoundID = 0xffffffff;
	return 1;
	}
	return 0;
}
}   // namespace ns_BSSoundHandle_NonForwardingRelease

// @f4 0x141ac8980  bsaudio/BSSoundHandle.cpp:320
namespace ns_BSSoundHandle_FadeTo {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    bool FadeTo(unsigned short a, unsigned short b) const;
};

void BSAudioManager_FadeTo(void* manager, int id, unsigned short a, unsigned short b, int extra);

// src: reasoned; passes two 16-bit parameters (and 0) to the manager for the handle (BSAudioManager_FadeTo). Name unknown.
bool BSSoundHandle::FadeTo(unsigned short ausTargetAttenuation, unsigned short ausMilliseconds) const
{
    int id = iSoundID;
    if (id != -1) {
        BSAudioManager_FadeTo(BSAudioManager_QInstance(), id, ausTargetAttenuation, ausMilliseconds, 0);
        return true;
    }
    return false;
}
}   // namespace ns_BSSoundHandle_FadeTo

// @f4 0x141ac89f0  bsaudio/BSSoundHandle.cpp:334
namespace ns_BSSoundHandle_FadeInPlay {
struct BSSoundHandle;

struct BSSoundHandle
{
	unsigned int iSoundID;
	char pad04[0x1];
	unsigned char eState;
    unsigned char FadeInPlay(unsigned short auiArg1);
};

unsigned __int64 BSAudioManager_QInstance();
void BSAudioManager_Play(unsigned __int64, unsigned int);
void BSAudioManager_FadeInPlay(unsigned __int64, unsigned int, unsigned int);

unsigned char BSSoundHandle::FadeInPlay(unsigned short ausMilliseconds)
{
	unsigned int v0 = iSoundID;
	if (v0 != 0xffffffff)
	{
	eState = 1;
	unsigned __int64 instance = BSAudioManager_QInstance();
	unsigned __int64 v1 = instance;
	if (!(unsigned short)((unsigned short)ausMilliseconds))
	{
	BSAudioManager_Play(v1, v0);
	return 1;
	}
	BSAudioManager_FadeInPlay(v1, v0, (unsigned short)((unsigned short)ausMilliseconds));
	return 1;
	}
	return 0;
}
}   // namespace ns_BSSoundHandle_FadeInPlay

// @f4 0x141ac8a60  bsaudio/BSSoundHandle.cpp:355
namespace ns_BSSoundHandle_FadeOutAndRelease {
// src: PC_PDB_2019 0x141ac8a60

class BSAudioManager
{
public:
	void FadeTo(
		unsigned int auiID,
		unsigned short ausTargetAttenuation,
		unsigned short ausMilliseconds,
		unsigned int auiFollowUpAction);
};

class BSSoundHandle
{
public:
	bool FadeOutAndRelease(unsigned short ausMilliseconds);

	unsigned int iSoundID;
	bool bAssumeSuccess;
	unsigned char eState;
};

BSAudioManager& BSAudioManager_QInstance();

bool BSSoundHandle::FadeOutAndRelease(unsigned short ausMilliseconds)
{
	if (iSoundID != 0xffffffff)
	{
		BSAudioManager_QInstance().FadeTo(iSoundID, 0xfa0, ausMilliseconds, 0x18);
		iSoundID = 0xffffffff;
		return true;
	}
	return false;
}
}   // namespace ns_BSSoundHandle_FadeOutAndRelease

// @f4 0x141ac8ae0  bsaudio/BSSoundHandle.cpp:444
namespace ns_BSSoundHandle_SetPriority {
struct Manager{void BSAudioManager_SetPriority(unsigned,unsigned char);};Manager* BSAudioManager_QInstance();struct BSSoundHandle{unsigned id;void BSSoundHandle_SetPriority(unsigned char);};void BSSoundHandle::BSSoundHandle_SetPriority(unsigned char aiPriority){if(id!=0xffffffffu)BSAudioManager_QInstance()->BSAudioManager_SetPriority(id,aiPriority);}
}   // namespace ns_BSSoundHandle_SetPriority

// @f4 0x141ac8b20  bsaudio/BSSoundHandle.cpp:452
namespace ns_BSSoundHandle_CloneState {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct BSSoundHandle {
    int iSoundID;              // 00
    bool bAssumeSuccess;         // 04
    unsigned char eState; // 05
    void CloneState(unsigned int value) const;
};

void BSAudioManager_CloneSound(void* manager, unsigned int value, int id);

// src: reasoned; passes the value to the manager for the handle (BSAudioManager_CloneSound, value first). Name unknown.
void BSSoundHandle::CloneState(unsigned int auiIDToClone) const
{
    int id = iSoundID;
    if (id != -1) {
        BSAudioManager_CloneSound(BSAudioManager_QInstance(), auiIDToClone, id);
    }
}
}   // namespace ns_BSSoundHandle_CloneState

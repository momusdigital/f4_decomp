// Functions of shared/facegen/BSFaceGenAnimationData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <cstdlib>
#include <string.h>
#include "Setting.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "BSFixedString.h"
#include "SEX.h"
#include "BSSoundHandle.h"
#include "enums/BSContainer.h"

// @f4 0x140667cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenAnimationData_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenAnimationData_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_3917b636_operator_call

// @f4 0x140667d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenAnimationData_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenAnimationData_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_4b841932_operator_call

// @f4 0x140667db0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BSFaceGenAnimationData_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140667e10  bsmain/Setting.h:728
// BSFaceGenAnimationData_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t BSFaceGenAnimationData_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::BSFaceGenAnimationData_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x140668040  shared/facegen/BSFaceGenAnimationData.cpp:389
namespace ns_BSFaceGenAnimationData_ReleaseLipHandleIfFinished {
extern const float real_3d088889;
extern const float fDefaultEmotionTransitionTime_uValue_str;

class LipSynchAnim
{
public:
    float GetDuration() const { return frameCount * real_3d088889; }

private:
    unsigned int frameCount;
};

namespace LipSynchAnimDB
{
struct DBTraits;
}

namespace BSResource
{
struct EntryBase
{
    enum State
    {
        kStateMask = 0x70000000,
        kLoaded = 0x30000000,
        kInUse = 0x40000000
    };

    bool IsReady() const
    {
        unsigned int state = control & kStateMask;
        return state == kLoaded || state == kInUse;
    }

    unsigned char resourceID[0xC];
    unsigned int control;
    unsigned char cacheLinks[0x10];
};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase*);
};

template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs;
};

template <class Data, class Args>
class Entry : public EntryBase
{
public:
    Data data;
};

template <class EntryT>
class EntryQueue
{
public:
    void Push(EntryT*);

private:
    void* queueStorage[3];
};

template <class EntryT, unsigned int Buckets>
class EntryBucketQueue
{
public:
    void Push(EntryT* entry, unsigned int offset)
    {
        offset += currentBucket;
        queues[offset & (Buckets - 1)].Push(entry);
    }

private:
    EntryQueue<EntryT> queues[Buckets];
    volatile unsigned int currentBucket;
};

template <class Traits>
class EntryDB;

typedef EntryDB<LipSynchAnimDB::DBTraits> LipEntryDB;
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, LipEntryDB>::CArgs> LipEntry;
extern LipEntryDB* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

template <class Traits>
class EntryDB
{
public:
    static EntryDB* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB; }

    unsigned char resourceCache[0x2700];
    EntryBucketQueue<LipEntry, 2> releaseQueue;
};

template <class EntryT, class DB>
class RHandleType
{
public:
    bool IsReady() const { return entry && entry->IsReady(); }
    EntryT* entry;
};
}

class BSSoundHandle
{
public:
    BSSoundHandle() { Reset(); }

    void Reset()
    {
        soundID = -1;
        hasCachedState = false;
        playbackState = 0;
    }
    bool IsPlaying() const;

private:
    unsigned int soundID;
    bool hasCachedState;
    unsigned char playbackState;
};

extern "C" bool BSSoundHandle_IsValid(const BSSoundHandle*);


namespace FaceEmotionalIdles
{
struct InstanceData
{
    unsigned int handle;
    unsigned char instanceState[0x18];
};

enum TransitionRequestResult { kTransitionSucceeded };
TransitionRequestResult TransitionToState(const BSFixedString&, const InstanceData&, float);
}

class BSFaceGenAnimationData
{
protected:
    void ReleaseLipHandleIfFinished();

private:
    enum LipState
    {
        kDialogue = 1,
        kFadingOut,
        kIdle
    };

    typedef BSResource::RHandleType<BSResource::LipEntry, BSResource::LipEntryDB> LipHandle;
    unsigned char animationData[0x2A0];
    float lipTime;
    FaceEmotionalIdles::InstanceData emotionalIdle;
    LipHandle lipAnim;
    BSSoundHandle lipSound;
    BSFixedString emotionalExpression;
    unsigned char eyeTrackingState[8];
    LipState lipState;
};

// src: PC_PDB_2019 0x140668040
void BSFaceGenAnimationData::ReleaseLipHandleIfFinished()
{
    if (lipAnim.IsReady() && !lipSound.IsPlaying() && !BSSoundHandle_IsValid(&lipSound)) {
        if (!(lipAnim.entry->data->GetDuration() >= lipTime)) {
            BSResource::LipEntry* entry = lipAnim.entry;
            if (entry) {
                lipAnim.entry = 0;
                BSResource::LipEntryDB* db = BSResource::LipEntryDB::GetSingleton();
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                    db->releaseQueue.Push(entry, 1);
                }
            }
            lipSound.Reset();
            lipState = kFadingOut;
            FaceEmotionalIdles::TransitionToState(emotionalExpression, emotionalIdle, fDefaultEmotionTransitionTime_uValue_str);
        }
    }
}
}   // namespace ns_BSFaceGenAnimationData_ReleaseLipHandleIfFinished

// @f4 0x140668170  shared/facegen/BSFaceGenAnimationData.cpp:299
namespace ns_BSFaceGenAnimationData_UpdateBlinking {
static float interpolate(float from, float to, float fraction) {
  return from + (to - from) * fraction;
}
static float clampedBlinkWeight(float value, float maxValue) {
  float limited = maxValue;
  if (value <= maxValue)
    limited = value;
  return limited > 0.0f ? limited : 0.0f;
}
struct FaceAnimationManager {
  char state[0x34f0];
  bool enabled;
};
extern FaceAnimationManager *BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern bool bConstantsAllowForBlinking;
extern bool bAllowBlinksDuringSpeech_uValue_str;                 // bAllowBlinksDuringSpeech
extern float fBlinkDownTime_uValue_str, fBlinkUpTime_uValue_str; // fBlinkDownTime and fBlinkUpTime
extern float fBlinkDelayMin_uValue_str, fBlinkDelayMax_uValue_str; // fBlinkDelayMin and fBlinkDelayMax
extern float fFGBlinkClosedValue_uValue_str;                // fFGBlinkClosedValue
extern float fBlinkDownTimeRecip,
    fBlinkUpTimeRecip; // inverse closing and opening durations
extern unsigned uFGBlinkLeftEyeMorphIndex_uValue_str,
    uFGBlinkRightEyeMorphIndex_uValue_str; // left and right eye morph indices
extern float BSRandom_Float(float minimum, float maximum);
struct FaceDialogue {
  unsigned state[3];
  unsigned flags;
};
struct BSFaceGenAnimationData {
  char controller[0x18];
  float morphs[164];
  enum BlinkState { Waiting, Closing, Opening, Reset, Forced } blinkState;
  float blinkTimer, openValue;
  char state[12];
  FaceDialogue *dialogue;
  char modes[19];
  bool forceClosed;
  void setMorph(unsigned index, float weight) {
    morphs[index] = !(0.0f <= weight) ? 0.0f : weight;
  }
  void BlinkEyes(float fraction);
    void UpdateBlinking(float delta);
};
// src: settings fBlinkDownTime, fBlinkUpTime, bAllowBlinksDuringSpeech
void BSFaceGenAnimationData::UpdateBlinking(float afDeltaTime) {
  if (afDeltaTime > 0.0f && BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->enabled && bConstantsAllowForBlinking) {
    float timer = blinkTimer;
    switch (blinkState) {
    case BSFaceGenAnimationData::Waiting:
      if (dialogue) {
        unsigned state = dialogue->flags & 0x70000000;
        if ((state == 0x30000000 || state == 0x40000000) && !bAllowBlinksDuringSpeech_uValue_str)
          break;
      }
      if (timer > afDeltaTime)
        timer -= afDeltaTime;
      else {
        blinkState = BSFaceGenAnimationData::Closing;
        timer = fBlinkDownTime_uValue_str;
      }
      {
        float maxValue = fFGBlinkClosedValue_uValue_str;
        float value = interpolate(openValue, maxValue, 0.0f);
        float weight = clampedBlinkWeight(value, maxValue);
        setMorph(uFGBlinkLeftEyeMorphIndex_uValue_str, weight);
        setMorph(uFGBlinkRightEyeMorphIndex_uValue_str, weight);
      }
      break;
    case BSFaceGenAnimationData::Closing: {
      float amount = 1.0f;
      if (timer > afDeltaTime) {
        timer -= afDeltaTime;
        amount -= fBlinkDownTimeRecip * timer;
      } else {
        timer = fBlinkUpTime_uValue_str;
        blinkState = BSFaceGenAnimationData::Opening;
      }
      {
        float maxValue = fFGBlinkClosedValue_uValue_str;
        float value = interpolate(openValue, maxValue, amount);
        float weight = clampedBlinkWeight(value, maxValue);
        setMorph(uFGBlinkLeftEyeMorphIndex_uValue_str, weight);
        setMorph(uFGBlinkRightEyeMorphIndex_uValue_str, weight);
      }
      break;
    }
    case BSFaceGenAnimationData::Opening: {
      float amount = 0.0f;
      if (timer > afDeltaTime) {
        timer -= afDeltaTime;
        amount = fBlinkUpTimeRecip * timer;
      } else {
        timer = BSRandom_Float(fBlinkDelayMin_uValue_str, fBlinkDelayMax_uValue_str);
        blinkState = BSFaceGenAnimationData::Waiting;
      }
      BlinkEyes(amount);
      break;
    }
    case BSFaceGenAnimationData::Reset:
      timer = BSRandom_Float(fBlinkDelayMin_uValue_str, fBlinkDelayMax_uValue_str);
      blinkState = BSFaceGenAnimationData::Waiting;
      break;
    case BSFaceGenAnimationData::Forced:
      if (forceClosed) {
        float amount = 1.0f;
        if (timer > afDeltaTime) {
          timer -= afDeltaTime;
          amount -= fBlinkDownTimeRecip * timer;
        }
        BlinkEyes(amount);
      } else {
        timer = fBlinkUpTime_uValue_str;
        blinkState = BSFaceGenAnimationData::Opening;
      }
      break;
    }
    blinkTimer = timer;
  }
}
}   // namespace ns_BSFaceGenAnimationData_UpdateBlinking

// @f4 0x1406685f0  shared/facegen/BSFaceGenAnimationData.cpp:175
namespace ns_BSFaceGenAnimationData_dtor {
// src: RTTI vtable ??_7BSFaceGenAnimationData@@6B@
extern const void* BSFaceGenAnimationData_vftable[];

struct FaceGenResource;

// Locked list of resources waiting to be released.
struct ResourceReleaseQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// The two release queues the resource manager alternates between.
struct ResourceReleaseQueues
{
    ResourceReleaseQueue queues[2];  // 00
    uint32_t current;                // 30
};

struct ResourceManager
{
    ResourceReleaseQueues& ReleaseQueues() { return *reinterpret_cast<ResourceReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x2700); }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(FaceGenResource* resource);
void BSResource_EntryQueue_Push_LipSynchAnim(ResourceReleaseQueue* queue, FaceGenResource* resource);

struct AnimationHandle
{
    uint32_t id;
    void FaceEmotionalIdles_InstanceData_dtor();
};

struct StringHandle
{
    const char* data;
    void BSFixedString_dtor();
};

struct BSFaceGenAnimationData
{
    const void* const* vtable;

    AnimationHandle& Handle() { return *reinterpret_cast<AnimationHandle*>(reinterpret_cast<uint8_t*>(this) + 0x2a4); }
    FaceGenResource*& Resource() { return *reinterpret_cast<FaceGenResource**>(reinterpret_cast<uint8_t*>(this) + 0x2c0); }
    StringHandle& Name() { return *reinterpret_cast<StringHandle*>(reinterpret_cast<uint8_t*>(this) + 0x2d0); }

    void BSFaceGenAnimationData_dtor();
};

// Base class destructor.
void NiExtraData_dtor(BSFaceGenAnimationData* data);

// Destructor body: releases the name, hands the resource to the deferred release queue, frees the handle.
void BSFaceGenAnimationData::BSFaceGenAnimationData_dtor()
{
    vtable = BSFaceGenAnimationData_vftable;
    Name().BSFixedString_dtor();
    FaceGenResource* resource = Resource();
    if (resource)
    {
        ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(resource))
        {
            ResourceReleaseQueues& queues = manager->ReleaseQueues();
            uint32_t next = queues.current + 1;
            const uint32_t* nextIndex = &next;
            BSResource_EntryQueue_Push_LipSynchAnim(&queues.queues[*nextIndex & 1], resource);
        }
    }
    Handle().FaceEmotionalIdles_InstanceData_dtor();
    NiExtraData_dtor(this);
}
}   // namespace ns_BSFaceGenAnimationData_dtor

// @f4 0x140668690  shared/facegen/BSFaceGenAnimationData.cpp:135
namespace ns_BSFaceGenAnimationData_Tag {
extern int S2_BSFaceGenAnimationData;
extern unsigned char tag_BSFaceGenAnimationData[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSFaceGenAnimationData_Tag_tag();

void* BSFaceGenAnimationData_Tag()
{
    if ((S2_BSFaceGenAnimationData & 1) == 0)
    {
        S2_BSFaceGenAnimationData = S2_BSFaceGenAnimationData | 1;
        BSFixedString_ctor_char(tag_BSFaceGenAnimationData, "FAD");
        atexit_atonexit(atexit_BSFaceGenAnimationData_Tag_tag);
    }
    return tag_BSFaceGenAnimationData;
}
}   // namespace ns_BSFaceGenAnimationData_Tag

// @f4 0x140668770  shared/facegen/BSFaceGenAnimationData.cpp:130
namespace ns_BSFaceGenAnimationData_GetSpeechDelay {
extern float fSpeechDelay_uValue_str;

float BSFaceGenAnimationData_GetSpeechDelay()
{
    return fSpeechDelay_uValue_str;
}
}   // namespace ns_BSFaceGenAnimationData_GetSpeechDelay

// @f4 0x140668800  shared/facegen/BSFaceGenAnimationData.cpp:269
namespace ns_BSFaceGenAnimationData_ResetCurrentMorphsForDeath {
struct BSFaceGenAnimationData;

struct BSFaceGenAnimationData
{
	char pad00[0x2a8];
	unsigned int eBlinkState;
	float fBlinkTime;
    void ResetCurrentMorphsForDeath(float afArg1);
};

unsigned __int64 BSFaceGenAnimationData_ResetCurrentMorphs();

void BSFaceGenAnimationData::ResetCurrentMorphsForDeath(float afTime)
{
	unsigned __int64 resetCurrentMorphs = BSFaceGenAnimationData_ResetCurrentMorphs();
	unsigned __int64 v0 = resetCurrentMorphs;
	eBlinkState = 5;
	fBlinkTime = afTime;
}
}   // namespace ns_BSFaceGenAnimationData_ResetCurrentMorphsForDeath

// @f4 0x140668900  shared/facegen/BSFaceGenAnimationData.cpp:767
namespace ns_BSFaceGenAnimationData_TransitionToExpression {
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern float fDefaultEmotionTransitionTime_uValue_str;
extern float fVATSEmotionTransitionTime_uValue_str;

int FaceEmotionalIdles_TransitionToState(void* arg, void* field, float tolerance);
void BSFixedString_operator_assign(void* target, void* arg);

struct BSFaceGenAnimationData
{
    uint8_t unk000[0x2a4];
    uint8_t field2a4;
    uint8_t unk2a5[0x2d0 - 0x2a5];
    uint8_t target2d0;
    bool TransitionToExpression(void* arg);
};

bool BSFaceGenAnimationData::TransitionToExpression(void* arExpression)
{
    void* global = BSTSingletonSDMBase_pinstanceS_VATS;
    float tolerance = fDefaultEmotionTransitionTime_uValue_str;
    if (*(int*)((uint8_t*)global + 0x40) != 0)
        tolerance = fVATSEmotionTransitionTime_uValue_str;

    int result = FaceEmotionalIdles_TransitionToState(arExpression, &field2a4, tolerance);
    if (result == -1)
        return true;
    if (result == 0)
        BSFixedString_operator_assign(&target2d0, arExpression);
    else
        return false;
    return true;
}
}   // namespace ns_BSFaceGenAnimationData_TransitionToExpression

// @f4 0x140668980  shared/facegen/BSFaceGenAnimationData.cpp:795
struct BSFaceGenAnimationData;

struct BSFaceGenAnimationData
{
    uint8_t pad0[0x2a4];
    unsigned char m8; // +0x8
    void GetEmotionalExpression();
};

void FaceEmotionalIdles_GetCurrentExpression(void*);

void BSFaceGenAnimationData::GetEmotionalExpression()
{
    FaceEmotionalIdles_GetCurrentExpression(&m8);
}

// @f4 0x140668e70  shared/facegen/BSFaceGenAnimationData.cpp:588
namespace ns_BSFaceGenAnimationData_SetLipSynchAnimResource {
extern "C" void BSResource_RHandleType_operator_assign_TESObjectREFR(void* self);
extern "C" void FaceEmotionalIdles_TransitionForDialogue(void* a, void* b, float c);
extern "C" void FaceEmotionalIdles_TransitionToState(void* a, void* b, float c);

struct BSFaceGenAnimationData {
    uint8_t unk00[0x2a0];
    uint32_t fCurrentSpeechTime;
    uint8_t unk2a4[0x1c];
    void* hLipSynchAnim;
    uint8_t unk2c8[8];
    uint8_t unk2d0[0x10];
    uint32_t ucLipSynchState;
};

extern "C" void BSFaceGenAnimationData_SetLipSynchAnimResource(BSFaceGenAnimationData* self)
{
    BSResource_RHandleType_operator_assign_TESObjectREFR(&self->hLipSynchAnim);
    void* p = self->hLipSynchAnim;
    if (p != nullptr) {
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0xc);
        v &= 0x70000000U;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        v += 0xd0000000U;
        if ((v & 0xefffffffU) == 0) {
            FaceEmotionalIdles_TransitionForDialogue(&self->unk2d0, &self->unk2a4, 0.5f);
            self->ucLipSynchState = 1;
            self->fCurrentSpeechTime = 0;
            return;
        }
    }
    if (self->ucLipSynchState != 3U) {
        FaceEmotionalIdles_TransitionToState(&self->unk2d0, &self->unk2a4, 0.1f);
        self->ucLipSynchState = 2;
    }
}
}   // namespace ns_BSFaceGenAnimationData_SetLipSynchAnimResource

// @f4 0x140668f30  shared/facegen/BSFaceGenAnimationData.cpp:806
struct BlinkStateOwner
{
    uint8_t unk000[0x2a8];
    int32_t blinkState;
};

extern const char str_PreBlink[];
extern const char str_BlinkDown[];
extern const char str_BlinkUp[];
extern const char str_NoBlink_LookingDown[];
extern const char str_BlinkDead[];
extern const char str_PreDead[];

const char* BSFaceGenAnimationData_GetBlinkStateString(BlinkStateOwner* owner)
{
    const char* names[6];
    names[0] = str_PreBlink;
    names[1] = str_BlinkDown;
    names[2] = str_BlinkUp;
    names[3] = str_NoBlink_LookingDown;
    names[4] = str_BlinkDead;
    names[5] = str_PreDead;
    return names[owner->blinkState];
}

// @f4 0x140668fa0  shared/facegen/BSFaceGenAnimationData.cpp:472
namespace ns_BSFaceGenAnimationUtils_UpdateChannelsFromLipFile_ctor_BSFaceGenAnimationData {
extern float fBlendInTimeAtStartOfLine_uValue_str;
extern float fBlendOutTimeAtEndOfLine_uValue_str;

struct UpdateChannelsFromLipFile
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
};

UpdateChannelsFromLipFile* BSFaceGenAnimationUtils_UpdateChannelsFromLipFile_ctor_BSFaceGenAnimationData(UpdateChannelsFromLipFile* object, uint64_t arhLip, uint64_t ahSound, uint64_t apSpeechChannelData, uint32_t auiNumChannels, float afCurrentSpeechTime)
{
    object->unknown000 = arhLip;
    object->unknown008 = ahSound;
    object->unknown010 = apSpeechChannelData;
    object->unknown018 = 0;
    object->unknown020 = auiNumChannels;
    object->unknown024 = afCurrentSpeechTime;
    object->unknown028 = fBlendInTimeAtStartOfLine_uValue_str;
    object->unknown02c = fBlendOutTimeAtEndOfLine_uValue_str;
    object->unknown030 = 0;
    return object;
}
}   // namespace ns_BSFaceGenAnimationUtils_UpdateChannelsFromLipFile_ctor_BSFaceGenAnimationData

// @f4 0x140668ff0  shared/facegen/BSFaceGenAnimationData.cpp:486
namespace ns_BSFaceGenAnimationUtils_UpdateChannelsFromLipFile_ctor_SEX {
extern float fBlendInTimeAtStartOfLine_uValue_str;
extern float fBlendOutTimeAtEndOfLine_uValue_str;

struct UpdateChannelsFromLipFile
{
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    uint32_t field020;
    float field024;
    float field028;
    float field02c;
    uint32_t field030;
};

UpdateChannelsFromLipFile* BSFaceGenAnimationUtils_UpdateChannelsFromLipFile_ctor_SEX(UpdateChannelsFromLipFile* object, uint64_t arhLip, uint64_t ahSound, uint64_t apSpeechChannelData, uint32_t auiNumChannels, float afCurrentSpeechTime, uint64_t apEmotionalData, uint32_t aeSex)
{
    object->field000 = arhLip;
    object->field008 = ahSound;
    object->field010 = apSpeechChannelData;
    object->field018 = apEmotionalData;
    object->field020 = auiNumChannels;
    object->field024 = afCurrentSpeechTime;
    object->field028 = fBlendInTimeAtStartOfLine_uValue_str;
    object->field02c = fBlendOutTimeAtEndOfLine_uValue_str;
    object->field030 = aeSex;
    return object;
}
}   // namespace ns_BSFaceGenAnimationUtils_UpdateChannelsFromLipFile_ctor_SEX

// @f4 0x140669050  shared/facegen/BSFaceGenAnimationData.cpp:496
namespace ns_BSFaceGenAnimationUtils_UpdateChannelsFromLip {
extern unsigned char BSSoundHandle_IsValid(const BSSoundHandle *);
class LipSynchAnim {
public:
  unsigned iNumFrames;
  float Duration() const { return iNumFrames * (1.0f / 30.0f); }
  bool IsOldVersion() const;
  bool GetPhonemesForTime(float, float *, unsigned, SEX);
};
// src: PC_PDB_2019 bscore/bscoremath.h:141; Value is volatile unsigned int.
template<class T> class BSTAtomicValue {
public:
  operator T() const { return Value; }
  T Value;
};
struct LipResourceEntry {
  unsigned fileID[3];
  BSTAtomicValue<volatile unsigned> Ctrl; // src: PC_PDB_2019 BSResource::EntryBase +0xc
  void *pStream;
  LipResourceEntry *pNext;
  LipSynchAnim *Data;
};
struct LipResourceHandle {
  LipResourceEntry *entry;
  bool IsReady() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
namespace FaceEmotionalIdles {
struct InstanceData { unsigned uiInstanceHandle; };
extern const BSFixedString &GetCurrentExpression(const InstanceData &);
extern bool GetValuesForState(const BSFixedString &, float *);
}
extern float fSpeechDelay_uValue_str, fBlendInTimeAtStartOfLineGenerated_uValue_str, fBlendInTimeAtStartOfLineGeneratedLips_uValue_str;
extern bool bBlendPCapEmotions_uValue_str;
extern bool BlendOutLipFile(float, float, float *, unsigned);
extern void BlendInLipFile_float_uint(float, float, float *, unsigned, bool);

namespace BSFaceGenAnimationUtils {
struct UpdateChannelsFromLipFile {
  const LipResourceHandle &hLip;
  BSSoundHandle hSound;
  float *pSpeechChannelData, *pEmotionalData;
  unsigned uiNumChannels;
  float fCurrentTime;
  const float fBlendInTime, fBlendOutTime;
  SEX eSex;
};
enum UpdateFromLipResult { Unavailable = -1, Playing, Finished };
// src: PC_PDB_2019 0x140669050
UpdateFromLipResult UpdateChannelsFromLip(UpdateChannelsFromLipFile &arData,
    float afDeltaTime, const FaceEmotionalIdles::InstanceData &arEmotionalData) {
  if (!arData.hLip.IsReady())
    return Unavailable;
  LipSynchAnim *lip = arData.hLip.entry->Data;
  float duration = lip ? lip->Duration() : 0.0f;
  float time = 0.0f, offset = 0.0f;
  if (!BSSoundHandle_IsValid(&arData.hSound)) {
    time = arData.fCurrentTime + afDeltaTime;
  } else if (arData.hSound.IsPlaying()) {
    offset = lip && lip->IsOldVersion() ? fSpeechDelay_uValue_str : 0.0f;
    time = arData.hSound.GetPlaybackPosition() * 0.001f + offset;
    if (arData.fCurrentTime >= time)
      time = arData.fCurrentTime + afDeltaTime;
  }
  float blendIn = lip && lip->IsOldVersion() ? fBlendInTimeAtStartOfLineGenerated_uValue_str : arData.fBlendInTime;
  UpdateFromLipResult result;
  if (lip && !(time >= duration - 1.0f / 30.0f)) {
    if (time > lip->Duration() - arData.fBlendOutTime &&
        lip->Duration() > arData.fBlendOutTime + blendIn) {
      lip->GetPhonemesForTime(time, arData.pSpeechChannelData, arData.uiNumChannels, arData.eSex);
      float elapsed = time - (lip->Duration() - arData.fBlendOutTime);
      bool active = BlendOutLipFile(arData.fBlendOutTime, elapsed, arData.pSpeechChannelData, arData.uiNumChannels);
      if (arData.pEmotionalData && bBlendPCapEmotions_uValue_str) {
        float stateData[54];
        if (!lip->IsOldVersion() && arEmotionalData.uiInstanceHandle != ~0u &&
            FaceEmotionalIdles::GetValuesForState(FaceEmotionalIdles::GetCurrentExpression(arEmotionalData), stateData))
          memcpy_s(arData.pEmotionalData, sizeof(stateData), stateData, sizeof(stateData));
        float weight = elapsed / arData.fBlendOutTime;
        for (unsigned i = 0; i < arData.uiNumChannels; ++i)
          arData.pEmotionalData[i] *= weight;
      }
      result = static_cast<unsigned char>(active) ? Playing : Finished;
    } else {
      unsigned active = lip->GetPhonemesForTime(time, arData.pSpeechChannelData, arData.uiNumChannels, arData.eSex);
      if (!(time >= blendIn + offset) && lip->Duration() > blendIn + arData.fBlendOutTime) {
        float elapsed = time - offset;
        float weight = elapsed / blendIn;
        float lips = elapsed / fBlendInTimeAtStartOfLineGeneratedLips_uValue_str;
        if (lips > 1.0f) lips = 1.0f;
        else if (!(lips >= 0.0f)) lips = 0.0f;
        BlendInLipFile_float_uint(weight, lips, arData.pSpeechChannelData, arData.uiNumChannels, lip->IsOldVersion());
        if (arData.pEmotionalData && bBlendPCapEmotions_uValue_str) {
          float emotional = 1.0f - weight;
          for (unsigned i = 0; i < arData.uiNumChannels; ++i)
            arData.pEmotionalData[i] *= emotional;
        }
      } else if (arData.pEmotionalData && bBlendPCapEmotions_uValue_str)
        memset(arData.pEmotionalData, 0, arData.uiNumChannels * sizeof(float));
      result = static_cast<unsigned char>(active) ? Playing : Finished;
    }
  } else {
    memset(arData.pSpeechChannelData, 0, arData.uiNumChannels * sizeof(float));
    result = time - afDeltaTime > duration ? Finished : Playing;
  }
  arData.fCurrentTime = time;
  return result;
}
}
}   // namespace ns_BSFaceGenAnimationUtils_UpdateChannelsFromLip

// @f4 0x140669490  game/ai/AIProcess.h:1380
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSFaceGenAnimationData_lambda_5e1bb7e9_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x1406694c0  game/ai/AIProcess.h:1395
namespace ns_BSFaceGenAnimationData_lambda_7e4e145a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSFaceGenAnimationData_lambda_7e4e145a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_7e4e145a_operator_call

// @f4 0x140669660  shared/facegen/BSFaceGenAnimationData.cpp:226
extern float fBlendInTimeRecip;   // the blend speed that goes with fBlendInTimeAtStartOfLine

// src: reasoned name (the handler BSFaceGenAnimationData::InitSDM installs for fBlendInTimeAtStartOfLine)
void OnBlendInTimeChanged(const Setting& setting)
{
    const float time = setting.Float();
    if (time > 0.001f)
        fBlendInTimeRecip = 1.0f / time;
    else
        fBlendInTimeRecip = 0.0f;
}

// @f4 0x1406696a0  shared/facegen/BSFaceGenAnimationData.cpp:412
namespace ns_BlendInLipFile {
// BlendInLipFile_float_uint: 287 bytes.
// Real name (PC_PDB_2019): `anonymous namespace'::BlendInLipFile
// Declaration: void `anonymous namespace'::BlendInLipFile(float afWeight, float afWeightLips, float* apModify, unsigned int auiNumValues, bool abGenerated)
// Original source file: Shared/FaceGen/BSFaceGenAnimationData.cpp
// Tag it: // src: PC_PDB_2019 0x1406696a0
// Read it with `python3 f4check.py --disasm 0x1406696a0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1406696a0

namespace {
typedef struct {
    unsigned char generated;
    unsigned char pad[15];
} LipEntry;
}

extern "C" const LipEntry BSFaceGenMorphData_Morphs_0_bBlendIn[];

namespace {
void BlendInLipFile(float afWeight, float afWeightLips, float* apModify,
                    unsigned int auiNumValues, bool abGenerated)
{
    unsigned int i = 0;
    for (; i < auiNumValues; ++i) {
        apModify[i] *= (abGenerated && !BSFaceGenMorphData_Morphs_0_bBlendIn[i].generated) ? afWeightLips : afWeight;
    }
}
}
}   // namespace ns_BlendInLipFile

// @f4 0x140669930  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenAnimationData_lambda_e76ed0ee_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenAnimationData_lambda_e76ed0ee_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_e76ed0ee_operator_call

// @f4 0x1406699b0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenAnimationData_lambda_1000518a_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140669a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenAnimationData_lambda_b6d06c61_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSFaceGenAnimationData_lambda_b6d06c61_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_b6d06c61_operator_call

// @f4 0x140669a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenAnimationData_lambda_b6d06c61_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSFaceGenAnimationData_lambda_b6d06c61_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_b6d06c61_helper_func_cdecl

// @f4 0x140669ad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenAnimationData_lambda_10572e4a_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BSFaceGenAnimationData_lambda_10572e4a_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_10572e4a_operator_call

// @f4 0x140669b20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenAnimationData_lambda_10572e4a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenAnimationData_lambda_10572e4a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_10572e4a_helper_func_cdecl

// @f4 0x140669ba0  game/ai/AIProcess.h:1441
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}

// @f4 0x140669be0  game/ai/AIProcess.h:1453
namespace ns_BSFaceGenAnimationData_lambda_0aceac51_operator_call {
// The item appended by the shared array-append routine.
struct AppendedItem;

// Appends an item to a dynamic array; the second argument is the source item.
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* array, const AppendedItem* item);

struct OwnerHolder {
    void* array;          // +0x00
};

struct OwnerRoot {
    OwnerHolder* holder;  // +0x00
};

// src: reasoned name -- forwards an item to the array held by a nested owner.
int AppendViaOwner(OwnerRoot* root, const AppendedItem* arEquippedItem) {
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(root->holder->array, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_0aceac51_operator_call

// @f4 0x140669c20  game/ai/AIProcess.h:1441
namespace ns_BSFaceGenAnimationData_lambda_3cef1b28_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BSFaceGenAnimationData_lambda_3cef1b28_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenAnimationData_lambda_3cef1b28_operator_call

// @f4 0x140669c90
namespace ns_BSFaceGenAnimationData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFaceGenAnimationData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenAnimationData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFaceGenAnimationData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSFaceGenAnimationData_scalar_deleting_dtor

// @f4 0x140669cf0  shared/facegen/BSFaceGenAnimationData.h:70
namespace ns_BSFaceGenAnimationData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSFaceGenAnimationData_ms_RTTI;

class BSFaceGenAnimationData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenAnimationData::GetRTTI() const
{
    return &BSFaceGenAnimationData_ms_RTTI;
}
}   // namespace ns_BSFaceGenAnimationData_GetRTTI

// @f4 0x140669d00  game/ai/FaceEmotionalIdles.h:36
bool FaceEmotionalIdles_InstanceData_IsValid(const int* value)
{
    return *value != -1;
}

// @f4 0x140669d10  shared/facegen/BSFaceGenManager.h:173
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x34F0.
uint8_t BSFaceGenManager_QUseProceduralEyeBlinking(void* object)
{
    return *(static_cast<char*>(object) + 0x34F0);
}

// @f4 0x142a51ab0  shared/facegen/BSFaceGenAnimationData.cpp:39
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char BSFaceGenAnimationData_ms_RTTI[];
extern unsigned char NiExtraData_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, void*);

void init_BSFaceGenAnimationData_ms_RTTI()
{
    NiRTTI_ctor(BSFaceGenAnimationData_ms_RTTI, "BSFaceGenAnimationData", NiExtraData_ms_RTTI);
}

// @f4 0x142a51ad0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSFaceGenAnimationData {
extern float DEG_1_BSFaceGenAnimationData;
extern float real_41700000;
extern float DEG_15_BSFaceGenAnimationData;

void init_DEG_15_BSFaceGenAnimationData()
{
	DEG_15_BSFaceGenAnimationData = real_41700000 * DEG_1_BSFaceGenAnimationData;
}
}   // namespace ns_init_DEG_15_BSFaceGenAnimationData

// @f4 0x142a51af0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSFaceGenAnimationData {
extern float DEG_TO_RAD_BSFaceGenAnimationData;
extern float DEG_1_BSFaceGenAnimationData;

void init_DEG_1_BSFaceGenAnimationData()
{
    DEG_1_BSFaceGenAnimationData = DEG_TO_RAD_BSFaceGenAnimationData;
}
}   // namespace ns_init_DEG_1_BSFaceGenAnimationData

// @f4 0x142a51b10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSFaceGenAnimationData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSFaceGenAnimationData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSFaceGenAnimationData, 0);
}

// @f4 0x142a51b20  shared/facegen/BSFaceGenAnimationData.cpp:108


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the GameSettingCollection singleton
extern Setting bAllowBlinksDuringSpeech;   // GameSetting "bAllowBlinksDuringSpeech"
void SettingT_GameSettingCollection_InitCollection();   // creates the GameSettingCollection singleton on first use
void atexit_bAllowBlinksDuringSpeech();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "bAllowBlinksDuringSpeech": registers it with the GameSettingCollection.
// src: STRING "bAllowBlinksDuringSpeech" (the key of the setting at bAllowBlinksDuringSpeech)
void InitGameSetting_bAllowBlinksDuringSpeech()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&bAllowBlinksDuringSpeech);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bAllowBlinksDuringSpeech);
}

// @f4 0x142a51c50  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSFaceGenAnimationData {
extern float fHk2BSScaleSC_BSFaceGenAnimationData;
extern float fBS2HkScaleSC_BSFaceGenAnimationData;

float init_bhkConvert_fBS2HkScaleSC_BSFaceGenAnimationData()
{
    fBS2HkScaleSC_BSFaceGenAnimationData = 1.0f / fHk2BSScaleSC_BSFaceGenAnimationData;
    return 1.0f / fHk2BSScaleSC_BSFaceGenAnimationData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSFaceGenAnimationData

// @f4 0x142a52d80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSFaceGenAnimationData {
extern float DEG_15_BSFaceGenAnimationData;
extern float fMaxAngleToConsiderForwardC_BSFaceGenAnimationData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSFaceGenAnimationData()
{
    fMaxAngleToConsiderForwardC_BSFaceGenAnimationData = DEG_15_BSFaceGenAnimationData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSFaceGenAnimationData

// @f4 0x142a52da0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenAnimationData {
extern float DEG_15_BSFaceGenAnimationData;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenAnimationData;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenAnimationData()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenAnimationData = DEG_15_BSFaceGenAnimationData;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenAnimationData

// @f4 0x142a52f10  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSFaceGenAnimationData;
extern float fSmallAngleS_BSFaceGenAnimationData;

void init_Movement_Constants_fSmallAngleS_BSFaceGenAnimationData()
{
    fSmallAngleS_BSFaceGenAnimationData = DEG_1_BSFaceGenAnimationData;
}

// @f4 0x142a52f30  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenAnimationData {
extern float DEG_1_BSFaceGenAnimationData;
extern float fSmallAngleSpeedS_BSFaceGenAnimationData;

void init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenAnimationData()
{
    fSmallAngleSpeedS_BSFaceGenAnimationData = DEG_1_BSFaceGenAnimationData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenAnimationData

// @f4 0x142a530a0  shared/facegen/BSFaceGenAnimationData.cpp:110
namespace ns_init_sNeutralEmotionalState {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the GameSettingCollection singleton
extern Setting sNeutralEmotionalState;   // GameSetting "sDefaultEmotionalState"
void SettingT_GameSettingCollection_InitCollection();   // creates the GameSettingCollection singleton on first use
void atexit_sNeutralEmotionalState();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "sDefaultEmotionalState": registers it with the GameSettingCollection.
// src: STRING "sDefaultEmotionalState" (the key of the setting at sNeutralEmotionalState)
void InitGameSetting_sDefaultEmotionalState()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&sNeutralEmotionalState);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sNeutralEmotionalState);
}
}   // namespace ns_init_sNeutralEmotionalState

// @f4 0x142a53100  shared/facegen/BSFaceGenAnimationData.cpp:101
namespace ns_init_uFGBlinkLeftEyeMorphIndex {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the GameSettingCollection singleton
extern Setting uFGBlinkLeftEyeMorphIndex;   // GameSetting "uFGBlinkLeftEyeMorphIndex"
void SettingT_GameSettingCollection_InitCollection();   // creates the GameSettingCollection singleton on first use
void atexit_uFGBlinkLeftEyeMorphIndex();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uFGBlinkLeftEyeMorphIndex": registers it with the GameSettingCollection.
// src: STRING "uFGBlinkLeftEyeMorphIndex" (the key of the setting at uFGBlinkLeftEyeMorphIndex)
void InitGameSetting_uFGBlinkLeftEyeMorphIndex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&uFGBlinkLeftEyeMorphIndex);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uFGBlinkLeftEyeMorphIndex);
}
}   // namespace ns_init_uFGBlinkLeftEyeMorphIndex

// @f4 0x142a53160  shared/facegen/BSFaceGenAnimationData.cpp:102


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the GameSettingCollection singleton
extern Setting uFGBlinkRightEyeMorphIndex;   // GameSetting "uFGBlinkRightEyeMorphIndex"
void SettingT_GameSettingCollection_InitCollection();   // creates the GameSettingCollection singleton on first use
void atexit_uFGBlinkRightEyeMorphIndex();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uFGBlinkRightEyeMorphIndex": registers it with the GameSettingCollection.
// src: STRING "uFGBlinkRightEyeMorphIndex" (the key of the setting at uFGBlinkRightEyeMorphIndex)
void InitGameSetting_uFGBlinkRightEyeMorphIndex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&uFGBlinkRightEyeMorphIndex);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uFGBlinkRightEyeMorphIndex);
}

// @f4 0x142a531c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSFaceGenAnimationData {
extern float fBS2HkScaleSC_BSFaceGenAnimationData;
extern float vBS2HkScaleSC_BSFaceGenAnimationData;
extern float vBS2HkScaleSC_m128_f32_1_BSFaceGenAnimationData;
extern float vBS2HkScaleSC_m128_f32_2_BSFaceGenAnimationData;

void init_bhkConvert_vBS2HkScaleSC_BSFaceGenAnimationData()
{
	vBS2HkScaleSC_BSFaceGenAnimationData = fBS2HkScaleSC_BSFaceGenAnimationData;
	vBS2HkScaleSC_m128_f32_1_BSFaceGenAnimationData = fBS2HkScaleSC_BSFaceGenAnimationData;
	vBS2HkScaleSC_m128_f32_2_BSFaceGenAnimationData = fBS2HkScaleSC_BSFaceGenAnimationData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSFaceGenAnimationData

// @f4 0x142a531f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSFaceGenAnimationData {
extern float fHk2BSScaleSC_BSFaceGenAnimationData;
extern float vHk2BSScaleSC_BSFaceGenAnimationData;
extern float vHk2BSScaleSC_m128_f32_1_BSFaceGenAnimationData;
extern float vHk2BSScaleSC_m128_f32_2_BSFaceGenAnimationData;

void init_bhkConvert_vHk2BSScaleSC_BSFaceGenAnimationData()
{
	vHk2BSScaleSC_BSFaceGenAnimationData = fHk2BSScaleSC_BSFaceGenAnimationData;
	vHk2BSScaleSC_m128_f32_1_BSFaceGenAnimationData = fHk2BSScaleSC_BSFaceGenAnimationData;
	vHk2BSScaleSC_m128_f32_2_BSFaceGenAnimationData = fHk2BSScaleSC_BSFaceGenAnimationData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSFaceGenAnimationData

// @f4 0x142bb61b0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bb6250
namespace ns_atexit_bAllowBlinksDuringSpeech {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "bAllowBlinksDuringSpeech".
extern SettingT<GameSettingCollection> bAllowBlinksDuringSpeech;

// Exit-time destructor of the game setting "bAllowBlinksDuringSpeech".  src: STRING "bAllowBlinksDuringSpeech" (the setting's key)
void DestroyGameSetting_bAllowBlinksDuringSpeech()
{
    bAllowBlinksDuringSpeech.~SettingT();
}
}   // namespace ns_atexit_bAllowBlinksDuringSpeech

// @f4 0x142bb62d0
namespace ns_atexit_fAllowedBlendLipMorphOutSpeedPerSecond {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fAllowedBlendLipMorphOutSpeedPerSecond".
extern SettingT<GameSettingCollection> fAllowedBlendLipMorphOutSpeedPerSecond;

// Exit-time destructor of the game setting "fAllowedBlendLipMorphOutSpeedPerSecond".  src: STRING "fAllowedBlendLipMorphOutSpeedPerSecond" (the setting's key)
void DestroyGameSetting_fAllowedBlendLipMorphOutSpeedPerSecond()
{
    fAllowedBlendLipMorphOutSpeedPerSecond.~SettingT();
}
}   // namespace ns_atexit_fAllowedBlendLipMorphOutSpeedPerSecond

// @f4 0x142bb6310
namespace ns_atexit_fBlendInTimeAtStartOfLine {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlendInTimeAtStartOfLine".
extern SettingT<GameSettingCollection> fBlendInTimeAtStartOfLine;

// Exit-time destructor of the game setting "fBlendInTimeAtStartOfLine".  src: STRING "fBlendInTimeAtStartOfLine" (the setting's key)
void DestroyGameSetting_fBlendInTimeAtStartOfLine()
{
    fBlendInTimeAtStartOfLine.~SettingT();
}
}   // namespace ns_atexit_fBlendInTimeAtStartOfLine

// @f4 0x142bb6350
namespace ns_atexit_fBlendInTimeAtStartOfLineGenerated {
struct GameSetting;

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

struct GameSetting
{
    const void* const* dispatchTable;
};

extern const void* const SettingT_GameSettingCollection_vftable[];
extern GameSetting fBlendInTimeAtStartOfLineGenerated;
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(GameSetting* setting);

void atexit_fBlendInTimeAtStartOfLineGenerated()
{
    fBlendInTimeAtStartOfLineGenerated.dispatchTable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&fBlendInTimeAtStartOfLineGenerated);
    Setting_dtor(&fBlendInTimeAtStartOfLineGenerated);
}
}   // namespace ns_atexit_fBlendInTimeAtStartOfLineGenerated

// @f4 0x142bb6390
namespace ns_atexit_fBlendInTimeAtStartOfLineGeneratedLips {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlendInTimeAtStartOfLineGeneratedLips".
extern SettingT<GameSettingCollection> fBlendInTimeAtStartOfLineGeneratedLips;

// Exit-time destructor of the game setting "fBlendInTimeAtStartOfLineGeneratedLips".  src: STRING "fBlendInTimeAtStartOfLineGeneratedLips" (the setting's key)
void DestroyGameSetting_fBlendInTimeAtStartOfLineGeneratedLips()
{
    fBlendInTimeAtStartOfLineGeneratedLips.~SettingT();
}
}   // namespace ns_atexit_fBlendInTimeAtStartOfLineGeneratedLips

// @f4 0x142bb63d0
namespace ns_atexit_fBlendOutTimeAtEndOfLine {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlendOutTimeAtEndOfLine".
extern SettingT<GameSettingCollection> fBlendOutTimeAtEndOfLine;

// Exit-time destructor of the game setting "fBlendOutTimeAtEndOfLine".  src: STRING "fBlendOutTimeAtEndOfLine" (the setting's key)
void DestroyGameSetting_fBlendOutTimeAtEndOfLine()
{
    fBlendOutTimeAtEndOfLine.~SettingT();
}
}   // namespace ns_atexit_fBlendOutTimeAtEndOfLine

// @f4 0x142bb6410
namespace ns_atexit_fBlinkDelayMax {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlinkDelayMax".
extern SettingT<GameSettingCollection> fBlinkDelayMax;

// Exit-time destructor of the game setting "fBlinkDelayMax".  src: STRING "fBlinkDelayMax" (the setting's key)
void DestroyGameSetting_fBlinkDelayMax()
{
    fBlinkDelayMax.~SettingT();
}
}   // namespace ns_atexit_fBlinkDelayMax

// @f4 0x142bb6450
namespace ns_atexit_fBlinkDelayMin {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlinkDelayMin".
extern SettingT<GameSettingCollection> fBlinkDelayMin;

// Exit-time destructor of the game setting "fBlinkDelayMin".  src: STRING "fBlinkDelayMin" (the setting's key)
void DestroyGameSetting_fBlinkDelayMin()
{
    fBlinkDelayMin.~SettingT();
}
}   // namespace ns_atexit_fBlinkDelayMin

// @f4 0x142bb6490
namespace ns_atexit_fBlinkDownTime {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlinkDownTime".
extern SettingT<GameSettingCollection> fBlinkDownTime;

// Exit-time destructor of the game setting "fBlinkDownTime".  src: STRING "fBlinkDownTime" (the setting's key)
void DestroyGameSetting_fBlinkDownTime()
{
    fBlinkDownTime.~SettingT();
}
}   // namespace ns_atexit_fBlinkDownTime

// @f4 0x142bb64d0
namespace ns_atexit_fBlinkUpTime {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlinkUpTime".
extern SettingT<GameSettingCollection> fBlinkUpTime;

// Exit-time destructor of the game setting "fBlinkUpTime".  src: STRING "fBlinkUpTime" (the setting's key)
void DestroyGameSetting_fBlinkUpTime()
{
    fBlinkUpTime.~SettingT();
}
}   // namespace ns_atexit_fBlinkUpTime

// @f4 0x142bb6510
namespace ns_atexit_fDefaultDialogueEmotionTransitionTime {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fDefaultDialogueEmotionTransitionTime".
extern SettingT<GameSettingCollection> fDefaultDialogueEmotionTransitionTime;

// Exit-time destructor of the game setting "fDefaultDialogueEmotionTransitionTime".  src: STRING "fDefaultDialogueEmotionTransitionTime" (the setting's key)
void DestroyGameSetting_fDefaultDialogueEmotionTransitionTime()
{
    fDefaultDialogueEmotionTransitionTime.~SettingT();
}
}   // namespace ns_atexit_fDefaultDialogueEmotionTransitionTime

// @f4 0x142bb6550
namespace ns_atexit_fDefaultEmotionTransitionTime {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fDefaultEmotionTransitionTime".
extern SettingT<GameSettingCollection> fDefaultEmotionTransitionTime;

// Exit-time destructor of the game setting "fDefaultEmotionTransitionTime".  src: STRING "fDefaultEmotionTransitionTime" (the setting's key)
void DestroyGameSetting_fDefaultEmotionTransitionTime()
{
    fDefaultEmotionTransitionTime.~SettingT();
}
}   // namespace ns_atexit_fDefaultEmotionTransitionTime

// @f4 0x142bb6c50
namespace ns_atexit_fFGBlinkClosedValue {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fFGBlinkClosedValue".
extern SettingT<GameSettingCollection> fFGBlinkClosedValue;

// Exit-time destructor of the game setting "fFGBlinkClosedValue".  src: STRING "fFGBlinkClosedValue" (the setting's key)
void DestroyGameSetting_fFGBlinkClosedValue()
{
    fFGBlinkClosedValue.~SettingT();
}
}   // namespace ns_atexit_fFGBlinkClosedValue

// @f4 0x142bb6c90
namespace ns_atexit_fLidsFollowingEyesScale {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fLidsFollowingEyesScale".
extern SettingT<GameSettingCollection> fLidsFollowingEyesScale;

// Exit-time destructor of the game setting "fLidsFollowingEyesScale".  src: STRING "fLidsFollowingEyesScale" (the setting's key)
void DestroyGameSetting_fLidsFollowingEyesScale()
{
    fLidsFollowingEyesScale.~SettingT();
}
}   // namespace ns_atexit_fLidsFollowingEyesScale

// @f4 0x142bb6d50
namespace ns_atexit_fMaxUpDownEyeMovementPerSecondTexCoords {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fMaxUpDownEyeMovementPerSecondTexCoords".
extern SettingT<GameSettingCollection> fMaxUpDownEyeMovementPerSecondTexCoords;

// Exit-time destructor of the game setting "fMaxUpDownEyeMovementPerSecondTexCoords".  src: STRING "fMaxUpDownEyeMovementPerSecondTexCoords" (the setting's key)
void DestroyGameSetting_fMaxUpDownEyeMovementPerSecondTexCoords()
{
    fMaxUpDownEyeMovementPerSecondTexCoords.~SettingT();
}
}   // namespace ns_atexit_fMaxUpDownEyeMovementPerSecondTexCoords

// @f4 0x142bb6d90
namespace ns_atexit_fSpeechDelay {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fSpeechDelay".
extern SettingT<GameSettingCollection> fSpeechDelay;

// Exit-time destructor of the game setting "fSpeechDelay".  src: STRING "fSpeechDelay" (the setting's key)
void DestroyGameSetting_fSpeechDelay()
{
    fSpeechDelay.~SettingT();
}
}   // namespace ns_atexit_fSpeechDelay

// @f4 0x142bb6dd0
namespace ns_atexit_fTimeBetweenHeadtrackSelectAndEyeMove {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fTimeBetweenHeadtrackSelectAndEyeMove".
extern SettingT<GameSettingCollection> fTimeBetweenHeadtrackSelectAndEyeMove;

// Exit-time destructor of the game setting "fTimeBetweenHeadtrackSelectAndEyeMove".  src: STRING "fTimeBetweenHeadtrackSelectAndEyeMove" (the setting's key)
void DestroyGameSetting_fTimeBetweenHeadtrackSelectAndEyeMove()
{
    fTimeBetweenHeadtrackSelectAndEyeMove.~SettingT();
}
}   // namespace ns_atexit_fTimeBetweenHeadtrackSelectAndEyeMove

// @f4 0x142bb6e10
namespace ns_atexit_fVATSEmotionTransitionTime {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fVATSEmotionTransitionTime".
extern SettingT<GameSettingCollection> fVATSEmotionTransitionTime;

// Exit-time destructor of the game setting "fVATSEmotionTransitionTime".  src: STRING "fVATSEmotionTransitionTime" (the setting's key)
void DestroyGameSetting_fVATSEmotionTransitionTime()
{
    fVATSEmotionTransitionTime.~SettingT();
}
}   // namespace ns_atexit_fVATSEmotionTransitionTime

// @f4 0x142bb6e50
namespace ns_atexit_sNeutralEmotionalState {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "sDefaultEmotionalState".
extern SettingT<GameSettingCollection> sNeutralEmotionalState;

// Exit-time destructor of the game setting "sDefaultEmotionalState".  src: STRING "sDefaultEmotionalState" (the setting's key)
void DestroyGameSetting_sDefaultEmotionalState()
{
    sNeutralEmotionalState.~SettingT();
}
}   // namespace ns_atexit_sNeutralEmotionalState

// @f4 0x142bb6e90
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tag_BSFaceGenAnimationData;
void BSFixedString_dtor(void *object);

void atexit_BSFaceGenAnimationData_Tag_tag() { BSFixedString_dtor(&tag_BSFaceGenAnimationData); }

// @f4 0x142bb6ea0
namespace ns_atexit_uFGBlinkLeftEyeMorphIndex {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "uFGBlinkLeftEyeMorphIndex".
extern SettingT<GameSettingCollection> uFGBlinkLeftEyeMorphIndex;

// Exit-time destructor of the game setting "uFGBlinkLeftEyeMorphIndex".  src: STRING "uFGBlinkLeftEyeMorphIndex" (the setting's key)
void DestroyGameSetting_uFGBlinkLeftEyeMorphIndex()
{
    uFGBlinkLeftEyeMorphIndex.~SettingT();
}
}   // namespace ns_atexit_uFGBlinkLeftEyeMorphIndex

// @f4 0x142bb6ee0
namespace ns_atexit_uFGBlinkRightEyeMorphIndex {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "uFGBlinkRightEyeMorphIndex".
extern SettingT<GameSettingCollection> uFGBlinkRightEyeMorphIndex;

// Exit-time destructor of the game setting "uFGBlinkRightEyeMorphIndex".  src: STRING "uFGBlinkRightEyeMorphIndex" (the setting's key)
void DestroyGameSetting_uFGBlinkRightEyeMorphIndex()
{
    uFGBlinkRightEyeMorphIndex.~SettingT();
}
}   // namespace ns_atexit_uFGBlinkRightEyeMorphIndex

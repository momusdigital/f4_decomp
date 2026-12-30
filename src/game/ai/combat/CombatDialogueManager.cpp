// Functions of game/ai/combat/CombatDialogueManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonImplicit.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <float.h>
#include <atomic>
#include <new>
#include "shared/Collector.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/EntryFilter.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/KeyObject.h"
#include "shared/ManagedObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "shared/CombatViewController.h"
#include "BSFixedString.h"
#include "shared/CombatBehaviorTree.h"
#include "shared/BSAudioManager.h"
#include "shared/NiTMallocInterface.h"
#include "shared/NiTArray.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/CombatPathController.h"
#include "shared/Form.h"
#include "types/CombatDelegateBase.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/CombatBehaviorController.h"
#include "types/TESCombatStyle.h"
#include "types/BGSDialogueBranch.h"
#include "types/CombatController.h"
#include "types/CombatDialogueTopicData.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"
#include "types/CombatGroupDetectionListener.h"
#include "enums/BSContainer.h"

// @f4 0x141022c60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatDialogueManager_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatDialogueManager_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatDialogueManager_lambda_3917b636_operator_call

// @f4 0x141022cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDialogueManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatDialogueManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatDialogueManager_lambda_4b841932_operator_call

// @f4 0x141022d00  game/ai/combat/CombatDialogueManager.cpp:162
namespace ns_CombatDialogueManager_StartDialogue_CombatController {
// src: modding community
class TESFile;



// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}

    ~NiPointer()
    {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

protected:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}

    operator bool() const { return this->handle != 0; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer) throw();
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x140ff8fd0
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(T* pointer, BSPointerHandle<T> handle)
        : pointer(pointer), handle(pointer ? BSUntypedPointerHandle_21_5_hNull : handle)
    {}

    T* pointer;
    BSPointerHandle<T> handle;
};

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& source)
    {
        if (source.handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(source.handle, smartPointer);
            pointer = smartPointer.get();
        } else {
            pointer = source.pointer;
        }
    }

    operator T*() const { return pointer; }

private:
    NiPointer<T> smartPointer;
    T* pointer;
};

// src: reasoned names for the combat event delegate table
template <class Key, class Value>
class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint64_t generation;
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;
};

class CombatEventSource {
    BSTHashMap<unsigned, CombatDelegateBase*> delegateMap;
    BSSpinLock eventLock;
    unsigned dispatchDepth;
    bool delegatesChanged;
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase {};

class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

enum COMBAT_STANCE : int;

// src: PC_PDB_2019 0x141022d00
class CombatController : public CombatEventSource {
public:
    CombatHandlePtr<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(spCachedAttacker.get(), hAttacker);
    }

    CombatHandlePtr<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(spCachedTarget.get(), hTarget);
    }

private:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

class CombatDialogueManager {
public:
    bool StartDialogue(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic,
                       bool abInterrupt, float afOverrideTimer) const throw();
    bool StartDialogue(Actor* apAttacker, TESObjectREFR* apTarget, int aiDialogueType,
                       int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const throw();
};

// src: PC_PDB_2019 0x141022d00
bool CombatDialogueManager::StartDialogue(CombatController* apCombatController, int aiDialogueType,
                                          int aiDialogueTopic, bool abInterrupt,
                                          float afOverrideTimer) const throw()
{
    CombatHandlePtrProxy<Actor> spattacker(apCombatController->GetAttacker());
    CombatHandlePtrProxy<Actor> sptarget(apCombatController->GetTarget());
    return StartDialogue(spattacker, sptarget, aiDialogueType, aiDialogueTopic, abInterrupt,
                         afOverrideTimer);
}
}   // namespace ns_CombatDialogueManager_StartDialogue_CombatController

// @f4 0x141022e80  game/ai/combat/CombatDialogueManager.cpp:178
bool CombatDialogueManager_StartDialogue_TESTopicInfo(void*, void*, void*, int, int, void*, float);  // CombatDialogueManager::StartDialogue (src: PDB 1.10.155)
void* CombatDialogueManager_FindDialogue(void*, void*, void*, int, int, bool, float);  // CombatDialogueManager::FindDialogue (src: PDB 1.10.155)

bool CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(void* object, void* entry, void* node, int value, int count, bool flag, float amount)
{
    bool found;
    void* item;

    item = CombatDialogueManager_FindDialogue(object, entry, node, value, count, flag, amount);
    found = CombatDialogueManager_StartDialogue_TESTopicInfo(object, entry, node, value, count, item, -1.0);
    return found;
}

// @f4 0x1410231b0  game/ai/combat/CombatDialogueManager.cpp:256
namespace ns_CombatDialogueManager_FindDialogue {

extern float AITimer_fTimer; // src: reasoned as the clock for dialogue timers

// src: PC_PDB_2019 0x1409baf30


// src: PC_PDB_2019 0x1409baf30 (CombatBlackboard::GetValue<AITimer>)
// The call writes the timer to the supplied buffer and returns a reference to it.
const AITimer& CombatBlackboard_GetValue_AITimer(const CombatBlackboard* apBlackboard, AITimer& arResult,
                            const CombatBlackboardKey<AITimer>& arKey);

// src: PC_PDB_2019 (name); the fields are the two dialogue topic tables of the executable (56 bytes per entry).
struct CombatDialogueTopicData
{
    const char* pName;                                 // 0x00
    const CombatBlackboardKey<AITimer>* pTimerKey;     // 0x08
    Setting* pMinElapsedTime;                          // 0x10
    Setting* pMaxElapsedTime;                          // 0x18
    Setting* pGlobalMaxElapsedTime;                    // 0x20
    Setting* pDistanceMult;                            // 0x28
    int eSpeakerTimerMode;                             // 0x30
    int eListenerTimerMode;                            // 0x34
};


// src: modding community (Gamebryo array layout) and RTTI (template class names).



// src: reasoned prefix layout from the combat group array and global dialogue timer access.
class CombatManager
{
public:
    const CombatBlackboard& GetBlackboard() const { return *pBlackboard; }

    BSReadWriteLock groupLock;
    NiTPrimitiveArray<CombatGroup*> combatGroups;
    CombatGroup* pPlayerCombatGroup;
    CombatBlackboard* pBlackboard;
};

// src: RTTI (class and its nested class, vtables 0x142c92538 and 0x142c92568)
class BSISoundOutputModel
{
public:
    class BSIAttenuationCharacteristics
    {
    public:
        virtual ~BSIAttenuationCharacteristics();
        virtual float GetMaxDistance() const;
    };

    virtual ~BSISoundOutputModel();

    BSIAttenuationCharacteristics* pAttenuation;   // 0x08 of the model
};

// src: RTTI (vtables 0x142c92618 and 0x142c92878): a form with the sound output model at +0x20
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
};

// src: RTTI (class name) and dialogue output selection (object table prefix).
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* defaultObjects[193];
    enum { kDialogueSoundOutput = 192 }; // src: reasoned from the dialogue attenuation lookup
};

// src: PC_PDB_2019 0x1407fa8e0 (type names) and topic table selection (values).
enum DIALOGUE_TYPE : int
{
    DIALOGUE_TYPE_COMBAT = 3,
    DIALOGUE_TYPE_DETECTION = 5
};

enum DIALOGUE_SUBTYPE : int;

// src: PC_PDB_2019 0x1407fa8e0
class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(
        DIALOGUE_TYPE aeDialogueType,
        DIALOGUE_SUBTYPE aeDialogueSubtype,
        TESObjectREFR* apSpeaker,
        TESObjectREFR* apListener,
        TESTopic* apTopic,
        BGSDialogueBranch* apBranch,
        BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x1410b6b10
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apObject, const NiPoint3& arPoint);
};

// src: reasoned from the flag tested before the combat dialogue search.
// Q14: Express the flag as a bit index.
inline bool ActorHasCombatFlag(const Actor* apActor)
{
    return (apActor->uiFlags >> 13) & 1;
}

// src: PC_PDB_2019 (reference methods) and reasoned from the dialogue interrupt check.
// This view supplies the additional reference virtuals needed to query the speaker.
class ActorVTableSlots : public Actor
{
public:
    virtual void Predestroy();
    virtual void ReservedReferenceSlot();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool HasActiveDialogue();            // slot 78 (+0x270)
};

// src: PC_PDB_2019 0x1410231b0
class CombatDialogueManager : public BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESTopicInfo* FindDialogue(Actor* apSpeaker, TESObjectREFR* apTarget, int aiDialogueType, int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const;

protected:
    bool CheckDialogueTimer(CombatController* apCombat, const CombatDialogueTopicData* apTopicData, float afOverrideTimer) const;

    BSReadWriteLock Lock;   // 0x04
};

// src: PC_PDB_2019 0x140db8920 (Actor::GetProcessLevel)
int Actor_GetProcessLevel(const Actor* apActor);

BSAudioManager* BSAudioManager_QInstance(); // src: PC_PDB_2019 (BSAudioManager::QPlatformInstance)
const NiPoint3& BSAudioManager_GetListenerPosition(BSAudioManager* apManager); // src: PC_PDB_2019 (BSAudioManager::GetListenerFront)

extern SettingT<INISettingCollection> bDisableCombatDialogue; // src: PC_PDB_2019
// src: reasoned ranges from the two dialogue subtype tables.
enum
{
    kFirstCombatTopic = 25,
    kLastCombatTopic = 45,
    kFirstDetectionTopic = 63,
    kLastDetectionTopic = 74
};

extern const CombatDialogueTopicData CombatDialogueTopicDataArray[kLastCombatTopic - kFirstCombatTopic + 1];
extern const CombatDialogueTopicData DetectionDialogueTopicDataArray[kLastDetectionTopic - kFirstDetectionTopic + 1];
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

// src: reasoned from the timer's start and target times.
inline bool IsDialogueTimerFinished(const AITimer& timer)
{
    return AITimer_fTimer - timer.fStartTime >= timer.fTargetTime;
}

// src: PC_PDB_2019 0x1410231b0
TESTopicInfo* CombatDialogueManager::FindDialogue(
    Actor* apSpeaker,
    TESObjectREFR* apTarget,
    int aiDialogueType,
    int aiDialogueTopic,
    bool abInterrupt,
    float afOverrideTimer) const
{
    Actor* const speaker = apSpeaker;
    TESTopicInfo* result = nullptr;

    if (!bDisableCombatDialogue.uValue.b && speaker && ActorHasCombatFlag(speaker) &&
        Actor_GetProcessLevel(speaker) == 0 && (abInterrupt || !static_cast<ActorVTableSlots*>(speaker)->HasActiveDialogue()))
    {
        const CombatDialogueTopicData* topicData = nullptr;

        if (aiDialogueType != DIALOGUE_TYPE_COMBAT)
        {
            if (aiDialogueType == DIALOGUE_TYPE_DETECTION &&
                static_cast<unsigned int>(aiDialogueTopic) - kFirstDetectionTopic <= kLastDetectionTopic - kFirstDetectionTopic)
                topicData = &DetectionDialogueTopicDataArray[aiDialogueTopic - kFirstDetectionTopic];
        }
        else if (static_cast<unsigned int>(aiDialogueTopic) - kFirstCombatTopic <= kLastCombatTopic - kFirstCombatTopic)
        {
            topicData = &CombatDialogueTopicDataArray[aiDialogueTopic - kFirstCombatTopic];
        }

        if (CheckDialogueTimer(speaker->pCombatController, topicData, afOverrideTimer))
        {
            AITimer timerBuffer;
            if (!topicData || !topicData->pGlobalMaxElapsedTime ||
                IsDialogueTimerFinished(CombatBlackboard_GetValue_AITimer(
                    &BSTSingletonSDMBase_pinstanceS_CombatManager->GetBlackboard(), timerBuffer, *topicData->pTimerKey)))
            {
                const float distanceMult = topicData && topicData->pDistanceMult ? topicData->pDistanceMult->uValue.f : 1.0f;
                const BGSSoundOutput* soundOutput = static_cast<BGSSoundOutput*>(
                    BGSDefaultObjectManager::QInstance().defaultObjects[BGSDefaultObjectManager::kDialogueSoundOutput]);
                const float baseDistance = soundOutput && soundOutput->pAttenuation
                    ? soundOutput->pAttenuation->GetMaxDistance()
                    : FLT_MAX;
                const float distanceSquared = CombatUtilities::CalculateDistanceSquared(speaker, BSAudioManager_GetListenerPosition(BSAudioManager_QInstance()));
                BGSStoryTeller* pStoryTeller = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
                const float maxDistance = baseDistance * distanceMult;

                result = distanceSquared > maxDistance * maxDistance
                    ? nullptr
                    : pStoryTeller->GetRunningQuestTopicInfo(
                        static_cast<DIALOGUE_TYPE>(aiDialogueType),
                        static_cast<DIALOGUE_SUBTYPE>(aiDialogueTopic),
                        speaker,
                        apTarget,
                        nullptr,
                        nullptr,
                        nullptr);
            }
        }
    }

    return result;
}
}   // namespace ns_CombatDialogueManager_FindDialogue

// @f4 0x1410233b0  game/ai/combat/CombatDialogueManager.cpp:374
// src: PC_PDB_2019 0x1410233b0
extern CombatDialogueTopicData CombatDialogueTopicDataArray[];
extern CombatDialogueTopicData DetectionDialogueTopicDataArray[];
class CombatDialogueManager {
protected:
    bool CheckDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopic, float afOverrideTimer) const;
public:
    bool CheckDialogueTimer(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic, float afOverrideTimer) const;
};
bool CombatDialogueManager::CheckDialogueTimer(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic, float afOverrideTimer) const
{
    const CombatDialogueTopicData* pTopic = 0;
    switch (aiDialogueType) {
    case 3:
        if ((uint32_t)(aiDialogueTopic - 0x19) <= 0x14)
            pTopic = &CombatDialogueTopicDataArray[aiDialogueTopic - 0x19];
        break;
    case 5:
        if ((uint32_t)(aiDialogueTopic - 0x3f) <= 0xb)
            pTopic = &DetectionDialogueTopicDataArray[aiDialogueTopic - 0x3f];
        break;
    }
    return CheckDialogueTimer(apCombatController, pTopic, afOverrideTimer);
}

// @f4 0x141023410  game/ai/combat/CombatDialogueManager.cpp:410
namespace ns_CombatDialogueManager_SetDialogueTimer_CombatController_int {
struct EffectTarget;

struct EffectData
{
	uint8_t unk00[0x38];
};

extern EffectData CombatDialogueTopicDataArray[];  // type 3 entries (ids 0x19..0x2D)
extern EffectData DetectionDialogueTopicDataArray[];  // type 5 entries (ids 0x3F..0x4A)

class CombatDialogueManager
{
public:
	void CombatDialogueManager_SetDialogueTimer_CombatDialogueTopicData(EffectTarget* a_target, EffectData* a_data, bool a_useA, float a_value);
	void CombatDialogueManager_SetDialogueTimer_int(EffectTarget* a_target, int32_t a_type, int32_t a_id, bool a_useA, float a_value);
};

void CombatDialogueManager::CombatDialogueManager_SetDialogueTimer_int(EffectTarget* apCombatController, int32_t aiDialogueType, int32_t aiDialogueTopic, bool abResult, float afTime)
{
	EffectData* data = 0;
	switch (aiDialogueType) {
	case 3:
		if (aiDialogueTopic >= 0x19 && aiDialogueTopic <= 0x2D)
			data = &CombatDialogueTopicDataArray[aiDialogueTopic - 0x19];
		break;
	case 5:
		if (aiDialogueTopic >= 0x3F && aiDialogueTopic <= 0x4A)
			data = &DetectionDialogueTopicDataArray[aiDialogueTopic - 0x3F];
		break;
	}
	CombatDialogueManager_SetDialogueTimer_CombatDialogueTopicData(apCombatController, data, abResult, afTime);
}
}   // namespace ns_CombatDialogueManager_SetDialogueTimer_CombatController_int

// @f4 0x141023480  game/ai/combat/CombatDialogueManager.cpp:420
namespace ns_CombatDialogueManager_SetDialogueTimer_CombatBlackboard {
extern "C" char CombatDialogueTopicDataArray;
extern "C" char DetectionDialogueTopicDataArray;
extern "C" float AITimer_fTimer;

class AITimer {
public:
    float initial;
    float duration;
};

class CombatBlackboard {
public:
    uint64_t pad00;
    void* key;
    void* p10;
    void* p18;
    template <class T> void Set(const CombatBlackboardKey<T>& key, const T& value);
};

namespace BSRandom {
float Float(float min, float max);
}

class CombatDialogueManager {
public:
    void SetDialogueTimer(CombatBlackboard* blackboard, int type, int index, float duration) const;
};

namespace {
struct TimerEntry {
    uint64_t f00;
    void* key;
    void* p10;
    void* p18;
    uint8_t rest[0x20];
};
}

// src: PC_PDB_2019 0x141023480
void CombatDialogueManager::SetDialogueTimer(CombatBlackboard* blackboard, int aiDialogueType, int aiDialogueTopic, float afTime) const
{
    TimerEntry* entry = 0;
    switch (aiDialogueType)
    {
    case 5:
    {
        if ((unsigned int)(aiDialogueTopic - 0x3f) <= 0xb)
            entry = (TimerEntry*)((char*)&DetectionDialogueTopicDataArray + (int64_t)(int)(aiDialogueTopic - 0x3f) * 0x38);
        break;
    }
    case 3:
    {
        if ((unsigned int)(aiDialogueTopic - 0x19) <= 0x14)
            entry = (TimerEntry*)((char*)&CombatDialogueTopicDataArray + (int64_t)(int)(aiDialogueTopic - 0x19) * 0x38);
        break;
    }
    }
    if (!blackboard || !entry || !entry->key)
        return;
    float t = afTime;
    if (!(t >= 0.0f))
        t = BSRandom::Float(*(float*)((char*)entry->p10 + 8), *(float*)((char*)entry->p18 + 8));
    AITimer timer;
    timer.duration = t;
    timer.initial = AITimer_fTimer;
    blackboard->Set(*(CombatBlackboardKey<AITimer>*)entry->key, timer);
}
}   // namespace ns_CombatDialogueManager_SetDialogueTimer_CombatBlackboard

// @f4 0x141023550  game/ai/combat/CombatDialogueManager.cpp:339
namespace ns_CombatDialogueManager_CheckCanSpeak {
class CombatDialogueManager;
extern uint8_t bDisableCombatDialogue_uValue_str;

int Actor_GetProcessLevel(void* obj);

struct Actor
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unk260();
    virtual void unk268();
    virtual bool IsTalking();

    char pad08[0x434];
    uint32_t uiFlags;
};

bool CombatDialogueManager_CheckCanSpeak(const CombatDialogueManager* self, Actor* apSpeaker, bool abInterrupt)
{
    return bDisableCombatDialogue_uValue_str == 0
        && apSpeaker != 0
        && (((uint8_t)(apSpeaker->uiFlags >> 13) & 1) != 0)
        && Actor_GetProcessLevel(apSpeaker) == 0
        && (abInterrupt || !apSpeaker->IsTalking());
}
}   // namespace ns_CombatDialogueManager_CheckCanSpeak

// @f4 0x1410237c0  game/ai/combat/CombatDialogueManager.cpp:384
namespace ns_CombatDialogueManager_CheckDialogueTimer_CombatDialogueTopicData {
extern float AITimer_fTimer; // Current AI time.

class AITimeStamp
{
public:
    float GetElapsedTime() const { return AITimer_fTimer - time; }

private:
    float time;
};

class AITimer
{
public:
    bool IsExpired() const { return IsExpired(duration); }
    bool IsExpired(float interval) const { return startTime.GetElapsedTime() >= interval; }

private:
    AITimeStamp startTime;
    float duration;
};

class CombatBlackboard
{
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& key) const;
};

class CombatGroup
{
public:
    CombatBlackboard* GetBlackboard() const { return blackboard; }

private:
    char groupData[0x78];
    CombatBlackboard* blackboard;
};

class CombatController
{
public:
    CombatGroup* GetCombatGroup() const { return group; }
    CombatBlackboard* GetBlackboard() const { return blackboard; }

private:
    char controllerData[0x40];
    CombatGroup* group;
    CombatState* state;
    CombatPathController* pathController;
    CombatBlackboard* blackboard;
};

struct CombatDialogueTopicData
{
    enum TIMER_SCOPE { kNoTimer, kControllerTimer, kGroupTimer, kControllerAndGroupTimers };

    char topicData[8];
    const CombatBlackboardKey<AITimer>* timerKey;
    char additionalTopicData[0x20];
    TIMER_SCOPE timerScope;
};

class CombatDialogueManager
{
protected:
    bool CheckDialogueTimer(CombatController* controller, const CombatDialogueTopicData* topic, float interval) const;
};

// src: PC_PDB_2019 0x1410237c0
bool CombatDialogueManager::CheckDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopicData,
                                                float afOverrideTimer) const
{
    bool expired = true;
    if (apCombatController && apTopicData && apTopicData->timerKey && apTopicData->timerScope != CombatDialogueTopicData::kNoTimer) {
        if (apTopicData->timerScope == CombatDialogueTopicData::kControllerTimer ||
            apTopicData->timerScope == CombatDialogueTopicData::kControllerAndGroupTimers) {
            const CombatBlackboard* board = apCombatController->GetBlackboard();
            expired = !(afOverrideTimer >= 0.0f) ? board->GetValue(*apTopicData->timerKey).IsExpired()
                                          : board->GetValue(*apTopicData->timerKey).IsExpired(afOverrideTimer);
        }
        if (expired && (apTopicData->timerScope == CombatDialogueTopicData::kGroupTimer ||
                        apTopicData->timerScope == CombatDialogueTopicData::kControllerAndGroupTimers)) {
            const CombatBlackboard* board = apCombatController->GetCombatGroup()->GetBlackboard();
            expired = !(afOverrideTimer >= 0.0f) ? board->GetValue(*apTopicData->timerKey).IsExpired()
                                          : board->GetValue(*apTopicData->timerKey).IsExpired(afOverrideTimer);
        }
    }
    return expired;
}
}   // namespace ns_CombatDialogueManager_CheckDialogueTimer_CombatDialogueTopicData

// @f4 0x1410238f0  game/ai/combat/CombatDialogueManager.cpp:437
namespace ns_CombatDialogueManager_SetDialogueTimer_CombatDialogueTopicData {
// Stand-ins for the game's types that the shared headers do not define yet; the layouts are the ones the
// 2019-10-20 PC development build has.

// src: the start time a new timer takes (a global the symbol map does not name)
extern float AITimer_fTimer;

// src: BSRandom::Float, the map's name of 0x141b12e50
namespace BSRandom
{
    float Float(float afMin, float afMax);
}

// src: PC_PDB_2019: the type of the two timer fields of a dialogue topic; which blackboard the timer goes on
enum TIMER
{
    TIMER_NONE = 0,
    TIMER_CONTROLLER = 1,             // the combat controller's own blackboard
    TIMER_GROUP = 2,                  // its combat group's blackboard
    TIMER_CONTROLLER_AND_GROUP = 3
};

// src: one entry of a combat blackboard (the key of CombatBlackboard::Set, 0x1409bb070)

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

// src: a timer on a combat blackboard (the map's CombatBlackboard::Set<AITimer> takes it by class), 8 bytes:
// when it started and how long it runs
class AITimer
{
public:
    AITimer(float afDuration) : fStart(AITimer_fTimer), fDuration(afDuration) {}

    float fStart;                     // +0x00
    float fDuration;                  // +0x04
};

// src: PC_PDB_2019 layout of CombatGroup (296 bytes, no vtable) as far as this function reads it.  The three element
// arrays and the smart pointer before the blackboard are declared by offset.
class CombatGroup
{
public:
    unsigned int uiGroupID;           // +0x00
    unsigned int uiGroupNum;          // +0x04
    void* TargetArray_pBuffer;                        // +0x08: TargetArray, a BSTArray<CombatTarget, BSTArrayHeapAllocator>
    void* m10;                        // +0x10
    void* m18;                        // +0x18
    void* MemberArray_pBuffer;                        // +0x20: MemberArray, a BSTArray<CombatMember, BSTArrayHeapAllocator>
    void* m28;                        // +0x28
    void* m30;                        // +0x30
    CombatGroupDetectionListener* spDetectionListener_m_pObject;                        // +0x38: spDetectionListener, a NiPointer<CombatGroupDetectionListener>
    void* ClusterArray_pBuffer;                        // +0x40: ClusterArray, a BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>
    void* m48;                        // +0x48
    void* m50;                        // +0x50
    AITimer CombatStrengthTimer;      // +0x58
    AITimer UpdateTimer;              // +0x60
    AITimer CombatMusicUpdateTimer;   // +0x68
    AITimer StealthPointUpdateTimer;  // +0x70
    CombatBlackboard* pCombatBlackboard;   // +0x78
};

// src: PC_PDB_2019 layout of CombatController (400 bytes, no vtable) as far as this function reads it.  Its first 64
// bytes are the base CombatEventSource, declared by offset: none of its members is read here.
class CombatState;
class CombatInventory;
class CombatController
{
public:
    void* m00;                        // +0x00
    void* m08;                        // +0x08
    void* m10;                        // +0x10
    void* Map_pTerminator;                        // +0x18
    void* m20;                        // +0x20
    void* Map_pTable;                        // +0x28
    void* m30;                        // +0x30
    void* m38;                        // +0x38
    CombatGroup* pCombatGroup;        // +0x40
    CombatState* pCombatState;               // +0x48: CombatState*, not read here
    CombatInventory* pCombatInventory;           // +0x50: CombatInventory*, not read here
    CombatBlackboard* pCombatBlackboard;   // +0x58
};

// src: PC_PDB_2019 layout of CombatDialogueTopicData (56 bytes)
struct CombatDialogueTopicData
{
    const char* pName;                              // +0x00
    CombatBlackboardKey<AITimer>* pTimerKey;        // +0x08
    SettingT<GameSettingCollection>* pTimeMinSetting;     // +0x10
    SettingT<GameSettingCollection>* pTimeMaxSetting;     // +0x18
    SettingT<GameSettingCollection>* pGlobalTimeSetting;  // +0x20
    SettingT<GameSettingCollection>* pDistanceMultSetting;   // +0x28
    TIMER eTimer;                                   // +0x30
    TIMER eFailureTimer;                            // +0x34
};

class CombatDialogueManager
{
protected:
    void SetDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopicData, bool abResult, float afTime) const;
};

// src: the inlined helper both Set calls of SetDialogueTimer go through (reasoned from the code)
inline void StartBlackboardTimer(CombatBlackboard* apBlackboard, const CombatBlackboardKey<AITimer>& arKey, float afDuration)
{
    apBlackboard->Set(arKey, AITimer(afDuration));
}

// src: PC_PDB_2019 0x1410238f0
void CombatDialogueManager::SetDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopicData, bool abResult, float afTime) const
{
    if (apCombatController && apTopicData && apTopicData->pTimerKey)
    {
        const TIMER eTimer = abResult ? apTopicData->eTimer : apTopicData->eFailureTimer;
        if (eTimer != TIMER_NONE)
        {
            // a time that is not positive asks for a random one between the topic's limits
            const float fTime = !(afTime >= 0.0f) ? BSRandom::Float(apTopicData->pTimeMinSetting->uValue.f, apTopicData->pTimeMaxSetting->uValue.f) : afTime;

            if (eTimer == TIMER_CONTROLLER || eTimer == TIMER_CONTROLLER_AND_GROUP)
            {
                StartBlackboardTimer(apCombatController->pCombatBlackboard, *apTopicData->pTimerKey, fTime);
            }

            if (eTimer == TIMER_GROUP || eTimer == TIMER_CONTROLLER_AND_GROUP)
            {
                StartBlackboardTimer(apCombatController->pCombatGroup->pCombatBlackboard, *apTopicData->pTimerKey, fTime);
            }
        }
    }
}
}   // namespace ns_CombatDialogueManager_SetDialogueTimer_CombatDialogueTopicData

// @f4 0x141023a30  game/ai/AIProcess.h:1380
namespace ns_CombatDialogueManager_lambda_2a26f429_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatDialogueManager_lambda_2a26f429_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatDialogueManager_lambda_2a26f429_operator_call

// @f4 0x141023a60  game/ai/AIProcess.h:1395
namespace ns_CombatDialogueManager_lambda_94712ee4_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatDialogueManager_lambda_94712ee4_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatDialogueManager_lambda_94712ee4_operator_call

// @f4 0x141023a90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatDialogueManager_lambda_f54280ef_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatDialogueManager_lambda_f54280ef_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatDialogueManager_lambda_f54280ef_operator_call

// @f4 0x141023b10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatDialogueManager_lambda_95b386d4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatDialogueManager_lambda_95b386d4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatDialogueManager_lambda_95b386d4_operator_call

// @f4 0x141023bc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDialogueManager_lambda_e593f824_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatDialogueManager_lambda_e593f824_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatDialogueManager_lambda_e593f824_operator_call

// @f4 0x141023be0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDialogueManager_lambda_e593f824_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatDialogueManager_lambda_e593f824_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatDialogueManager_lambda_e593f824_helper_func_cdecl

// @f4 0x141023c30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDialogueManager_lambda_b2c10b9d_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatDialogueManager_lambda_b2c10b9d_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatDialogueManager_lambda_b2c10b9d_operator_call

// @f4 0x141023c80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatDialogueManager_lambda_b2c10b9d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatDialogueManager_lambda_b2c10b9d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatDialogueManager_lambda_b2c10b9d_helper_func_cdecl

// @f4 0x141023d00  game/ai/AIProcess.h:1441
namespace ns_CombatDialogueManager_lambda_5a6e49cf_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatDialogueManager_lambda_5a6e49cf_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatDialogueManager_lambda_5a6e49cf_operator_call

// @f4 0x141023d40  game/ai/AIProcess.h:1453
namespace ns_CombatDialogueManager_lambda_163d60cf_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatDialogueManager_lambda_163d60cf_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatDialogueManager_lambda_163d60cf_operator_call

// @f4 0x141023d80  game/ai/AIProcess.h:1441
namespace ns_CombatDialogueManager_lambda_187b0f5d_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t CombatDialogueManager_lambda_187b0f5d_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatDialogueManager_lambda_187b0f5d_operator_call

// @f4 0x141023db0  game/ai/combat/CombatDialogueManager.cpp:86
extern "C" {
    void BSReadWriteLock_LockForWrite(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* AutoCombatDialogueWriteLock_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        BSReadWriteLock_LockForWrite(value);
    }
    return self;
}

// @f4 0x142ab83f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDialogueManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDialogueManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDialogueManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDialogueManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDialogueManager

// @f4 0x142ab8420  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatDialogueManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab8430  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDialogueManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDialogueManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDialogueManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDialogueManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDialogueManager

// @f4 0x142ab8440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDialogueManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDialogueManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDialogueManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDialogueManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDialogueManager

// @f4 0x142ab8450  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDialogueManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDialogueManager();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDialogueManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDialogueManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDialogueManager

// @f4 0x142ab8460  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDialogueManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDialogueManager();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDialogueManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDialogueManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDialogueManager

// @f4 0x142ab8470  game/ai/combat/CombatDialogueManager.cpp:95
namespace ns_init_CombatDialogueAllyKilledTimerKey {
extern char str_DialogueAllyKilledTimer;

extern KeyObject CombatDialogueAllyKilledTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatDialogueAllyKilledTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueAllyKilledTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatDialogueAllyKilledTimerKey, &str_DialogueAllyKilledTimer);
    CombatDialogueAllyKilledTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatDialogueAllyKilledTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatDialogueAllyKilledTimerKey);
}
}   // namespace ns_init_CombatDialogueAllyKilledTimerKey

// @f4 0x142ab84f0  game/ai/combat/CombatDialogueManager.cpp:95
namespace ns_init_CombatDialogueAttackTimerKey {
extern char str_DialogueAttackTimer;

extern KeyObject CombatDialogueAttackTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatDialogueAttackTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueAttackTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatDialogueAttackTimerKey, &str_DialogueAttackTimer);
    CombatDialogueAttackTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatDialogueAttackTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatDialogueAttackTimerKey);
}
}   // namespace ns_init_CombatDialogueAttackTimerKey

// @f4 0x142ab8570  game/ai/combat/CombatDialogueManager.cpp:95
namespace ns_init_CombatDialogueAvoidThreatTimerKey {
extern char str_DialogueAvoidThreatTimer;

extern KeyObject CombatDialogueAvoidThreatTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatDialogueAvoidThreatTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueAvoidThreatTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatDialogueAvoidThreatTimerKey, &str_DialogueAvoidThreatTimer);
    CombatDialogueAvoidThreatTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatDialogueAvoidThreatTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatDialogueAvoidThreatTimerKey);
}
}   // namespace ns_init_CombatDialogueAvoidThreatTimerKey

// @f4 0x142ab85f0  game/ai/combat/CombatDialogueManager.cpp:95
namespace ns_init_CombatDialogueBleedoutTimerKey {
extern char str_DialogueBleedoutTimer;

extern KeyObject CombatDialogueBleedoutTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatDialogueBleedoutTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueBleedoutTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatDialogueBleedoutTimerKey, &str_DialogueBleedoutTimer);
    CombatDialogueBleedoutTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatDialogueBleedoutTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatDialogueBleedoutTimerKey);
}
}   // namespace ns_init_CombatDialogueBleedoutTimerKey

// @f4 0x142ab8670  game/ai/combat/CombatDialogueManager.cpp:95
namespace ns_init_CombatDialogueFleeTimerKey {
extern char str_DialogueFleeTimer;

extern KeyObject CombatDialogueFleeTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatDialogueFleeTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueFleeTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatDialogueFleeTimerKey, &str_DialogueFleeTimer);
    CombatDialogueFleeTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatDialogueFleeTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatDialogueFleeTimerKey);
}
}   // namespace ns_init_CombatDialogueFleeTimerKey

// @f4 0x142ab86f0  game/ai/combat/CombatDialogueManager.cpp:95
namespace ns_init_CombatDialogueOrderTimerKey {
extern char str_DialogueOrderTimer;

extern KeyObject CombatDialogueOrderTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatDialogueOrderTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueOrderTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatDialogueOrderTimerKey, &str_DialogueOrderTimer);
    CombatDialogueOrderTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatDialogueOrderTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatDialogueOrderTimerKey);
}
}   // namespace ns_init_CombatDialogueOrderTimerKey

// @f4 0x142ab8770  game/ai/combat/CombatDialogueManager.cpp:95
namespace ns_init_CombatDialogueProvideSupportTimerKey {
extern char str_DialogueProvideSupportTimer;

extern KeyObject CombatDialogueProvideSupportTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatDialogueProvideSupportTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueProvideSupportTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatDialogueProvideSupportTimerKey, &str_DialogueProvideSupportTimer);
    CombatDialogueProvideSupportTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatDialogueProvideSupportTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatDialogueProvideSupportTimerKey);
}
}   // namespace ns_init_CombatDialogueProvideSupportTimerKey

// @f4 0x142ab87f0  game/ai/combat/CombatDialogueManager.cpp:95
namespace ns_init_CombatDialogueRequestSupportTimerKey {

// Named key into a combat blackboard holding a value of type T.
template <class T>
class CombatBlackboardKey {
public: // members
    virtual ~CombatBlackboardKey();

    const char* name;
};

class CombatBlackboardKeyRegistry;

extern __declspec(thread) uint32_t etMemContextS;   // per-thread allocation context
extern uint8_t CombatDialogueRequestSupportTimerKey[];                     // the DialogueRequestSupportTimer key
void CombatBlackboardMemberBase_ctor(void* key, const char* name);    // initializes the key's name
CombatBlackboardKeyRegistry* BSTSingletonImplicit_CombatBlackboardManager_QInstance();       // returns the key registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, void* key);
void atexit_CombatDialogueRequestSupportTimerKey();                               // destroys the key at exit
int atexit_atonexit(void (*func)());

// src: STRING "DialogueRequestSupportTimer" (dynamic initializer of the combat blackboard key)
int InitDialogueRequestSupportTimerKey()
{
    CombatBlackboardMemberBase_ctor(CombatDialogueRequestSupportTimerKey, "DialogueRequestSupportTimer");
    new (CombatDialogueRequestSupportTimerKey) CombatBlackboardKey<AITimer>;
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), CombatDialogueRequestSupportTimerKey);
    etMemContextS = savedContext;
    return atexit_atonexit(atexit_CombatDialogueRequestSupportTimerKey);
}
}   // namespace ns_init_CombatDialogueRequestSupportTimerKey

// @f4 0x142ab8870  game/ai/combat/CombatDialogueManager.cpp:95
namespace ns_init_CombatDialogueTauntTimerKey {
extern char str_DialogueTauntTimer;

extern KeyObject CombatDialogueTauntTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatDialogueTauntTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueTauntTimerKey() {
    CombatBlackboardMemberBase_ctor(&CombatDialogueTauntTimerKey, &str_DialogueTauntTimer);
    CombatDialogueTauntTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatDialogueTauntTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatDialogueTauntTimerKey);
}
}   // namespace ns_init_CombatDialogueTauntTimerKey

// @f4 0x142ab88f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatDialogueManager {
extern float DEG_1_CombatDialogueManager;
extern float DEG_15_CombatDialogueManager;

// Derives one global setting from another at startup.
void init_DEG_15_CombatDialogueManager()
{
    DEG_15_CombatDialogueManager = DEG_1_CombatDialogueManager * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatDialogueManager

// @f4 0x142ab8910  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatDialogueManager {
extern float DEG_TO_RAD_CombatDialogueManager;
extern float DEG_1_CombatDialogueManager;

void init_DEG_1_CombatDialogueManager()
{
    DEG_1_CombatDialogueManager = DEG_TO_RAD_CombatDialogueManager;
}
}   // namespace ns_init_DEG_1_CombatDialogueManager

// @f4 0x142ab8930  game/ai/combat/CombatDialogueManager.cpp:96
namespace ns_init_DetectionDialogueEndTimerKey {
extern char str_DetectionDialogueEndTimer;

extern KeyObject DetectionDialogueEndTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_DetectionDialogueEndTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_DetectionDialogueEndTimerKey() {
    CombatBlackboardMemberBase_ctor(&DetectionDialogueEndTimerKey, &str_DetectionDialogueEndTimer);
    DetectionDialogueEndTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &DetectionDialogueEndTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_DetectionDialogueEndTimerKey);
}
}   // namespace ns_init_DetectionDialogueEndTimerKey

// @f4 0x142ab89b0  game/ai/combat/CombatDialogueManager.cpp:96
namespace ns_init_DetectionDialogueIdleTimerKey {
extern char str_DialogueDetectionIdleTimer;

extern KeyObject DetectionDialogueIdleTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_DetectionDialogueIdleTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_DetectionDialogueIdleTimerKey() {
    CombatBlackboardMemberBase_ctor(&DetectionDialogueIdleTimerKey, &str_DialogueDetectionIdleTimer);
    DetectionDialogueIdleTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &DetectionDialogueIdleTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_DetectionDialogueIdleTimerKey);
}
}   // namespace ns_init_DetectionDialogueIdleTimerKey

// @f4 0x142ab8a30  game/ai/combat/CombatDialogueManager.cpp:96
namespace ns_init_DetectionDialogueStartTimerKey {
extern char str_DialogueDetectionStartTimer;

extern KeyObject DetectionDialogueStartTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_DetectionDialogueStartTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_DetectionDialogueStartTimerKey() {
    CombatBlackboardMemberBase_ctor(&DetectionDialogueStartTimerKey, &str_DialogueDetectionStartTimer);
    DetectionDialogueStartTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &DetectionDialogueStartTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_DetectionDialogueStartTimerKey);
}
}   // namespace ns_init_DetectionDialogueStartTimerKey

// @f4 0x142ab8ab0  game/ai/combat/CombatDialogueManager.cpp:96
namespace ns_init_DetectionDialogueTransitionTimerKey {
extern char str_DialogueDetectionTransitionTimer;

extern KeyObject DetectionDialogueTransitionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_DetectionDialogueTransitionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_DetectionDialogueTransitionTimerKey() {
    CombatBlackboardMemberBase_ctor(&DetectionDialogueTransitionTimerKey, &str_DialogueDetectionTransitionTimer);
    DetectionDialogueTransitionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &DetectionDialogueTransitionTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_DetectionDialogueTransitionTimerKey);
}
}   // namespace ns_init_DetectionDialogueTransitionTimerKey

// @f4 0x142ab8b30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatDialogueManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatDialogueManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatDialogueManager, 0);
}

// @f4 0x142ab8c00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatDialogueManager {
extern float fHk2BSScaleSC_CombatDialogueManager;
extern float fBS2HkScaleSC_CombatDialogueManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatDialogueManager()
{
    fBS2HkScaleSC_CombatDialogueManager = 1.0f / fHk2BSScaleSC_CombatDialogueManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatDialogueManager

// @f4 0x142ab8c20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDialogueManager {
extern float DEG_15_CombatDialogueManager;
extern float fMaxAngleToConsiderForwardC_CombatDialogueManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDialogueManager()
{
    fMaxAngleToConsiderForwardC_CombatDialogueManager = DEG_15_CombatDialogueManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDialogueManager

// @f4 0x142ab8c40  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDialogueManager {
extern float DEG_15_CombatDialogueManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDialogueManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDialogueManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDialogueManager = DEG_15_CombatDialogueManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDialogueManager

// @f4 0x142ab8c60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatDialogueManager {
extern float DEG_1_CombatDialogueManager;
extern float fSmallAngleS_CombatDialogueManager;

void init_Movement_Constants_fSmallAngleS_CombatDialogueManager()
{
    fSmallAngleS_CombatDialogueManager = DEG_1_CombatDialogueManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatDialogueManager

// @f4 0x142ab8c80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatDialogueManager {
extern float DEG_1_CombatDialogueManager;
extern float fSmallAngleSpeedS_CombatDialogueManager;

void init_Movement_Constants_fSmallAngleSpeedS_CombatDialogueManager()
{
    fSmallAngleSpeedS_CombatDialogueManager = DEG_1_CombatDialogueManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatDialogueManager

// @f4 0x142ab8ca0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatDialogueManager {
extern float fBS2HkScaleSC_CombatDialogueManager;
extern float vBS2HkScaleSC_CombatDialogueManager;
extern float vBS2HkScaleSC_m128_f32_1_CombatDialogueManager;
extern float vBS2HkScaleSC_m128_f32_2_CombatDialogueManager;

void init_bhkConvert_vBS2HkScaleSC_CombatDialogueManager()
{
	vBS2HkScaleSC_CombatDialogueManager = fBS2HkScaleSC_CombatDialogueManager;
	vBS2HkScaleSC_m128_f32_1_CombatDialogueManager = fBS2HkScaleSC_CombatDialogueManager;
	vBS2HkScaleSC_m128_f32_2_CombatDialogueManager = fBS2HkScaleSC_CombatDialogueManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatDialogueManager

// @f4 0x142ab8cd0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_CombatDialogueManager;
extern float vHk2BSScaleSC_CombatDialogueManager;
extern float vHk2BSScaleSC_m128_f32_1_CombatDialogueManager;
extern float vHk2BSScaleSC_m128_f32_2_CombatDialogueManager;

void init_bhkConvert_vHk2BSScaleSC_CombatDialogueManager()
{
	vHk2BSScaleSC_CombatDialogueManager = fHk2BSScaleSC_CombatDialogueManager;
	vHk2BSScaleSC_m128_f32_1_CombatDialogueManager = fHk2BSScaleSC_CombatDialogueManager;
	vHk2BSScaleSC_m128_f32_2_CombatDialogueManager = fHk2BSScaleSC_CombatDialogueManager;
}

// @f4 0x142bea260
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDialogueManager {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDialogueManager()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDialogueManager

// @f4 0x142bea2c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDialogueManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDialogueManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDialogueManager

// @f4 0x142bea2d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDialogueManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDialogueManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDialogueManager

// @f4 0x142bea2e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDialogueManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDialogueManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDialogueManager

// @f4 0x142bea2f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDialogueManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDialogueManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDialogueManager

// @f4 0x142bea300
namespace ns_atexit_CombatDialogueAllyKilledTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDialogueAllyKilledTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDialogueAllyKilledTimerKey() { CombatBlackboardMemberBase_dtor(&CombatDialogueAllyKilledTimerKey); }
}   // namespace ns_atexit_CombatDialogueAllyKilledTimerKey

// @f4 0x142bea310
namespace ns_atexit_CombatDialogueAttackTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDialogueAttackTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDialogueAttackTimerKey() { CombatBlackboardMemberBase_dtor(&CombatDialogueAttackTimerKey); }
}   // namespace ns_atexit_CombatDialogueAttackTimerKey

// @f4 0x142bea320
namespace ns_atexit_CombatDialogueAvoidThreatTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDialogueAvoidThreatTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDialogueAvoidThreatTimerKey() { CombatBlackboardMemberBase_dtor(&CombatDialogueAvoidThreatTimerKey); }
}   // namespace ns_atexit_CombatDialogueAvoidThreatTimerKey

// @f4 0x142bea330
namespace ns_atexit_CombatDialogueBleedoutTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDialogueBleedoutTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDialogueBleedoutTimerKey() { CombatBlackboardMemberBase_dtor(&CombatDialogueBleedoutTimerKey); }
}   // namespace ns_atexit_CombatDialogueBleedoutTimerKey

// @f4 0x142bea340
namespace ns_atexit_CombatDialogueFleeTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDialogueFleeTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDialogueFleeTimerKey() { CombatBlackboardMemberBase_dtor(&CombatDialogueFleeTimerKey); }
}   // namespace ns_atexit_CombatDialogueFleeTimerKey

// @f4 0x142bea350
namespace ns_atexit_CombatDialogueOrderTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDialogueOrderTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDialogueOrderTimerKey() { CombatBlackboardMemberBase_dtor(&CombatDialogueOrderTimerKey); }
}   // namespace ns_atexit_CombatDialogueOrderTimerKey

// @f4 0x142bea360
namespace ns_atexit_CombatDialogueProvideSupportTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDialogueProvideSupportTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDialogueProvideSupportTimerKey() { CombatBlackboardMemberBase_dtor(&CombatDialogueProvideSupportTimerKey); }
}   // namespace ns_atexit_CombatDialogueProvideSupportTimerKey

// @f4 0x142bea370
namespace ns_atexit_CombatDialogueRequestSupportTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDialogueRequestSupportTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDialogueRequestSupportTimerKey() { CombatBlackboardMemberBase_dtor(&CombatDialogueRequestSupportTimerKey); }
}   // namespace ns_atexit_CombatDialogueRequestSupportTimerKey

// @f4 0x142bea380
namespace ns_atexit_CombatDialogueTauntTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDialogueTauntTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDialogueTauntTimerKey() { CombatBlackboardMemberBase_dtor(&CombatDialogueTauntTimerKey); }
}   // namespace ns_atexit_CombatDialogueTauntTimerKey

// @f4 0x142bea390
namespace ns_atexit_DetectionDialogueEndTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DetectionDialogueEndTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_DetectionDialogueEndTimerKey() { CombatBlackboardMemberBase_dtor(&DetectionDialogueEndTimerKey); }
}   // namespace ns_atexit_DetectionDialogueEndTimerKey

// @f4 0x142bea3a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DetectionDialogueIdleTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_DetectionDialogueIdleTimerKey() { CombatBlackboardMemberBase_dtor(&DetectionDialogueIdleTimerKey); }

// @f4 0x142bea3b0
namespace ns_atexit_DetectionDialogueStartTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DetectionDialogueStartTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_DetectionDialogueStartTimerKey() { CombatBlackboardMemberBase_dtor(&DetectionDialogueStartTimerKey); }
}   // namespace ns_atexit_DetectionDialogueStartTimerKey

// @f4 0x142bea3c0
namespace ns_atexit_DetectionDialogueTransitionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DetectionDialogueTransitionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_DetectionDialogueTransitionTimerKey() { CombatBlackboardMemberBase_dtor(&DetectionDialogueTransitionTimerKey); }
}   // namespace ns_atexit_DetectionDialogueTransitionTimerKey

// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include <new>
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "AITimer.h"
#include "ActorPackage.h"
#include "Actor.h"
#include "Setting.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include <math.h>
#include <xmmintrin.h>
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "shared/BGSDefaultObjectManager.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/TESDataHandler.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "BSTEventSource.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/SubgraphHandle.h"
#include "BSFaceGenAnimationData.h"
#include "NiPointer.h"
#include "SEX.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSPathingActorAttributes.h"
#include "ActorState.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSEquipSlot.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphManager.h"
#include "shared/NiTFlags.h"
#include "types/BGSSaveLoadGame.h"
#include "types/TESFaction.h"
#include "AIProcess.h"
#include "types/DoorTeleportData.h"
#include "types/Calendar.h"
#include "types/MiddleLowProcessData.h"
#include "types/HighProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/BGSKeyword.h"
#include "types/BGSStoryEventManager.h"
#include "types/BGSAttackData.h"
#include "types/TBO_InstanceData.h"
#include "types/REFR_LOCK.h"
#include "types/BGSDialogueBranch.h"
#include "types/CombatGroup.h"
#include "types/CombatController.h"
#include "types/ActorPackageData.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingGoal.h"
#include "types/CachedValues.h"
#include "types/BGSAction.h"
#include "types/BGSIdleCollection.h"
#include "types/TESCombatStyle.h"
#include "types/BGSScene.h"
#include "types/TESTopicInfo.h"
#include "types/TESTopic.h"
#include "types/DetectionEvent.h"
#include "types/PathingRequest.h"
#include "types/Crime.h"
#include "types/DetectionListener.h"
#include "types/QueuedItem.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormData.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSListForm.h"
#include "types/ObjectstoAcquire.h"
#include "types/ExtraDataList.h"
#include "types/BGSLocation.h"
#include "types/IMovementParameters.h"
#include "types/PlayerCamera.h"
#include "types/DialogueItem.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"
#include "enums/PACKAGE_OBJECT_TYPE.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"
#include "enums/PackageNS.h"
#include "types/BGSHeadPart.h"

// @f4 0x140e34e60  game/ai/AIProcess_High.cpp:11206
namespace ns_AIProcess_MoveToMiddleHigh {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t, unsigned int, bool);
    void Deallocate(void*, bool);
};

struct MiddleLowProcessData {
    MiddleLowProcessData() : flags(0) {}

    unsigned int flags;
};

class MiddleHighProcessData {
public:
    MiddleHighProcessData();

private:
    char data[0x4c0];
};

class HighProcessData {
public:
    ~HighProcessData();
};


class AIProcess {
public:
    void MoveToMiddleHigh();

private:
    enum PROCESS_LEVEL { kMiddleHigh = 1 };
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    char precedingCachedValues[0x40];
    CachedValues* cachedValues;
    char precedingProcessLevel[0x7f];
    unsigned char processLevel;
};

// src: PC_PDB_2019 0x140e34e60
void AIProcess::MoveToMiddleHigh()
{
    processLevel = kMiddleHigh;
    if (!middleHigh) {
        if (!middleLow) {
            void* storage = MemoryManager::GetSingleton().Allocate(sizeof(MiddleLowProcessData), 0, false);
            middleLow = storage ? ::new (storage) MiddleLowProcessData() : nullptr;
        }
        void* storage = MemoryManager::GetSingleton().Allocate(sizeof(MiddleHighProcessData), 0, false);
        middleHigh = storage ? ::new (storage) MiddleHighProcessData : nullptr;
        if (!cachedValues) {
            void* cacheStorage = MemoryManager::GetSingleton().Allocate(sizeof(CachedValues), 0, false);
            cachedValues = cacheStorage ? ::new (cacheStorage) CachedValues : nullptr;
        }
    } else if (high) {
        HighProcessData* oldHigh = high;
        oldHigh->~HighProcessData();
        MemoryManager::GetSingleton().Deallocate(oldHigh, false);
        high = nullptr;
    }
}
}   // namespace ns_AIProcess_MoveToMiddleHigh

// @f4 0x140e352d0  game/ai/AIProcess_High.cpp:1857
namespace ns_AIProcess_FindSpecialIdletoPlay {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static void Destroy(const BSPointerHandle<T>& handle);
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR();
    BSPointerHandle<TESObjectREFR> GetHandle();

    void SetObjectReference(TESBoundObject* object)
    {
        typedef void (*SetBaseObject)(TESObjectREFR*, TESBoundObject*);
        (*reinterpret_cast<SetBaseObject* const*>(this))[0x550 / 8](this, object);
    }

private:
    unsigned char referenceData[0xe0];
};

void TESForm_SetTemporary(TESForm* form);

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    void SetInitialPointer(T* value)
    {
        if (value) {
            value->IncRefCount();
            object = value;
        }
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

class Actor : public TESObjectREFR {};
enum DEFAULT_OBJECT : int { kDefaultObjectCount = 0x18a };


class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    BGSAction* GetAction(DEFAULT_OBJECT action) const { return objects[action]; }

private:
    unsigned char formData[0x20];
    BGSAction* objects[kDefaultObjectCount];
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* entry;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { kHighPriority = 2 };
    struct Data {
        Data() : value(0.0f) {}

        float value;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data);

private:
    unsigned char inputData[0x20];
};

struct ActionEventNames {
    BSFixedString eventName;
    BSFixedString targetEventName;
};

class TESIdleForm;
class BGSActionData : public ActionInput, private ActionEventNames {
protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data)
        : ActionInput(priority, source, action, target, data), flags(0),
          sequence(nullptr), idle(nullptr), result(0), state(0) {}

public:
    virtual ~BGSActionData() {}

    bool HasIdle() const { return sequence || idle; }

private:
    uint32_t flags;
    __declspec(align(16)) void* sequence;
    TESIdleForm* idle;
    uint32_t result;
    unsigned char actionState[4];
    uint32_t state;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, const Data& data)
        : BGSActionData(priority, source, action, target, data) {}
    virtual ~TESActionData() {}
};

namespace BGSAnimationSystemUtils {
    bool RunActionOnActor(Actor& actor, TESActionData& actionData, bool queue);
}

extern const float fAIIdleWaitTime_uValue_str;

class HighProcessData {
public:
    unsigned char timingData[0x3e4];
    float specialIdleTimer;
    unsigned char animationData[0x189];
    bool specialIdleFailed;
};

class AIProcess {
public:
    bool FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeDefaultAction,
        TESBoundObject* apObject, TESObjectREFR* apRef);

private:
    void ResetSpecialIdleTimer()
    {
        if (pHigh)
            pHigh->specialIdleTimer = fAIIdleWaitTime_uValue_str;
    }

    unsigned char lowerProcessData[0x10];
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e352d0
bool AIProcess::FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeDefaultAction,
    TESBoundObject* apObject, TESObjectREFR* apRef)
{
    bool succeeded = false;
    if (pHigh) {
        NiPointer<TESObjectREFR> temporaryRef;
        if (!apRef && apObject) {
            void* memory = MemoryManager::Instance().Allocate(sizeof(TESObjectREFR), 16, true);
            if (memory)
                temporaryRef.SetInitialPointer(new (memory) TESObjectREFR);
            TESForm_SetTemporary(temporaryRef.get());
            temporaryRef->SetObjectReference(apObject);
            apRef = temporaryRef.get();
        }

        BGSAction* action = BGSDefaultObjectManager::QInstance().GetAction(aeDefaultAction);
        TESActionData actionData(ActionInput::kHighPriority, &arActor, action, apRef, ActionInput::Data());
        if (BGSAnimationSystemUtils::RunActionOnActor(arActor, actionData, false) && actionData.HasIdle()) {
            pHigh->specialIdleFailed = false;
            ResetSpecialIdleTimer();
        } else {
            pHigh->specialIdleFailed = true;
        }

        if (temporaryRef.get())
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(temporaryRef->GetHandle());

        succeeded = !pHigh->specialIdleFailed;
    }

    return succeeded;
}
}   // namespace ns_AIProcess_FindSpecialIdletoPlay

// @f4 0x140e358c0  game/ai/AIProcess_High.cpp:2001
namespace ns_AIProcess_StopCurrentIdle {
class TESPackage;
class MiddleLowProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESObjectREFR;
class Actor;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    unsigned int QLength() const;
    static const BSFixedString& QEmptyString();

    const char* pString;
};

enum ENUM_FORM_ID
{
    IDLM = 0x31 // idle marker
};

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    // Slots 1 to 49 are not called here.
    virtual void FormSlot01(); virtual void FormSlot02(); virtual void FormSlot03(); virtual void FormSlot04();
    virtual void FormSlot05(); virtual void FormSlot06(); virtual void FormSlot07(); virtual void FormSlot08();
    virtual void FormSlot09(); virtual void FormSlot10(); virtual void FormSlot11(); virtual void FormSlot12();
    virtual void FormSlot13(); virtual void FormSlot14(); virtual void FormSlot15(); virtual void FormSlot16();
    virtual void FormSlot17(); virtual void FormSlot18(); virtual void FormSlot19(); virtual void FormSlot20();
    virtual void FormSlot21(); virtual void FormSlot22(); virtual void FormSlot23(); virtual void FormSlot24();
    virtual void FormSlot25(); virtual void FormSlot26(); virtual void FormSlot27(); virtual void FormSlot28();
    virtual void FormSlot29(); virtual void FormSlot30(); virtual void FormSlot31(); virtual void FormSlot32();
    virtual void FormSlot33(); virtual void FormSlot34(); virtual void FormSlot35(); virtual void FormSlot36();
    virtual void FormSlot37(); virtual void FormSlot38(); virtual void FormSlot39(); virtual void FormSlot40();
    virtual void FormSlot41(); virtual void FormSlot42(); virtual void FormSlot43(); virtual void FormSlot44();
    virtual void FormSlot45(); virtual void FormSlot46(); virtual void FormSlot47(); virtual void FormSlot48();
    virtual void FormSlot49();
    virtual TESObjectREFR* IsReference();             // slot 51: a reference returns itself, other forms none
    virtual const TESObjectREFR* IsReference() const; // slot 50

    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};

class BGSKeyword : public TESForm
{
};

class BGSAction : public BGSKeyword
{
};

// The idle marker's two keyword slots (offsets 0xd8 and 0xe0) are not in the shared headers yet.
class BGSIdleMarker : public TESBoundObject
{
public:
    BGSKeyword* QKeywordD8() const { return *reinterpret_cast<BGSKeyword* const*>(reinterpret_cast<const char*>(this) + 0xd8); }
    BGSKeyword* QKeywordE0() const { return *reinterpret_cast<BGSKeyword* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};


struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    // Slots 1 to 19 are not called here.
    virtual void HolderSlot01(); virtual void HolderSlot02(); virtual void HolderSlot03(); virtual void HolderSlot04();
    virtual void HolderSlot05(); virtual void HolderSlot06(); virtual void HolderSlot07(); virtual void HolderSlot08();
    virtual void HolderSlot09(); virtual void HolderSlot10(); virtual void HolderSlot11(); virtual void HolderSlot12();
    virtual void HolderSlot13(); virtual void HolderSlot14(); virtual void HolderSlot15(); virtual void HolderSlot16();
    virtual void HolderSlot17(); virtual void HolderSlot18(); virtual void HolderSlot19();
    virtual bool GetGraphVariableImplInt(const BSFixedString& arName, int& ariValue) const; // slot 20

    bool GetGraphVariableInt(const BSFixedString& arName, int& ariValue) const { return GetGraphVariableImplInt(arName, ariValue); }
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    // data.objectReference (offset 0xe0) is not in the shared headers yet.
    TESBoundObject* GetObjectReference() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

class Actor : public TESObjectREFR
{
public:
    bool GetRequiresIdleStop() const;
};

namespace ActorUtils
{
bool ChangeAnimFlavor(Actor& arActor, const BGSKeyword* apKeyword);
}

namespace BGSAnimationSystemUtils
{
bool CancelLoadingIdle(const TESObjectREFR& arRef, const BSFixedString& arIdle);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}


// Indices into the default object table (names from the executable's default object descriptions).
enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_ACTION_IDLE_STOP = 70,
    DEFAULT_OBJECT_ACTION_MOVE_START = 94,
    DEFAULT_OBJECT_ACTION_TURN_RIGHT = 96,
    DEFAULT_OBJECT_ACTION_TURN_LEFT = 97,
    DEFAULT_OBJECT_ACTION_IDLE_STOP_INSTANT = 105,
    DEFAULT_OBJECT_COUNT = 394
};

class BGSDefaultObjectManager : public TESForm
{
public:
    static BGSDefaultObjectManager& QInstance() { return BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance(); }

    template <class T>
    T* GetDefaultObject(DEFAULT_OBJECT eObject) const
    {
        return static_cast<T*>(pDefaultObjectA[eObject]);
    }

    TESForm* pDefaultObjectA[DEFAULT_OBJECT_COUNT];
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_0 = 0
    };

    struct Data
    {
        Data(float afValue) { Data* ap[1] = { this }; ap[0]->fValue = afValue; }

        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data akData);

public:
    NiPointer<TESObjectREFR> spRef;
    NiPointer<TESObjectREFR> spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data kData;
};

// What an action produced: the animation events to send and the idle sequence chosen (member names as in the modding
// community's Skyrim layout, which this one extends).
class TESIdleForm;
class ActionOutput
{
public:
    ActionOutput() : eResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0), uiValue30(0) {}

    BSFixedString kAnimEvent;
    BSFixedString kTargetAnimEvent;
    unsigned int eResult;
    TESIdleForm* pSequence;
    TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
    unsigned int uiValue2C;
    unsigned int uiValue30;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, Data(0.0f))
    {
    }
    virtual ~BGSActionData() {}
    virtual bool DoIt() = 0;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef)
    {
    }
    virtual bool DoIt();
};

// Offsets in the process data that are not in the shared headers yet.
class MiddleHighProcessData
{
public:
    bool& QIdleStopFlag() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x4b2); }
};

class HighProcessData
{
public:
    char cData000[0x178];
    BSPointerHandle<TESObjectREFR> hHandle178;
    char cData17C[0x420 - 0x17c];
    BSFixedString kLoadingIdle;
};



class AIProcess
{
public:
    bool StopCurrentIdle(Actor& arActor, bool abInstant, bool abKillFlavor);
    BSPointerHandle<TESObjectREFR> GetTarget() const; // the target handle
    BSPointerHandle<TESObjectREFR> GetIdleTarget() const; // the idle target handle (GetIdleTarget in the 2019 symbols)
    void SetEating(bool abValue);                     // SetFleeing in the 2019 symbols
    void SetIdleStopFlag(bool abValue) { pMiddleHigh->QIdleStopFlag() = abValue; }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR> hFollowTarget;
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<TESObjectREFR> hGenericLocation;
    BSPointerHandle<TESObjectREFR> hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR> hPatrolLocation;
    BSPointerHandle<TESObjectREFR> hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle
extern const BSFixedString FixedStrings_strSyncLocomotionState;            // the graph variable name "iSyncIdleLocomotion"
extern const BSFixedString FixedStrings_strSyncTurnState;            // the graph variable name "iSyncTurnState"

// src: PC_PDB_2019 0x140e358c0
bool AIProcess::StopCurrentIdle(Actor& arActor, bool abInstant, bool abKillFlavor)
{
    bool bIdleRunning = true;
    if (pMiddleHigh && (!pHigh || pHigh->hHandle178 == BSUntypedPointerHandle_21_5_hNull))
    {
        NiPointer<TESObjectREFR> spidletarget = GetReference(GetIdleTarget());
        if (abKillFlavor && spidletarget)
        {
            TESBoundObject* pBase = spidletarget->GetObjectReference();
            if (pBase->cFormType == IDLM)
            {
                BGSIdleMarker* pMarker = static_cast<BGSIdleMarker*>(pBase);
                if (pMarker->QKeywordD8())
                    ActorUtils::ChangeAnimFlavor(arActor, 0);
                if (pMarker->QKeywordE0())
                    ActorUtils::ChangeAnimFlavor(arActor, 0);
            }
        }
        SetIdleStopFlag(false);
        NiPointer<TESObjectREFR> sptarget = GetReference(GetTarget());
        TESObjectREFR* pTarget = pItemBeingUsed ? pItemBeingUsed->IsReference() : sptarget.get();
        // <<SEL
        BGSAction* pAction;
        if (!abInstant)
        {
            pAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_IDLE_STOP);
        }
        else
        {
            pAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_IDLE_STOP_INSTANT);
            if (pAction)
            {
                TESActionData actionData(ActionInput::ACTIONPRIORITY_0, &arActor, pAction, pTarget);
                if (actionData.DoIt())
                    bIdleRunning = false;
            }
            if (!bIdleRunning)
            {
                BGSAction* pMoveTurnAction = 0;
                int isyncIdleLocomotion = 0;
                if (arActor.GetGraphVariableInt(FixedStrings_strSyncLocomotionState, isyncIdleLocomotion) && isyncIdleLocomotion == 1)
                {
                    pMoveTurnAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_MOVE_START);
                }
                else
                {
                    int isyncTurnState = 1;
                    if (arActor.GetGraphVariableInt(FixedStrings_strSyncTurnState, isyncTurnState))
                    {
                        if (isyncTurnState == 0)
                            pMoveTurnAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_TURN_RIGHT);
                        else if (isyncTurnState == 2)
                            pMoveTurnAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_TURN_LEFT);
                    }
                }
                if (pMoveTurnAction)
                {
                    TESActionData moveTurnActionData(ActionInput::ACTIONPRIORITY_0, &arActor, pMoveTurnAction, pTarget);
                    moveTurnActionData.DoIt();
                }
            }
            else
                pAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_IDLE_STOP);
        }
        if (!abInstant || bIdleRunning)
        {
            TESActionData actionData(ActionInput::ACTIONPRIORITY_0, &arActor, pAction, pTarget);
            if (!actionData.DoIt() && abInstant)
                SetIdleStopFlag(arActor.GetRequiresIdleStop());
        }
        // SEL>>
        if (!abInstant && pHigh && pHigh->kLoadingIdle.QLength())
        {
            BGSAnimationSystemUtils::CancelLoadingIdle(arActor, pHigh->kLoadingIdle);
            pHigh->kLoadingIdle = BSFixedString::QEmptyString();
        }
        SetEating(false);
    }
    return !bIdleRunning;
}
}   // namespace ns_AIProcess_StopCurrentIdle

// @f4 0x140e35ff0  game/ai/AIProcess_High.cpp:2276
namespace ns_AIProcess_SetLastSeenLocationFromTarget {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};



// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};



class TESBoundObject;


struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class BGSInventoryList;




// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}



// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    void SetLastSeenLocationFromTarget();

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    // Fields from 0x18 to 0xbc are not used here.
    uint64_t unk018;
    uint64_t CurrentPackage_pPackage;
    uint64_t CurrentPackage_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t pCachedValues;
    uint64_t unk060;
    uint64_t ObjectList_m_item;
    uint64_t ObjectList_m_pkNext;
    uint64_t GenericLocationsList_m_item;
    uint64_t GenericLocationsList_m_pkNext;
    uint64_t pAcquireObject;
    uint64_t pSavedAcquireObject;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t pItemBeingUsed;
    uint64_t unk0B0;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

// Remembers where the target is now as the place it was last seen.  Only high-process actors keep it.
// src: PC_PDB_2019 0x140e35ff0
void AIProcess::SetLastSeenLocationFromTarget()
{
    if (pHigh) {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        if (sptarget) {
            pMiddleHigh->lastSeenPosition = sptarget->data.Location;
        }
    }
}
}   // namespace ns_AIProcess_SetLastSeenLocationFromTarget

// @f4 0x140e37930  game/ai/AIProcess_High.cpp:2821
namespace ns_AIProcess_RandomlyPlaySpecialIdles {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class TESObjectREFR;
class AIProcess;
class Actor;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Handle GetHandle() throw();
};
class ActorState {
public:
  void **vtable;
  unsigned flags;
  unsigned GetSitSleepState() {
    return reinterpret_cast<unsigned (*)(ActorState *)>(vtable[36])(this);
  }
};
struct NiAVObject { char objectState[0xbc]; float worldBoundRadius; };
struct TESRace { char raceData[0x1ac]; int size; };
class Actor : public TESObjectREFR {
public:
  char referenceData[0x100 - 0x30];
  ExtraDataList* extraList;
  char animationState[0x128 - 0x108];
  ActorState state;
  char animationData[0x2d0 - 0x138];
  unsigned boolBits;
  char processState[0x418 - 0x2d4];
  TESRace* pRace;
  char visibility[0x484 - 0x420];
  unsigned nVisFlags;
  bool IsAnimationBlocked() const { return (boolBits >> 31) & 1; }
  NiAVObject* Get3D() const {
    typedef NiAVObject* (*Getter)(const Actor*);
    return reinterpret_cast<Getter>((*reinterpret_cast<void***>(const_cast<Actor*>(this)))[140])(this);
  }
};
class TESBoundObject {
public:
  struct Methods {
    void *formMethods[51];
    TESObjectREFR *(*GetReference)(TESBoundObject *);
  } *methods;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *old = ptr;
      if (rhs.ptr)
        _InterlockedIncrement(&rhs.ptr->refCount);
      ptr = rhs.ptr;
      if (old)
        old->release();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
class HighProcessData {
public:
  char state[0x344];
  float fDistanceSqFromPlayer;
  char idleTimers[0x3e4 - 0x348];
  float idleTimer;
  char idleSettings[0x410 - 0x3e8];
  TESIdleForm* currentIdle;
  char fileData[8];
  BSFixedString dynamicIdleFilename;
  unsigned idleTarget;
  char idleState[0x571 - 0x42c];
  bool bPlayIdle, bIdleStarted;
};
class AIProcess {
  public:
  void RandomlyPlaySpecialIdles(Actor *);

public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char packageState[0xa8 - 0x18];
  TESBoundObject *pItemBeingUsed;
  char targetState[0xbc - 0xb0];
  Handle hTarget;
};
class TESPackage {
public:
  char formState[0x24];
  unsigned char type;
  char packageData[0x48 - 0x25];
  BGSIdleCollection* pIdleCollection;
};
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(Handle) const throw();
};
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern DialogueState *BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull, Main_iSceneIsComplex;
extern float fAIIdleWaitTimeComplexScene_uValue_str, fAIIdleWaitTime_uValue_str;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern class TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self) throw();

extern bool Actor_IsKnockedOut(Actor const *self) throw();
extern bool Actor_IsKnockedDown(Actor const *self) throw();
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern bool BGSAnimationSystemUtils_RunActionOnActorGetFile(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots) throw();
__forceinline bool CanPlayIdle(AIProcess *process, Actor *actor) {
  if (!process->pHigh || (actor == pPlayer_2 && BSTSingletonSDMBase_pinstanceS_VATS->mode == 1))
    return false;
  BGSSynchronizedAnimationManager *manager = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
  if (manager->IsReferenceInSynchronizedScene(actor->GetHandle()))
    return false;
  switch (actor->state.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  return (actor->state.flags & 0x1e0000) != 0xc0000 &&
         !actor->IsAnimationBlocked() && !Actor_IsKnockedOut(actor) &&
         !Actor_IsKnockedDown(actor);
}

__forceinline void PlaySpecialIdle(AIProcess *process, Actor *actor) {
  const Handle invalid(BSUntypedPointerHandle_21_5_hNull);
  RefPointer idleTarget;
  RefManager::GetSmartPointer(invalid, idleTarget);
  {
    RefPointer packageTarget;
    RefManager::GetSmartPointer(process->hTarget, packageTarget);
    idleTarget = packageTarget;
  }
  TESObjectREFR *target = process->pItemBeingUsed
                              ? process->pItemBeingUsed->methods->GetReference(
                                    process->pItemBeingUsed)
                              : idleTarget.ptr;
  if (process->pHigh->bPlayIdle) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData action(ActionInput::Normal, actor, defaults.objects[53],
                         target, ActionInput::Data(0));
    if (BGSAnimationSystemUtils_RunActionOnActorGetFile(*actor, action, process->pHigh->dynamicIdleFilename,
                      false) &&
        (action.pSequence || action.pAnimObjIdle)) {
      process->pHigh->bIdleStarted = false;
      process->pHigh->bPlayIdle = false;
      float timer = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
      if (process->pHigh)
        process->pHigh->idleTimer = timer;
      process->pHigh->currentIdle = 0;
      process->pHigh->idleTarget = BSUntypedPointerHandle_21_5_hNull;
    } else {
      process->pHigh->bPlayIdle = true;
    }
  }
}

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float fSpecialIdleTime, BSPrecisionTimer_fFrequencyMS, BSPrecisionTimer_fFrequencyMSRecip, fAIIdleAnimationDistance_uValue_str, fAIIdleAnimationLargeCreatureDistanceMult_uValue_str;
extern unsigned S35_AIProcess_High;
extern __int64 timer_AIProcess_High, timer_iTargetTime;
extern bool Actor_IsPathing(const Actor*) throw();
extern bool Actor_GetMoving(const Actor*) throw();
extern unsigned* AIProcess_GetCurrentFurniture(AIProcess*, unsigned*) throw();
extern bool PlayerCamera_QCameraEquals(const PlayerCamera*, unsigned) throw();
extern __int64 BSPrecisionTimer_GetTimer() throw();
extern TESPackage* ExtraDataList_GetPackageExtra(const ExtraDataList*) throw();
extern bool Actor_IsEating(Actor*) throw();

// src: PC_PDB_2019 0x140e37930
void AIProcess::RandomlyPlaySpecialIdles(Actor* apActor) {
  if (!pHigh || !(fSpecialIdleTime > 0) || !apActor ||
      (Actor_IsPathing(apActor) && !Actor_GetMoving(apActor)) ||
      !apActor->Get3D() || (apActor->nVisFlags & 7) != 7) return;
  unsigned furniture;
  if ((!apActor->state.GetSitSleepState() && *AIProcess_GetCurrentFurniture(this, &furniture) != BSUntypedPointerHandle_21_5_hNull) ||
      apActor->state.GetSitSleepState() == 7 ||
      (apActor == pPlayer_2 && !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 1))) return;
  if (!(S35_AIProcess_High & 1)) {
    S35_AIProcess_High |= 1;
    timer_AIProcess_High = 0;
    timer_iTargetTime = 0;
  }
  timer_AIProcess_High = BSPrecisionTimer_GetTimer();
  timer_iTargetTime = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * 100.0f);
  float distance = apActor->Get3D()->worldBoundRadius * 0.015625f * fAIIdleAnimationDistance_uValue_str;
  if (apActor->pRace && apActor->pRace->size >= 2) distance *= fAIIdleAnimationLargeCreatureDistanceMult_uValue_str;
  if (!pHigh->currentIdle && distance * distance >= pHigh->fDistanceSqFromPlayer) {
    TESPackage* package = AIProcess_GetPackageThatIsRunning_2(this);
    if (package && package->type == 0x1c) package = ExtraDataList_GetPackageExtra(apActor->extraList);
    if ((!package || (!package->pIdleCollection && package->type != 0x1a)) &&
        !Actor_IsEating(apActor) && !apActor->IsAnimationBlocked() && CanPlayIdle(this, apActor))
      PlaySpecialIdle(this, apActor);
  }
  float elapsed = static_cast<float>(BSPrecisionTimer_GetTimer() - timer_AIProcess_High) * BSPrecisionTimer_fFrequencyMSRecip;
  fSpecialIdleTime -= elapsed;
}
}   // namespace ns_AIProcess_RandomlyPlaySpecialIdles

// @f4 0x140e38380  game/ai/AIProcess_High.cpp:3165
namespace ns_AIProcess_SetPreloadedFurnitureSubgraph {


class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long iRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <typename T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.pObject->iRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};



// A small array of subgraph handles (two kept in place).
struct SubgraphHandleArray
{
    uint64_t uiAllocator[3];
    uint32_t uiSize;
    uint32_t uiPad;

    bool BSTArray_CopyTo_SubgraphHandle_16(SubgraphHandleArray& arDest) const;
};

// A small array of subgraph identifiers (two kept in place).
struct SubgraphIdentifierArray
{
    uint32_t uiCapacityAndLocal;
    uint32_t uiPad;
    union
    {
        SubgraphIdentifier* pHeap;
        SubgraphIdentifier kLocal[2];
    };
    uint32_t uiSize;
    uint32_t uiPad1c;

    SubgraphIdentifier& operator[](uint32_t auiIndex)
    {
        SubgraphIdentifier* pData = (uiCapacityAndLocal & 0x80000000) ? kLocal : pHeap;
        return pData[auiIndex];
    }
};

struct IdleManagerRootArena
{
    uint8_t pad00[0x38];
};

enum
{
    SUBGRAPH_FURNITURE = 5
};

class ExtraAnimGraphPreload
{
public:
    uint8_t pad00[0x30];
    SubgraphHandleArray* pSubGraphHandles;
    uint64_t uiSubGraphHandleCapacity;
    uint32_t uiSubGraphHandleCount;
    uint8_t pad44[0xb8 - 0x44];
    IdleManagerRootArena FurnitureIdleManagerRootsA;
    uint8_t padf0[0x130 - 0xf0];
    SubgraphIdentifierArray FurnitureSubGraphID;
    BSPointerHandle<TESObjectREFR> hFurniture;
    bool bInitialGraphsSet;
    bool bFurnitureGraphSet;
};

class MiddleHighProcessData
{
public:
    uint8_t pad000[0x2b8];
    SubgraphHandleArray* pSubGraphHandles;
};

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;

    void SetPreloadedFurnitureSubgraph(const Actor& arActorC, ExtraAnimGraphPreload& arPreloadExtra);
    void SetFurnitureSubgraphID(const SubgraphIdentifier& arID);
};

bool TESFurniture_IsFirstOnly(TESObjectREFR* apFurnitureRef);
void BGSAnimationSystemUtils_ReleaseSubGraph(const Actor& arActor, SubgraphHandleArray& arHandles, bool abRelease);
void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaHeapAlloc(IdleManagerRootArena& arRoots, AIProcess& arProcess);

// src: PC_PDB_2019 0x140e38380
void AIProcess::SetPreloadedFurnitureSubgraph(const Actor& arActorC, ExtraAnimGraphPreload& arPreloadExtra)
{
    NiPointer<TESObjectREFR> spfurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arPreloadExtra.hFurniture, spfurniture);
    if (spfurniture)
    {
        if (arPreloadExtra.FurnitureSubGraphID.uiSize > 0)
        {
            SubgraphHandleArray& rPreloadedHandles = arPreloadExtra.pSubGraphHandles[SUBGRAPH_FURNITURE];
            if (pMiddleHigh)
            {
                if (pMiddleHigh->pSubGraphHandles[SUBGRAPH_FURNITURE].uiSize != 0)
                {
                    BGSAnimationSystemUtils_ReleaseSubGraph(arActorC, pMiddleHigh->pSubGraphHandles[SUBGRAPH_FURNITURE], true);
                }
                rPreloadedHandles.BSTArray_CopyTo_SubgraphHandle_16(pMiddleHigh->pSubGraphHandles[SUBGRAPH_FURNITURE]);
            }
            BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaHeapAlloc(arPreloadExtra.FurnitureIdleManagerRootsA, *this);
            uint32_t uiCount = arPreloadExtra.FurnitureSubGraphID.uiSize;
            if (uiCount != 0)
            {
                uint32_t uiIndex = 0;
                if (uiCount > 1)
                {
                    uiIndex = TESFurniture_IsFirstOnly(spfurniture) ? 1 : 0;
                }
                SetFurnitureSubgraphID(arPreloadExtra.FurnitureSubGraphID[uiIndex]);
            }
            arPreloadExtra.bFurnitureGraphSet = true;
        }
    }
}
}   // namespace ns_AIProcess_SetPreloadedFurnitureSubgraph

// @f4 0x140e38540  game/ai/AIProcess_High.cpp:3044
namespace ns_AIProcess_LoadSubGraphsForLoadGame {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    bool operator!=(const BSPointerHandle& arHandle) const { return handle.iHandle != arHandle.handle.iHandle; }

    Handle handle;
};




// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, IKeywordFormBase at 50)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const IKeywordFormBase& AsKeywordFormBase() const { return keywordFormBase; }

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    IKeywordFormBase keywordFormBase;       // 50
};

// src: Gamebryo NiPointer<T> (holds the pointer only; the reference it stands for is dropped by its owner)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    // Takes over the reference held by another pointer.
    NiPointer& operator=(NiPointer&& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        arPointer.m_pObject = 0;
        m_pObject = pObject;
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the reference a stored handle stands for, held while it is in scope and dropped at its end)
struct REFRLock
{
    explicit REFRLock(BSPointerHandle<TESObjectREFR>& arHandle)
    {
        NiPointer<TESObjectREFR> spLookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spLookup);
        spRef = static_cast<NiPointer<TESObjectREFR>&&>(spLookup);
    }
    ~REFRLock()
    {
        if (spRef.m_pObject)
            spRef.m_pObject->DecRefCount();
    }

    NiPointer<TESObjectREFR> spRef;
};

// src: PC_PDB_2019 (BSTSmallArray<SubgraphHandle,2>; nothing of it is read here)
template <class T, unsigned int N>
class BSTSmallArray
{
};

// src: PC_PDB_2019 (BGSAnimationSubGraphDataSingleton::Role)
class BGSAnimationSubGraphDataSingleton
{
public:
    // src: reasoned name (the role the furniture subgraph is requested for)
    enum Role
    {
        kFurniture = 2
    };
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
// src: reasoned name (the first, most urgent priority)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0
};

// src: PC_PDB_2019 (BGSAnimationSystemUtils)
namespace BGSAnimationSystemUtils
{
    // src: PC_PDB_2019 0x140f91980
    bool RequestAnimationSubGraph(const Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC,
                                  const BGSAnimationSubGraphDataSingleton::Role& areRole,
                                  const IKeywordFormBase& arKeywords, const IO_TASK_PRIORITY& arePriority,
                                  BSTSmallArray<SubgraphHandle, 2>& arSubgraphs);
    // src: PC_PDB_2019 0x140f90ab0
    void ApplyActiveDynamicIdlesForLoadedActor(Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC);
    // src: PC_PDB_2019 0x140f91420
    void ApplyUnrecoverableSubgraphsForLoadedActor(Actor& arActor,
                                                   const BSAnimationGraphManager& arAnimationGraphManagerC);
}

// src: reasoned name (the animation data of the middle-high process; holds the furniture subgraph handles)
struct ProcessAnimationData
{
    uint64_t unk00;                            // 00
    uint64_t unk08;                            // 08
    uint64_t unk10;                            // 10
    uint64_t unk18;                            // 18
    uint64_t unk20;                            // 20
    uint64_t unk28;                            // 28
    uint64_t unk30;                            // 30
    uint64_t unk38;                            // 38
    uint64_t unk40;                            // 40
    uint64_t unk48;                            // 48
    uint64_t unk50;                            // 50
    uint64_t unk58;                            // 58
    uint64_t unk60;                            // 60
    uint64_t unk68;                            // 68
    uint64_t unk70;                            // 70
    uint64_t unk78;                            // 78
    uint64_t unk80;                            // 80
    uint64_t unk88;                            // 88
    uint64_t unk90;                            // 90
    uint64_t unk98;                            // 98
    uint64_t unka0;                            // a0
    uint64_t unka8;                            // a8
    uint64_t unkb0;                            // b0
    uint64_t unkb8;                            // b8
    BSTSmallArray<SubgraphHandle, 2> FurnitureSubgraphs;   // c0
};

// src: PC_PDB_2019 (MiddleHighProcessData)
// src: reasoned names (the two members read here)
struct MiddleHighProcessData
{
    uint64_t unk00;                            // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;                            // 08
    uint64_t unk10;                            // 10
    uint64_t unk18;                            // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;                            // 20
    uint64_t unk28;                            // 28
    uint64_t unk30;                            // 30
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;                            // 38
    uint64_t unk40;                            // 40
    uint64_t unk48;                            // 48
    uint64_t unk50;                            // 50
    uint64_t spPoseBound_m_pObject;                            // 58
    uint64_t unk60;                            // 60
    uint64_t RunOncePackage_pPackage;                            // 68
    uint64_t RunOncePackage_pData;                            // 70
    uint64_t unk78;                            // 78
    uint64_t unk80;                            // 80
    uint64_t unk88;                            // 88
    uint64_t DeadDetectList_pBuffer;                            // 90
    uint64_t unk98;                            // 98
    uint64_t unka0;                            // a0
    uint64_t RefListChairBed_m_item;                            // a8
    uint64_t RefListChairBed_m_pkNext;                            // b0
    uint64_t unkb8;                            // b8
    uint64_t unkc0;                            // c0
    uint64_t unkc8;                            // c8
    uint64_t unkd0;                            // d0
    uint64_t unkd8;                            // d8
    uint64_t unke0;                            // e0
    uint64_t unke8;                            // e8
    uint64_t unkf0;                            // f0
    uint64_t unkf8;                            // f8
    uint64_t spAnimResponse_pPtr;                           // 100
    uint64_t CommandedActorsA_pBuffer;                           // 108
    uint64_t unk110;                           // 110
    uint64_t unk118;                           // 118
    uint64_t unk120;                           // 120
    uint64_t unk128;                           // 128
    uint64_t unk130;                           // 130
    uint64_t unk138;                           // 138
    uint64_t unk140;                           // 140
    uint64_t unk148;                           // 148
    uint64_t unk150;                           // 150
    uint64_t unk158;                           // 158
    uint64_t unk160;                           // 160
    uint64_t unk168;                           // 168
    uint64_t unk170;                           // 170
    uint64_t unk178;                           // 178
    uint64_t unk180;                           // 180
    uint64_t unk188;                           // 188
    uint64_t unk190;                           // 190
    uint64_t unk198;                           // 198
    uint64_t unk1a0;                           // 1a0
    uint64_t unk1a8;                           // 1a8
    uint64_t unk1b0;                           // 1b0
    uint64_t unk1b8;                           // 1b8
    uint64_t unk1c0;                           // 1c0
    uint64_t unk1c8;                           // 1c8
    uint64_t unk1d0;                           // 1d0
    uint64_t unk1d8;                           // 1d8
    uint64_t unk1e0;                           // 1e0
    uint64_t unk1e8;                           // 1e8
    uint64_t pWeaponBone;                           // 1f0
    uint64_t pHeadNode;                           // 1f8
    uint64_t pTorsoNode;                           // 200
    uint64_t pFaceTargetSourceNode;                           // 208
    uint64_t pFaceNodeSkinned;                           // 210
    uint64_t pLightingProperty_m_pObject;                           // 218
    uint64_t pListItemstoEquipUnequip;                           // 220
    uint64_t pLastHitData;                           // 228
    uint64_t pHeadDeferredHideLimb;                           // 230
    uint64_t ActiveEffects_DataA_pBuffer;                           // 238
    uint64_t unk240;                           // 240
    uint64_t unk248;                           // 248
    uint64_t unk250;                           // 250
    uint64_t spAnimationGraphManager_pPtr;                           // 258
    uint64_t pAnimationVariableCache;                           // 260
    uint64_t SubGraphIdleManagerRootA_pBuffer;                           // 268
    uint64_t unk270;                           // 270
    uint64_t unk278;                           // 278
    uint64_t unk280;                           // 280
    uint64_t EquippedItems_pBuffer;                           // 288
    uint64_t unk290;                           // 290
    uint64_t unk298;                           // 298
    uint64_t ClothExtraDataCacheA_pBuffer;                           // 2a0
    uint64_t unk2a8;                           // 2a8
    uint64_t unk2b0;                           // 2b0
    ProcessAnimationData* pAnimationData;                  // 2b8
    uint64_t unk2c0;                           // 2c0
    uint64_t unk2c8;                           // 2c8
    uint64_t unk2d0;                           // 2d0
    uint64_t unk2d8;                           // 2d8
    uint64_t unk2e0;                           // 2e0
    uint64_t unk2e8;                           // 2e8
    uint64_t unk2f0;                           // 2f0
    uint64_t unk2f8;                           // 2f8
    uint64_t unk300;                           // 300
    uint64_t unk308;                           // 308
    uint64_t unk310;                           // 310
    uint64_t unk318;                           // 318
    uint64_t unk320;                           // 320
    uint64_t unk328;                           // 328
    uint64_t unk330;                           // 330
    uint64_t unk338;                           // 338
    uint64_t unk340;                           // 340
    uint64_t unk348;                           // 348
    uint64_t spStanceData_pPtr;                           // 350
    uint64_t NodeLocationArray_pBuffer;                           // 358
    uint64_t unk360;                           // 360
    uint64_t unk368;                           // 368
    uint64_t unk370;                           // 370
    uint64_t unk378;                           // 378
    uint64_t unk380;                           // 380
    uint64_t unk388;                           // 388
    uint64_t unk390;                           // 390
    uint64_t unk398;                           // 398
    uint32_t fHeadHeightOffset;                                       // 3a0
    BSPointerHandle<TESObjectREFR> hCurrentFurniture;      // 3a4
};

// src: PC_PDB_2019 0x140e63820 (`anonymous namespace'::LoadInitialSubgraphsHelper)
bool LoadInitialSubgraphsHelper(Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC,
                   IO_TASK_PRIORITY& arePriority, MiddleHighProcessData& arMiddleHigh);

// src: PC_PDB_2019 0x140e75370 (AIProcess::GetOccupiedFurniture, returning the handle through the second argument)
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apHandle);

// The null reference handle.
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (AIProcess; only the members used here)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e38100
    void ClearSubGraphs(const Actor& arActor, bool abClearAll);
    // src: PC_PDB_2019 0x140e753a0 (AIProcess::GetOccupiedFurniture)
    BSPointerHandle<TESObjectREFR> GetOccupiedFurniture() const;

    bool LoadSubGraphsForLoadGame(Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC);

    MiddleLowProcessData* pMiddleLow;                      // 00  MiddleLowProcessData*
    MiddleHighProcessData* pMiddleHigh;    // 08
};

// src: PC_PDB_2019 0x140e38540
bool AIProcess::LoadSubGraphsForLoadGame(Actor& arActor, const BSAnimationGraphManager& arAnimationGraphManagerC)
{
    // Q14: the result is declared first, set to false, and returned once at the end; declared where the initial
    // subgraphs are loaded and returned from inside the block, the two handle compares below use other registers.
    bool bResult = false;
    // Start over from no subgraphs at all.
    ClearSubGraphs(arActor, true);
    if (pMiddleHigh)
    {
        // Load the initial subgraphs at the most urgent priority.
        IO_TASK_PRIORITY epriority = IO_TASK_PRIORITY_CRITICAL;
        bResult = LoadInitialSubgraphsHelper(arActor, arAnimationGraphManagerC, epriority, *pMiddleHigh);
        // An actor saved while using furniture also needs the furniture subgraph.
        if (pMiddleHigh->hCurrentFurniture != BSUntypedPointerHandle_21_5_hNull)
        {
            BSPointerHandle<TESObjectREFR> hOccupied;
            // Q14: the handle filled in by the other GetOccupiedFurniture overload is compared in place, as the left
            // side; through an inline wrapper returning a reference that overload is called first.
            if (*reinterpret_cast<BSPointerHandle<TESObjectREFR>*>(
                    AIProcess_GetCurrentFurnitureHandle(this, &hOccupied.handle.iHandle)) != GetOccupiedFurniture())
            {
                REFRLock spcurrentFurniture(pMiddleHigh->hCurrentFurniture);
                bool bRequested = false;
                if (spcurrentFurniture.spRef)
                {
                    BGSAnimationSubGraphDataSingleton::Role eRole = BGSAnimationSubGraphDataSingleton::kFurniture;
                    bRequested = BGSAnimationSystemUtils::RequestAnimationSubGraph(
                        arActor, arAnimationGraphManagerC, eRole, spcurrentFurniture.spRef->AsKeywordFormBase(),
                        epriority, pMiddleHigh->pAnimationData->FurnitureSubgraphs);
                }
                bResult = bRequested || bResult;
            }
        }
        // Put back the dynamic idles and the subgraphs that cannot be rebuilt later.
        BGSAnimationSystemUtils::ApplyActiveDynamicIdlesForLoadedActor(arActor, arAnimationGraphManagerC);
        BGSAnimationSystemUtils::ApplyUnrecoverableSubgraphsForLoadedActor(arActor, arAnimationGraphManagerC);
    }
    return bResult;
}
}   // namespace ns_AIProcess_LoadSubGraphsForLoadGame

// @f4 0x140e39650  game/ai/AIProcess_High.cpp:3734
namespace ns_AIProcess_CreateFollownoEscort {
class Actor;
class TESPackage;

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

enum PTYPE
{
    PTYPE_FOLLOW = 1
};

enum PACK_TARG_TYPE
{
    PACK_TARG_REFERENCE = 0
};

class PackageTarget
{
public:
    PackageTarget();
    ~PackageTarget();
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(TESObjectREFR* apRef);
    void SetTargValue(int aiValue);

    char pad00[0x18];
};

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    void SetPackageTarget(PackageTarget* apTarget);

    char pad00[0x20];
    uint32_t iPackFlags;
    bool GetFlag23() const { return (iPackFlags >> 23) & 1; }
    void SetFlag23(bool abSet)
    {
        if (abSet)
            iPackFlags |= 0x800000;
        else
            iPackFlags &= ~0x800000;
    }
    uint8_t ePackType;
    char pad25[0x40 - 0x25];
    PackageTarget* pPackTarget;
    char pad48[0x68 - 0x48];
    TESCombatStyle* pData68;
    char pad70[0xc0 - 0x70];
    int iProcedureType;
};

class ActorPackage
{
public:
    char pad00[0x24];
    uint32_t bFlag0 : 1;
    uint32_t iFlags1 : 8;
    uint32_t bFlag9 : 1;
    uint32_t iFlags10 : 22;
    bool Flag9() const { return bFlag9; }
    bool Flag0() const { return bFlag0; }
};

extern int* Procedure_Action[];

inline int GetProcedureType(int aiPackType, int aiIndex) { return Procedure_Action[aiPackType][aiIndex]; }

extern TESObjectREFR* pPlayer_2;
extern float fAIAwareofPlayerTimer_uValue_str;
extern BSPointerHandle<TESObjectREFR> hPlayer_2;


class HighProcessData
{
public:
    char pad000[0x3f8];
    float fFollowTimer;
    char pad3fc[0x570 - 0x3fc];
    bool b570;
    char pad571[3];
    bool b574;
    bool b575;
};

void SetHeadTrackTargetActorsOnly(HighProcessData* apHigh, MiddleHighProcessData* apMiddleHigh, Actor* apActor, int abFlag, TESObjectREFR* apTarget, BSFaceGenAnimationData* apFaceData);

class Actor
{
public:
    virtual void Actor_v000();
    virtual void Actor_v001();
    virtual void Actor_v002();
    virtual void Actor_v003();
    virtual void Actor_v004();
    virtual void Actor_v005();
    virtual void Actor_v006();
    virtual void Actor_v007();
    virtual void Actor_v008();
    virtual void Actor_v009();
    virtual void Actor_v00a();
    virtual void Actor_v00b();
    virtual void Actor_v00c();
    virtual void Actor_v00d();
    virtual void Actor_v00e();
    virtual void Actor_v00f();
    virtual void Actor_v010();
    virtual void Actor_v011();
    virtual void Actor_v012();
    virtual void Actor_v013();
    virtual void Actor_v014();
    virtual void Actor_v015();
    virtual void Actor_v016();
    virtual void Actor_v017();
    virtual void Actor_v018();
    virtual void Actor_v019();
    virtual void Actor_v01a();
    virtual void Actor_v01b();
    virtual void Actor_v01c();
    virtual void Actor_v01d();
    virtual void Actor_v01e();
    virtual void Actor_v01f();
    virtual void Actor_v020();
    virtual void Actor_v021();
    virtual void Actor_v022();
    virtual void Actor_v023();
    virtual void Actor_v024();
    virtual void Actor_v025();
    virtual void Actor_v026();
    virtual void Actor_v027();
    virtual void Actor_v028();
    virtual void Actor_v029();
    virtual void Actor_v02a();
    virtual void Actor_v02b();
    virtual void Actor_v02c();
    virtual void Actor_v02d();
    virtual void Actor_v02e();
    virtual void Actor_v02f();
    virtual void Actor_v030();
    virtual void Actor_v031();
    virtual void Actor_v032();
    virtual void Actor_v033();
    virtual void Actor_v034();
    virtual void Actor_v035();
    virtual void Actor_v036();
    virtual void Actor_v037();
    virtual void Actor_v038();
    virtual void Actor_v039();
    virtual void Actor_v03a();
    virtual void Actor_v03b();
    virtual void Actor_v03c();
    virtual void Actor_v03d();
    virtual void Actor_v03e();
    virtual void Actor_v03f();
    virtual void Actor_v040();
    virtual void Actor_v041();
    virtual void Actor_v042();
    virtual void Actor_v043();
    virtual void Actor_v044();
    virtual void Actor_v045();
    virtual void Actor_v046();
    virtual void Actor_v047();
    virtual void Actor_v048();
    virtual void Actor_v049();
    virtual void Actor_v04a();
    virtual void Actor_v04b();
    virtual void Actor_v04c();
    virtual void Actor_v04d();
    virtual void Actor_v04e();
    virtual void Actor_v04f();
    virtual void Actor_v050();
    virtual void Actor_v051();
    virtual void Actor_v052();
    virtual void Actor_v053();
    virtual void Actor_v054();
    virtual void Actor_v055();
    virtual void Actor_v056();
    virtual void Actor_v057();
    virtual void Actor_v058();
    virtual void Actor_v059();
    virtual void Actor_v05a();
    virtual void Actor_v05b();
    virtual void Actor_v05c();
    virtual void Actor_v05d();
    virtual void Actor_v05e();
    virtual void Actor_v05f();
    virtual void Actor_v060();
    virtual void Actor_v061();
    virtual void Actor_v062();
    virtual void Actor_v063();
    virtual void Actor_v064();
    virtual void Actor_v065();
    virtual void Actor_v066();
    virtual void Actor_v067();
    virtual void Actor_v068();
    virtual void Actor_v069();
    virtual void Actor_v06a();
    virtual void Actor_v06b();
    virtual void Actor_v06c();
    virtual void Actor_v06d();
    virtual void Actor_v06e();
    virtual void Actor_v06f();
    virtual void Actor_v070();
    virtual void Actor_v071();
    virtual void Actor_v072();
    virtual void Actor_v073();
    virtual void Actor_v074();
    virtual void Actor_v075();
    virtual void Actor_v076();
    virtual void Actor_v077();
    virtual void Actor_v078();
    virtual void Actor_v079();
    virtual void Actor_v07a();
    virtual void Actor_v07b();
    virtual void Actor_v07c();
    virtual void Actor_v07d();
    virtual void Actor_v07e();
    virtual void Actor_v07f();
    virtual void Actor_v080();
    virtual void Actor_v081();
    virtual void Actor_v082();
    virtual void Actor_v083();
    virtual void Actor_v084();
    virtual void Actor_v085();
    virtual void Actor_v086();
    virtual void Actor_v087();
    virtual void Actor_v088();
    virtual void Actor_v089();
    virtual void Actor_v08a();
    virtual void Actor_v08b();
    virtual void Actor_v08c();
    virtual void Actor_v08d();
    virtual void Actor_v08e();
    virtual void Actor_v08f();
    virtual void Actor_v090();
    virtual void Actor_v091();
    virtual void Actor_v092();
    virtual void Actor_v093();
    virtual void Actor_v094();
    virtual void Actor_v095();
    virtual void Actor_v096();
    virtual void Actor_v097();
    virtual void Actor_v098();
    virtual void Actor_v099();
    virtual void Actor_v09a();
    virtual void Actor_v09b();
    virtual void Actor_v09c();
    virtual void Actor_v09d();
    virtual void Actor_v09e();
    virtual void Actor_v09f();
    virtual void Actor_v0a0();
    virtual void Actor_v0a1();
    virtual void Actor_v0a2();
    virtual void Actor_v0a3();
    virtual void Actor_v0a4();
    virtual void Actor_v0a5();
    virtual void Actor_v0a6();
    virtual void Actor_v0a7();
    virtual void Actor_v0a8();
    virtual void Actor_v0a9();
    virtual void Actor_v0aa();
    virtual void Actor_v0ab();
    virtual void Actor_v0ac();
    virtual void Actor_v0ad();
    virtual void Actor_v0ae();
    virtual void Actor_v0af();
    virtual void Actor_v0b0();
    virtual void Actor_v0b1();
    virtual void Actor_v0b2();
    virtual void Actor_v0b3();
    virtual void Actor_v0b4();
    virtual void Actor_v0b5();
    virtual void Actor_v0b6();
    virtual void Actor_v0b7();
    virtual void Actor_v0b8();
    virtual void Actor_v0b9();
    virtual void Actor_v0ba();
    virtual void Actor_v0bb();
    virtual void Actor_v0bc();
    virtual void Actor_v0bd();
    virtual void Actor_v0be();
    virtual void Actor_v0bf();
    virtual void Actor_v0c0();
    virtual void Actor_v0c1();
    virtual void Actor_v0c2();
    virtual void Actor_v0c3();
    virtual void Actor_v0c4();
    virtual void Actor_v0c5();
    virtual void Actor_v0c6();
    virtual void Actor_v0c7();
    virtual void Actor_v0c8();
    virtual void Actor_v0c9();
    virtual void Actor_v0ca();
    virtual void Actor_v0cb();
    virtual void Actor_v0cc();
    virtual void Actor_v0cd();
    virtual void Actor_v0ce();
    virtual void Actor_v0cf();
    virtual void Actor_v0d0();
    virtual void Actor_v0d1();
    virtual void Actor_v0d2();
    virtual void Actor_v0d3();
    virtual void Actor_v0d4();
    virtual void Actor_v0d5();
    virtual void Actor_v0d6();
    virtual void Actor_v0d7();
    virtual void Actor_v0d8();
    virtual void Actor_v0d9();
    virtual void Actor_v0da();
    virtual void Actor_v0db();
    virtual void Actor_v0dc();
    virtual void Actor_v0dd();
    virtual void Actor_v0de();
    virtual void Actor_v0df();
    virtual void Actor_v0e0();
    virtual void Actor_v0e1();
    virtual void Actor_v0e2();
    virtual void Actor_v0e3();
    virtual void Actor_v0e4();
    virtual void Actor_v0e5();
    virtual void Actor_v0e6();
    virtual void Actor_v0e7();
    virtual void Actor_v0e8();
    virtual void Actor_v0e9();
    virtual void Actor_v0ea();
    virtual void Actor_v0eb();
    virtual void Actor_v0ec();
    virtual void Actor_v0ed();
    virtual void Actor_v0ee();
    virtual void Actor_v0ef();
    virtual void Actor_v0f0();
    virtual void Actor_v0f1();
    virtual void Actor_v0f2();
    virtual void Actor_v0f3();
    virtual void Actor_v0f4();
    virtual void Actor_v0f5();
    virtual void Actor_v0f6();
    virtual void Actor_v0f7();
    virtual void Actor_v0f8();
    virtual void StandUp();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abSomething);

    bool IsInSittingSleepingState(bool abCheckGetUp);
    bool Actor_GetCommandState();
    bool GetCommandWorkshopState() { return Actor_GetCommandState(); }
};

class AIProcess
{
public:
    TESPackage* AIProcess_GetPackageThatIsRunning_2();
    TESPackage* GetPackageThatIsRunning() { return AIProcess_GetPackageThatIsRunning_2(); }
    ActorPackage* GetActorPackageThatIsRunning();
    int GetProcedureIndexRunning() const;
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& arActor);
    void AIProcess_SetFollowTarget(BSPointerHandle<TESObjectREFR> ahTarget);
    void SetFollowTarget(BSPointerHandle<TESObjectREFR> ahTarget) { AIProcess_SetFollowTarget(ahTarget); }
    void CreateFollownoEscort(Actor* apActor, bool abflag, bool abForce);

    bool Get570() const { return pHigh && pHigh->b570; }
    bool Get574() const { return pHigh && pHigh->b574; }
    bool Get575() const { return pHigh && pHigh->b575; }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

void AIProcess::CreateFollownoEscort(Actor* apActor, bool abflag, bool abForce)
{
    if (!pHigh)
        return;
    TESPackage* pPackage = GetPackageThatIsRunning();
    if (!abForce && pPackage && !apActor->GetCommandWorkshopState() && !Get570() && !Get574())
    {
        ActorPackage* pActorPackage = GetActorPackageThatIsRunning();
        if (!pActorPackage || !pActorPackage->Flag9() || !pActorPackage->Flag0())
        {
            if (pPackage->ePackType == 5)
            {
                int iType = pPackage->iProcedureType; if (Procedure_Action[iType][GetProcedureIndexRunning()] != 1)
                    return;
            }
            else if (pPackage->ePackType == 6 || pPackage->ePackType == 0)
            {
                int iType = pPackage->iProcedureType; if (Procedure_Action[iType][GetProcedureIndexRunning()] != 0x37)
                    return;
            }
            else
            {
                return;
            }
        }
    }
    if (apActor->IsInSittingSleepingState(false) && !abflag)
        apActor->StandUp();
    TESPackage* pNewPackage = TESPackage::CreatePackage(PTYPE_FOLLOW);
    pNewPackage->SetPackType(PTYPE_FOLLOW);
    pNewPackage->iPackFlags |= 6;
    PackageTarget newtarget;
    pNewPackage->SetPackageTarget(&newtarget);
    pNewPackage->pPackTarget->SetTargType(PACK_TARG_REFERENCE);
    pNewPackage->pPackTarget->SetTargReference(pPlayer_2);
    PackageTarget* pTarget = pNewPackage->pPackTarget;
    if (abflag)
        pTarget->SetTargValue(3000);
    else
        pTarget->SetTargValue(200);
    if (pPackage)
    {
        pNewPackage->pData68 = pPackage->pData68;
        pNewPackage->SetFlag23(pPackage->GetFlag23());
    }
    pNewPackage->iProcedureType = 0x2b;
    if (Get575())
        apActor->PutCreatedPackage(pNewPackage, false, true, false);
    else
        apActor->PutCreatedPackage(pNewPackage, true, true, false);
    TESObjectREFR* pPlayer = pPlayer_2;
    if (pHigh)
        SetHeadTrackTargetActorsOnly(pHigh, pMiddleHigh, apActor, true, pPlayer, GetFaceAnimationData(*apActor));
    SetFollowTarget(hPlayer_2);
    if (abflag)
        pHigh->fFollowTimer = fAIAwareofPlayerTimer_uValue_str;
}
}   // namespace ns_AIProcess_CreateFollownoEscort

// @f4 0x140e3a4d0  game/ai/AIProcess_High.cpp:5141
namespace ns_AIProcess_ProcessGreet_DIALOGUE_TYPE {
extern __declspec(thread) unsigned etMemContextS;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern const float real_3f800000;

struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apObject);
};

static inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apObject) {
  if (apObject && !(apObject->uiRefCount & 0x3ff))
    return BSPointerHandle<TESObjectREFR>();
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

class AIProcess;

enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};



class Actor : public TESObjectREFR {
public:
  char pad30[0x300 - 0x30];
  AIProcess *currentProcess;
  char pad308[0x37c - 0x308];
  BSPointerHandle<TESObjectREFR> hDialogueTarget;
  void StopMoving(float afDecelerationMult);
};

class PlayerCharacter : public Actor {};

class BGSStoryTeller {
public:
  TESTopicInfo *GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                                         TESObjectREFR *apActor, TESObjectREFR *apTarget,
                                         TESTopic *apPrevTopic, BGSDialogueBranch *apBranch,
                                         BGSKeyword *apKeyword);
};

extern BGSStoryTeller *BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;

class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;

  bool ProcessGreet(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                    TESObjectREFR *apTarget, BGSDialogueBranch *apBranch, bool abForceSub,
                    bool abStop, bool abQue, bool abSayCallBack);
  DialogueItem *GetGreetingInfo();
  void CreateFollownoEscort(Actor *apActor, bool abflag, bool abForce);

private:
  bool ProcessGreet_High(Actor *apActor, TESTopic *apGreetTopic, TESTopicInfo *apGreetTopicInfo,
                         bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
};

// src: PC_PDB_2019 0x140e3a4d0
bool AIProcess::ProcessGreet(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                             TESObjectREFR *apTarget, BGSDialogueBranch *apBranch,
                             bool abForceSub, bool abStop, bool abQue, bool abSayCallBack) {
  bool bResult = false;
  if (pHigh) {
    MemoryContextScope context(0x72);
    TESTopicInfo *pInfo = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetRunningQuestTopicInfo(aeType, aeSubtype, apActor,
                                                                 apTarget, 0, apBranch, 0);
    if (pInfo) {
      Actor *pTargetActor = 0;
      if (apTarget) {
        apActor->hDialogueTarget = GetHandle(apTarget);
        if (apTarget->cFormType == 0x41)
          pTargetActor = static_cast<Actor *>(apTarget);
      }
      bResult = ProcessGreet_High(apActor, pInfo->pParentTopic, pInfo, abForceSub, abStop, abQue,
                                  abSayCallBack);
      if (bResult && pTargetActor && apActor == TESObjectREFR_pPlayerRefr) {
        DialogueItem *pItem = pPlayer_2->currentProcess->GetGreetingInfo();
        if (pItem && pItem->pInfo->GetScene()) {
          pTargetActor->StopMoving(real_3f800000);
          pTargetActor->currentProcess->CreateFollownoEscort(pTargetActor, true, true);
        }
      }
    }
  }
  return bResult;
}
}   // namespace ns_AIProcess_ProcessGreet_DIALOGUE_TYPE

// @f4 0x140e3a7d0  game/ai/AIProcess_High.cpp:5355
namespace ns_AIProcess_QueueDialogueToSay {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) throw() : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = previous; }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();

enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};

class Actor;

struct ActorVtbl {
    void *slots[0x4e];
    bool (*IsTalking)(const Actor *);
};
class Actor {
public:
    const ActorVtbl *vtbl;
    bool IsTalking() const throw() { return vtbl->IsTalking(this); }
};

class PlayerCharacter;
extern TESObjectREFR *pPlayer_2;


template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(const T &value) throw() {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != unsigned(-1))
            new (static_cast<T *>(data) + index) T(value);
    }
};

struct QueuedDialogue {
    DIALOGUE_TYPE eType;
    DIALOGUE_SUBTYPE eSubtype;
    TESTopic *pTopic;
    TESTopicInfo *pInfo;
    TESObjectREFR *pTarget;
    QueuedDialogue() throw() : eType(DIALOGUE_TYPE(0)), eSubtype(DIALOGUE_SUBTYPE(0)), pTopic(0), pInfo(0), pTarget(0) {}
    static void *operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

struct HighProcessData {
    char state[0x308];
    BSTArray<QueuedDialogue *> dialogueQueue;
};

class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData *pHigh;

    bool ProcessGreet(Actor *apActor, TESTopic *apGreetTopic, TESTopicInfo *apGreetTopicInfo, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack) throw();
    bool ProcessGreet(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR *apTarget, BGSDialogueBranch *apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack) throw();
    void QueueDialogueToSay(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESTopic *apTopic, TESObjectREFR *apTarget);
};

// src: PC_PDB_2019 0x140e3a7d0
void AIProcess::QueueDialogueToSay(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESTopic *apTopic, TESObjectREFR *apTarget)
{
    if (!pHigh)
        return;
    MemoryContextScope context(0x72);
    if (apActor && !apActor->IsTalking()) {
        if (apTopic)
            ProcessGreet(apActor, apTopic, 0, false, false, false, false);
        else
            ProcessGreet(apActor, aeType, aeSubtype, apTarget, 0, false, false, false, false);
    } else {
        QueuedDialogue *pDialogue = new QueuedDialogue;
        pDialogue->eType = aeType;
        pDialogue->eSubtype = aeSubtype;
        pDialogue->pTopic = apTopic;
        pDialogue->pTarget = apTarget;
        if (apTopic) {
            bool bdispositionfailure = false;
            pDialogue->pInfo = apTopic->GetMatchingInfo(bdispositionfailure, reinterpret_cast<TESObjectREFR *>(apActor), pPlayer_2);
        }
        pHigh->dialogueQueue.Add(pDialogue);
    }
}
}   // namespace ns_AIProcess_QueueDialogueToSay

// @f4 0x140e3cd00  game/ai/AIProcess_High.cpp:7868
namespace ns_AIProcess_ActivateLastDoor {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The null handle (bss).
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;




template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};


class TESBoundObject;



// Actor pointer in uninitialized data (set at runtime).
extern Actor* TESObjectREFR_pPlayerRefr;

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class HighProcessData {
public:
    UnknownBlock100 Unknown000;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    ObjectRefHandle hLastDoor;          // +0x178
    uint32_t uiUnknown17C;
    UnknownBlock100 Unknown180[3];
    void* pUnknown480;
    void* pUnknown488;
    void* pUnknown490;
    void* pUnknown498;
    void* pUnknown4A0;
    uint32_t uiUnknown4A8;
    uint32_t uiUnknown4AC;              // +0x4ac
    void* pUnknown4B0;
    DetectionEvent* pUnknown4B8;
    void* pUnknown4C0;
    void* pUnknown4C8;
    PathingRequest* pUnknown4D0;
    void* pUnknown4D8;
    void* pUnknown4E0;
    void* pUnknown4E8;
    void* pUnknown4F0;
    void* pUnknown4F8;
    void* pUnknown500;
    void* pUnknown508;
    void* pUnknown510;
    void* pUnknown518;
    void* pUnknown520;
    void* pUnknown528;
    void* pUnknown530;
    void* pUnknown538;
    void* pUnknown540;
    void* pUnknown548;
    Crime* pUnknown550;
    void* pUnknown558;
    TESForm* pUnknown560;
    void* pUnknown568;
    void* pUnknown570;
    void* pUnknown578;
    void* pUnknown580;
    void* pUnknown588;
    bool bUnknown590;                   // +0x590
};

class AIProcess {
public:
    bool ActivateLastDoor(Actor* apActor);

    MiddleLowProcessData* pMiddleLow;                   // +0x00
    MiddleHighProcessData* pMiddleHigh;                  // +0x08
    HighProcessData* pHigh;             // +0x10
};

// src: PC_PDB_2019 0x140e3cd00
bool AIProcess::ActivateLastDoor(Actor* apActor)
{
    bool bActivated = false;
    if (pHigh) {
        NiPointer<TESObjectREFR> spdoor;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pHigh->hLastDoor, spdoor);
        if (spdoor) {
            pHigh->uiUnknown4AC = 0;
            pHigh->hLastDoor = BSUntypedPointerHandle_21_5_hNull;
            if (apActor != TESObjectREFR_pPlayerRefr) {
                spdoor->ActivateRef(apActor, nullptr, 1, false, false, false);
                bActivated = true;
                pHigh->bUnknown590 = false;
            }
        }
    }
    return bActivated;
}
}   // namespace ns_AIProcess_ActivateLastDoor

// @f4 0x140e3cfb0  game/ai/AIProcess_High.cpp:7974
namespace ns_AIProcess_IsTalking {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <unsigned A, unsigned B> class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T, class Base = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Base
{
};




template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointer);
};

struct ActorPackage
{
    char pad000[0x24];
    unsigned char type;
    char pad025[0xc8 - 0x25];
    BSPointerHandle<Actor> hTarget;
};

struct HighProcessData
{
    char pad000[0x3cc];
    char soundHandle[0x570 - 0x3cc];
    bool bFlag;
};

bool BSSoundHandle_IsValid(void* soundHandle);

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;

    ActorPackage* GetPackageThatIsRunning();
    bool IsTalking(Actor* apActor);
};

// src: PC_PDB_2019 0x140e3cfb0
bool AIProcess::IsTalking(Actor* apActor)
{
    bool result = false;
    if (pHigh)
    {
        if (apActor && apActor->IsinDialogue())
        {
            ActorPackage* pkg = GetPackageThatIsRunning();
            if (pkg && pkg->type == 0x1c)
            {
                NiPointer<Actor> sptalkingactor;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pkg->hTarget, sptalkingactor);
                result = (sptalkingactor == apActor);
            }
        }
        else if (BSSoundHandle_IsValid(&pHigh->soundHandle[0]) || (pHigh && pHigh->bFlag))
        {
            result = true;
        }
    }
    return result;
}
}   // namespace ns_AIProcess_IsTalking

// @f4 0x140e42180  game/ai/AIProcess_High.cpp:18279
namespace ns_AIProcess_InitLoadGame {

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;


struct HandleEntry
{
    unsigned int uiBits;   // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of the handle manager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<unsigned int>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefrSmartPointer;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};




class PlayerCharacter : public Actor
{
public:
    unsigned char ucUnknown490[0xbc0 - 0x490];
    float fUnknownBC0;   // src: reasoned, cleared when a loaded actor is no longer sitting
};

extern PlayerCharacter* pPlayer_2;   // the player

class ActorKnowledge
{
public:
    unsigned char ucUnknown00[0x48];
    unsigned int uiFlags;   // 0x48

    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void ForceAddDetectionListener(DetectionListener* apListener);
};

enum SIT_SLEEP_STATE
{
};

struct MiddleHighProcessData;
struct HighProcessData;
class TESBoundObject;

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;   // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;   // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6

    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void InitLoadGameFurniture(Actor* apActor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > aspFurniture, unsigned int auiMarkerId);
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
    void CheckCachedValueFlags(Actor* apActor);
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct HighProcessData
{
    unsigned char ucUnknown000[0x2e8];
    BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator> KnowledgeA;   // 0x2e8
    unsigned char ucUnknown300[0x4c0 - 0x300];
    DetectionListener* pDetectionListener;   // 0x4c0
};

struct MiddleHighProcessData
{
    unsigned char ucUnknown000[0x60];
    ActorPackage RunOncePackage;   // 0x60
    unsigned char ucUnknown090[0x220 - 0x60 - sizeof(ActorPackage)];
    QueuedItem* pQueuedItems;   // 0x220
    unsigned char ucUnknown228[0x3a4 - 0x228];
    RefrHandle hCurrentFurniture;    // 0x3a4
    RefrHandle hOccupiedFurniture;   // 0x3a8
    unsigned char ucUnknown3ac[0x46c - 0x3ac];
    int iReservedMarker;   // 0x46c
    unsigned char ucUnknown470[0x478 - 0x470];
    unsigned int iCurrentFurnitureMarkerId;    // 0x478
    unsigned int iOccupiedFurnitureMarkerId;   // 0x47c
    unsigned char ucUnknown480[0x4b9 - 0x480];
    bool bUnknown4b9;   // 0x4b9
};

namespace MiddleHighUtil
{
    void InitLoadGame_QueuedItems(QueuedItem*& arpItems, BGSLoadFormBuffer* apLoadGameBuffer);
}

extern "C" {
bool TESObjectREFR_SetMarkerReserved(TESObjectREFR* apRef, unsigned int auiMarker, Actor* apActor, bool abReserve, bool abForce);
void ActorPackage_InitLoadGame(ActorPackage* apPackage, BGSLoadFormBuffer* apLoadGameBuffer);
void AIProcess_StartKillMoveTimer(AIProcess* apProcess);
void AIProcess_InitLoadGameFurniture(AIProcess* apThis, Actor* apActor, TESObjectREFR* const& aspFurniture, unsigned int auiMarkerId);
}

// src: PC_PDB_2019 0x140e42180
void AIProcess::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (pMiddleHigh)
        ucProcessLevel = (pHigh == 0);
    else
        ucProcessLevel = (pMiddleLow == 0) + 2;

    ActorPackage_InitLoadGame(&CurrentPackage, apLoadGameBuffer);

    if (pMiddleHigh)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(110), false, 0, 0);
        Actor* pActor = apLoadGameBuffer->GetActor();
        ActorPackage_InitLoadGame(&pMiddleHigh->RunOncePackage, apLoadGameBuffer);

        RefrSmartPointer sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        RefrSmartPointer spcurrentFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
        RefrSmartPointer spoccupiedFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hOccupiedFurniture, spoccupiedFurniture);

        if (spcurrentFurniture)
            spcurrentFurniture->IncRefCount();
        TESObjectREFR* pArg1;
        unsigned int uiM1 = pMiddleHigh->iCurrentFurnitureMarkerId;
        pArg1 = spcurrentFurniture;
        AIProcess_InitLoadGameFurniture(this, pActor, pArg1, uiM1);
        if (spoccupiedFurniture)
            spoccupiedFurniture->IncRefCount();
        TESObjectREFR* pArg2;
        unsigned int uiM2 = pMiddleHigh->iOccupiedFurnitureMarkerId;
        pArg2 = spoccupiedFurniture;
        AIProcess_InitLoadGameFurniture(this, pActor, pArg2, uiM2);

        if (!spoccupiedFurniture && pActor && pActor->nInteractingState)
        {
            SetSitSleepState(pActor, static_cast<SIT_SLEEP_STATE>(0));
            pMiddleHigh->bUnknown4b9 = true;
            if (pActor == pPlayer_2)
                pPlayer_2->fUnknownBC0 = 0.0f;
        }

        if (pMiddleHigh->iReservedMarker >= 0 && sptarget)
            TESObjectREFR_SetMarkerReserved(sptarget, pMiddleHigh->iReservedMarker, pActor, true, false);

        if (pActor)
        {
            CheckCachedValueFlags(pActor);
            if (static_cast<bool>((pActor->uiFlags >> 14) & 1))
                AIProcess_StartKillMoveTimer(this);
        }

        MiddleHighUtil::InitLoadGame_QueuedItems(pMiddleHigh->pQueuedItems, apLoadGameBuffer);

        if (pHigh)
        {
            unsigned int uiSize = pHigh->KnowledgeA.size;
            for (unsigned int i = 0; i < uiSize; ++i)
            {
                BSTTuple<unsigned int, NiPointer<ActorKnowledge> >& rEntry =
                    static_cast<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >*>(pHigh->KnowledgeA.data)[i];
                rEntry.second->InitLoadGame(apLoadGameBuffer);
                if (static_cast<bool>((rEntry.second->uiFlags >> 1) & 1))
                    rEntry.second->ForceAddDetectionListener(pHigh->pDetectionListener);
            }
        }
    }
}
}   // namespace ns_AIProcess_InitLoadGame

// @f4 0x140e424b0  game/ai/AIProcess_High.cpp:18339
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AIProcess_FinishLoadGame {
// AIProcess::FinishLoadGame (0x140e424b0): finishes loading an actor's AI process: restores the middle-high data,
// sit/sleep furniture setup, deferred kill timer, cached pathing location and the furniture marker the actor uses.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class BGSLoadFormBuffer;
class TESRace;
class ProcessLists;
class Actor;
class TESObjectREFR;

template <class T, class U>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& r) : iBits(r.iBits) {}
    bool operator==(const BSPointerHandle& r) const { return iBits == r.iBits; }
    bool operator!=(const BSPointerHandle& r) const { return iBits != r.iBits; }
    uint32_t iBits;
};
template <int A, int B> class BSUntypedPointerHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { T* p = m_pObject; if (p) p->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct RefHolder { TESObjectREFR* pObject; };

class TESFormBase
{
public:
    virtual ~TESFormBase();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual void vf050();
    virtual void vf051();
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
    virtual void vf076();
    virtual void vf077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESRace* GetVisualsRace() const;
    unsigned char pad_0008[0x18];
};

class TESBoundObject
{
public:
    unsigned char pad_0000[0x17c];
    uint32_t uiFlags17c;
    unsigned char pad_0180[0x18];
    uint32_t uiMarkerCount;
    bool IsMarkerBlocked() const { return ((uiFlags17c >> 26) & 1) != 0; }
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject
{
public:
    unsigned char pad_0030[0xe0 - 0x30];
    TESBoundObject* pObjectReference;   // e0
    unsigned char pad_00e8[0x110 - 0xe8];
};


class ActorState
{
public:
    virtual ~ActorState();
    virtual void vs01();
    virtual void vs02();
    virtual void vs03();
    virtual void vs04();
    virtual void vs05();
    virtual void vs06();
    virtual void vs07();
    virtual void vs08();
    virtual void vs09();
    virtual void vs10();
    virtual void vs11();
    virtual void vs12();
    virtual void vs13();
    virtual void vs14();
    virtual void vs15();
    virtual void vs16();
    virtual void vs17();
    virtual void vs18();
    virtual void vs19();
    virtual void vs20();
    virtual void vs21();
    virtual void vs22();
    virtual void vs23();
    virtual void vs24();
    virtual void vs25();
    virtual void vs26();
    virtual void vs27();
    virtual void vs28();
    virtual void vs29();
    virtual void vs30();
    virtual void vs31();
    virtual void vs32();
    virtual void vs33();
    virtual void vs34();
    virtual void vs35();
    virtual int GetSitSleepState() const;
    uint32_t uiFlags1;          // 08
    uint32_t uiReanimating : 1; // 0c
    uint32_t nWeaponState : 3;
};

enum WEAPON_STATE { kSheathed = 0, kWantToDraw = 1, kDrawing = 2, kDrawn = 3 };
enum SIT_SLEEP_STATE { kNormal = 0 };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    ObjectRefHandle GetInteractionHandle() const;
    ActorHandle GetActorHandle();
    SEX GetAnimationSex() const;
    WEAPON_STATE GetWeaponState() const { return (WEAPON_STATE)nWeaponState; }
};

class ProcessLists
{
public:
    void AddActorToInitPackageLocationsQueue(ActorHandle ahActor);
};

class ActorPackage
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char pad[0x30];
};

class ActiveEffectList
{
public:
    void FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BGSLoadFormData
{
public:
    Actor* GetActor();
};

class BGSLoadFormBuffer
{
public:
    unsigned char pad_0000[0x28];
    BGSLoadFormData FormData;           // 28
    unsigned char pad_0029[0x48 - 0x29];
    unsigned short usFlags;             // 48
    bool IsFlag4() const { return ((usFlags >> 4) & 1) != 0; }
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    unsigned char pad[0x30];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    __forceinline ~BSScrapArray()
    {
        if (data) {
            uint32_t n = size;
            T* p = static_cast<T*>(data);
            for (uint32_t i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

namespace InteractionUtils
{
    struct MarkerEntry { unsigned char pad[0x18]; void* pValue; };
    struct MarkerData
    {
        uint32_t uiIndex;
        BSScrapArray<MarkerEntry> EntryA;
    };
    bool GetAllAvailableEntryPoints(TESObjectREFR& arRef, const TESRace& arRace, SEX aeSex, bool abPlayer, bool abBlocked, TESObjectREFR& arFurniture, BSScrapArray<MarkerData>& arMarkers);
}

struct MiddleHighProcessData
{
    unsigned char pad_0000[0x60];
    ActorPackage RunOncePackage;        // 60
    unsigned char pad_0090[0x238 - 0x90];
    ActiveEffectList ActiveEffects;     // 238
    unsigned char pad_0239[0x3a4 - 0x239];
    ObjectRefHandle hCurrentFurniture;  // 3a4
    unsigned char pad_03a8[0x470 - 0x3a8];
    void* pFurnitureMarker;             // 470
    uint32_t uiSitSleepFlags;           // 478
    unsigned char pad_047c[0x4b8 - 0x47c];
    bool bQueuedInstantInteraction;     // 4b8
};

struct HighProcessData
{
    unsigned char pad_0000[0x178];
    uint32_t hHandle178;                // 178
    unsigned char pad_017c[0x220 - 0x17c];
    int iState220;                      // 220
    unsigned char pad_0224[0x4ac - 0x224];
    float fValue4ac;                    // 4ac
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float fActivateDoorFailedTimer_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr);
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr);

__forceinline void GetSmartPointer(const ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr)
{
    aspPtr.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, aspPtr);
}
__forceinline void GetSmartPointer(ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr)
{
    aspPtr.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahHandle, aspPtr);
}

struct WeaponDrawnFunctor
{
    WeaponDrawnFunctor(Actor*& arActor, bool& arDrawn) : rpActor(arActor), rbDrawn(arDrawn) {}
    Actor*& rpActor;
    bool& rbDrawn;
};

class MiddleLowProcessData;
class AIProcess
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void ForEachEquippedWeapon(WeaponDrawnFunctor& arFunctor);
    void SetupCharacterControllerForSitSleep(Actor& arActor, TESObjectREFR* apFurniture, unsigned int auiFlags);
    void SetupAnimationForSitSleep(Actor& arActor, TESObjectREFR* apFurniture);
    bool PerformInstantInteractionAnimationIfQueued(Actor& arActor, bool abForce);
    bool IsDeferredKill();
    bool GetCachedPathingLocation(const Actor& arActor, BSPathingLocation& arLocation);
    ObjectRefHandle GetCurrentFurniture();
    ObjectRefHandle GetOccupiedFurniture();
    unsigned int GetFurnitureIndex() const;
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aeState);
private:
    void StartDeferredKillTimer();
public:

    MiddleLowProcessData* pMiddleLow;                       // 00
    MiddleHighProcessData* pMiddleHigh;     // 08
    HighProcessData* pHigh;                 // 10
    ActorPackage CurrentPackage;            // 18
    unsigned char pad_0048[0xe6 - 0x48];
    bool InitializingPosition;              // e6
};

// src: PC_PDB_2019 0x140e424b0
void AIProcess::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CurrentPackage.FinishLoadGame(apLoadGameBuffer);
    if (pMiddleHigh) {
        MemoryContextScope kScope(0x6e);
        pMiddleHigh->RunOncePackage.FinishLoadGame(apLoadGameBuffer);
        pMiddleHigh->ActiveEffects.FinishLoad(apLoadGameBuffer);
        Actor* pactor = apLoadGameBuffer->FormData.GetActor();
        if (pactor) {
            bool bweaponDrawn = pactor->GetWeaponState() >= kDrawn;
            WeaponDrawnFunctor kFunctor(pactor, bweaponDrawn);
            ForEachEquippedWeapon(kFunctor);
            int iSitState = pactor->GetSitSleepState();
            if ((unsigned int)(iSitState - 1) <= 3 || (unsigned int)(iSitState - 5) <= 3) {
                NiPointer<TESObjectREFR> spInteraction;
                GetSmartPointer(pactor->GetInteractionHandle(), spInteraction);
                SetupCharacterControllerForSitSleep(*pactor, spInteraction, pMiddleHigh->uiSitSleepFlags);
                SetupAnimationForSitSleep(*pactor, spInteraction);
            }
            if (pMiddleHigh->bQueuedInstantInteraction)
                PerformInstantInteractionAnimationIfQueued(*pactor, false);
            if (pHigh && (pactor->uiFlags1 & 0x1e0000) != 0xa0000 && pHigh->iState220 == 2)
                pHigh->iState220 = 1;
            if (InitializingPosition) {
                ProcessLists* pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
                pLists->AddActorToInitPackageLocationsQueue(pactor->GetActorHandle());
            }
        }
        if (pHigh && pHigh->hHandle178 != BSUntypedPointerHandle_21_5_hNull)
            pHigh->fValue4ac = fActivateDoorFailedTimer_uValue_str;
        if (IsDeferredKill())
            StartDeferredKillTimer();
        if (pHigh && !apLoadGameBuffer->IsFlag4() && pactor) {
            BSPathingLocation tempPathingLocation;
            GetCachedPathingLocation(*pactor, tempPathingLocation);
        }
        if (pactor && GetCurrentFurniture().iBits != BSUntypedPointerHandle_21_5_hNull && GetCurrentFurniture() != GetOccupiedFurniture()) {
            TESRace* prace = pactor->GetVisualsRace();
            NiPointer<TESObjectREFR> spfurniture;
            GetSmartPointer(pMiddleHigh->hCurrentFurniture, spfurniture);
            TESBoundObject* pBase = spfurniture->pObjectReference;
            bool bfoundMarker = false;
            if (pBase)
                bfoundMarker = pBase->IsMarkerBlocked();
            if (prace && pBase && !bfoundMarker) {
                uint32_t uiMarkerCount = pBase->uiMarkerCount;
                BSScrapArray<InteractionUtils::MarkerData> markersA;
                markersA.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&markersA), uiMarkerCount, sizeof(InteractionUtils::MarkerData));
                bool bPlayer = pactor == TESObjectREFR_pPlayerRefr;
                InteractionUtils::GetAllAvailableEntryPoints(*pactor, *prace, pactor->GetAnimationSex(), bPlayer, bfoundMarker, *spfurniture, markersA);
                unsigned int uiIndex = GetFurnitureIndex();
                uint32_t uiFound = 0xFFFFFFFF;
                uint32_t uiSize = markersA.size;
                InteractionUtils::MarkerData* pMarkers = static_cast<InteractionUtils::MarkerData*>(markersA.data);
                for (uint32_t i = 0; i < uiSize; ++i) {
                    if (uiFound != 0xFFFFFFFF)
                        break;
                    if (pMarkers[i].uiIndex == uiIndex)
                        uiFound = i;
                }
                if (uiFound != 0xFFFFFFFF && pMarkers[uiFound].EntryA.size > 0) {
                    pMiddleHigh->pFurnitureMarker = pMarkers[uiFound].EntryA[0].pValue;
                    bfoundMarker = true;
                }
            }
            if (pactor && !bfoundMarker)
                ClearFurniture(*pactor, kNormal);
        }
    }
}
}   // namespace ns_AIProcess_FinishLoadGame
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e437b0  game/ai/AIProcess_High.cpp:18257
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_AIProcess_InitLoadGameFurniture {
// src: PC_PDB_2019 0x140e437b0 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts, virtual slots)
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class Actor;
class TESObjectREFR;

// src: PDB 1.10.155 (enumerator ACHR_ID)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumerators SIT_SLEEP_NORMAL to SIT_SLEEP_COUNT)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9,
    SIT_SLEEP_RIDING_MOUNT = 3
};



// src: PDB 1.10.155 (the class template, the typedefs ObjectType and H, GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (the class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (the member BSUntypedPointerHandle<21,5>::operator==(const BSUntypedPointerHandle<21,5>& ahHandle) const, which
// the shared header lacks: this free function stands in for it; its game copy is 0x14000a410): the bits are the handle's identity.
inline bool operator==(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arLeft,
                       const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
{
    return arLeft.iBits == ahHandle.iBits;
}

// src: PDB 1.10.155 (the virtual destructor, member cFormType; the size, 0x20); its other slots by their offset
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknown190();
    virtual void unknown198();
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

    Actor* IsActor();

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;
    uint8_t unknown01B[0x5];
};

// src: PDB 1.10.155 (bases, IsFurniture, IsPerch, GetHandle, SetMarkerUsed and SetMarkerReserved with their
// parameters, IsDead in slot 192; the size, 0x110); its other slots by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    bool IsPerch() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool SetMarkerUsed(unsigned int aiMarkerIndex, Actor& arActor, bool abVal, bool abIgnoreReservations);
    bool SetMarkerReserved(unsigned int aiMarkerIndex, Actor* apActor, bool abVal, bool abAllowOverwriting);

    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

private:
    uint8_t unknown030[0xE0];
};

// src: PDB 1.10.155 (base, members pCurrentProcess and uiFlags, IsMount; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    bool IsMount() const { return ((uiFlags >> 1) & 1) ? true : false; }

private:
    uint8_t GetObstacle[0x300 - 0x110];
    class AIProcess* pCurrentProcess;
    uint8_t unknown308[0x43c - 0x308];
    unsigned int uiFlags;
    uint8_t unknown440[0x490 - 0x440];
};

// src: PDB 1.10.155 (IsActor, at its game copies 0x1400439a0 and 0x140024320)
inline Actor* TESForm::IsActor()
{
    return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

struct MiddleHighProcessData;

// src: PDB 1.10.155 (members hCurrentFurniture, hOccupiedFurniture and pFaceAnimationData; the size, 0x4c0)
struct MiddleHighProcessData
{
    uint8_t unknown000[0x3a4];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentFurniture;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture;
    uint8_t unknown3ac[0x3c8 - 0x3ac];
    BSFaceGenAnimationData* pFaceAnimationData;
    uint8_t unknown3d0[0x4c0 - 0x3d0];
};


// src: PDB 1.10.155 (members pMiddleLow, pMiddleHigh and pHigh, InitLoadGameFurniture and ClearFurniture with their
// parameters; the size, 0xe8)
class AIProcess
{
public:
    void InitLoadGameFurniture(Actor* pactor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spFurniture, unsigned int iMarkerID);
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    uint8_t ClearDataComponent[0xe8 - 0x18];
};

// src: PDB 1.10.155 (ExistInSameSpace and its parameters)
namespace TESObjectREFR_Util
{
    bool ExistInSameSpace(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2, bool abSameIfSameLandData);
}

// Initialises the furniture saved with a loaded game for the actor: while the actor is alive and either in the
// furniture's space or on a perch, the furniture's marker is used when it is the occupied furniture and reserved
// otherwise; in every other case the actor's furniture is cleared.
void AIProcess::InitLoadGameFurniture(Actor* pactor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spFurniture, unsigned int iMarkerID)
{
    if (spFurniture && pactor && pMiddleHigh)
    {
        if (spFurniture->IsFurniture() || (spFurniture->IsActor() && spFurniture->IsActor()->IsMount()))
        {
            if (!pactor->IsDead(false) && (TESObjectREFR_Util::ExistInSameSpace(pactor, spFurniture, true) || spFurniture->IsPerch()))
            {
                if (spFurniture && iMarkerID != static_cast<unsigned int>(-1))
                {
                    if (pMiddleHigh->hOccupiedFurniture == spFurniture->GetHandle())
                        spFurniture->SetMarkerUsed(iMarkerID, *pactor, true, true);
                    else
                        spFurniture->SetMarkerReserved(iMarkerID, pactor, true, false);
                }
            }
            else
                ClearFurniture(*pactor, SIT_SLEEP_COUNT);
        }
        else
            ClearFurniture(*pactor, SIT_SLEEP_COUNT);
    }
}
}   // namespace ns_AIProcess_InitLoadGameFurniture
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140e43b10  game/ai/AIProcess_High.cpp:8137
namespace ns_AIProcess_PackageDone {
class TESObjectREFR;
class Actor;
class TESIdleForm;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};


// src: PC_PDB_2019
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, spResult);
    return spResult;
}

class TESForm
{
public:
    virtual ~TESForm();
    virtual void TESForm_v001();
    virtual void TESForm_v002();
    virtual void TESForm_v003();
    virtual void TESForm_v004();
    virtual void TESForm_v005();
    virtual void TESForm_v006();
    virtual void TESForm_v007();
    virtual void TESForm_v008();
    virtual void TESForm_v009();
    virtual void TESForm_v00a();
    virtual void TESForm_v00b();
    virtual void TESForm_v00c();
    virtual void TESForm_v00d();
    virtual void TESForm_v00e();
    virtual void TESForm_v00f();
    virtual void TESForm_v010();
    virtual void TESForm_v011();
    virtual void TESForm_v012();
    virtual void TESForm_v013();
    virtual void TESForm_v014();
    virtual void TESForm_v015();
    virtual void TESForm_v016();
    virtual void TESForm_v017();
    virtual void TESForm_v018();
    virtual void TESForm_v019();
    virtual void TESForm_v01a();
    virtual void TESForm_v01b();
    virtual void TESForm_v01c();
    virtual void TESForm_v01d();
    virtual void TESForm_v01e();
    virtual void TESForm_v01f();
    virtual void TESForm_v020();
    virtual void TESForm_v021();
    virtual void TESForm_v022();
    virtual void TESForm_v023();
    virtual void TESForm_v024();
    virtual void TESForm_v025();
    virtual void TESForm_v026();
    virtual void TESForm_v027();
    virtual void TESForm_v028();
    virtual void TESForm_v029();
    virtual void TESForm_v02a();
    virtual void TESForm_v02b();
    virtual void TESForm_v02c();
    virtual void TESForm_v02d();
    virtual void TESForm_v02e();
    virtual void TESForm_v02f();
    virtual void TESForm_v030();
    virtual void TESForm_v031();
    virtual void TESForm_v032();
    virtual void TESForm_v033();
    virtual void TESForm_v034();
    virtual void TESForm_v035();
    virtual void TESForm_v036();
    virtual void TESForm_v037();
    virtual void TESForm_v038();
    virtual void TESForm_v039();
    virtual void TESForm_v03a();
    virtual void TESForm_v03b();
    virtual void TESForm_v03c();
    virtual void TESForm_v03d();
    virtual void TESForm_v03e();
    virtual void TESForm_v03f();
    virtual void TESForm_v040();
    virtual void TESForm_v041();
    virtual void TESForm_v042();
    virtual void TESForm_v043();
    virtual void TESForm_v044();
    virtual void TESForm_v045();
    virtual void TESForm_v046();
    virtual void TESForm_v047();
    virtual void TESForm_v048();
    virtual void TESForm_v049();
    virtual void TESForm_v04a();
    virtual void TESForm_v04b();
    virtual void TESForm_v04c();
    virtual void TESForm_v04d();
    virtual void TESForm_v04e();
    virtual void TESForm_v04f();
    virtual void TESForm_v050();
    virtual void TESForm_v051();
    virtual void TESForm_v052();
    virtual void TESForm_v053();
    virtual void TESForm_v054();
    virtual void TESForm_v055();
    virtual void TESForm_v056();
    virtual void TESForm_v057();
    virtual void TESForm_v058();
    virtual void TESForm_v059();
    virtual void TESForm_v05a();
    virtual void TESForm_v05b();
    virtual void TESForm_v05c();
    virtual void TESForm_v05d();
    virtual void TESForm_v05e();
    virtual void TESForm_v05f();
    virtual void TESForm_v060();
    virtual void SetCommandMode(bool abCommanded);   // 308

    char pad008[0xc];
    uint32_t formID;   // 14
    char pad018[8];
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abIgnoreDisabled) const;
};

class Actor : public TESObjectREFR
{
public:
    void EvaluatePackage(bool abImmediate, bool abResetAI);
    void DoCommand(TESObjectREFR* apTarget);
    void ClearPath();
    bool Actor_DidPathingFail() const;
    bool DidPathingFail() const { return Actor_DidPathingFail(); }
};

class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;
};


class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void TESPackage_v001();
    virtual void TESPackage_v002();
    virtual void TESPackage_v003();
    virtual void TESPackage_v004();
    virtual void TESPackage_v005();
    virtual void TESPackage_v006();
    virtual void TESPackage_v007();
    virtual void TESPackage_v008();
    virtual void TESPackage_v009();
    virtual void TESPackage_v00a();
    virtual void TESPackage_v00b();
    virtual void TESPackage_v00c();
    virtual void TESPackage_v00d();
    virtual void TESPackage_v00e();
    virtual void TESPackage_v00f();
    virtual void TESPackage_v010();
    virtual void TESPackage_v011();
    virtual void TESPackage_v012();
    virtual void TESPackage_v013();
    virtual void TESPackage_v014();
    virtual void TESPackage_v015();
    virtual void TESPackage_v016();
    virtual void TESPackage_v017();
    virtual void TESPackage_v018();
    virtual void TESPackage_v019();
    virtual void TESPackage_v01a();
    virtual void TESPackage_v01b();
    virtual void TESPackage_v01c();
    virtual void TESPackage_v01d();
    virtual void TESPackage_v01e();
    virtual void TESPackage_v01f();
    virtual void TESPackage_v020();
    virtual void TESPackage_v021();
    virtual void TESPackage_v022();
    virtual void TESPackage_v023();
    virtual void TESPackage_v024();
    virtual void TESPackage_v025();
    virtual void TESPackage_v026();
    virtual void TESPackage_v027();
    virtual void TESPackage_v028();
    virtual void TESPackage_v029();
    virtual void TESPackage_v02a();
    virtual void TESPackage_v02b();
    virtual void TESPackage_v02c();
    virtual void TESPackage_v02d();
    virtual void TESPackage_v02e();
    virtual void TESPackage_v02f();
    virtual void TESPackage_v030();
    virtual void TESPackage_v031();
    virtual void TESPackage_v032();
    virtual void TESPackage_v033();
    virtual void TESPackage_v034();
    virtual void TESPackage_v035();
    virtual void TESPackage_v036();
    virtual void TESPackage_v037();
    virtual void TESPackage_v038();
    virtual void TESPackage_v039();
    virtual void TESPackage_v03a();
    virtual void TESPackage_v03b();
    virtual void TESPackage_v03c();
    virtual void TESPackage_v03d();
    virtual void TESPackage_v03e();
    virtual void TESPackage_v03f();
    virtual void TESPackage_v040();
    virtual void TESPackage_v041();
    virtual void TESPackage_v042();
    virtual void TESPackage_v043();
    virtual void TESPackage_v044();
    virtual void TESPackage_v045();
    virtual void TESPackage_v046();
    virtual void TESPackage_v047();
    virtual void TESPackage_v048();
    virtual void TESPackage_v049();
    virtual bool IsActorAtLocation(Actor* apActor, bool abIgnoreDistance, float afDistance, bool abFlag);   // 250

    TESTopicInfo* TESPackage_GetOnEndTopicInfo(Actor* apActor);
    TESTopicInfo* GetOnChangeTopicInfo(Actor* apActor) { return TESPackage_GetOnEndTopicInfo(apActor); }
    bool GetFlag2() const { return (iPackFlags >> 2) & 1; }

    char pad008[0xc];
    uint32_t formID;   // 14
    char pad018[8];
    uint32_t iPackFlags;   // 20
    char pad024[0x38 - 0x24];
    PackageLocation* pPackLoc;   // 38
    char pad040[0x90 - 0x40];
    TESIdleForm* pOnEndIdle;   // 90
};

namespace TESPackageEvent
{
    enum PackageEventType
    {
        PACKAGE_START = 0,
        PACKAGE_END = 1,
    };
}

namespace TESObjectREFR_Events
{
    void SendPackage(uint32_t auiPackageID, const NiPointer<TESObjectREFR>& aspRef, TESPackageEvent::PackageEventType aeType);
    void SendCommandModeCompleteCommand(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTarget, int aiCommandType);
}

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_35 = 0x35,
};

enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_4 = 4,
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_18 = 0x18,
};

class HighProcessData
{
public:
    char pad000[0x430];
    TESPackage* pCommandPackage;   // 430
    char pad438[0x55c - 0x438];
    int iCommandType;   // 55c
    char pad560[0x576 - 0x560];
    bool bCommandComplete;   // 576
    char pad577[0x595 - 0x577];
    bool bDoingFavor;   // 595
};


extern TESObjectREFR* pPlayer_2;

class AIProcess
{
public:
    void PackageDone(Actor* apActor, TESPackage* apPack);

    bool SetupSpecialIdle(Actor& arActor, DEFAULT_OBJECT aeDefault, TESIdleForm* apIdle, bool abFlag, TESObjectREFR* apTarget);
    void AIProcess_SetEndIdlesPlayed(bool abPlayed);
    bool ProcessGreet(Actor* apActor, TESTopic* apTopic, TESTopicInfo* apInfo, bool abA, bool abB, bool abC, bool abD);
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abA, bool abB, bool abC, bool abD);
    BSPointerHandle<TESObjectREFR> AIProcess_GetTarget() const;

    TESPackage* GetCommandPackage() const { return pHigh ? pHigh->pCommandPackage : 0; }
    void SetDoingFavor(bool abFavor) { if (pHigh) pHigh->bDoingFavor = abFavor; }
    void SetCommandPackage(TESPackage* apPack)
    {
        if (pHigh)
        {
            pHigh->pCommandPackage = apPack;
            SetDoingFavor(false);
        }
    }
    int GetCommandType() const { return pHigh ? pHigh->iCommandType : 0; }
    void SetCommandType(int aiType) { if (pHigh) pHigh->iCommandType = aiType; }
    bool GetCommandComplete() const { return pHigh ? pHigh->bCommandComplete : false; }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019
void AIProcess::PackageDone(Actor* apActor, TESPackage* apPack)
{
    if (!apPack)
        return;

    {
        NiPointer<TESObjectREFR> spthis = GetRefSmartPointer(apActor->GetHandle());
        TESObjectREFR_Events::SendPackage(apPack->formID, spthis, TESPackageEvent::PACKAGE_END);
    }

    bool bhigh = false;
    if (pHigh)
    {
        bhigh = true;
        if (apPack->pOnEndIdle)
        {
            SetupSpecialIdle(*apActor, DEFAULT_OBJECT_35, apPack->pOnEndIdle, bhigh, 0);
            if (apPack->GetFlag2() && bhigh)
                AIProcess_SetEndIdlesPlayed(bhigh);
        }
    }


    TESTopicInfo* pinfo = apPack->GetOnChangeTopicInfo(apActor);
    if (pinfo)
        ProcessGreet(apActor, pinfo->pParentTopic, pinfo, false, true, bhigh, false);

    if (pHigh && apPack == GetCommandPackage())
    {
        NiPointer<TESObjectREFR> spref = GetRefSmartPointer(AIProcess_GetTarget());
        if ((apPack->pPackLoc && apPack->pPackLoc->GetLocReference() && apPack->IsActorAtLocation(apActor, false, -1.0f, false))
            || (spref && !(spref->GetDistanceFromReference(apActor, false, false) > 400.0f)))
        {
            if (GetCommandComplete())
            {
                pHigh->iCommandType = 0;
                SetCommandPackage(0);
                apActor->EvaluatePackage(false, false);
            }
            else
            {
                int icommandType = GetCommandType();
                NiPointer<TESObjectREFR> spref2 = GetRefSmartPointer(AIProcess_GetTarget());
                apActor->DoCommand(spref2);
                if (!GetCommandPackage())
                {
                    NiPointer<TESObjectREFR> spthis = GetRefSmartPointer(apActor->GetHandle());
                    TESObjectREFR_Events::SendCommandModeCompleteCommand(spthis, spref2, icommandType);
                }
            }
        }
        else
        {
            apActor->SetCommandMode(false);
            if (apActor->DidPathingFail())
                ProcessGreet(apActor, DIALOGUE_TYPE_4, DIALOGUE_SUBTYPE_18, pPlayer_2, 0, false, false, true, false);
            SetCommandPackage(0);
            SetCommandType(0);
            apActor->ClearPath();
        }
    }
}
}   // namespace ns_AIProcess_PackageDone

// @f4 0x140e44930  game/ai/AIProcess_High.cpp:8338
namespace ns_AIProcess_NotifyGuardAboutActivation {

// src: PC_PDB_2019 (TESObjectREFR; only the parts used here)
class TESObjectREFR
{
public:
    void* vtable;                  // 00
    char pad08[0x1a - 0x08];
    uint8_t formType;              // 1a
    char pad1b[0x20 - 0x1b];
    BSHandleRefObject handleRef;   // 20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool CanAttackActor(Actor* apTarget) throw();
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}

    Handle handle;
};

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) throw() : ptr(apObject) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    T* ptr;
};

// The shared map's name for NiPointer<TESObjectREFR> as filled by the handle lookup (a reference the caller then owns).
struct SmartPtr
{
    SmartPtr() throw() : pObject(0) {}
    TESObjectREFR* pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle(const unsigned int* phHandle, SmartPtr& arspObject) throw();

// The reference a handle points to, or none.
__forceinline NiPointer<TESObjectREFR> ResolveReference(unsigned int hHandle) throw()
{
    SmartPtr spObject;
    ResolveHandle(&hHandle, spObject);
    return NiPointer<TESObjectREFR>(spObject.pObject, NiPointer<TESObjectREFR>::Adopt());
}

// src: PC_PDB_2019 (TESPackage; only the procedure type)
class TESPackage
{
public:
    enum PROCEDURE_TYPE
    {
        kGuard = 0x27
    };

    char pad00[0xc0];
    int32_t eProcedureType;        // c0
};

// src: PC_PDB_2019 (ActorPackage; only the parts used here)
struct ActorPackage
{
    uint64_t PackageLock;                          // 00
    TESPackage* pPackage;                          // 08
    char pad10[0x18 - 0x10];
    BSPointerHandle<TESObjectREFR> hTarget;        // 18
};

// src: PC_PDB_2019 (MiddleHighProcessData; only the run-once package)
struct MiddleHighProcessData
{
    char pad00[0x60];
    ActorPackage RunOncePackage;                   // 60
};


// src: PC_PDB_2019 (AIProcess; only the parts used here)
class AIProcess
{
public:
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apSecondTarget) throw();
    void NotifyGuardAboutActivation(Actor* apActor, TESObjectREFR* apActionRef, TESObjectREFR* apActivated,
                                    bool abOldStyleGuardPackage);

    MiddleLowProcessData* pMiddleLow;              // 00
    MiddleHighProcessData* pMiddleHigh;            // 08
    HighProcessData* pHigh;                        // 10
    ActorPackage CurrentPackage;                   // 18
};

// src: PC_PDB_2019 0x140e44930 (Game/AI/AIProcess_High.cpp)
// A guard whose guard package watches the activated reference turns on whoever activated it.
void AIProcess::NotifyGuardAboutActivation(Actor* apActor, TESObjectREFR* apActionRef, TESObjectREFR* apActivated,
                                           bool abOldStyleGuardPackage)
{
    if (pHigh && apActionRef)
    {
        Actor* pActionActor = apActionRef->formType == 0x41 ? static_cast<Actor*>(apActionRef) : 0;
        if (pActionActor && apActor != apActivated)
        {
            if (abOldStyleGuardPackage)
            {
                ActorPackage* pactorPacks[2] = { &pMiddleHigh->RunOncePackage, &CurrentPackage };
                for (__int64 i = 0; i < 2; ++i)
                {
                    TESPackage* pPackage = pactorPacks[i]->pPackage;
                    NiPointer<TESObjectREFR> spTarget(ResolveReference(pactorPacks[i]->hTarget.handle.iHandle));
                    if (pPackage && pPackage->eProcedureType == TESPackage::kGuard && spTarget.ptr == apActivated &&
                        apActor->CanAttackActor(pActionActor))
                    {
                        EnterCombat(apActor, pActionActor, 0);
                        return;
                    }
                }
            }
            else if (apActor->CanAttackActor(pActionActor))
            {
                EnterCombat(apActor, pActionActor, 0);
            }
        }
    }
}
}   // namespace ns_AIProcess_NotifyGuardAboutActivation

// @f4 0x140e457c0  game/ai/AIProcess_High.cpp:8931
namespace ns_AIProcess_ClearAllHeadTrackTargets {
class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  const NiPoint3 &GetLookingAtLocation(NiPoint3 &result) const {
    struct ReferenceVtable {
      void *beforeGetLookingAtLocation[123];
      NiPoint3 *(*getLookingAtLocation)(const TESObjectREFR *, NiPoint3 *);
    };
    const ReferenceVtable *methods =
        *reinterpret_cast<const ReferenceVtable *const *>(this);
    return *methods->getLookingAtLocation(this, &result);
  }
  char referenceState[160];
  NiPoint3 location;
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
  unsigned Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - 0xe0];
  unsigned stateFlags;
  bool TestFlag(unsigned bit) const { return ((stateFlags >> bit) & 1) != 0; }
  bool IsThirdPerson() {
    typedef bool (*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[142](this);
  }
  NiAVObject *Get3D() {
    typedef NiAVObject *(*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[140](this);
  }
  NiAVObject *GetPlayer3D() {
    typedef NiAVObject *(*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[178](this);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p = 0) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  void Set(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->Release();
    }
  }
  NiPointer(const NiPointer &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class BGSHeadPart {
public:
  char headPartData[0x170];
  BSFixedString partName;
};
class NiCamera : public NiAVObject {};
class TESNPC;
struct HighProcessData {
  char processData[0x234];
  RefHandle HeadTrackingTargets[6];
  bool HeadTrackingTargetFlags[6];
  float fHeadTrackTargetTimer;
  NiPoint3 HeadTrackTargetOffset;
  float fHeadTrackHoldOffsetHoldTimer, fHeadTrackTargetOffsetTimer;
  unsigned uiEyeTrackHandle;
  RefHandle hLastTarget;
  char movementData[0x589 - 0x274];
  bool bForceRotate;
};
class AIProcess {
public:
  MiddleLowProcessData* pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  void ClearAllHeadTrackTargets(Actor *apForActor);
};
extern float fAIHeadTrackDialogueStayInOffsetMin_uValue_str;
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern Actor *TESObjectREFR_pPlayerRefr, *pPlayer_2;
struct CameraTarget {
  char camera[0x14];
  RefHandle target;
};
extern CameraTarget *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern unsigned EyeTrackingService_uiInvalidEyeHandleC;
extern NiPoint3 NiPoint3_ZERO;
extern class BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *self,
                                                   class Actor &arActor);
extern class NiCamera *Main_WorldRootCamera();
extern class TESNPC *Actor_GetNPC(Actor const *self);
extern class BGSHeadPart *TESNPC_GetHeadPart_2(TESNPC *self, int aeType);
extern class NiAVObject *BSUtilities_GetObjectByName(class NiAVObject *apScene,
                                       class BSFixedString const &aName,
                                       bool bTestScenegraph, bool abDefer);
extern void SetupEyeTrackingTarget(struct HighProcessData &arData,
                          class Actor const *apActor,
                          class NiAVObject *apTarget,
                          class BSFaceGenAnimationData *apFaceAnimData);
extern void EyeTrackingService_ChangeEyeTarget(unsigned int auiHandle, void *aspTarget);
extern void PendingHeadTrackQueue_AddPending(float afTime, class Actor *apActor,
                          struct MiddleHighProcessData *apData,
                          class NiPoint3 const &arTargetLocation);

inline void UpdateEyeTrackingTarget(HighProcessData &data, Actor *actor,
                                    NiAVObject *node,
                                    BSFaceGenAnimationData *face) {
  if (data.uiEyeTrackHandle == EyeTrackingService_uiInvalidEyeHandleC)
    SetupEyeTrackingTarget(data, actor, node, face);
  else {
    NiPointer<NiAVObject> target(node);
    EyeTrackingService_ChangeEyeTarget(data.uiEyeTrackHandle, &target);
  }
}

inline void FindActorEyeObject(Actor *actor, NiPointer<NiAVObject> &eye) {
  NiAVObject *object = 0;
  if (actor) {
    BGSHeadPart *part = TESNPC_GetHeadPart_2(Actor_GetNPC(actor), ::BGSHeadPart::HeadPartEyes);
    if (part) {
      NiAVObject *root = actor == pPlayer_2 ? pPlayer_2->GetPlayer3D()
                                                : actor->Get3D();
      object = BSUtilities_GetObjectByName(root, part->partName, true, true);
    }
  }
  eye.Set(object);
}

inline void OnNewHeadTrackTarget(HighProcessData &data,
                                 MiddleHighProcessData &middle,
                                 Actor *apForActor,
                                 BSFaceGenAnimationData *face) {
  RefHandle target = BSUntypedPointerHandle_21_5_hNull;
  for (int i = 5; i >= 0 && target.value == BSUntypedPointerHandle_21_5_hNull.value; --i) {
    if (data.HeadTrackingTargetFlags[i])
      target = data.HeadTrackingTargets[i];
  }
  if (apForActor == TESObjectREFR_pPlayerRefr && !pPlayer_2->IsThirdPerson() &&
      target.value != BSTSingletonSDMBase_pinstanceS_MenuTopicManager->target.value)
    target = BSUntypedPointerHandle_21_5_hNull;
  if (data.hLastTarget.value == target.value)
    return;
  data.bForceRotate = false;
  data.hLastTarget = target;
  NiPointer<TESObjectREFR> reference;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(target,
                                                                  reference);
  NiPointer<NiAVObject> eye;
  if (reference.ptr) {
    NiPoint3 position;
    data.HeadTrackTargetOffset = reference.ptr->GetLookingAtLocation(position);
    Actor *actor =
        reference.ptr->cFormType == 65 ? static_cast<Actor *>(reference.ptr) : 0;
    if (actor == pPlayer_2 && !pPlayer_2->IsThirdPerson())
      eye.Set(Main_WorldRootCamera());
    else
      FindActorEyeObject(actor, eye);
  }
  data.fHeadTrackTargetOffsetTimer = 0;
  data.fHeadTrackHoldOffsetHoldTimer = fAIHeadTrackDialogueStayInOffsetMin_uValue_str;
  if (apForActor->TestFlag(31))
    UpdateEyeTrackingTarget(data, apForActor, eye.ptr, face);
  else
    UpdateEyeTrackingTarget(data, apForActor, 0, face);
  PendingHeadTrackQueue_AddPending(0.4f, apForActor, &middle, NiPoint3_ZERO);
}

// src: PC_PDB_2019 0x140e457c0
void AIProcess::ClearAllHeadTrackTargets(Actor *apForActor) {
  if (!pHigh)
    return;
  for (unsigned i = 0; i < 6; ++i)
    pHigh->HeadTrackingTargets[i] = BSUntypedPointerHandle_21_5_hNull;
  for (unsigned i = 0; i < 6; ++i)
    pHigh->HeadTrackingTargetFlags[i] = false;
  OnNewHeadTrackTarget(*pHigh, *pMiddleHigh, apForActor,
                       AIProcess_GetFaceAnimationData(this, *apForActor));
}
}   // namespace ns_AIProcess_ClearAllHeadTrackTargets

// @f4 0x140e461f0  game/ai/AIProcess_High.cpp:7534
namespace ns_AIProcess_SetFaceGenLoadPending {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};



// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};



class TESBoundObject;


struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;




// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

struct MiddleLowProcessData;
struct MiddleHighProcessData;


// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    static void SetFaceGenLoadPending(void* apData);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// A character; form type 0x41.  src: PC_PDB_2019 (Actor layout)
class Actor : public TESObjectREFR {
public:
    // The bases and fields from 0x110 to 0x300 are not used here.
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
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
    uint64_t pPendingUnregistersA_pBuffer;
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
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* pCurrentProcess;
};

// Marks the actor whose handle the data holds as waiting for its face to load.
// src: PC_PDB_2019 0x140e461f0
void AIProcess::SetFaceGenLoadPending(void* apData)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href;
    href.iBits = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apData));
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
    if (spref) {
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : nullptr;
        if (pActor && pActor->pCurrentProcess && pActor->pCurrentProcess->pHigh) {
            pActor->pCurrentProcess->pHigh->bFaceGenLoadPending = true;
        }
    }
}
}   // namespace ns_AIProcess_SetFaceGenLoadPending

// @f4 0x140e46390  game/ai/AIProcess_High.cpp:9541
namespace ns_AIProcess_CreateActorKnowledge {

class ActorKnowledge : public NiRefObject {
public:
  ActorKnowledge(Actor *apOwner, Actor *apTarget);
  char pad[0x58 - 0x10];
};

void *AllocateDefaultAlignedBytes(size_t);

template <class T> class NiPointer {
public:
  NiPointer() : p(0) {}
  NiPointer(T *q) : p(q) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &o) : p(o.p) {
    if (p)
      p->IncRefCount();
  }
  ~NiPointer() {
    if (p)
      p->DecRefCount();
  }
  T *p;
};

template <class K, class V> struct BSTTuple {
  K first;
  V second;
  BSTTuple(K k, const V &v) : first(k), second(v) {}
  int compare(const BSTTuple &other) const {
    if (other.first > first)
      return 1;
    if (first > other.first)
      return -1;
    return 0;
  }
};
typedef BSTTuple<unsigned, NiPointer<ActorKnowledge> > KnowledgeEntry;


extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

struct WriteGuard {
  BSReadWriteLock *lock;
  explicit WriteGuard(BSReadWriteLock *l) : lock(l) { lock->LockForWrite(); }
  ~WriteGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

struct HighProcessData;
extern ActorKnowledge *GetActorKnowledge_Util(HighProcessData &arData, Actor *apTarget);

extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
struct Functor {
  const void *const *vtable;
  void *allocator;
};
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *self, void *arFunctor, void *apBuffer,
                          unsigned auiAllocSize, unsigned auiIndex,
                          unsigned auiElemSize);

struct KnowledgeArray : BSTArrayHeapAllocator, BSTArrayBase {
  KnowledgeEntry &at(unsigned i) { return static_cast<KnowledgeEntry *>(data)[i]; }
  __forceinline void Insert(const KnowledgeEntry &item) {
    unsigned index = ~0u;
    int lo = 0;
    if (!size)
      index = 0;
    else {
      int hi = size - 1;
      while (lo <= hi && index == ~0u) {
        unsigned mid = lo + ((hi - lo) >> 1);
        int order = at(mid).compare(item);
        if (order < 0)
          hi = mid - 1;
        else if (order > 0)
          lo = mid + 1;
        else
          index = mid;
      }
      if (index == ~0u)
        index = lo;
    }
    if (index != ~0u) {
      Functor functor;
      functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
      functor.allocator = this;
      if (BSTArrayBase_InsertUninitialized(this, &functor, data, capacity, index,
                        sizeof(KnowledgeEntry))) {
        KnowledgeEntry *slot = &at(index);
        if (slot) {
          slot->first = item.first;
          slot->second.p = item.second.p;
          if (slot->second.p) slot->second.p->IncRefCount();
          slot->second.p = item.second.p;
        }
      }
    }
  }
};

struct HighProcessData {
  char pad0[0x2e8];
  KnowledgeArray knowledge;
  BSReadWriteLock lock;
};

class AIProcess {
public:
  char pad0[0x10];
  HighProcessData *pHigh;
  ActorKnowledge *CreateActorKnowledge(Actor *apOwner, Actor *apTarget);
};

// src: PC_PDB_2019 0x140e46390
ActorKnowledge *AIProcess::CreateActorKnowledge(Actor *apOwner,
                                                Actor *apTarget) {
  ActorKnowledge *result = 0;
  if (pHigh && apOwner != apTarget) {
    unsigned version = pHigh->knowledge.size;
    result = GetActorKnowledge_Util(*pHigh, apTarget);
    if (!result) {
      WriteGuard guard(&pHigh->lock);
      if (pHigh->knowledge.size != version)
        result = GetActorKnowledge_Util(*pHigh, apTarget);
      if (!result) {
        MemoryContext context(0x6d);
        void *mem = AllocateDefaultAlignedBytes(0x58);
        result = mem ? new (mem) ActorKnowledge(apOwner, apTarget) : 0;
        NiPointer<ActorKnowledge> pointer(result);
        KnowledgeEntry entry(apTarget->iFormID, pointer);
        pHigh->knowledge.Insert(entry);
      }
    }
  }
  return result;
}
}   // namespace ns_AIProcess_CreateActorKnowledge

// @f4 0x140e465d0  game/ai/AIProcess_High.cpp:9582
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AIProcess_UpdateDetection_AIProcess_High {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : iBits(other.iBits) {}
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void *GetSceneObject() const {
    struct Methods {
      void *earlier[140];
      void *(*Get3D)(const TESObjectREFR *);
    };
    return (*reinterpret_cast<const Methods *const *>(this))->Get3D(this);
  }
  BGSLocation *GetCurrentLocation() const;
  bool IsAttractionEnabled() const { return (sInGameFormFlags >> 5) & 1; }
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

class BGSAttractionRule {
public:
  char form[0x20];
  struct {
    unsigned flags;
    float minDelay, maxDelay;
  } Data;
};
class BGSAttractionObject {
public:
  unsigned hOwner, hAttractionObject;
  BGSLocation *pLocation;
  unsigned uiValue;
  BGSAttractionObject(TESObjectREFR *, TESObjectREFR *, BGSLocation *,
                      unsigned);
};
struct HighProcessData {
  char highState[0x2e8];
  struct KnowledgeList : BSTArrayHeapAllocator, BSTArrayBase {
  } KnowledgeArray;
  BSReadWriteLock KnowledgeLock;
};
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  void UpdateDetection(Actor *apOwner);
  void UpdateDetection(Actor *apOwner, Actor *apTarget);
};
class ProcessLists {
public:
  char managerState[0x30];
  bool bRunDetection;
  char processFlags[15];
  struct HighActors : BSTArrayHeapAllocator, BSTArrayBase {
  } HighActorHandleArray;
};
struct AttractionObjectEntry {
  ObjectHandle handle;
  const BGSKeyword *keyword;
};
class AttractionObjects : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  AttractionObjects() {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 32,
                   sizeof(AttractionObjectEntry));
  }
  ~AttractionObjects() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  AttractionObjectEntry &operator[](unsigned index) {
    return static_cast<AttractionObjectEntry *>(data)[index];
  }
};
class BGSLoadedReferenceCollection {
public:
  char collections[0x118];
  struct AttractionMap {
    void *table;
  };
  struct LockedCollection {
    BSReadWriteLock lock;
    void *collectionData;
    AttractionMap entries;
  } attractionObjects;
};
struct AttractionVisitor {
  Actor *&owner;
  AttractionObjects &objects;
  void Visit(BGSLoadedReferenceCollection::LockedCollection &collection);
};
struct ReferenceHandleVisitor {
  AttractionVisitor &visitor;
};
struct RemoveInvalidKnowledge {
  RemoveInvalidKnowledge() {}
};
struct AttractionDelayMap {
  char kernel[0x20];
  void *table;
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern Actor *TESObjectREFR_pPlayerRefr, *pPlayer_2;
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern unsigned BGSAttractionObject_uiIndex;
extern float AITimer_fTimer;
extern AttractionDelayMap AttractionKeywordDelayMap_at_8;
extern void BSTScatterTableBase_ForEachImpl_lambda_6e130bc2(const BGSLoadedReferenceCollection::AttractionMap *,
                          const ReferenceHandleVisitor &);
extern void BSTArray_ConditionalRemove_uint(HighProcessData::KnowledgeList *,
                          const RemoveInvalidKnowledge &, bool);
extern unsigned BSRandom_UnsignedInt_uint(unsigned);
extern float BSRandom_Float(float, float);
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned BGSStoryEventManager_AddEvent(BGSStoryEventManager *, unsigned, const void *);
extern BGSAttractionRule *BGSKeyword_GetAttractionRuleForKeyword(const BGSKeyword *);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_NoOpPreviousValueFunctor(AttractionDelayMap *, void *, unsigned,
                          const BGSKeyword *const &, const AITimeStamp &,
                          NoOpPreviousValueFunctor &);
extern void BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp(AttractionDelayMap *);

__forceinline void AttractionVisitor::Visit(
    BGSLoadedReferenceCollection::LockedCollection &collection) {
  BSReadWriteLock *lock = &collection.lock;
  lock->LockForRead();
  ReferenceHandleVisitor handles = {*this};
  BSTScatterTableBase_ForEachImpl_lambda_6e130bc2(&collection.entries, handles);
  if (lock)
    lock->UnlockRead();
}
// src: PC_PDB_2019 0x140e465d0
void AIProcess::UpdateDetection(Actor *apOwner) {
  if (!pHigh)
    return;
  if (BSTSingletonSDMBase_pinstanceS_ProcessLists->bRunDetection && apOwner != TESObjectREFR_pPlayerRefr) {
    for (unsigned index = 0; index < BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray.size;
         ++index) {
      NiPointer<Actor> sptarget;
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          static_cast<const BSPointerHandle<Actor> *>(
              BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray.data)[index],
          sptarget);
      if (sptarget.pObject && sptarget.pObject != apOwner &&
          sptarget.pObject->GetSceneObject())
        UpdateDetection(apOwner, sptarget.pObject);
    }
    UpdateDetection(apOwner, pPlayer_2);
    if (apOwner->IsAttractionEnabled()) {
      AttractionObjects attractObjects;
      AttractionVisitor visitor = {apOwner, attractObjects};
      visitor.Visit(pLoadedReferenceCollection->attractionObjects);
      if (attractObjects.size) {
        AttractionObjectEntry &entry =
            attractObjects[BSRandom_UnsignedInt_uint(attractObjects.size)];
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<
            TESObjectREFR, HandleManager>::GetSmartPointer(entry.handle, spref);
        if (spref.pObject) {
          BGSAttractionObject attractionevent(
              apOwner, spref.pObject, spref.pObject->GetCurrentLocation(), 0);
          BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSAttractionObject_uiIndex, &attractionevent);
          if (entry.keyword) {
            BGSAttractionRule *rule = BGSKeyword_GetAttractionRuleForKeyword(entry.keyword);
            if (rule) {
              AITimeStamp delay = {
                  BSRandom_Float(rule->Data.minDelay, rule->Data.maxDelay) +
                  AITimer_fTimer};
              unsigned hash;
              BSCRC32_GenerateCRC_uint64(
                  hash, reinterpret_cast<unsigned __int64>(entry.keyword), 0);
              const unsigned hashValue = hash;
              NoOpPreviousValueFunctor previous;
              while (!BSTScatterTableKernel_SetAt_BGSKeyword_AITimeStamp_NoOpPreviousValueFunctor(&AttractionKeywordDelayMap_at_8, AttractionKeywordDelayMap_at_8.table,
                                    hashValue, entry.keyword, delay, previous))
                BSTScatterTableBase_Rehash_BGSKeyword_AITimeStamp(&AttractionKeywordDelayMap_at_8);
            }
          }
        }
      }
    }
  }
  BSReadWriteLock *lock = &pHigh->KnowledgeLock;
  lock->LockForWrite();
  BSTArray_ConditionalRemove_uint(&pHigh->KnowledgeArray, RemoveInvalidKnowledge(), false);
  if (lock)
    lock->UnlockWrite();
}
}   // namespace ns_AIProcess_UpdateDetection_AIProcess_High
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e46aa0  game/ai/AIProcess_High.cpp:9726
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_AimAtTarget {
#define NIPOINT3_SPECIAL_MEMBERS

class TESAmmo;

enum ACTOR_LOS_LOCATION
{
    LOS_LOCATION_EYE = 0,
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* get() const { return pObject; }

    T* pObject;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}

    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};


class BGSProjectile
{
public:
    bool GetGravityDisabled() const { return (uiFlags >> 17) & 1; }

    char pad000[0xc0];
    uint32_t uiFlags;   // c0
    float fGravity;     // c4
    float fSpeed;       // c8
};

class TESObjectWEAP
{
public:
    struct InstanceData : public TBO_InstanceData
    {
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;

    bool IsMelee() const { int type = cWeaponType; return type >= -1 && type <= 6; }

    char pad000[0x2cf];
    signed char cWeaponType;   // 2cf
};

class NiAVObject
{
public:
    char pad000[0xa0];
    NiPoint3 kWorldTranslate;   // a0
};

class TESObjectREFR
{
public:
    char pad000[0xd0];
    NiPoint3 kLocation;   // d0
};

class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
    void SetLookAtTarget(const NiPoint3& arPoint, float afTolerance, float afA, float afB);
};

class CombatUtilities
{
public:
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR* apTarget, ACTOR_LOS_LOCATION aeLocation);
    static NiPoint3 GetProjectedPointForTarget(NiPoint3 akReleasePoint, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_LOS_LOCATION aeLocation, bool abHighArc);
    static bool IsTargetWithinStrikeAngle(Actor* apActor, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afScale, float* apAngle, bool abFlag);
    static bool IsTargetWithinFiringArc(Actor* apActor, const NiPoint3& arReleasePoint, const NiPoint3& arTargetPoint, float afTolerance, float afArc);
};

class MiddleHighProcessData
{
public:
    char pad000[0x49b];
    bool bAimingAtTarget;   // 49b
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern const float TWOPI_AIProcess_High;

class AIProcess
{
public:
    bool AimAtTarget(Actor* apActor, TESObjectREFR* apTarget, bool abHighArc, float afAngleTolerance, ACTOR_LOS_LOCATION aeAimLocation);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019
bool AIProcess::AimAtTarget(Actor* apActor, TESObjectREFR* apTarget, bool abHighArc, float afAngleTolerance, ACTOR_LOS_LOCATION aeAimLocation)
{
    if (!pHigh || !apTarget)
        return false;

    NiPoint3 targetPoint;
    targetPoint.x = NiPoint3_ZERO;
    targetPoint.y = NiPoint3_ZERO_y;
    targetPoint.z = NiPoint3_ZERO_z;

    BGSEquipIndex weaponEquipIndex = apActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0));
    BGSObjectInstanceT<TESObjectWEAP> weapon = apActor->GetCurrentWeapon(weaponEquipIndex);
    TESObjectWEAP* pweapon = weapon.GetObject();
    TESAmmo* pammo = apActor->GetCurrentAmmo(weaponEquipIndex);
    BGSProjectile* pprojectile = pweapon ? pweapon->GetProjectile(pammo, static_cast<const TESObjectWEAP::InstanceData*>(weapon.spInstanceData.get())) : 0;

    NiAVObject* pfireNode = apActor->GetFireNode(weaponEquipIndex);
    NiPoint3 releasePoint = pfireNode ? pfireNode->kWorldTranslate : apActor->kLocation;

    if (pprojectile)
    {
        float fspeed = (abHighArc ? 0.67f : 1.0f) * pprojectile->fSpeed;
        targetPoint = CombatUtilities::GetProjectedPointForTarget(NiPoint3(releasePoint.x, releasePoint.y, releasePoint.z), apTarget, fspeed, pprojectile->GetGravityDisabled() ? 1.0f : pprojectile->fGravity, aeAimLocation, abHighArc);
    }
    else
        targetPoint = CombatUtilities::GetTargetAttackLocation(apTarget, aeAimLocation);

    apActor->SetLookAtTarget(targetPoint, afAngleTolerance, 1.0f, 1.0f);
    pMiddleHigh->bAimingAtTarget = true;

    bool bresult;
    if (pweapon && !pweapon->IsMelee())
        bresult = CombatUtilities::IsTargetWithinFiringArc(apActor, releasePoint, targetPoint, afAngleTolerance, TWOPI_AIProcess_High);
    else
        bresult = CombatUtilities::IsTargetWithinStrikeAngle(apActor, apTarget, 0, 1.0f, 0, false);
    return bresult;
}
}   // namespace ns_AIProcess_AimAtTarget
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140e48700  game/ai/AIProcess_High.cpp:10632
namespace ns_AIProcess_PlayTorchUnequip {
class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

class BGSAction;
class TESBoundObject;
class Actor;


template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESForm {
public:
    virtual ~TESForm();
    char formIdentity[0x12];
    unsigned char formType;
    void SetTemporary() throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR() throw();
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(size, 16, true);
    }
    ObjectRefHandle GetHandle() throw();
    void SetObjectReference(TESBoundObject* apObject) {
        typedef void (*Setter)(TESObjectREFR*, TESBoundObject*);
        reinterpret_cast<Setter>((*reinterpret_cast<void***>(this))[170])(this, apObject);
    }
    char refData[0x110 - 0x30];
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) throw() : m_pObject(p) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static void Destroy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle) throw();
};

class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data) throw();

public:
    virtual ~ActionInput() throw();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class Actor : public TESObjectREFR {};

class BGSDefaultObjectManager {
public:
    char formData[32];
    BGSAction* objects[394];
};
extern BGSDefaultObjectManager& BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

class HighProcessData;
class MiddleLowProcessData;
class MiddleHighProcessData;
class AIProcess {
public:
    void PlayTorchUnequip(Actor& arActor, TESBoundObject* apObject);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e48700
void AIProcess::PlayTorchUnequip(Actor& arActor, TESBoundObject* apObject)
{
    if (pHigh && apObject) {
        NiPointer<TESObjectREFR> sptorchRef(new TESObjectREFR);
        sptorchRef->SetTemporary();
        sptorchRef->SetObjectReference(apObject);
        ObjectRefHandle htargetRef = sptorchRef->GetHandle();
        BGSDefaultObjectManager& defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        TESActionData actionData(ActionInput::Normal, &arActor, defaults.objects[43], sptorchRef, ActionInput::Data(0));
        actionData.DoIt();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(htargetRef);
    }
}
}   // namespace ns_AIProcess_PlayTorchUnequip

// @f4 0x140e494a0  game/ai/AIProcess_High.cpp:9059
namespace ns_AIProcess_GetActorEyeLocation {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class BSGeometry : public NiRefObject
{
public:
    char pad[0xb0 - 0x10];
    NiPoint3 m_kWorldTranslate;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject && AtomicDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }
    T* m_pObject;
};

void FindActorEyeGeometry(const Actor* apActor, NiPointer<BSGeometry>& arGeo);

class AIProcess
{
public:
    bool GetActorEyeLocation(const Actor* apActor, NiPoint3& arEyeLocation) const;
};

// src: PC_PDB_2019 0x140e494a0
bool AIProcess::GetActorEyeLocation(const Actor* apActor, NiPoint3& arEyeLocation) const
{
    NiPointer<BSGeometry> speyeGeometry;
    FindActorEyeGeometry(apActor, speyeGeometry);
    if (speyeGeometry.m_pObject)
        arEyeLocation = speyeGeometry.m_pObject->m_kWorldTranslate;
    return speyeGeometry.m_pObject != 0;
}
}   // namespace ns_AIProcess_GetActorEyeLocation

// @f4 0x140e4a020  game/ai/AIProcess_High.cpp:6544
namespace ns_AIProcess_EvaluateOrderAcquireList_High {
class AIProcess;
class Actor;
class ExtraDataList;
class ProcessLists;
class TESBoundObject;
class TESNPC;
class TESObjectREFR;
class TESPackage;
template <class T> class NiPointer;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
  Handle hHandle;
  BSPointerHandle();
  BSPointerHandle(const BSPointerHandle &h) { hHandle.uiHandle = h.hHandle.uiHandle; }
  inline NiPointer<T> get() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
template <class T, class Handle> inline BSPointerHandle<T, Handle>::BSPointerHandle() {
  hHandle.uiHandle = BSUntypedPointerHandle_21_5_hNull;
}
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Ref74(); virtual void Ref75(); virtual void Ref76(); virtual void Ref77(); virtual void Ref78(); virtual void Ref79();
  virtual void Ref80(); virtual void Ref81(); virtual void Ref82(); virtual void Ref83(); virtual void Ref84(); virtual void Ref85();
  virtual void Ref86(); virtual void Ref87(); virtual void Ref88(); virtual void Ref89(); virtual void Ref90(); virtual void Ref91();
  virtual void Ref92(); virtual void Ref93(); virtual void Ref94(); virtual void Ref95(); virtual void Ref96(); virtual void Ref97();
  virtual void Ref98(); virtual void Ref99(); virtual void Ref100(); virtual void Ref101(); virtual void Ref102(); virtual void Ref103();
  virtual void Ref104(); virtual void Ref105(); virtual void Ref106(); virtual void Ref107(); virtual void Ref108(); virtual void Ref109();
  virtual void Ref110(); virtual void Ref111(); virtual void Ref112(); virtual void Ref113(); virtual void Ref114(); virtual void Ref115();
  virtual void Ref116(); virtual void Ref117(); virtual void Ref118(); virtual void Ref119(); virtual void Ref120(); virtual void Ref121();
  virtual void Ref122(); virtual void Ref123(); virtual void Ref124(); virtual void Ref125(); virtual void Ref126(); virtual void Ref127();
  virtual void Ref128(); virtual void Ref129(); virtual void Ref130(); virtual void Ref131(); virtual void Ref132(); virtual void Ref133();
  virtual void Ref134(); virtual void Ref135(); virtual void Ref136(); virtual void Ref137(); virtual void Ref138(); virtual void Ref139();
  virtual void Ref140(); virtual void Ref141(); virtual void Ref142(); virtual void Ref143(); virtual void Ref144(); virtual void Ref145();
  virtual void Ref146(); virtual void Ref147(); virtual void Ref148(); virtual void Ref149(); virtual void Ref150(); virtual void Ref151();
  virtual void Ref152(); virtual void Ref153(); virtual void Ref154(); virtual void Ref155(); virtual void Ref156(); virtual void Ref157();
  virtual void Ref158(); virtual void Ref159(); virtual void Ref160(); virtual void Ref161(); virtual void Ref162(); virtual void Ref163();
  virtual void Ref164(); virtual void Ref165(); virtual void Ref166(); virtual void Ref167(); virtual void Ref168(); virtual void Ref169();
  virtual void Ref170(); virtual void Ref171(); virtual void Ref172(); virtual void Ref173(); virtual void Ref174(); virtual void Ref175();
  virtual void Ref176(); virtual void Ref177(); virtual void Ref178(); virtual void Ref179(); virtual void Ref180(); virtual void Ref181();
  virtual void Ref182(); virtual void Ref183(); virtual void Ref184(); virtual void Ref185(); virtual void Ref186(); virtual void Ref187();
  virtual void Ref188(); virtual void Ref189(); virtual void Ref190(); virtual void Ref191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void Ref193(); virtual void Ref194(); virtual void Ref195(); virtual void Ref196(); virtual void Ref197(); virtual void Ref198();
  virtual void Ref199(); virtual void Ref200(); virtual void Ref201(); virtual void Ref202(); virtual void Ref203(); virtual void Ref204();
  virtual void Ref205(); virtual void Ref206(); virtual void Ref207(); virtual void Ref208(); virtual void Ref209(); virtual void Ref210();
  virtual void Ref211(); virtual void Ref212(); virtual void Ref213(); virtual void Ref214(); virtual void Ref215(); virtual void Ref216();
  virtual void Ref217(); virtual void Ref218(); virtual void Ref219(); virtual void Ref220(); virtual void Ref221(); virtual void Ref222();
  virtual void Ref223(); virtual void Ref224(); virtual void Ref225(); virtual void Ref226(); virtual void Ref227(); virtual void Ref228();
  virtual void Ref229(); virtual void Ref230(); virtual void Ref231(); virtual void Ref232(); virtual void Ref233(); virtual void Ref234();
  virtual void Ref235(); virtual void Ref236(); virtual void Ref237(); virtual void Ref238(); virtual void Ref239(); virtual void Ref240();
  virtual void Ref241(); virtual void Ref242(); virtual void Ref243(); virtual void Ref244(); virtual void Ref245(); virtual void Ref246();
  virtual void Ref247(); virtual void Ref248(); virtual void Ref249(); virtual void Ref250(); virtual void Ref251(); virtual void Ref252();
  virtual void Ref253();
  virtual bool IsInCombat() const;
  Actor *AsActor() { return cFormType == 0x41 ? (Actor *)this : 0; }
};
class Actor : public TESObjectREFR {};
class ProcessLists {
public:
  ActorHandle GetActorRefInHigh(TESNPC *apNpc, bool abDetection);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer<T> &operator=(const NiPointer<T> &arOther) {
    if (m_pObject != arOther.m_pObject) {
      T *pOld = m_pObject;
      if (arOther.m_pObject)
        arOther.m_pObject->IncRefCount();
      m_pObject = arOther.m_pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};
struct BSHandleEntry {
  unsigned uiEntryData;
  BSHandleRefObject *pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned uiHandle = aHandle.hHandle.uiHandle;
  if (uiHandle) {
    unsigned uiIndex = uiHandle & 0x1fffff;
    unsigned uiAge = uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    spSmartPointerOut = rEntry.pPointer ? static_cast<T *>(rEntry.pPointer) : 0;
    unsigned uiEntryData = rEntry.uiEntryData;
    if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != uiIndex)
      spSmartPointerOut = 0;
  } else
    spSmartPointerOut = 0;
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned uiHandle = aHandle.hHandle.uiHandle;
  if (uiHandle) {
    unsigned uiIndex = uiHandle & 0x1fffff;
    unsigned uiAge = uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    spSmartPointerOut = rEntry.pPointer ? static_cast<T *>(rEntry.pPointer) : 0;
    unsigned uiEntryData = rEntry.uiEntryData;
    if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != uiIndex)
      spSmartPointerOut = 0;
  } else
    spSmartPointerOut = 0;
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Handle> inline NiPointer<T> BSPointerHandle<T, Handle>::get() const {
  NiPointer<T> spResult;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spResult);
  return spResult;
}
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TESBoundObject *pLockpick;
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern bool TESObjectREFR_IsAnOwner(TESObjectREFR const *self, Actor const *apTestOwner, bool abUseFaction, bool abRequiresOwner);
extern float TESObjectREFR_GetDistanceFromReference(TESObjectREFR const *self, TESObjectREFR const *apRef, bool abDisabled, bool abSameSpace);
extern TESForm *TESObjectREFR_GetOwner(TESObjectREFR const *self);
extern bool Actor_CalculateSellsBuysObject(Actor *self, TESBoundObject *apObject, bool abBuying, bool abStolen, bool abBypassStolenCheck,
                          bool abBypassKeywordCheck);
extern int TESPackage_GetObjectTypeFromForm(TESForm *apForm);
extern TBO_InstanceData *ExtraDataList_GetInstanceData(ExtraDataList const *self);
extern int TESValueForm_GetFormValue(TESForm const *apForm, TBO_InstanceData const *apData);
extern unsigned TESObjectREFR_GetGoldAmount(TESObjectREFR const *self);
extern bool Actor_HasObjects(Actor const *self, TESBoundObject *apObj, int aeFormID, int ainumber, unsigned aId,
                          int &aeMatchId);
extern REFR_LOCK *TESObjectREFR_GetLock(TESObjectREFR const *self);
extern void TESObjectREFR_SetTargeted(TESObjectREFR *self, bool abVal);
class ExtraDataList {
public:
  volatile long uiRefCount;
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
};
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer(const BSTSmartPointer &arOther) : pObject(arOther.pObject) {
    if (arOther.pObject)
      arOther.pObject->IncRef();
  }
  operator T *() const { return pObject; }
  T *pObject;
};
struct EvaluateForAcquire_Item {
  EvaluateForAcquire_Item(const EvaluateForAcquire_Item &o)
      : hRef(o.hRef), pObject(o.pObject), uiCount(o.uiCount), iDistance(o.iDistance), pExtra(o.pExtra),
        eState(o.eState), bSteal(o.bSteal), bPickpocket(o.bPickpocket) {}
  ObjectRefHandle hRef;
  TESForm *pObject;
  unsigned uiCount;
  int iDistance;
  BSTSmartPointer<ExtraDataList> pExtra;
  unsigned eState;
  bool bSteal;
  bool bPickpocket;
};
struct EvaluateForAcquire_Results {
  Actor *pRef;
  char resultData[0x28];
  EvaluateForAcquire_Item *pItems;
  unsigned uiAllocSize;
  unsigned uiPad;
  unsigned uiSize;
};
class TESPackage {
public:
  char packageData[0x2a];
  unsigned short usFlags;
  bool GetFlag(unsigned auiBit) const { return (usFlags >> auiBit) & 1; }
};
class AIProcess {
public:
  char processData[0x68];
  BSSimpleList<EvaluateForAcquire_Item *> ObjectList;

private:
  void SortObjectListByType();
  void SortObjectListByDistance();
  void EvaluateOrderAcquireList_High(EvaluateForAcquire_Results &arResults);
};

// src: PC_PDB_2019 0x140e4a020
void AIProcess::EvaluateOrderAcquireList_High(EvaluateForAcquire_Results &arResults) {
  bool bBuy;
  bool bPickpocket;
  bool bSteal;
  TESPackage *pPackage = AIProcess_GetPackageThatIsRunning_2(this);
  if (pPackage) {
    bBuy = (pPackage->usFlags >> 8) & 1;
    bSteal = (pPackage->usFlags >> 10) & 1;
    bPickpocket = (pPackage->usFlags >> 9) & 1;
  } else {
    bBuy = false;
    bSteal = false;
    bPickpocket = false;
  }
  for (unsigned i = 0; i < arResults.uiSize; ++i) {
    EvaluateForAcquire_Item &rItem = arResults.pItems[i];
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rItem.hRef, spref);
    TESForm *pObject = rItem.pObject;
    if (spref) {
      bool badd = true;
      if (pObject->cFormType != 0x2d) {
        if (TESObjectREFR_IsAnOwner(spref, arResults.pRef, true, false) && !spref->AsActor()) {
          rItem.iDistance = (int)TESObjectREFR_GetDistanceFromReference(arResults.pRef, spref, false, false);
        } else {
          bool bpickpocket = false;
          bool bsteal = false;
          NiPointer<Actor> spbuyactor = ActorHandle().get();
          bool bdone = false;
          if (!spref->IsDead(false)) {
            spbuyactor = spref->AsActor();
          } else {
            TESForm *pOwner = TESObjectREFR_GetOwner(spref);
            if (pOwner && pOwner->cFormType == 0x2d)
              spbuyactor = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh((TESNPC *)pOwner, false).get();
          }
          if (spbuyactor && !spbuyactor->IsDead(false)) {
            if (bBuy && Actor_CalculateSellsBuysObject(spbuyactor, (TESBoundObject *)pObject, false, false, false, false) &&
                (TESPackage_GetObjectTypeFromForm(pObject) == 15 ||
                 (int)TESObjectREFR_GetGoldAmount(arResults.pRef) >=
                     TESValueForm_GetFormValue(rItem.pObject, rItem.pExtra ? ExtraDataList_GetInstanceData(rItem.pExtra) : 0))) {
              if (!arResults.pRef->IsInCombat()) {
                rItem.eState = 3;
                rItem.iDistance = (int)TESObjectREFR_GetDistanceFromReference(arResults.pRef, spref, false, false);
                bdone = true;
              } else {
                badd = false;
              }
            }
          } else if (spref->AsActor()) {
            badd = true;
            rItem.eState = 1;
            bdone = true;
          }
          if (!bdone) {
            if (!spref->AsActor()) {
              if (bSteal)
                bsteal = true;
            } else if (!spref->IsDead(false) && spref->AsActor()) {
              if (bSteal)
                bsteal = true;
              if (bPickpocket)
                bpickpocket = true;
            }
            if (bsteal || bpickpocket) {
              if (!spref->AsActor()) {
                if (rItem.eState == 2) {
                  rItem.eState = 5;
                  int eacquireItem = POTYPE_NONE;
                  if (!Actor_HasObjects(arResults.pRef, pLockpick, POTYPE_NONE, 1, 0, eacquireItem) && TESObjectREFR_GetLock(spref))
                    badd = false;
                } else {
                  rItem.eState = 4;
                }
              } else if (bsteal) {
                if (!arResults.pRef->IsInCombat())
                  rItem.eState = 5;
                else
                  badd = false;
              } else if (bpickpocket) {
                if (!arResults.pRef->IsInCombat())
                  rItem.eState = 6;
                else
                  badd = false;
              }
              rItem.bSteal = bsteal;
              rItem.bPickpocket = bpickpocket;
            } else {
              badd = false;
            }
          }
        }
      }
      if (badd) {
        TESObjectREFR_SetTargeted(spref, true);
        void *pMem = MemoryManager::Instance().Allocate(sizeof(EvaluateForAcquire_Item), 0, false);
        if (pMem) {
          EvaluateForAcquire_Item *pNew = new (pMem) EvaluateForAcquire_Item(rItem);
          BSSimpleList<EvaluateForAcquire_Item *> *pNode = &ObjectList;
          while (pNode->m_pkNext)
            pNode = pNode->m_pkNext;
          if (pNode->m_item) {
            typedef BSSimpleList<EvaluateForAcquire_Item *> Node;
            void *pNodeMem = MemoryManager::Instance().Allocate(sizeof(Node), 0, false);
            Node value = {pNew, 0};
            pNode->m_pkNext = pNodeMem ? new (pNodeMem) Node(value) : 0;
          } else {
            pNode->m_item = pNew;
          }
        }
      }
    }
  }
  SortObjectListByType();
  SortObjectListByDistance();
}
}   // namespace ns_AIProcess_EvaluateOrderAcquireList_High

// @f4 0x140e4a620  game/ai/AIProcess_High.cpp:12688
namespace ns_AIProcess_ReactToCrime {
class AIProcess;
class Actor;
class Crime;
class DetectionState;
class TESObjectREFR;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  unsigned int QRefCount() const { return m_uiRefCount; }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.iHandleEntryBits & 0x4000000) ||
          (rEntry.iHandleEntryBits & 0x3e00000) != uiAge ||
          (spSmartPointerOut->QRefCount() >> 11) != uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};

class BGSWorldLocation {
public:
  NiPoint3 Point;
  class TESForm *pSpace;
};

class TESForm {
public:
  struct Methods {
    void *precedingMethods[0xfe];
    bool (*IsInCombat)(const Actor *);
  };
  virtual ~TESForm();
  Methods *GetMethods() const {
    return *reinterpret_cast<Methods *const *>(this);
  }
  char formFlagsAndID[0x1a - 8];
  unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
};

class Crime {
public:
  ObjectRefHandle GetCrimeTarget() const { return hCrimetarget; }
  ActorHandle GetCriminal() const { return hCriminal; }
  void AddtoActorKnowList(ActorHandle ahActor);
  void RemoveActorKnowList(ActorHandle ahActor);

  unsigned int iRefCount;
  int ecrime;
  ObjectRefHandle hCrimetarget;
  ActorHandle hCriminal;
  char crimeObjectData[0x58 - 0x10];
  unsigned int iCrimeGoldAdded;
  TESFaction *pCrimeFaction;
  bool bCanNotRemove;
  unsigned short iNumberComments;
  unsigned int iValue;
  float fWeight;
  bool bProcessed;
};

class Actor : public TESObjectREFR {
public:
  bool IsInCombat() const { return GetMethods()->IsInCombat(this); }
  bool GetActorFlag(unsigned auiBit) const { return (m_uFlags >> auiBit) & 1; }
  ActorHandle GetActorHandle();

  char referenceAndActorState[0x2d0 - 0x30];
  unsigned int m_uFlags;
  char timers[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char processState[0x328 - 0x308];
  CombatController *pCombatController;
  char combatState[0x43c - 0x330];
  unsigned int uiFlags;
};

extern void Actor_AddCrimeTrackingFactionCrimeGold(Actor *self, Crime *apCrime);
extern void Actor_SetCrimeSearch(Actor *self, bool abFlag);
extern int Actor_RequestDetectionLevel(Actor *self, Actor *apTarget, int aePriority);
extern bool Actor_HasFactionThatCaresAboutCrime(Actor *self, TESFaction *apFaction);
extern bool Actor_GetIgnoreCrime(Actor *self, int aeType, Actor *apCriminal,
                          TESObjectREFR *apTarget, unsigned int aiCrimeGold);
extern bool Actor_GetShouldAttackActor(Actor *self, Actor *apActor, char acAttacked);
extern bool Actor_GetShouldHelp(Actor *self, Actor *apActor);
extern void Actor_SayCrimeDialogue(Actor *self, int aeType, Actor *apCriminal,
                          TESObjectREFR *apTarget, int eSubType);
extern void Actor_InitiateAlarm(Actor *self, Crime *apCrime, int aiProcedureIndex,
                          bool abSendAlarm, Actor *apActor);
extern void Actor_SetAngryAtPlayer(Actor *self, bool abFlag);
extern void CombatGroup_AddSearchLocation(CombatGroup *self, Actor *apActor,
                          const BGSWorldLocation &arLocation, int aeType,
                          float afRadius, float afTime);
extern DetectionState *Actor_GetDetectionState(Actor *self, Actor *apTarget);

extern Actor *pPlayer_2;
extern Setting iCrimeCommentNumber;

class HighProcessData {
public:
  char highState[0x550];
  Crime *pCrimeToReactTo;
};

class AIProcess {
public:
  bool EnterCombat(Actor *apActor, Actor *apTarget, Actor *apAlly);
  bool ProcessGreet(Actor *apActor, int aeType, int aeSubtype,
                    TESObjectREFR *apTarget, BGSDialogueBranch *apBranch,
                    bool abForceSub, bool abStop, bool abQue,
                    bool abSayCallBack);

  MiddleLowProcessData* pMiddleLow;
  MiddleHighProcessData* pMiddleHigh;
  HighProcessData *pHigh;

private:
  void ReactToCrime(Actor *apActor);
};
extern bool AIProcess_EnterCombat(AIProcess *self, Actor *apActor, Actor *apTarget,
                          Actor *apAlly);
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess *self, Actor *apActor, int aeType,
                          int aeSubtype, TESObjectREFR *apTarget,
                          BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);

// src: PC_PDB_2019 0x140e4a620
void AIProcess::ReactToCrime(Actor *apActor) {
  Crime *pCrime = pHigh->pCrimeToReactTo;
  if (!pCrime || !pCrime->bProcessed)
    return;
  if ((apActor->uiFlags >> 24) & 1) {
    if (apActor->IsInCombat() && apActor->GetActorFlag(14) &&
        pHigh->pCrimeToReactTo->iCrimeGoldAdded <= 0)
      Actor_AddCrimeTrackingFactionCrimeGold(apActor, pHigh->pCrimeToReactTo);
    Actor_SetCrimeSearch(apActor, false);
    pHigh->pCrimeToReactTo = 0;
    return;
  }
  TESFaction *pFaction = pCrime->pCrimeFaction;
  NiPointer<Actor> spcriminal;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      pCrime->GetCriminal(), spcriminal);
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
      pHigh->pCrimeToReactTo->GetCrimeTarget(), sptarget);
  Actor *pTargetActor = 0;
  if (sptarget && sptarget->cFormType == 0x41)
    pTargetActor = static_cast<Actor *>(sptarget.m_pObject);
  bool bDone = false;
  if (spcriminal && Actor_RequestDetectionLevel(apActor, spcriminal, DETECTION_PRIORITY_NORMAL) > 0 && pFaction &&
      Actor_HasFactionThatCaresAboutCrime(apActor, pFaction)) {
    bool bReact = !Actor_GetIgnoreCrime(apActor, pHigh->pCrimeToReactTo->ecrime,
                                 spcriminal, sptarget,
                                 pHigh->pCrimeToReactTo->iCrimeGoldAdded);
    if (!apActor->IsInCombat()) {
      int eSubType = 0x2e;
      int eIgnoreSubType = 0x37;
      bool bSay = false;
      if (pHigh->pCrimeToReactTo->iNumberComments <
          iCrimeCommentNumber.uValue.i) {
        switch (pHigh->pCrimeToReactTo->ecrime) {
        case PackageNS::CRIME_TYPE_PICKPOCKET:
          eSubType = 0x31;
          eIgnoreSubType = 0x36;
          break;
        case PackageNS::CRIME_TYPE_TRESPASS:
          eSubType = 0x39;
          eIgnoreSubType = 0x38;
          break;
        case PackageNS::CRIME_TYPE_ATTACK:
          eSubType = 0x32;
          eIgnoreSubType = 0x34;
          break;
        case PackageNS::CRIME_TYPE_MURDER:
          eSubType = 0x33;
          eIgnoreSubType = 0x35;
          break;
        case PackageNS::CRIME_TYPE_ESCAPE:
          eSubType = 0x33;
          eIgnoreSubType = 0x35;
          break;
        }
        bSay = true;
      }
      if (bReact) {
        pHigh->pCrimeToReactTo->AddtoActorKnowList(apActor->GetActorHandle());
        if (!apActor->GetActorFlag(30) &&
            (Actor_GetShouldAttackActor(apActor, spcriminal, -1) ||
             (eSubType == 0x33 && Actor_GetShouldHelp(apActor, pTargetActor)))) {
          AIProcess_EnterCombat(apActor->pCurrentProcess, apActor, spcriminal, 0);
          pHigh->pCrimeToReactTo = 0;
        } else {
          if (bSay) {
            Actor_SayCrimeDialogue(apActor, pHigh->pCrimeToReactTo->ecrime, spcriminal,
                          sptarget, eSubType);
            ++pHigh->pCrimeToReactTo->iNumberComments;
          }
          Actor_InitiateAlarm(apActor, pHigh->pCrimeToReactTo, 0, true, 0);
          pHigh->pCrimeToReactTo = 0;
        }
      } else {
        if (bSay) {
          Actor_SayCrimeDialogue(apActor, pHigh->pCrimeToReactTo->ecrime, spcriminal,
                        sptarget, eIgnoreSubType);
          ++pHigh->pCrimeToReactTo->iNumberComments;
          pHigh->pCrimeToReactTo->RemoveActorKnowList(
              apActor->GetActorHandle());
        }
        pHigh->pCrimeToReactTo = 0;
      }
      bDone = true;
    } else if (bReact) {
      pHigh->pCrimeToReactTo = 0;
      bDone = true;
    }
  }
  if (!bDone && pTargetActor && Actor_RequestDetectionLevel(apActor, pTargetActor, DETECTION_PRIORITY_NORMAL) > 0) {
    if (spcriminal &&
        ((pFaction && apActor->GetActorFlag(30) &&
          Actor_HasFactionThatCaresAboutCrime(apActor, pFaction)) ||
         Actor_GetShouldAttackActor(apActor, spcriminal, -1) ||
         (Actor_GetShouldHelp(apActor, pTargetActor) &&
          (!Actor_GetShouldHelp(apActor, spcriminal) ||
           (pFaction && Actor_HasFactionThatCaresAboutCrime(apActor, pFaction)))))) {
      if (spcriminal == pPlayer_2)
        Actor_SetAngryAtPlayer(apActor, true);
      AIProcess_EnterCombat(apActor->pCurrentProcess, apActor, spcriminal, 0);
      if (apActor->pCombatController) {
        CombatGroup *pGroup = apActor->pCombatController->pCombatGroup;
        CombatGroup_AddSearchLocation(pGroup, spcriminal, spcriminal->GetWorldLocation(), 2,
                      0.0f, -3.402823466e+38f);
      }
      if (pHigh->pCrimeToReactTo->ecrime == PackageNS::CRIME_TYPE_MURDER)
        AIProcess_ProcessGreet_DIALOGUE_TYPE(this, apActor, DT_DETECTION, DST_DETECTION_DETECT_FRIEND_DIE, sptarget, 0, false, false, true,
                      false);
      Actor_SetCrimeSearch(apActor, true);
      return;
    } else if (pHigh->pCrimeToReactTo->ecrime == PackageNS::CRIME_TYPE_MURDER &&
               pHigh->pCrimeToReactTo->iNumberComments <
                   iCrimeCommentNumber.uValue.i) {
      Actor_SayCrimeDialogue(apActor, pHigh->pCrimeToReactTo->ecrime, spcriminal,
                    sptarget, 0x33);
      ++pHigh->pCrimeToReactTo->iNumberComments;
    }
  }
  if (pHigh->pCrimeToReactTo) {
    if ((!spcriminal || Actor_GetDetectionState(apActor, spcriminal)) &&
        (!pTargetActor || Actor_GetDetectionState(apActor, pTargetActor))) {
      pHigh->pCrimeToReactTo->RemoveActorKnowList(apActor->GetActorHandle());
      pHigh->pCrimeToReactTo = 0;
    }
  }
}
}   // namespace ns_AIProcess_ReactToCrime

// @f4 0x140e55020  game/ai/AIProcess_High.cpp:16406
namespace ns_AIProcess_ProcessLand_High {
class Actor;
class AIProcess;
class TESPackage;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class TES;


// src: PC_PDB_2019 (NiPoint3A)
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A operator-(const NiPoint3A& p) const { return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)); }
    float XYLength() const
    {
        __m128 v = _mm_load_ps(&x);
        __m128 sum = _mm_mul_ss(v, v);
        v = _mm_shuffle_ps(v, v, 0x55);
        v = _mm_mul_ss(v, v);
        sum = _mm_add_ss(sum, v);
        return _mm_cvtss_f32(_mm_sqrt_ss(sum));
    }
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};


// src: PC_PDB_2019 (TESObjectREFR)
class TESBoundObject;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    TESObjectCELL* GetParentCell() const { return pParentCell; }

    char data30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char dataC0[0xc8 - 0xc0];
    float fMarkerRadius;
    NiPoint3A Location;
    TESBoundObject* pBaseObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR {
public:
    unsigned int QFlyState() const { return eFlyState; }

    char dataF0[0x130 - 0xf0];
    unsigned int uiFlagsLow : 14;
    unsigned int eFlyState : 3;
};

// src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManager)
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T>
class BSTSmartPointer {
public:
    T* p;
    BSTSmartPointer() : p(0) {}
    BSTSmartPointer(T* ptr) : p(ptr)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& o) : p(o.p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = p;
        if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
            delete pOld;
    }
    T* operator->() const { return p; }
    operator bool() const { return p != 0; }
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution {
public:
    virtual ~BSPathingSolution();
    long refCount;
    int pad0C;
    char data10[0x58 - 0x10];
    NiPoint3 EndPoint;
};

// src: PC_PDB_2019 (BSPathingRequest)
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    void SetGoalRadius(float afRadius)
    {
        eRadiusMode = 1;
        fGoalRadius = afRadius;
        iGoalFlags = 0;
    }


    long refCount;
    int pad0C;
    char data10[0x48 - 0x10];
    float fGoalRadius;
    char data4C[0x54 - 0x4c];
    int iGoalFlags;
    char data58[0x83 - 0x58];
    unsigned char ucLowBits : 2;
    unsigned char eRadiusMode : 2;
};

// src: PC_PDB_2019 (PathingRequestFlyLand)
extern unsigned int PathingRequestFlyLand_GetClassType();
class PathingRequestFlyLand : public BSPathingRequest {
public:
    PathingRequestFlyLand();
    PathingRequestFlyLand(const PathingRequestFlyLand&);
    void SetFlightLimits(float afMaxDistance, float afRadius)
    {
        fMaxDistance = afMaxDistance;
        fFlightRadius = afRadius;
    }
    void SetLanding(float afRadius, float afHeight, bool abPerch)
    {
        fLandRadius = afRadius;
        fLandHeight = afHeight;
        bPerch = abPerch;
    }

    char data88[0x140 - 0x88];
    ObjectRefHandle hActor;
    char data144[0x154 - 0x144];
    float fLandRadius;
    float fLandHeight;
    bool bPerch;
    ObjectRefHandle hLandTarget;
    char data164[0x170 - 0x164];
    int eLandType;
    float fMaxDistance;
    float fFlightRadius;
    unsigned short usFlightFlags;
};

// src: PC_PDB_2019 (FindTriangleForLocationFilter)
struct FindTriangleForLocationFilter {
    virtual bool Check() const;
    ~FindTriangleForLocationFilter() {}
};

// src: PC_PDB_2019 (FindTriangleForLocationFilterCheckDeltaZ)
struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter {
    FindTriangleForLocationFilterCheckDeltaZ() : fMaxDeltaZUp(3.402823466e+38f), fMaxDeltaZDown(3.402823466e+38f) {}
    virtual bool Check() const;
    float fMaxDeltaZUp;
    float fMaxDeltaZDown;
};

// src: PC_PDB_2019 (FindTriangleForLocationTraversableFilter)
struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilterCheckDeltaZ {
    FindTriangleForLocationTraversableFilter(unsigned char, float, float);
    virtual bool Check() const;
    void* pTraversal;
};

// src: PC_PDB_2019 (BSPathingLocation)
class BSPathingLocation {
public:
    struct Space {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual bool IsLoaded();
    };
    ~BSPathingLocation();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);
    void SetLocation(const NiPoint3& arLocation);

    NiPoint3 Location;
    char data0C[0x20 - 0x0c];
    Space* pSpace;
    char data28[0x30 - 0x28];
};

// src: PC_PDB_2019 (Pathing)
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 (IAIWorldLocation)
class IAIWorldLocation {
public:
    virtual void v0();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual float GetRadius() const;
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void v11();
    virtual void IsMobile();
    virtual bool HasRadius() const;
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual ObjectRefHandle GetRef() const;
};

// src: PC_PDB_2019 (PackageLocation)
class TESQuest;
struct AIWorldLocationContext {
    AIWorldLocationContext(Actor* apActor, ActorPackageData* apData, TESPackage* apPackage);
    Actor* pActor;
    void* pData;
    TESQuest* pTarget;
};

class PackageLocation {
public:
    virtual void v0();
    virtual IAIWorldLocation* CreateWorldLocation(const AIWorldLocationContext& arContext) const;
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage {
public:
    const NiPoint3 GetLocationCoord(Actor* apActor);

    bool TestFlag(unsigned int auiBit) const { return ((usFlags >> auiBit) & 1) != 0; }
    void ClearFlag(unsigned int auiBit) { usFlags &= ~(1 << auiBit); }

    char data00[0x2a];
    unsigned short usFlags;
    char data2C[0x38 - 0x2c];
    PackageLocation* pLocation;
    char data40[0x70 - 0x40];
    TESQuest* pTarget;
};

// src: PC_PDB_2019 (MovementControllerNPC interfaces)
struct IMovementQueryPathingState {
    virtual void v0();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void DidRequestComplete();
    virtual int QueryRequestState(const BSTSmartPointer<BSPathingRequest>& arRequest);
};

struct MovementControllerNPC {
    virtual void v0();
    virtual void RegisterInterface();
    virtual void v2();
    virtual IMovementQueryPathingState* QueryInterface(const void* apType);
    long refCount;
};

extern TES* tes_2;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern char IMovementQueryPathingState_TypeString[];
extern float fFlightLandingSearchStartDist_uValue_str;
extern const float real_7f7fffff;
extern float fFlightLandingSearchRadiusBaseDefault_uValue_str;
extern unsigned short iFlightLandingSearchMaxAttempts_uValue_str;
extern void* pXMarker;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* self);
extern bool Actor_GetCurrentPathingRequest(const Actor* self, void* aspRet);
extern bool TES_IsCoordInLoadedArea(TES* self, const NiPoint3& aCoord);
extern void Actor_EndDeferredKill(Actor* self, bool abFromScript);
extern const BSTSmartPointer<MovementControllerNPC>& Actor_QMovementControllerNPC(const Actor* self);
extern ActorPackageData* AIProcess_GetInstanceDataThatIsRunning(AIProcess* self);
extern void* operator_new(unsigned __int64 aSize);
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR* self);
extern void Actor_BuildRequest_TESObjectCELL(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspRequest, const NiPoint3& aGoalLocation,
    TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspPathingRequest);
extern void AIProcess_SetActorsAnimation(AIProcess* self, Actor* apActor, int emovemode, bool abCheckAlwaysRun);
extern void BGSAIWorldLocationFactory_DestroySafe(const IAIWorldLocation* apLoc);
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern TESWorldSpace* TESPackage_GetLocationWorld(TESPackage* self, Actor* apActor);
extern TESObjectCELL* TESPackage_GetLocationCell(TESPackage* self, Actor* apActor);
extern bool TES_GetLandHeight(TES* self, const NiPoint3& acoord, float& afHeight);
extern bool TESObjectREFR_IsDragonCrashMarker(const TESObjectREFR* self);
extern bool Actor_HasRequestedStopHover(Actor* self);
extern bool Actor_RequestStopHover(Actor* self);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess* self, Actor* apActor, int ainumb);

inline AIWorldLocationContext::AIWorldLocationContext(Actor* apActor, ActorPackageData* apData, TESPackage* apPackage)
    : pActor(apActor), pData(reinterpret_cast<char*>(apData) + 8), pTarget(apPackage->pTarget)
{
}

// src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const ObjectRefHandle& aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};

static inline void* MemoryManagerAllocate(unsigned __int64 aSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
}

// src: PC_PDB_2019 (AIProcess)
class AIProcess {
public:
    void ProcessLand_High(Actor* apActor);
};

// src: PC_PDB_2019 0x140e55020
void AIProcess::ProcessLand_High(Actor* apActor)
{
    TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(this);
    if (pPackage->TestFlag(13)) {
        BSTSmartPointer<BSPathingSolution> spSolution;
        Actor_GetCurrentPathingRequest(apActor, &spSolution);
        if (spSolution) {
            if (!TES_IsCoordInLoadedArea(tes_2, spSolution->EndPoint))
                Actor_EndDeferredKill(apActor, false);
        }
    } else if (apActor->QFlyState() == 2) {
        BSTSmartPointer<BSPathingRequest> spcurRequest;
        Actor_GetCurrentPathingRequest(apActor, &spcurRequest);
        IMovementQueryPathingState* pFlyLand = Actor_QMovementControllerNPC(apActor) ? Actor_QMovementControllerNPC(apActor)->QueryInterface(IMovementQueryPathingState_TypeString) : 0;
        bool bLanding = spcurRequest && spcurRequest->GetType() == PathingRequestFlyLand_GetClassType() && pFlyLand
            && pFlyLand->QueryRequestState(spcurRequest) == 0;
        if (pPackage->TestFlag(15) && bLanding) {
            AIWorldLocationContext locContext(apActor, AIProcess_GetInstanceDataThatIsRunning(this), pPackage);
            IAIWorldLocation* pLoc = pPackage->pLocation->CreateWorldLocation(locContext);


            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(pLoc->GetRef());
            if (spref) {
                BSPathingLocation location = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(spref.m_pObject);
                if (location.pSpace && location.pSpace->IsLoaded()) {
                    NiPoint3A pos = apActor->Location - spref->Location;
                    if (!(pos.XYLength() >= fFlightLandingSearchStartDist_uValue_str)) {
                        FindTriangleForLocationFilterCheckDeltaZ filter;
                        if (!location.ResolveToClosestNavmeshAndTriangle(filter))
                            location.SetLocation(spref->Location);
                        void* pMemory = operator_new(sizeof(PathingRequestFlyLand));
                        BSTSmartPointer<PathingRequestFlyLand> spRequest(
                            pMemory ? new (pMemory) PathingRequestFlyLand(*static_cast<PathingRequestFlyLand*>(spcurRequest.p)) : 0);
                        spRequest->eRadiusMode = 0;
                        spRequest->SetFlightLimits(3.402823466e+38f, fFlightLandingSearchRadiusBaseDefault_uValue_str);
                spRequest->usFlightFlags = iFlightLandingSearchMaxAttempts_uValue_str;
                        Actor_BuildRequest_TESObjectCELL(apActor, spRequest, location.Location, apActor->GetParentCell(), TESObjectREFR_GetWorldSpace(apActor), -1.0f, 0, false);
                        Actor_SetPathfindingGoal_BSTSmartPointer(apActor, spRequest);
                        AIProcess_SetActorsAnimation(this, apActor, 0x41, true);
                        pPackage->ClearFlag(15);
                    }
                }
            }
            BGSAIWorldLocationFactory_DestroySafe(pLoc);
        }
        if (!bLanding || pPackage->TestFlag(11)) {
            void* pMemory = MemoryManagerAllocate(sizeof(PathingRequestFlyLand));
            BSTSmartPointer<PathingRequestFlyLand> spRequest(pMemory ? new (pMemory) PathingRequestFlyLand() : 0);
            spRequest->hActor = apActor->GetHandle();
            if (pPackage->TestFlag(11)) {
                BSPathingLocation location = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor);
                FindTriangleForLocationFilterCheckDeltaZ filter;
                if (!location.ResolveToClosestNavmeshAndTriangle(filter))
                    location.SetLocation(apActor->Location);
                Actor_BuildRequest_TESObjectCELL(apActor, spRequest, location.Location, apActor->GetParentCell(), TESObjectREFR_GetWorldSpace(apActor), -1.0f, 0, false);
                spRequest->eLandType = 0;
                spRequest->eRadiusMode = 0;
                spRequest->SetFlightLimits(3.402823466e+38f, fFlightLandingSearchRadiusBaseDefault_uValue_str);
                spRequest->usFlightFlags = iFlightLandingSearchMaxAttempts_uValue_str;
                pPackage->ClearFlag(11);
            } else {
                bool bHasLocation = pPackage->pLocation != 0;
                TESWorldSpace* pWorld;
                TESObjectCELL* pCell;
                NiPoint3 locationCoord;
                if (bHasLocation) {
                    pWorld = TESPackage_GetLocationWorld(pPackage, apActor);
                    pCell = TESPackage_GetLocationCell(pPackage, apActor);
                    locationCoord = pPackage->GetLocationCoord(apActor);
                } else {
                    pWorld = TESObjectREFR_GetWorldSpace(apActor);
                    pCell = apActor->pParentCell;
                    BSPathingLocation searchStart = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor);
                    FindTriangleForLocationTraversableFilter filterWalk(1, real_7f7fffff, real_7f7fffff);
                    FindTriangleForLocationTraversableFilter filterAll(0, real_7f7fffff, real_7f7fffff);
                    if (!searchStart.ResolveToClosestNavmeshAndTriangle(filterWalk)
                        && !searchStart.ResolveToClosestNavmeshAndTriangle(filterAll)) {
                        NiPoint3 pos = apActor->Location;
                        TES_GetLandHeight(tes_2, pos, pos.z);
                        searchStart.SetLocation(pos);
                    }
                    locationCoord = searchStart.Location;
                }
                Actor_BuildRequest_TESObjectCELL(apActor, spRequest, locationCoord, pCell, pWorld, -1.0f, 0, false);
                if (bHasLocation) {
                    AIWorldLocationContext locContext(apActor, AIProcess_GetInstanceDataThatIsRunning(this), pPackage);
                    IAIWorldLocation* pLoc = pPackage->pLocation->CreateWorldLocation(locContext);


                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(pLoc->GetRef());
                    if (spref) {
                        if (spref->pBaseObject != pXMarker)
                            spRequest->SetGoalRadius(spref->fMarkerRadius);
                        spRequest->eLandType = TESObjectREFR_IsDragonCrashMarker(spref) ? 2 : 0;
                        spRequest->hLandTarget = spref->GetHandle();
                    } else {
                        if (pLoc->HasRadius())
                            spRequest->SetGoalRadius(pLoc->GetRadius());
                        spRequest->eLandType = 0;
                    }
                    BGSAIWorldLocationFactory_DestroySafe(pLoc);
                } else {
                    spRequest->eRadiusMode = 0;
                    spRequest->eLandType = 0;
                }
            }
            spRequest->SetLanding(200.0f, 400.0f, pPackage->TestFlag(12));
            Actor_SetPathfindingGoal_BSTSmartPointer(apActor, spRequest);
            AIProcess_SetActorsAnimation(this, apActor, 0x41, true);
        }
    } else if (apActor->QFlyState() == 3) {
        if (!Actor_HasRequestedStopHover(apActor))
            Actor_RequestStopHover(apActor);
    }
    if (apActor->QFlyState() == 0 || apActor->QFlyState() == 5)
        AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
}
}   // namespace ns_AIProcess_ProcessLand_High

// @f4 0x140e5a7d0  game/ai/AIProcess_High.cpp:16587
namespace ns_AIProcess_CheckIfHasObject_High {
class Actor;
class AIProcess;
class TESBoundObject;
class TESObjectREFR;


// The handle classes have copy constructors of their own in the game (a handle travels through a temporary, never
// in a register), which the shared layout-only headers cannot express.
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer; its body is further down.
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<TESObjectREFR>& arspObject);

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}

    // The object the handle stands for, or null when it is gone.
    NiPointer<T> get() const
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*this, spObject);
        return spObject;
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

// What a package target names. The enumerator names are reasoned from how each value is handled below.
enum PACK_TARG_TYPE
{
    PTT_REFERENCE = 0,        // one reference
    PTT_OBJECT = 1,           // a base object
    PTT_OBJECT_TYPE = 2,      // any object of a type
    PTT_LINKED_REFERENCE = 3  // the actor's linked reference
};

enum PACKAGE_OBJECT_TYPE
{
    POTYPE_NONE = 0
};

class PackageTarget
{
    friend class AIProcess;

public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;

private:
    ObjectRefHandle GetTargReference() const;
};

// The base object of a PTT_OBJECT target (a PackageTarget member; the published symbols do not name it).
TESBoundObject* PackageTarget_GetTargObject(const PackageTarget* apTarget);

// Only the target pointer is read here; the member and accessor names are reasoned.
class TESPackage
{
public:
    PackageTarget* GetPackTarg() const { return pPackTarg; }

    uint8_t unk00[0x40];
    PackageTarget* pPackTarg; // 0x40
};

// The package an actor is running; hTarget is the reference it currently works on (names reasoned).
class ActorPackage
{
public:
    ObjectRefHandle QTarget() const { return hTarget; }

    uint8_t unk00[0x18];
    ObjectRefHandle hTarget; // 0x18
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);

    uint8_t unk030[0xe0 - 0x30];
    TESBoundObject* pObjectReference; // 0xe0
    uint8_t unk0e8[0x110 - 0xe8];
};

class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFormID, PACKAGE_OBJECT_TYPE& areFoundType) const;
};

// Only the object type that Actor::HasObjects reports back is used here (name reasoned).
class MiddleHighProcessData
{
public:
    uint8_t unk000[0x490];
    PACKAGE_OBJECT_TYPE eFoundObjectType; // 0x490
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();

private:
    bool CheckIfHasObject_High(Actor* apActor, int ainumb);

public:
    MiddleLowProcessData* pMiddleLow;   // 0x00
    MiddleHighProcessData* pMiddleHigh; // 0x08
};

// AIProcess::GetPackageThatIsRunning (PC_PDB_2019 name; the shared map does not bind it yet).
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* apProcess);

// The handle that stands for "no reference".
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// One slot of the handle manager's table.
struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer. The game compiles this template
// member in every file that uses it, so it is carried here too: the caller's code depends on its body being known.
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arspObject)
{
    uint32_t uiBits = arHandle.iBits;
    if (uiBits)
    {
        uint32_t uiIndex = uiBits & 0x1fffff;
        const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspObject = static_cast<TESObjectREFR*>(rEntry.pObject);
        if (!((rEntry.uiBits >> 26) & 1) || (rEntry.uiBits & 0x3e00000) != (uiBits & 0x3e00000) ||
            (arspObject->m_uiRefCount >> 11) != uiIndex)
        {
            arspObject = 0;
        }
    }
    else
    {
        arspObject = 0;
    }
    return arspObject != 0;
}

// The handle of a reference that may be null. A reference nobody holds any more gets the empty handle.
inline ObjectRefHandle GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0)
    {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// Whether the actor carries what its running package's target asks for: the target reference's base object, a
// given object, or ainumb objects of a type.
// src: PC_PDB_2019 0x140e5a7d0
bool AIProcess::CheckIfHasObject_High(Actor* apActor, int ainumb)
{
    TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(this);
    PackageTarget* pTarget = pPackage ? pPackage->GetPackTarg() : 0;
    if (!pTarget)
    {
        return false;
    }
    PACK_TARG_TYPE eType = pTarget->GetTargType();
    bool bHasObject = false;
    switch (eType)
    {
    case PTT_REFERENCE:
    case PTT_LINKED_REFERENCE:
    {
        // The reference the package already settled on, else the one its target names.
        NiPointer<TESObjectREFR> sptarget = GetActorPackageThatIsRunning()->QTarget().get();
        if (!sptarget)
        {
            sptarget = (eType == PTT_REFERENCE) ? pTarget->GetTargReference().get() : GetHandle(apActor->GetLinkedRef(0)).get();
        }
        if (sptarget)
        {
            unsigned int uiFormID = sptarget->iFormID;
            bHasObject = apActor->HasObjects(sptarget->pObjectReference, POTYPE_NONE, 1, uiFormID, pMiddleHigh->eFoundObjectType);
        }
        break;
    }
    case PTT_OBJECT_TYPE:
        bHasObject = apActor->HasObjects(0, pTarget->GetTargObjectType(), ainumb, 0, pMiddleHigh->eFoundObjectType);
        break;
    case PTT_OBJECT:
        bHasObject = apActor->HasObjects(PackageTarget_GetTargObject(pTarget), POTYPE_NONE, ainumb, 0, pMiddleHigh->eFoundObjectType);
        break;
    }
    return bHasObject;
}
}   // namespace ns_AIProcess_CheckIfHasObject_High

// @f4 0x140e5aa80  game/ai/AIProcess_High.cpp:13483
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_ProcessSurface_High {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
extern __m128 DirectX_g_XMInfinity;

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(const NiPoint3A &p) { put(p.get()); }
  NiPoint3A &operator=(const NiPoint3A &p) { put(p.get()); return *this; }
  NiPoint3A(__m128 p) { put(p); }
  __m128 get() const { return _mm_load_ps(&x); }
  void put(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A operator*(float f) const { return _mm_mul_ps(get(), _mm_set1_ps(f)); }
  NiPoint3A operator+(const NiPoint3A &p) const { return _mm_add_ps(get(), p.get()); }
  NiPoint3A operator-(const NiPoint3A &p) const { return _mm_sub_ps(get(), p.get()); }
  void Unitize() {
    __m128 direction = get();
    __m128 squares = _mm_mul_ps(direction, direction);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    squares = _mm_add_ss(squares, yz);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squares, squares, 0));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    put(_mm_and_ps(unit, finite));
  }
};

extern const NiPoint3 NiPoint3_ZERO, WorldForwardS_AIProcess_High;

template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class Ref> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *ptr) : pPtr(ptr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->iRefCount);
  }
  template <class U> BSTSmartPointer(const BSTSmartPointer<U, Ref> &o) : pPtr(o.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->iRefCount);
  }
  ~BSTSmartPointer() {
    if (T *pOld = pPtr) {
      if (_InterlockedDecrement(&pOld->iRefCount) == 0)
        delete pOld;
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long iRefCount;
};
class PathingRequest : public BSPathingRequest {
public:
  char pad_010[0x88 - 0x10];
  float fGoalRadius;
  char pad_08c[0x140 - 0x8c];
  PathingRequest();
};
class BSPathingLocation {
public:
  char pad_000[0x30];
  BSPathingLocation();
  BSPathingLocation(const NiPoint3 &arLocation, const BSPathingLocation &arOther);
  ~BSPathingLocation();
};
class BSPathingAvoidNodeArray;
class TESWorldSpace;
class Actor;
class IMovementMessageInterface {
public:
  virtual void v0();
  virtual void Warp(const BSPathingLocation &arLocation, const NiPoint3 &arAngles);
};
class MovementControllerNPC {
public:
  virtual void v0();
  virtual void RegisterInterface();
  virtual void v2();
  virtual IMovementMessageInterface *QueryInterface(const void *apType);
};
class ActorState {
public:
  virtual void s0();
  virtual void s1();
  virtual void s2();
  virtual void s3();
  virtual void GetAngles(NiPoint3 &arAngles);
  bool IsSwimming() const { return DoGetMoveModeBits(0x400); }

protected:
  bool DoGetMoveModeBits(unsigned short asBits) const;
};
class TESObjectREFR {
public:
  float GetRelevantWaterHeight() const;
  TESWorldSpace *GetWorldspace();

  char pad_000[0xb8];
  TESObjectCELL *pParentCell;
  char pad_0c0[0xd0 - 0xc0];
  NiPoint3A Location;
};
extern bool Actor_IsPathing(const Actor *apActor); // Actor::IsPathing
extern bool Actor_DidPathingFail(const Actor *apActor); // Actor::DidPathingFail
class Actor : public TESObjectREFR {
public:
  bool CheckBreathTimer();
  bool IsFollowing(Actor *apLeader);
  const NiPoint3 &GetLocationOnActor() const;
  const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> &QMovementControllerNPC() const;
  NiPoint3 &GetActorRotation(NiPoint3 &arRotation) const;
  bool GetCachedPathingLocation(BSPathingLocation &arLocation) const;
  void StopMoving(float afDecelerationMult);
  void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
                    const NiPoint3 &arGoal, TESObjectCELL *apCell, TESWorldSpace *apWorld,
                    float afRadius, BSPathingAvoidNodeArray *apAvoidNodes, bool abWalkingExitsOnly);
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest);

  char pad_0e0[0x128 - 0xe0];
  ActorState State;
};
namespace ActorUtils {
void ApplyActorRotation(const NiPoint3 &arRotation, NiPoint3 &arVector);
}

extern Actor *pPlayer_2; // the player
extern char IMovementMessageInterface_TypeString[]; // warp interface id
void *AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

static __forceinline void BuildPathRequest(
    Actor *apActor,
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspRequest,
    const NiPoint3 &arGoal, float afRadius) {
  TESObjectCELL *pCell = apActor->pParentCell;
  apActor->BuildRequest(aspRequest, arGoal, pCell, apActor->GetWorldspace(), afRadius, 0, false);
}

class AIProcess {
public:
  void ClearRunOncePackage(Actor &arActor);

private:
  void ProcessSurface_High(Actor *apActor);
};

// src: PC_PDB_2019 0x140e5aa80
void AIProcess::ProcessSurface_High(Actor *apActor) {
  if (!apActor)
    return;
  if (!apActor->CheckBreathTimer()) {
    if (Actor_IsPathing(apActor) && !Actor_DidPathingFail(apActor))
      return;
    NiPoint3A surfacepos = apActor->Location;
    if (Actor_DidPathingFail(apActor) && apActor->IsFollowing(pPlayer_2)) {
      NiPoint3A playerPos(pPlayer_2->GetLocationOnActor());
      if (pPlayer_2->State.IsSwimming()) {
        NiPoint3A vectToPlayer = playerPos - surfacepos;
        vectToPlayer.z = 0.0f;
        vectToPlayer.Unitize();
        surfacepos = playerPos + vectToPlayer * 200.0f;
      } else if (apActor->QMovementControllerNPC().pPtr) {
        IMovementMessageInterface *pWarper =
            apActor->QMovementControllerNPC().pPtr->QueryInterface(IMovementMessageInterface_TypeString);
        if (pWarper) {
          NiPoint3A actorRot(NiPoint3_ZERO);
          pPlayer_2->GetActorRotation(actorRot);
          NiPoint3A offsetVector(WorldForwardS_AIProcess_High);
          ActorUtils::ApplyActorRotation(actorRot, offsetVector);
          offsetVector.z = 0.0f;
          offsetVector.Unitize();
          BSPathingLocation playerLoc;
          pPlayer_2->GetCachedPathingLocation(playerLoc);
          BSPathingLocation warpLoc(playerPos - offsetVector * 200.0f, playerLoc);
          NiPoint3 angles;
          apActor->State.GetAngles(angles);
          pWarper->Warp(warpLoc, angles);
          ClearRunOncePackage(*apActor);
          apActor->StopMoving(1.0f);
          return;
        }
      }
    }
    surfacepos.z = apActor->GetRelevantWaterHeight() + 25.0f;
    void *pMemory = AllocateDefaultAlignedBytes(sizeof(PathingRequest));
    PathingRequest *pCreated = pMemory ? new (pMemory) PathingRequest() : 0;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(pCreated);
    BuildPathRequest(apActor, spRequest, surfacepos, 25.0f);
    spRequest.pPtr->fGoalRadius = 25.0f;
    apActor->SetPathfindingGoal(spRequest);
  } else {
    ClearRunOncePackage(*apActor);
    apActor->StopMoving(1.0f);
  }
}
}   // namespace ns_AIProcess_ProcessSurface_High
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140e5dcd0  game/ai/AIProcess_High.cpp:15085
namespace ns_AIProcess_ProcessAccompany_High {
class AIProcess;
class Actor;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
};
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;

  void Delete() throw() { DeleteThis(); }
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      Delete();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};


class TESForm {
public:
  virtual ~TESForm();
  char formBase[8];
  unsigned flags, formID;
  bool TestFlag(unsigned bit) const { return (flags >> bit) & 1; }
  unsigned short changeFlags;
  unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xa0];
  NiPoint3 location;
  Actor *AsActor() {
    return formType == 65 ? reinterpret_cast<Actor *>(this) : 0;
  }
  bool IsDead(bool essential) const {
    typedef bool (*IsDeadFn)(const TESObjectREFR *, bool);
    return (*reinterpret_cast<IsDeadFn *const *>(this))[192](this, essential);
  }
};
class ActorState {};
class Actor : public TESObjectREFR {
public:
  char actorBase[0x128 - 0xe0];
  ActorState state;
  char actorData[0x300 - 0x129];
  AIProcess *currentProcess;
};
class TESPackage {
public:
  char packageForm[0x22];
  unsigned char procedureType;
};
class AIProcess {
  char packageData[0xbc];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hTarget;
  void ProcessAccompany_High(Actor *apActor);

public:
  NiPoint3 GetCurrentDestinationCoordinate(Actor *, bool) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  NiPointer(const NiPointer &o) throw() : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

// One slot of the handle manager's table.
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T Object;
  // Resolves a handle; a stale handle is cleared.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.handle = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

extern class TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self) throw();
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor *apActor) throw();
extern bool TESObjectREFR_HasObjectId(TESObjectREFR const *self, unsigned int aId,
                          bool abSkipRefHandleCheck) throw();
extern class TESObjectCELL *AIProcess_GetCurrentDestinationCell(AIProcess *self,
                                          class Actor *apActor) throw();
extern class TESWorldSpace *AIProcess_GetCurrentDestinationWorldSpace(AIProcess *self,
                                          class Actor *apActor) throw();
extern int TESPackage_GetEscortFollowDistance(TESPackage *self) throw();
extern bool Actor_IsPathingComplete(Actor const *self) throw();
extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const *self,
                           class TESObjectREFR const *apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight) throw();
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, class Actor *apActor,
                          int ainumb) throw();
extern bool Actor_IsPathing(Actor const *self) throw();
extern unsigned short ActorState_DoGetMoveMode(ActorState const *self) throw();
extern bool ActorState_DoSetMoveMode(ActorState *self, unsigned short anMoveMode) throw();
extern bool Actor_SetPathfindingGoal_NiPoint3(Actor *self, class NiPoint3 const &aGoalLocation,
                          class TESObjectCELL *apCell,
                          class TESWorldSpace *apWorldSpace,
                          float afTargetRadius,
                          class BSPathingAvoidNodeArray *apAvoidNodes) throw();

// src: PC_PDB_2019 0x140e5dcd0
void AIProcess::ProcessAccompany_High(Actor *apActor) {
  TESPackage *package = AIProcess_GetPackageThatIsRunning_2(this);
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hTarget,
                                                                  sptarget);
  if (!package || (package->procedureType & 1))
    return;
  if (!sptarget.ptr || !sptarget.ptr->AsActor()) {
    AIProcess_SetTargetForPackage(this, apActor);
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(hTarget,
                                                                    sptarget);
    if (!sptarget.ptr || (!sptarget.ptr->AsActor() &&
                          !TESObjectREFR_HasObjectId(apActor, sptarget.ptr->formID, false)))
      goto noTarget;
  }
  {
    Actor *target = sptarget.ptr->AsActor();
    if (!target)
      return;
    AIProcess *process = target->currentProcess;
    if (!process || !AIProcess_GetPackageThatIsRunning_2(process))
      return;
    NiPoint3 TargetCoordinate =
        process->GetCurrentDestinationCoordinate(target, true);
    TESObjectCELL *cell = AIProcess_GetCurrentDestinationCell(process, target);
    TESWorldSpace *world = AIProcess_GetCurrentDestinationWorldSpace(process, target);
    if (target->IsDead(false) || target->TestFlag(11))
      goto noTarget;
    struct {
      NiPoint3A actor, target;
    } goals;
    goals.actor = NiPoint3_INFINITY_POINT3;
    NiPoint3 actorDelta = TargetCoordinate - apActor->location;
    NiPoint3 targetDelta = TargetCoordinate - target->location;
    NiPoint3 actorOffset = target->location - apActor->location;
    goals.target = NiPoint3_INFINITY_POINT3;
    NiPoint3 delta = goals.target - goals.actor;
    float follow = static_cast<float>(TESPackage_GetEscortFollowDistance(package));
    float radiusSq = follow * follow;
    float goalSeparation = delta.SqrLength();
    if (Actor_IsPathingComplete(apActor) &&
        (!(actorDelta.SqrLength() >= targetDelta.SqrLength() &&
           actorOffset.SqrLength() >= radiusSq))) {
      follow += 300.0f;
      if (TESObjectREFR_GetDistanceSqFromReference(apActor, target, false, false, true) > follow * follow)
        AIProcess_AddToProcedureIndexRunning(this, apActor, -1);
    } else if (!Actor_IsPathing(apActor) && goalSeparation > radiusSq) {
      ActorState_DoSetMoveMode(&apActor->state, ActorState_DoGetMoveMode(&target->state));
      Actor_SetPathfindingGoal_NiPoint3(apActor, goals.actor, cell, world, follow, 0);
    }
  }
  return;
noTarget:
  AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
  Actor_IsPathingComplete(apActor);
}
}   // namespace ns_AIProcess_ProcessAccompany_High

// @f4 0x140e5fa00  game/ai/AIProcess_High.cpp:16965
namespace ns_AIProcess_ProcessWanderOneHour_High {

template <class T, class Policy> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T* p) : ptr(p) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
    T* ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    void SetLocation(const BSPathingLocation& arDestination) {
        unsigned char data = Location.uiClientData;
        Location = arDestination;
        Location.uiClientData = data;
    }
};
class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    unsigned __int64 Restrictions[3];
    unsigned __int64 SearchParameters[2];
    BSPathingActorAttributes ActorAttributes;
    unsigned __int64 ActorAvoidanceParameters[4];
    IMovementParameters* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};
class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
    ~PathingRequest();
};
class IValidateGoalFunctor {
public:
    virtual ~IValidateGoalFunctor();
    long refCount;
};
class __declspec(novtable) PathingRequestClosePoint : public PathingRequest {
public:
    PathingRequestClosePoint();
    BSTSmartPointer<IValidateGoalFunctor, BSTSmartPointerIntrusiveRefCount> spValidGoalFunc;
    BSPathingLocation MinDistLoc;
    float fMinDistance;
    float fMaxDistance;
    bool bPreferredTrisOnly;
    bool NonPreferredTrisOnly;
    bool bStochastic;
    bool bSucceeded;
};
template <class T> class BSPathfindingTemporary : public T {
public:
    BSPathfindingTemporary() { _InterlockedIncrement(&this->refCount); }
    virtual ~BSPathfindingTemporary() { _InterlockedDecrement(&this->refCount); }
};
typedef BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> PathingRequestClosePointPtr;

class TESWorldSpace;
class TESObjectCELL;
class BSPathingAvoidNodeArray;
class ActorState;
struct MovementStateMethods {
    void* precedingMethods[36];
    unsigned (*DoGetSitSleepState)(const ActorState*);
};
class ActorState {
public:
    MovementStateMethods* methods;
};
class TESObjectREFR : public TESForm {
public:
    char referenceState[0x98];
    TESObjectCELL* pParentCell;
    TESWorldSpace* GetWorldspace();
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x68];
    ActorState movement;
    bool SetPathfindingGoal(const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, BSPathingAvoidNodeArray*);
};
class TESPackage : public TESForm {
public:
    char packageData[0xa0];
    int ePROCEDURE_TYPE;
    const NiPoint3 GetLocationCoord(Actor*);
    unsigned GetLocationRadius(Actor*);
};
class TESDataHandler {
public:
    TESObjectCELL* GetCellFromWorldCoord(float, float, TESWorldSpace*, bool);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectCELL*);
    void FindClosePoint(const PathingRequestClosePointPtr&, NiPoint3*);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
class AIProcess {
public:
    void AddToProcedureIndexRunning(Actor*, int);
    void ProcessGetUpOneHour(Actor*);
private:
    bool ProcessWanderOneHour_High(Actor*);
};
extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess*);

// src: PC_PDB_2019 0x140e5fa00
bool AIProcess::ProcessWanderOneHour_High(Actor* apActor)
{
    if (!apActor->pParentCell)
        return false;
    TESPackage* package = AIProcess_GetPackageThatIsRunning_2(this);
    if (!package)
        return false;
    if (package->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_EXPLORE_WANDER)
        AddToProcedureIndexRunning(apActor, -1);
    NiPoint3 pointP = package->GetLocationCoord(apActor);
    TESObjectCELL* cell = apActor->pParentCell;
    if (!cell) {
        TESDataHandler* handler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        TESWorldSpace* world = apActor->GetWorldspace();
        cell = handler->GetCellFromWorldCoord(pointP.x, pointP.y, world, false);
    }
    BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
    closePointRequest.Start.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pointP, cell));
    closePointRequest.fMinDistance = 32.0f;
    closePointRequest.fMaxDistance = static_cast<float>(package->GetLocationRadius(apActor));
    BSTSingletonSDMBase_pinstanceS_Pathing->FindClosePoint(&closePointRequest, &pointP);
    if (apActor->movement.methods->DoGetSitSleepState(&apActor->movement))
        ProcessGetUpOneHour(apActor);
    TESObjectCELL* goalCell = apActor->pParentCell;
    TESWorldSpace* goalWorld = apActor->GetWorldspace();
    apActor->SetPathfindingGoal(pointP, goalCell, goalWorld, 100.0f, 0);
    return false;
}
}   // namespace ns_AIProcess_ProcessWanderOneHour_High

// @f4 0x140e5fc50  game/ai/AIProcess_High.cpp:15906
namespace ns_AIProcess_ProcessSleep_High {

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;



// One slot of the engine's handle table.
struct HandleEntry
{
    unsigned int iBits;
    BSHandleRefObject* pPointer;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits) {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arOut = rEntry.pPointer ? static_cast<T*>(rEntry.pPointer) : 0;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != uiAge || (arOut->m_uiRefCount >> 11) != uiIndex) {
                arHandle.iBits = 0;
                arOut = 0;
            }
        } else {
            arOut = 0;
        }
        return arOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits) {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arOut = rEntry.pPointer ? rEntry.pPointer : 0;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != uiAge || (arOut->m_uiRefCount >> 11) != uiIndex)
                arOut = 0;
        } else {
            arOut = 0;
        }
        return arOut != 0;
    }
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// The handle of a reference, or the null handle when nothing holds one.
static inline ObjectRefHandle GetRefHandle(TESObjectREFR* apRef)
{
    if (apRef && !(apRef->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SLEEPING = 7,
    SIT_SLEEP_STATE_WANT_TO_WAKE = 9
};

// The actor state's slots, read through its vtable.  src: PC_PDB_2019 (ActorState)
class ActorStateReader
{
public:
    virtual void unresolved_vfunc_0();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual SIT_SLEEP_STATE GetSitSleepState() const;   // slot 36 (+0x120)
};

// The actor's virtual slots past TESForm's.  src: PC_PDB_2019 (Actor vtable)
class ActorVirtuals : public Actor
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual void unresolved_vfunc_199();   // slot 199 (+0x638)
    virtual void unresolved_vfunc_200();   // slot 200 (+0x640)
    virtual void unresolved_vfunc_201();   // slot 201 (+0x648)
    virtual void unresolved_vfunc_202();   // slot 202 (+0x650)
    virtual void unresolved_vfunc_203();   // slot 203 (+0x658)
    virtual void unresolved_vfunc_204();   // slot 204 (+0x660)
    virtual void unresolved_vfunc_205();   // slot 205 (+0x668)
    virtual void unresolved_vfunc_206();   // slot 206 (+0x670)
    virtual void unresolved_vfunc_207();   // slot 207 (+0x678)
    virtual void unresolved_vfunc_208();   // slot 208 (+0x680)
    virtual void unresolved_vfunc_209();   // slot 209 (+0x688)
    virtual void unresolved_vfunc_210();   // slot 210 (+0x690)
    virtual void unresolved_vfunc_211();   // slot 211 (+0x698)
    virtual void unresolved_vfunc_212();   // slot 212 (+0x6a0)
    virtual void unresolved_vfunc_213();   // slot 213 (+0x6a8)
    virtual void unresolved_vfunc_214();   // slot 214 (+0x6b0)
    virtual void unresolved_vfunc_215();   // slot 215 (+0x6b8)
    virtual void unresolved_vfunc_216();   // slot 216 (+0x6c0)
    virtual void unresolved_vfunc_217();   // slot 217 (+0x6c8)
    virtual void unresolved_vfunc_218();   // slot 218 (+0x6d0)
    virtual void unresolved_vfunc_219();   // slot 219 (+0x6d8)
    virtual void unresolved_vfunc_220();   // slot 220 (+0x6e0)
    virtual void unresolved_vfunc_221();   // slot 221 (+0x6e8)
    virtual void unresolved_vfunc_222();   // slot 222 (+0x6f0)
    virtual void unresolved_vfunc_223();   // slot 223 (+0x6f8)
    virtual void unresolved_vfunc_224();   // slot 224 (+0x700)
    virtual void unresolved_vfunc_225();   // slot 225 (+0x708)
    virtual void unresolved_vfunc_226();   // slot 226 (+0x710)
    virtual void unresolved_vfunc_227();   // slot 227 (+0x718)
    virtual void unresolved_vfunc_228();   // slot 228 (+0x720)
    virtual void unresolved_vfunc_229();   // slot 229 (+0x728)
    virtual void unresolved_vfunc_230();   // slot 230 (+0x730)
    virtual void unresolved_vfunc_231();   // slot 231 (+0x738)
    virtual void unresolved_vfunc_232();   // slot 232 (+0x740)
    virtual void unresolved_vfunc_233();   // slot 233 (+0x748)
    virtual void unresolved_vfunc_234();   // slot 234 (+0x750)
    virtual void unresolved_vfunc_235();   // slot 235 (+0x758)
    virtual void unresolved_vfunc_236();   // slot 236 (+0x760)
    virtual void unresolved_vfunc_237();   // slot 237 (+0x768)
    virtual void unresolved_vfunc_238();   // slot 238 (+0x770)
    virtual void unresolved_vfunc_239();   // slot 239 (+0x778)
    virtual void unresolved_vfunc_240();   // slot 240 (+0x780)
    virtual void unresolved_vfunc_241();   // slot 241 (+0x788)
    virtual void unresolved_vfunc_242();   // slot 242 (+0x790)
    virtual void unresolved_vfunc_243();   // slot 243 (+0x798)
    virtual void unresolved_vfunc_244();   // slot 244 (+0x7a0)
    virtual void unresolved_vfunc_245();   // slot 245 (+0x7a8)
    virtual void unresolved_vfunc_246();   // slot 246 (+0x7b0)
    virtual void unresolved_vfunc_247();   // slot 247 (+0x7b8)
    virtual void unresolved_vfunc_248();   // slot 248 (+0x7c0)
    virtual void unresolved_vfunc_249();   // slot 249 (+0x7c8)

    SIT_SLEEP_STATE GetSitSleepState() const
    {
        return reinterpret_cast<const ActorStateReader*>(reinterpret_cast<const char*>(this) + 0x128)->GetSitSleepState();
    }
};

bool Actor_IsInSittingSleepingState(Actor* apActor, bool abIncludeSitting);
void Actor_StopInteractingQuick(Actor* apActor, bool abA, bool abB, bool abC);
bool Actor_DidPathingFail(Actor* apActor);
bool TESObjectREFR_HasFreeMarker(TESObjectREFR* apRef, bool abA);
TESForm* TESObjectREFR_GetOwner(const TESObjectREFR* apRef);
void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>* apList, void (*apFunc)(BSSimpleList<TESObjectREFR*>*, void*), void* apArg);

namespace BSRandom
{
unsigned int UnsignedInt(unsigned int auiMax);
}

// src: PC_PDB_2019 (MiddleHighProcessData)
struct MiddleHighProcessData
{
    unsigned char pad_000[0xa8];
    BSSimpleList<TESObjectREFR*> RefListChairBed;   // 0xa8
    unsigned char pad_0b8[0x2ec];
    ObjectRefHandle hCurrentFurniture;   // 0x3a4
};


// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void SetCurrentActionComplete(bool abComplete);
    void AddToProcedureIndexRunning(Actor* apActor, int aiAmount);
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aeState);
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);

private:
    void FindBedChairs(Actor* apActor, bool abSit, TESObjectREFR* apIgnore);
    bool ProcessActivate_High(Actor* apActor, bool abForce);
    void ProcessSleep_High(Actor* apActor);

public:
    MiddleLowProcessData* pMiddleLow;                    // 0x0
    MiddleHighProcessData* pMiddleHigh;  // 0x8
    HighProcessData* pHigh;              // 0x10
    unsigned char pad_018[0xa4];
    ObjectRefHandle hTarget;             // 0xbc
};

void AIProcess_CloseEyes(AIProcess* apProcess, Actor* apActor);

// A handle passed by value through a copy, as the engine's handle type is.
struct RefHandleArg
{
    unsigned int iBits;
    RefHandleArg(const ObjectRefHandle& arHandle) : iBits(arHandle.iBits) {}
    RefHandleArg(const RefHandleArg& arOther) : iBits(arOther.iBits) {}
};

void AIProcess_SetTarget(AIProcess* apProcess, Actor* apActor, RefHandleArg ahRef);

// src: PC_PDB_2019 0x140e5fc50
void AIProcess::ProcessSleep_High(Actor* apActor)
{
    ActorVirtuals* pActor = static_cast<ActorVirtuals*>(apActor);
    NiPointer<TESObjectREFR> spcurrentFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    if (!spcurrentFurniture && pActor->GetSitSleepState() != SIT_SLEEP_STATE_NORMAL)
        Actor_StopInteractingQuick(apActor, true, true, true);
    if (pActor->GetSitSleepState() == SIT_SLEEP_STATE_NORMAL && !spcurrentFurniture &&
        !pMiddleHigh->RefListChairBed.m_pkNext && !pMiddleHigh->RefListChairBed.m_item)
        FindBedChairs(apActor, false, 0);

    if (pActor->GetSitSleepState() != SIT_SLEEP_STATE_IS_SLEEPING) {
        if (Actor_IsInSittingSleepingState(apActor, true)) {
            pActor->unresolved_vfunc_249();
            return;
        }
        if (!spcurrentFurniture) {
            unsigned int uiCount = 0;
            for (BSSimpleList<TESObjectREFR*>* pNode = &pMiddleHigh->RefListChairBed; pNode; pNode = pNode->m_pkNext) {
                if (pNode->m_item)
                    ++uiCount;
            }
            if (uiCount) {
                pMiddleHigh->hCurrentFurniture = GetRefHandle(pMiddleHigh->RefListChairBed.m_item);
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                while (spcurrentFurniture) {
                    if (TESObjectREFR_HasFreeMarker(spcurrentFurniture, false)) {
                        if (spcurrentFurniture && !TESObjectREFR_GetOwner(spcurrentFurniture)) {
                            int iCount = 0;
                            for (BSSimpleList<TESObjectREFR*>* pNode = &pMiddleHigh->RefListChairBed; pNode; pNode = pNode->m_pkNext) {
                                if (pNode->m_item)
                                    ++iCount;
                            }
                            int iIndex = BSRandom::UnsignedInt(0xffffffff) % iCount;
                            if (iIndex >= iCount)
                                iIndex = iCount;
                            BSSimpleList<TESObjectREFR*>* pNode = &pMiddleHigh->RefListChairBed;
                            for (int i = 0; i < iIndex; ++i)
                                pNode = pNode->m_pkNext;
                            pMiddleHigh->hCurrentFurniture = GetRefHandle(pNode->m_item);
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                        }
                        break;
                    }
                    BSSimpleList<TESObjectREFR*>* pList = &pMiddleHigh->RefListChairBed;
                    if (spcurrentFurniture && (pList->m_pkNext || pList->m_item)) {
                        BSSimpleList<TESObjectREFR*>* pNode = pList;
                        BSSimpleList<TESObjectREFR*>* pPrev = pList;
                        do {
                            if (pNode->m_item == spcurrentFurniture)
                                break;
                            pPrev = pNode;
                            pNode = pNode->m_pkNext;
                        } while (pNode);
                        if (pNode) {
                            if (pNode == pList) {
                                BSSimpleList<TESObjectREFR*>* pNext = pList->m_pkNext;
                                if (pNext) {
                                    pList->m_pkNext = pNext->m_pkNext;
                                    pList->m_item = pNext->m_item;
                                    pNext->m_pkNext = 0;
                                    pNext->m_item = 0;
                                    MemoryManager::Instance().Deallocate(pNext, false);
                                } else {
                                    pList->m_item = 0;
                                }
                            } else {
                                pPrev->m_pkNext = pNode->m_pkNext;
                                pNode->m_pkNext = 0;
                                pNode->m_item = 0;
                                MemoryManager::Instance().Deallocate(pNode, false);
                            }
                        }
                    }
                    pMiddleHigh->hCurrentFurniture = GetRefHandle(pMiddleHigh->RefListChairBed.m_item);
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                }
            }
        }
        if (pMiddleHigh->hCurrentFurniture.iBits) {
            if (!hTarget.iBits)
                AIProcess_SetTarget(this, apActor, pMiddleHigh->hCurrentFurniture);
            ProcessActivate_High(apActor, false);
        }
    }

    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    if (pActor->GetSitSleepState() == SIT_SLEEP_STATE_IS_SLEEPING) {
        SetCurrentActionComplete(true);
        MiddleHighProcessData* pData = pMiddleHigh;
        BSSimpleList<TESObjectREFR*>& rList = pData->RefListChairBed;
        while (rList.m_pkNext) {
            BSSimpleList<TESObjectREFR*>* pNext = rList.m_pkNext->m_pkNext;
            rList.m_pkNext->m_pkNext = 0;
            BSSimpleList<TESObjectREFR*>* pNode = rList.m_pkNext;
            if (pNode) {
                BSSimpleList_TESObjectREFR_RemoveAll(pNode, 0, 0);
                MemoryManager::Instance().Deallocate(pNode, false);
            }
            rList.m_pkNext = pNext;
        }
        rList.m_item = 0;
    } else if (!spcurrentFurniture && !pMiddleHigh->RefListChairBed.m_pkNext && !pMiddleHigh->RefListChairBed.m_item) {
        pHigh->fEvaluateAcquireTimer = 20.0f;
        AddToProcedureIndexRunning(apActor, 1);
        return;
    } else if (Actor_DidPathingFail(apActor)) {
        ClearFurniture(*apActor, SIT_SLEEP_STATE_WANT_TO_WAKE);
        SetSitSleepState(apActor, SIT_SLEEP_STATE_NORMAL);
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (pActor->GetSitSleepState() == SIT_SLEEP_STATE_IS_SLEEPING)
        AIProcess_CloseEyes(this, apActor);
}
}   // namespace ns_AIProcess_ProcessSleep_High

// @f4 0x140e60370  game/ai/AIProcess_High.cpp:16630
namespace ns_AIProcess_CleanUpAfterProcessUseWeapon {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(T *object, TBO_InstanceData *data)
      : BGSObjectInstance(object, data) {}
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};
class TESObjectWEAP : public TESForm {
public:
  char formComponents[0x198 - sizeof(TESForm)];
  struct {
    char properties[0x137];
    unsigned char eType;
  } WeaponData;
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecHandleRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor;
struct ActorVTable {
  void *priorMethods[201];
  void (*DrawWeaponMagicHands)(Actor *, bool);
};
class Actor {
public:
  ActorVTable *methods;
  char actorComponents[0x128];
  unsigned movementState : 30;
  unsigned bForceSneak : 1;
  unsigned bHeadTracking : 1;
  BGSEquipIndex
  GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP> &) const;
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  void ClearLookAtTarget();
  void SetLooking(float);
};
class TESPackage;
class TESUseWeaponPackageData {
public:
  void *packageMethods;
  class PackageTarget *pAttackTarget;
  class PackageLocation *pTargetLocation;
  bool bAlwaysHit, bDoNoDamage, bCrouch, bHoldFire, bVolleyFire;
  bool bRepeatFire;
};
class MiddleLowProcessData;
struct MiddleHighProcessData;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecHandleRef();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecHandleRef();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  operator bool() const { return iBits != 0; }
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

struct HighProcessData {
  char processState[0x234];
  RefHandle HeadTrackingTargets[6];
  bool HeadTrackingTargetFlags[6];
  float fHeadTrackTargetTimer;
};
class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  void ClearProcedureHeadTrackTarget(Actor *, bool);
  RefHandle GetCurrentHeadTrackTarget(unsigned index) const;
  BSFaceGenAnimationData *GetFaceAnimationData(Actor &);

private:
  void CleanUpAfterProcessUseWeapon(Actor *apActor);
};
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *);
extern const TESUseWeaponPackageData *TESPackage_GetUseWeaponPackageData(const TESPackage *);
class ActorEquipManager {
public:
  bool UnequipObject(Actor *, const BGSObjectInstance &, unsigned,
                     const BGSEquipSlot *, unsigned, bool, bool, bool, bool,
                     const BGSEquipSlot *);
};
namespace MiddleHighUtil {
void ClearShootingAction(MiddleHighProcessData &, Actor &);
}
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern float fAIHoldDefaultHeadTrackTimer_uValue_str;

extern void SetHeadTrackTargetUtil(HighProcessData &, MiddleHighProcessData &, Actor *,
                          int, TESObjectREFR *, BSFaceGenAnimationData *);
extern void OnNewHeadTrackTarget(HighProcessData &, MiddleHighProcessData &, Actor *,
                          BSFaceGenAnimationData *);
extern bool Actor_IsPathingComplete(const Actor *);

inline RefHandle AIProcess::GetCurrentHeadTrackTarget(unsigned index) const {
  return pHigh ? pHigh->HeadTrackingTargets[index] : BSUntypedPointerHandle_21_5_hNull;
}

inline void ClearHeadTrackTarget_OptionalDefaultHold(
    HighProcessData &high, MiddleHighProcessData &middle, Actor *actor,
    int type, bool defaultHold, BSFaceGenAnimationData *face) {
  NiPointer<TESObjectREFR> target;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::
      GetSmartPointer(high.HeadTrackingTargets[type], target);
  high.HeadTrackingTargets[type] = BSUntypedPointerHandle_21_5_hNull;
  high.HeadTrackingTargetFlags[type] = false;
  if (defaultHold && target)
    SetHeadTrackTargetUtil(high, middle, actor, ::AIProcess::HEAD_TRACK_TYPE_DEFAULT, target, face);
  else
    OnNewHeadTrackTarget(high, middle, actor, face);
}
inline void AIProcess::ClearProcedureHeadTrackTarget(Actor *actor,
                                                     bool defaultHold) {
  if (pHigh) {
    ClearHeadTrackTarget_OptionalDefaultHold(*pHigh, *pMiddleHigh, actor, 5,
                                             defaultHold,
                                             GetFaceAnimationData(*actor));
    if (defaultHold && GetCurrentHeadTrackTarget(0) && pHigh)
      pHigh->fHeadTrackTargetTimer = fAIHoldDefaultHeadTrackTimer_uValue_str;
  }
}

// src: PC_PDB_2019 0x140e60370
void AIProcess::CleanUpAfterProcessUseWeapon(Actor *apActor) {
  bool singleShot = !TESPackage_GetUseWeaponPackageData(AIProcess_GetPackageThatIsRunning_2(this))->bRepeatFire;
  TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(
      apActor
          ->GetCurrentWeapon(
              apActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()))
          .pObject);
  if (singleShot && weapon &&
      (weapon->WeaponData.eType == 10 || weapon->WeaponData.eType == 11)) {
    apActor->methods->DrawWeaponMagicHands(apActor, false);
    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(apActor,
                                 BGSObjectInstanceT<TESObjectWEAP>(weapon, 0),
                                 1, 0, 1, false, false, true, false, 0);
  }
  apActor->ClearLookAtTarget();
  apActor->SetLooking(0.0f);
  apActor->bForceSneak = false;
  MiddleHighUtil::ClearShootingAction(*pMiddleHigh, *apActor);
  ClearProcedureHeadTrackTarget(apActor, true);
  Actor_IsPathingComplete(apActor);
}
}   // namespace ns_AIProcess_CleanUpAfterProcessUseWeapon

// @f4 0x140e611a0  game/ai/AIProcess_High.cpp:4017
namespace ns_MiddleHighUtil_ClearReservation {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool SetMarkerReserved(unsigned int aiMarkerIndex, Actor *apActor, bool abVal, bool abAllowOverwriting);
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSSaveLoadGame {
public:
  char pad00[0x360];
  unsigned int uiFlags;
  bool TestFlag(unsigned int auiBit) const { return (uiFlags >> auiBit) & 1; }
};
extern BGSSaveLoadGame *pSaveLoadGame;

class AIProcess {
public:
  ObjectRefHandle GetTarget();
};

struct MiddleHighProcessData {
  char pad000[0x3a4];
  ObjectRefHandle hOccupiedFurniture;
  ObjectRefHandle hCurrentFurniture;
  char pad3ac[0x46c - 0x3ac];
  int iIdleMarker;
  char pad470[0x478 - 0x470];
  unsigned int uiOccupiedFurnitureMarker;
  unsigned int uiCurrentFurnitureMarker;
};

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(static_cast<const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &>(aHandle), *this);
  }
};

namespace MiddleHighUtil {
void ClearReservation(AIProcess &arProcess, MiddleHighProcessData &arData);
}

// src: PC_PDB_2019 0x140e611a0
void MiddleHighUtil::ClearReservation(AIProcess &arProcess, MiddleHighProcessData &arData) {
  if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData) {
    BSPointerHandleSmartPointer<TESObjectREFR> sptarget(arProcess.GetTarget());
    if (sptarget && arData.iIdleMarker >= 0) {
      sptarget->SetMarkerReserved(arData.iIdleMarker, 0, false, true);
      arData.iIdleMarker = -1;
    }
    NiPointer<TESObjectREFR> spcurrentFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arData.hOccupiedFurniture, spcurrentFurniture);
    if (spcurrentFurniture && !pSaveLoadGame->TestFlag(1))
      spcurrentFurniture->SetMarkerReserved(arData.uiOccupiedFurnitureMarker, 0, false, false);
    NiPointer<TESObjectREFR> spoccupiedFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arData.hCurrentFurniture, spoccupiedFurniture);
    if (spoccupiedFurniture && !pSaveLoadGame->TestFlag(1))
      spoccupiedFurniture->SetMarkerReserved(arData.uiCurrentFurnitureMarker, 0, false, true);
  }
}
}   // namespace ns_MiddleHighUtil_ClearReservation

// @f4 0x140e61890  game/ai/AIProcess_High.cpp:421


struct LoadGame_AvoidArea_Scratch;
void PathingStreamLoadGame_ctor(LoadGame_AvoidArea_Scratch* scratch);
void PathingStreamLoadGame_dtor(LoadGame_AvoidArea_Scratch* scratch);

struct LoadGame_AvoidArea_Scratch {
    LoadGame_AvoidArea_Scratch()
    {
        PathingStreamLoadGame_ctor(this);
    }

    ~LoadGame_AvoidArea_Scratch()
    {
        PathingStreamLoadGame_dtor(this);
    }

    char unknown0[0x10];
};

struct LoadGame_AvoidArea_Stream;

struct LoadGame_AvoidArea_Object {
    char unknown0[0x24];
    uint32_t value;
    TESObjectREFR* reference;

    void LoadGame_AvoidArea(LoadGame_AvoidArea_Stream* stream);
};

void BSPathingAvoidNode_Read(LoadGame_AvoidArea_Object* object, LoadGame_AvoidArea_Scratch* scratch);
void BGSLoadGameBuffer_LoadDataEndian(LoadGame_AvoidArea_Stream* stream, void* destination, uint32_t size, uint32_t count);
void BGSLoadGameBuffer_LoadFormID(LoadGame_AvoidArea_Stream* stream, uint32_t* result);
TESForm* TESForm_GetFormByNumericID(uint32_t id);

// Loads the object's value and the form id of its reference from the stream.
void LoadGame_AvoidArea_Object::LoadGame_AvoidArea(LoadGame_AvoidArea_Stream* stream)
{
    LoadGame_AvoidArea_Scratch scratch;
    BSPathingAvoidNode_Read(this, &scratch);
    BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(stream, &id);
    reference = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(id));
}

// @f4 0x140e619c0  game/ai/AIProcess_High.cpp:445
namespace ns_SaveGame_DetectionEvent {
// src: PDB 1.10.155 (the function's name, in the comment above it, and its parameter names)
// src: PDB 1.10.155 (class and member names, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};


// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overloads used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for int 0x140025db0, NiPoint3 0x140007c30; SaveSimpleData<int> 0x14001e240,
// SaveSimpleData<NiPoint3> 0x140007870; SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aiUnusuedMetaDataArg);
    }
    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(NiPoint3), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x4)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (members; the size, 0x18)
struct DetectionEvent
{
    int iActionValue;
    NiPoint3 Location;
    AITimeStamp fTimeStamp;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
};

void SaveGame_DetectionEvent(const DetectionEvent& arEvt, BGSSaveFormBuffer* apSaveGameBuffer);

// `anonymous namespace'::SaveGame_DetectionEvent (src: PDB 1.10.155), a function of its file's anonymous namespace: its
// decorated name is unique to that file, so it keeps its placeholder name here (ruling 27.1).
// Saves a detection event: its action value, where it happened, when, and the reference its handle names (none when
// the handle is stale). The metadata argument is unused by these writes and the game's code shows no value for it:
// written 0.
void SaveGame_DetectionEvent(const DetectionEvent& arEvt, BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&arEvt.iActionValue, sizeof(arEvt.iActionValue), 0);
    apSaveGameBuffer->SaveData(&arEvt.Location, sizeof(arEvt.Location), 0);
    arEvt.fTimeStamp.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(arEvt.hRef, 0);
}
}   // namespace ns_SaveGame_DetectionEvent

// @f4 0x140e62ae0  game/ai/AIProcess_High.cpp:1263
namespace ns_UpdateEyeTrackingTarget {
extern uint32_t EyeTrackingService_uiInvalidEyeHandleC;

class NiRefObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* p) : object(p) { if (object) _InterlockedIncrement(&object->refCount); }
    ~NiPointer() { T* p = object; if (p && _InterlockedDecrement(&p->refCount) == 0) p->DeleteThis(); }
    T* object;
};

struct Owner
{
    char pad[0x26c];
    uint32_t id;    // 0x26c
};

void SetupEyeTrackingTarget(Owner* self, void* a, NiRefObject* b);
// Out-parameter filled by the lookup; the handle is passed in and may be replaced.
struct Lookup
{
    Lookup(NiRefObject* r) : ref(r) {}
    NiPointer<NiRefObject> ref;   // 0x00
    uint32_t flags;                           // 0x08
};

void EyeTrackingService_ChangeEyeTarget(uint32_t id, Lookup* result);

void UpdateEyeTrackingTarget(Owner* arData, void* apActor, NiRefObject* apTarget)
{
    if (arData->id == EyeTrackingService_uiInvalidEyeHandleC)
    {
        SetupEyeTrackingTarget(arData, apActor, apTarget);
    }
    else
    {
        Lookup result(apTarget);
        EyeTrackingService_ChangeEyeTarget(arData->id, &result);
    }
}
}   // namespace ns_UpdateEyeTrackingTarget

// @f4 0x140e62b60  game/ai/AIProcess_High.cpp:1277
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_OnNewHeadTrackTarget {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  unsigned short formInfo;
  unsigned char formType;
  char formState[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  const NiPoint3 &GetLookingAtLocation(NiPoint3 &result) const {
    struct ReferenceVtable {
      void *beforeGetLookingAtLocation[123];
      NiPoint3 *(*getLookingAtLocation)(const TESObjectREFR *, NiPoint3 *);
    };
    const ReferenceVtable *methods =
        *reinterpret_cast<const ReferenceVtable *const *>(this);
    return *methods->getLookingAtLocation(this, &result);
  }
  char referenceState[160];
  NiPoint3 location;
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
  unsigned Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - 0xe0];
  unsigned stateFlags;
  bool TestFlag(unsigned bit) const { return ((stateFlags >> bit) & 1) != 0; }
  bool IsThirdPerson() {
    typedef bool (*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[142](this);
  }
  NiAVObject *Get3D() {
    typedef NiAVObject *(*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[140](this);
  }
  NiAVObject *GetPlayer3D() {
    typedef NiAVObject *(*Query)(Actor *);
    return (*reinterpret_cast<Query **>(this))[178](this);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p = 0) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  void Set(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->Release();
    }
  }
  NiPointer(const NiPointer &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class BGSHeadPart {
public:
  char headPartData[0x170];
  BSFixedString partName;
};
class NiCamera : public NiAVObject {};
class TESNPC;
struct MiddleHighProcessData;
struct HighProcessData {
  char processData[0x234];
  RefHandle HeadTrackingTargets[6];
  bool HeadTrackingTargetFlags[6];
  float fHeadTrackTargetTimer;
  NiPoint3 HeadTrackTargetOffset;
  float fHeadTrackHoldOffsetHoldTimer, fHeadTrackTargetOffsetTimer;
  unsigned uiEyeTrackHandle;
  RefHandle hLastTarget;
  char movementData[0x589 - 0x274];
  bool bForceRotate;
};
class MiddleLowProcessData;
class AIProcess {
public:
  MiddleLowProcessData* pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  void ClearAllHeadTrackTargets(Actor *apForActor);
};
extern float fAIHeadTrackDialogueStayInOffsetMin_uValue_str;
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern Actor *TESObjectREFR_pPlayerRefr, *pPlayer_2;
struct CameraTarget {
  char camera[0x14];
  RefHandle target;
};
extern CameraTarget *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern unsigned EyeTrackingService_uiInvalidEyeHandleC;
extern NiPoint3 NiPoint3_ZERO;
extern class BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *self,
                                                   class Actor &arActor);
extern class NiCamera *Main_WorldRootCamera();
extern class TESNPC *Actor_GetNPC(Actor const *self);
extern class BGSHeadPart *TESNPC_GetHeadPart_2(TESNPC *self, int aeType);
extern class NiAVObject *BSUtilities_GetObjectByName(class NiAVObject *apScene,
                                       class BSFixedString const &aName,
                                       bool bTestScenegraph, bool abDefer);
extern void SetupEyeTrackingTarget(struct HighProcessData &arData,
                          class Actor const *apActor,
                          class NiAVObject *apTarget,
                          class BSFaceGenAnimationData *apFaceAnimData);
extern void EyeTrackingService_ChangeEyeTarget(unsigned int auiHandle, void *aspTarget);
extern void PendingHeadTrackQueue_AddPending(float afTime, class Actor *apActor,
                          struct MiddleHighProcessData *apData,
                          class NiPoint3 const &arTargetLocation);

inline void UpdateEyeTrackingTarget(HighProcessData &data, Actor *actor,
                                    NiAVObject *node,
                                    BSFaceGenAnimationData *face) {
  if (data.uiEyeTrackHandle == EyeTrackingService_uiInvalidEyeHandleC)
    SetupEyeTrackingTarget(data, actor, node, face);
  else {
    NiPointer<NiAVObject> target(node);
    EyeTrackingService_ChangeEyeTarget(data.uiEyeTrackHandle, &target);
  }
}

inline void FindActorEyeObject(Actor *actor, NiPointer<NiAVObject> &eye) {
  NiAVObject *object = 0;
  if (actor) {
    BGSHeadPart *part = TESNPC_GetHeadPart_2(Actor_GetNPC(actor), ::BGSHeadPart::HeadPartEyes);
    if (part) {
      NiAVObject *root = actor == pPlayer_2 ? pPlayer_2->GetPlayer3D()
                                                : actor->Get3D();
      object = BSUtilities_GetObjectByName(root, part->partName, true, true);
    }
  }
  eye.Set(object);
}

namespace {
// src: PC_PDB_2019 0x140e62b60
void OnNewHeadTrackTarget(HighProcessData &data,
                                 MiddleHighProcessData &arMHData,
                                 Actor *apActor,
                                 BSFaceGenAnimationData *apFaceAnimData) {
  RefHandle target = BSUntypedPointerHandle_21_5_hNull;
  for (int i = 5; i >= 0 && target.value == BSUntypedPointerHandle_21_5_hNull.value; --i) {
    if (data.HeadTrackingTargetFlags[i])
      target = data.HeadTrackingTargets[i];
  }
  if (apActor == TESObjectREFR_pPlayerRefr && !pPlayer_2->IsThirdPerson() &&
      target.value != BSTSingletonSDMBase_pinstanceS_MenuTopicManager->target.value)
    target = BSUntypedPointerHandle_21_5_hNull;
  if (data.hLastTarget.value == target.value)
    return;
  data.bForceRotate = false;
  data.hLastTarget = target;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(target,
                                                                  spref);
  NiPointer<NiAVObject> eye;
  if (spref.ptr) {
    NiPoint3 position;
    data.HeadTrackTargetOffset = spref.ptr->GetLookingAtLocation(position);
    Actor *actor =
        spref.ptr->formType == 65 ? static_cast<Actor *>(spref.ptr) : 0;
    if (actor == pPlayer_2 && !pPlayer_2->IsThirdPerson())
      eye.Set(Main_WorldRootCamera());
    else
      FindActorEyeObject(actor, eye);
  }
  data.fHeadTrackTargetOffsetTimer = 0;
  data.fHeadTrackHoldOffsetHoldTimer = fAIHeadTrackDialogueStayInOffsetMin_uValue_str;
  if (apActor->TestFlag(31))
    UpdateEyeTrackingTarget(data, apActor, eye.ptr, apFaceAnimData);
  else
    UpdateEyeTrackingTarget(data, apActor, 0, apFaceAnimData);
  PendingHeadTrackQueue_AddPending(0.4f, apActor, &arMHData, NiPoint3_ZERO);
}
}
}   // namespace ns_OnNewHeadTrackTarget
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140e63060  game/ai/AIProcess_High.cpp:1367
namespace ns_UpdateHeadTrackTargets {
class NiRefObject
{
public:
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;
};

struct Object
{
    char pad[0x10];
    uint32_t flags;
    char pad2[0x20 - 0x14];
    NiRefObject inner;     // 0x20
    bool IsDeleted() const { return (flags >> 5) & 1; }
};

struct TargetPtr
{
    Object* sp;
    TargetPtr() : sp(0) {}
    ~TargetPtr()
    {
        if (sp)
        {
            NiRefObject* r = &sp->inner;
            if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0)
                r->Destroy();
        }
    }
};

struct HighProcessData
{
    char pad[0x234];
    uint32_t HeadTrackingTargets[6];
    bool HeadTrackingTargetFlags[6];
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, TargetPtr* out);
void OnNewHeadTrackTarget(HighProcessData* data, void* mhData, void* actor, void* faceAnim);

void UpdateHeadTrackTargets(HighProcessData* arData, void* arMHData, void* apForActor, void* apFaceAnimData)
{
    bool changed = false;
    for (int i = 5; i >= 0; --i)
    {
        TargetPtr sptarg;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&arData->HeadTrackingTargets[i], &sptarg);
        if (arData->HeadTrackingTargetFlags[i])
        {
            if (!sptarg.sp || sptarg.sp->IsDeleted())
            {
                arData->HeadTrackingTargetFlags[i] = false;
                changed = true;
                arData->HeadTrackingTargets[i] = 0;
            }
        }
    }
    if (changed)
        OnNewHeadTrackTarget(arData, arMHData, apForActor, apFaceAnimData);
}
}   // namespace ns_UpdateHeadTrackTargets

// @f4 0x140e63820  game/ai/AIProcess_High.cpp:3016
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_LoadInitialSubgraphsHelper {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140e63820 (function name, parameters and local)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names, bases, virtual
// slots and layouts of the stand-in types; untouched ranges are gaps named by their offset)

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
class BGSInventoryList;

// src: PDB 1.10.155 (enumeration)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the conversion,
// operator->, operator* and getPtr, Acquire and Release with their parameters)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject)
    {
        Acquire(apObject);
    }
    ~NiPointer()
    {
        Release(m_pObject);
    }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template BSPointerHandle: base, the copy constructor and the constructor from the
// untyped handle)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
    BSPointerHandle(const THandle& arOther) : THandle(arOther) {}
    bool IsBitwiseNull() const { return this->iBits == 0; }
    unsigned int QIndex() const { return this->iBits & 0x1fffff; }
    unsigned int QAge() const { return this->iBits & 0x3e00000; }
};

// BSUntypedPointerHandle<21, 5>::hNull (src: PDB 1.10.155), the null handle: a class-template static the
// shared map does not name, read through its placeholder
class TESObjectREFR;
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

struct HandleEntry
{
    bool IsInUse() const { return pObject != 0; }

    unsigned int unknown000 : 21;
    unsigned int uiAge : 5;    // 0x0 bits 21..25
    unsigned int bValid : 1;   // bit 26
    unsigned int unknown027 : 5;
    unsigned int unknown004;    // 0x4
    BSHandleRefObject* pObject; // 0x8
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle entries

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            T* pObject = rEntry.IsInUse() ? static_cast<T*>(rEntry.pObject) : 0;
            aSmartPointerOut = pObject;
            if (!rEntry.bValid || (rEntry.uiAge << 21) != uiAge || aSmartPointerOut->QHandleEntryIndex() != uiIndex)
                aSmartPointerOut = 0;
        }
        else
        {
            aSmartPointerOut = 0;
        }
        return aSmartPointerOut.getPtr() != 0;
    }
};


// src: PDB 1.10.155 (bases, the members and the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    unsigned char unknown10c[0x4];
};








// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (base, the destructor, operator[] and its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const;
};

// src: PDB 1.10.155 (base, the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members at their offsets; the size, 0x4c0)
struct MiddleHighProcessData
{
    unsigned char unknown000[0x2b8];
    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> SubGraphHandleA; // 0x2b8
    BSTSmallArray<SubgraphIdentifier, 2> CurrentDefaultSubGraphID; // 0x2d0
    unsigned char unknown2f0[0x20]; // 0x2f0..0x310
    BSTSmallArray<SubgraphIdentifier, 2> CurrentWeaponSubGraphID; // 0x310
    unsigned char unknown330[0x3a8 - 0x330]; // 0x330..0x3a8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture; // 0x3a8
    unsigned char unknown3ac[0x408 - 0x3ac]; // 0x3ac..0x408
    NiPoint3 LookAtLocation; // 0x408
    unsigned char unknown414[0x4aa - 0x414]; // 0x414..0x4aa
    bool bLookAt; // 0x4aa
    unsigned char unknown4ab[0x4c0 - 0x4ab]; // 0x4ab..0x4c0
};

// src: PDB 1.10.155 (class, nested enumeration Role with its enumerators)
class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role
    {
        SGR_MT = 0,
        SGR_WEAPON = 1,
        SGR_FURNITURE = 2,
        SGR_IDLE = 3,
        SGR_PIPBOY = 4,
        SGR_COUNT = 5
    };
};


extern BGSSaveLoadGame* pSaveLoadGame;

namespace BGSAnimationSystemUtils
{
    // src: PDB 1.10.155 (RequestAnimationSubGraph and its parameters)
    bool RequestAnimationSubGraph(const Actor& arActorC, const BSAnimationGraphManager& arAnimationGraphManager,
                                  const BGSAnimationSubGraphDataSingleton::Role& areRole, const IKeywordFormBase& arTarget,
                                  const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA);
}

namespace
{
    // src: PC_PDB_2019 0x140e636c0, 0x140e63520 (RequestDefaultSubGraph, RequestWeaponSubGraph)
    // src: PDB 1.10.155 (their parameters)
    bool RequestDefaultSubGraph(const Actor& arActorC, const BSAnimationGraphManager& arAnimationGraphManagerC,
                                const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandle,
                                BSTSmallArray<SubgraphIdentifier, 2>& arSubGraphID);
    bool RequestWeaponSubGraph(const Actor& arActorC, const BSAnimationGraphManager& arAnimationGraphManagerC,
                               const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandle,
                               BSTSmallArray<SubgraphIdentifier, 2>& arSubGraphID);

    // src: PC_PDB_2019 0x140e63820
    bool LoadInitialSubgraphsHelper(const Actor& arActorC, const BSAnimationGraphManager& arAnimationGraphManagerC,
                                    const IO_TASK_PRIORITY& arePriorityC, MiddleHighProcessData& arMiddleHigh)
    {
        const bool bDefaultSubGraphRequested = RequestDefaultSubGraph(arActorC, arAnimationGraphManagerC, arePriorityC,
                                                                      arMiddleHigh.SubGraphHandleA[0], arMiddleHigh.CurrentDefaultSubGraphID); // Q14: whether the default subgraph was requested, kept for the bytes (the PDB lists no such local); with the two const results folded into one bitwise expression it is 323 B against 351 B
        const bool bWeaponSubGraphRequested = RequestWeaponSubGraph(arActorC, arAnimationGraphManagerC, arePriorityC,
                                                                    arMiddleHigh.SubGraphHandleA[2], arMiddleHigh.CurrentWeaponSubGraphID); // Q14: whether the weapon subgraph was requested, kept for the bytes (the PDB lists no such local); folded together with the default one it is 323 B against 351 B
        bool bSubgraphsRequested = bWeaponSubGraphRequested || bDefaultSubGraphRequested; // Q14: whether either subgraph was requested, kept for the bytes (the PDB lists no such local); with the flag removed and the return written directly it is 352 B against 351 B

        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhOccupiedFurniture =
            ((arActorC.eModelState != 1 || (pSaveLoadGame && (((pSaveLoadGame->iGlobalFlags >> 1) & 1) ? true : false))) && arActorC.nInteractingState != 0)
                ? arMiddleHigh.hOccupiedFurniture
                : BSUntypedPointerHandle_21_5_hNull;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture = rhOccupiedFurniture; // Q14: copy of the chosen furniture handle, kept for the bytes (the PDB lists no such local); without the reference and copy, the wrapper construction is 333 B and the direct lookup call 332 B, neither matches
        NiPointer<TESObjectREFR> spoccupiedFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hOccupiedFurniture, spoccupiedFurniture);

        if ((spoccupiedFurniture && BGSAnimationSystemUtils::RequestAnimationSubGraph(arActorC, arAnimationGraphManagerC,
                                                                                      BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, *spoccupiedFurniture,
                                                                                      arePriorityC, arMiddleHigh.SubGraphHandleA[5])) || bSubgraphsRequested)
            bSubgraphsRequested = true;

        return bSubgraphsRequested;
    }
}
}   // namespace ns_LoadInitialSubgraphsHelper
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140e657f0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_AIProcess_High_lambda_6e130bc2_operator_call {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure {
    void* pOwner;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& ahRef, TESObjectREFR*& aspOut);
int AIProcess_High_lambda_ce48759b_operator_call(void* apOwner, TESObjectREFR* apRef);

int AIProcess_High_lambda_6e130bc2_operator_call(Closure* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, raw);
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return AIProcess_High_lambda_ce48759b_operator_call(apThis->pOwner, spref.m_pObject);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_High_lambda_6e130bc2_operator_call

// @f4 0x140e66180  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_ActorKnowledge {
// ForEachResult, IteratorAt and the handle check below are reasoned names (ConditionalRemove, Remove, RemoveAt,
// RemoveFast, DestructItems, begin, end and ClearDetectionState are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Reference count at +0x08; slot 1 of the vtable frees the object when the count reaches zero.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// One slot of the handle manager's table (bit 26 = in use, bits 21-25 = age). Field names are guesses.
struct HandleEntry
{
    uint32_t uiBits;
    NiRefObject* pObject;   // the upper bits of its reference count hold its handle index
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // handle manager entries

// The handle manager's inline check that a handle still names a live object (name is a guess).
static inline bool IsHandleValid(const uint32_t& auiHandle)
{
    const uint32_t uiIndex = auiHandle & 0x1fffff;
    const HandleEntry& kEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    if ((kEntry.uiBits & (1 << 26)) == 0 || ((auiHandle ^ kEntry.uiBits) & 0x3e00000) != 0)
        return false;
    return (static_cast<uint32_t>(kEntry.pObject->refCount) >> 11) == uiIndex;
}


// The object ActorKnowledge+0x28 points to (ClearDetectionState releases it). Names are guesses.
class DetectionState : public NiRefObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    AITimeStamp kTimeStamp;   // compared with the current time; name is a guess
};

// Only the members this function uses; field names are guesses.
class ActorKnowledge : public NiRefObject
{
public:
    void ClearDetectionState();

    uint32_t uiUnknown10;               // meaning unknown
    uint32_t hTarget;                   // a handle, checked for validity; name is a guess
    uint64_t uiUnknown18;               // meaning unknown
    uint64_t uiUnknown20;               // meaning unknown
    NiPointer<DetectionState> spDetectionState;   // ClearDetectionState releases and clears it
};

extern float AITimer_fTimer;   // current time (guess)
extern float fDetectionStateExpireTime_uValue_str;   // time-out (guess)

// The engine's array template. Its iterator (BSTArrayIterator in the symbols) has a copy constructor (the game's
// out-of-line BSTArray functions take it by reference) and a destructor.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(const iterator& aRhs) : pEntry(aRhs.pEntry) {}
        ~iterator() {}
        // Guess: the assignment operator is assumed to test for self-assignment.
        iterator& operator=(const iterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { if (size == 0) return iterator(0); return iterator(GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

private:
    // Matches the game's out-of-line DestructItems (0x140e6c410).
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }
public:
    // Destroys the entries and fills their place with the last ones (the game's copy is at 0x140e6da70).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

typedef BSTTuple<uint32_t, NiPointer<ActorKnowledge> > KnowledgeEntry;

// Stands in for the caller's lambda (its type has no source name, its name here is a guess): it removes the entries
// whose handle is no longer valid, and clears the detection state of the others when it has timed out.
struct RemoveInvalidKnowledge
{
    BSContainer::ForEachResult operator()(KnowledgeEntry& arEntry, bool& abRemove) const
    {
        ActorKnowledge* pKnowledge = arEntry.second;
        if (!IsHandleValid(pKnowledge->hTarget))
        {
            abRemove = true;
            return BSContainer::Continue;
        }
        NiPointer<DetectionState> spState(pKnowledge->spDetectionState);
        if (spState)
        {
            AITimeStamp kStamp = spState->kTimeStamp;
            if (AITimer_fTimer - kStamp.fTimeStamp > fDetectionStateExpireTime_uValue_str)
                pKnowledge->ClearDetectionState();
        }
        abRemove = false;
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140e66180
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(*curr, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<KnowledgeEntry, BSTArrayHeapAllocator>::ConditionalRemove<RemoveInvalidKnowledge>(const RemoveInvalidKnowledge& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_ActorKnowledge

// @f4 0x140e679c0  bsanimation/AnimationClipDataSingleton.h:304
namespace ns_ClipGeneratorData_ForEachEvent_lambda_2b9d4475 {


class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    long refCount;  // 08
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }

    T* ptr;  // 00
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& a_eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool a_state);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_manager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_manager) const
    {
        return GetAnimationGraphManagerImpl(a_manager);
    }
};




struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

class TESObjectREFR :
    public TESForm,                                      // 00
    public BSHandleRefObject,                            // 20
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,   // 30
    public BSTEventSink<BSAnimationGraphEvent>,          // 38
    public BSTEventSink<BGSInventoryListEvent::Event>,   // 40
    public IAnimationGraphManagerHolder                  // 48
{
};

namespace BGSAnimationSystemUtils
{
    bool NotifySinksAnimEvent(const BSTSmartPointer<BSAnimationGraphManager>& a_manager, const char* a_eventName,
                              const char* a_argument, const TESObjectREFR* a_ref);
}

extern BSFixedString FixedStrings_strAnimObjLoad;
extern BSFixedString FixedStrings_strAnimObjDraw;

// src: reasoned name
struct UnkAnimEventEntry
{
    BSFixedString name;  // 00
    uint64_t unk08;      // 08
};

// src: reasoned name
struct UnkAnimEventList
{
    void ClipGeneratorData_ForEachEvent_lambda_2b9d4475(TESObjectREFR* const& a_ref) const;

    uint64_t unk00;                 // 00
    uint64_t unk08;                 // 08
    uint8_t count;                  // 10
    UnkAnimEventEntry entries[8];   // 18
};

void UnkAnimEventList::ClipGeneratorData_ForEachEvent_lambda_2b9d4475(TESObjectREFR* const& arfunctor) const
{
    for (uint32_t i = 0; i < count; ++i) {
        const char* dot = strchr(entries[i].name.QString(), '.');
        if (dot) {
            const char* prefix = FixedStrings_strAnimObjLoad.QString();
            const char* name = entries[i].name.QString();
            if (_strnicmp(name, prefix, FixedStrings_strAnimObjLoad.QLength()) == 0) {
                BSTSmartPointer<BSAnimationGraphManager> manager;
                if (arfunctor->GetAnimationGraphManager(manager)) {
                    BGSAnimationSystemUtils::NotifySinksAnimEvent(manager, FixedStrings_strAnimObjLoad.QString(), dot + 1, arfunctor);
                    BGSAnimationSystemUtils::NotifySinksAnimEvent(manager, FixedStrings_strAnimObjDraw.QString(), dot + 1, arfunctor);
                }
            }
        }
    }
}
}   // namespace ns_ClipGeneratorData_ForEachEvent_lambda_2b9d4475

// @f4 0x140e67b40  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6e130bc2 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// Name is a guess: the inner lambda's closure type; AIProcess_High_lambda_ce48759b_operator_call is its operator().
class ReferenceVisitor;
BSContainer::ForEachResult AIProcess_High_lambda_ce48759b_operator_call(const ReferenceVisitor&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_6e130bc24e6aea991ada89f3ca2195c7>.
struct VisitReferenceHandle
{
    const ReferenceVisitor& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? AIProcess_High_lambda_ce48759b_operator_call(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x140e67b40
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const VisitReferenceHandle&) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6e130bc2

// @f4 0x140e6ad20  game/ai/AIProcess_High.cpp:6862
namespace ns_FindActorsToRespondCrimeAlarmVisitor_operator_call {
class Actor;
class TESObjectCELL;
class TESWorldSpace;
class TESPackage;
class CombatGroup;

extern int iCrimeAlarmRecDistance_uValue_str;   // the radius around the criminal, in units
extern int iCrimeAlarmLowRecDistance_uValue_str;   // the radius around a door, in units
extern float real_3f800000;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;   // Calendar::pinstanceS

// src: reasoned (only the flag byte this function reads)
struct GlobalState
{
    char pad[0xdff];
    unsigned char flags;
};
extern GlobalState* pPlayer_2;



template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iBits(ahHandle.iBits) {}

    unsigned int iBits;   // 0x0
};


// One slot of the global reference handle table (names are reasoned).
struct HandleEntry
{
    unsigned int uiBits;         // 0x0 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // 0x8
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of HandleManager

enum
{
    HANDLE_INDEX_MASK = (1u << 21) - 1,
    HANDLE_AGE_MASK = ((1u << 5) - 1) << 21,
    HANDLE_IN_USE_BIT = 1u << 26
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy per type.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & HANDLE_INDEX_MASK;
            unsigned int uiAge = uiHandle & HANDLE_AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & HANDLE_IN_USE_BIT) || (rEntry.uiBits & HANDLE_AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class ActorState
{
public:
    virtual void UnknownVirtual00(), UnknownVirtual01(), UnknownVirtual02(), UnknownVirtual03(), UnknownVirtual04(),
        UnknownVirtual05(), UnknownVirtual06(), UnknownVirtual07(), UnknownVirtual08(), UnknownVirtual09(),
        UnknownVirtual10(), UnknownVirtual11(), UnknownVirtual12(), UnknownVirtual13(), UnknownVirtual14(),
        UnknownVirtual15(), UnknownVirtual16(), UnknownVirtual17(), UnknownVirtual18(), UnknownVirtual19(),
        UnknownVirtual20(), UnknownVirtual21(), UnknownVirtual22(), UnknownVirtual23(), UnknownVirtual24(),
        UnknownVirtual25(), UnknownVirtual26(), UnknownVirtual27(), UnknownVirtual28(), UnknownVirtual29(),
        UnknownVirtual30(), UnknownVirtual31(), UnknownVirtual32(), UnknownVirtual33(), UnknownVirtual34(),
        UnknownVirtual35();
    virtual int DoGetSitSleepState() const;   // slot 36

    int GetSitSleepState() const { return DoGetSitSleepState(); }
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char pad00[0x40];
    unsigned char cCellFlags;   // 0x40
};

class TESForm
{
public:
    virtual void UnknownVirtual000();

    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
    bool IsDisabled() const { return (iFormFlags & 0x800) != 0; }

    char pad08[0x8];
    unsigned int iFormFlags;   // 0x10
    char pad14[0xc];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnknownVirtual001(), UnknownVirtual002(), UnknownVirtual003(),
        UnknownVirtual004(), UnknownVirtual005(), UnknownVirtual006(), UnknownVirtual007(), UnknownVirtual008(),
        UnknownVirtual009(), UnknownVirtual010(), UnknownVirtual011(), UnknownVirtual012(), UnknownVirtual013(),
        UnknownVirtual014(), UnknownVirtual015(), UnknownVirtual016(), UnknownVirtual017(), UnknownVirtual018(),
        UnknownVirtual019(), UnknownVirtual020(), UnknownVirtual021(), UnknownVirtual022(), UnknownVirtual023(),
        UnknownVirtual024(), UnknownVirtual025(), UnknownVirtual026(), UnknownVirtual027(), UnknownVirtual028(),
        UnknownVirtual029(), UnknownVirtual030(), UnknownVirtual031(), UnknownVirtual032(), UnknownVirtual033(),
        UnknownVirtual034(), UnknownVirtual035(), UnknownVirtual036(), UnknownVirtual037(), UnknownVirtual038(),
        UnknownVirtual039(), UnknownVirtual040(), UnknownVirtual041(), UnknownVirtual042(), UnknownVirtual043(),
        UnknownVirtual044(), UnknownVirtual045(), UnknownVirtual046(), UnknownVirtual047(), UnknownVirtual048(),
        UnknownVirtual049(), UnknownVirtual050(), UnknownVirtual051(), UnknownVirtual052(), UnknownVirtual053(),
        UnknownVirtual054(), UnknownVirtual055(), UnknownVirtual056(), UnknownVirtual057(), UnknownVirtual058(),
        UnknownVirtual059(), UnknownVirtual060(), UnknownVirtual061(), UnknownVirtual062(), UnknownVirtual063(),
        UnknownVirtual064(), UnknownVirtual065(), UnknownVirtual066(), UnknownVirtual067(), UnknownVirtual068(),
        UnknownVirtual069(), UnknownVirtual070(), UnknownVirtual071(), UnknownVirtual072(), UnknownVirtual073(),
        UnknownVirtual074(), UnknownVirtual075(), UnknownVirtual076(), UnknownVirtual077(), UnknownVirtual078(),
        UnknownVirtual079(), UnknownVirtual080(), UnknownVirtual081(), UnknownVirtual082(), UnknownVirtual083(),
        UnknownVirtual084(), UnknownVirtual085(), UnknownVirtual086(), UnknownVirtual087(), UnknownVirtual088(),
        UnknownVirtual089(), UnknownVirtual090(), UnknownVirtual091(), UnknownVirtual092(), UnknownVirtual093(),
        UnknownVirtual094(), UnknownVirtual095(), UnknownVirtual096(), UnknownVirtual097(), UnknownVirtual098(),
        UnknownVirtual099(), UnknownVirtual100(), UnknownVirtual101(), UnknownVirtual102(), UnknownVirtual103(),
        UnknownVirtual104(), UnknownVirtual105(), UnknownVirtual106(), UnknownVirtual107(), UnknownVirtual108(),
        UnknownVirtual109(), UnknownVirtual110(), UnknownVirtual111(), UnknownVirtual112(), UnknownVirtual113(),
        UnknownVirtual114(), UnknownVirtual115(), UnknownVirtual116(), UnknownVirtual117(), UnknownVirtual118(),
        UnknownVirtual119(), UnknownVirtual120(), UnknownVirtual121(), UnknownVirtual122(), UnknownVirtual123(),
        UnknownVirtual124(), UnknownVirtual125(), UnknownVirtual126(), UnknownVirtual127(), UnknownVirtual128(),
        UnknownVirtual129(), UnknownVirtual130(), UnknownVirtual131(), UnknownVirtual132(), UnknownVirtual133(),
        UnknownVirtual134(), UnknownVirtual135(), UnknownVirtual136(), UnknownVirtual137(), UnknownVirtual138(),
        UnknownVirtual139(), UnknownVirtual140(), UnknownVirtual141(), UnknownVirtual142(), UnknownVirtual143(),
        UnknownVirtual144(), UnknownVirtual145(), UnknownVirtual146(), UnknownVirtual147(), UnknownVirtual148(),
        UnknownVirtual149(), UnknownVirtual150(), UnknownVirtual151(), UnknownVirtual152(), UnknownVirtual153(),
        UnknownVirtual154(), UnknownVirtual155(), UnknownVirtual156(), UnknownVirtual157(), UnknownVirtual158(),
        UnknownVirtual159(), UnknownVirtual160(), UnknownVirtual161(), UnknownVirtual162(), UnknownVirtual163(),
        UnknownVirtual164(), UnknownVirtual165(), UnknownVirtual166(), UnknownVirtual167(), UnknownVirtual168(),
        UnknownVirtual169(), UnknownVirtual170(), UnknownVirtual171(), UnknownVirtual172(), UnknownVirtual173(),
        UnknownVirtual174(), UnknownVirtual175(), UnknownVirtual176(), UnknownVirtual177(), UnknownVirtual178(),
        UnknownVirtual179(), UnknownVirtual180(), UnknownVirtual181(), UnknownVirtual182(), UnknownVirtual183(),
        UnknownVirtual184(), UnknownVirtual185(), UnknownVirtual186(), UnknownVirtual187(), UnknownVirtual188(),
        UnknownVirtual189(), UnknownVirtual190(), UnknownVirtual191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192

    DoorTeleportData* GetTeleport() const;
    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreDisabled, bool abIgnoreZ,
                                     bool abUseEditorLocation) const;

    char pad30[0x88];
    TESObjectCELL* pParentCell;         // 0xb8
};

enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = 0   // src: reasoned
};

class Actor : public TESObjectREFR
{
public:
    virtual void UnknownVirtual193(), UnknownVirtual194(), UnknownVirtual195(), UnknownVirtual196(),
        UnknownVirtual197(), UnknownVirtual198(), UnknownVirtual199(), UnknownVirtual200(), UnknownVirtual201(),
        UnknownVirtual202(), UnknownVirtual203(), UnknownVirtual204(), UnknownVirtual205(), UnknownVirtual206(),
        UnknownVirtual207(), UnknownVirtual208(), UnknownVirtual209(), UnknownVirtual210(), UnknownVirtual211(),
        UnknownVirtual212(), UnknownVirtual213(), UnknownVirtual214(), UnknownVirtual215(), UnknownVirtual216(),
        UnknownVirtual217(), UnknownVirtual218(), UnknownVirtual219(), UnknownVirtual220(), UnknownVirtual221(),
        UnknownVirtual222(), UnknownVirtual223(), UnknownVirtual224(), UnknownVirtual225(), UnknownVirtual226(),
        UnknownVirtual227(), UnknownVirtual228(), UnknownVirtual229(), UnknownVirtual230(), UnknownVirtual231(),
        UnknownVirtual232(), UnknownVirtual233(), UnknownVirtual234(), UnknownVirtual235(), UnknownVirtual236(),
        UnknownVirtual237(), UnknownVirtual238(), UnknownVirtual239(), UnknownVirtual240(), UnknownVirtual241();
    virtual CombatGroup* GetCombatGroup() const;   // slot 242
    virtual void UnknownVirtual243(), UnknownVirtual244(), UnknownVirtual245(), UnknownVirtual246(),
        UnknownVirtual247(), UnknownVirtual248(), UnknownVirtual249(), UnknownVirtual250(), UnknownVirtual251(),
        UnknownVirtual252(), UnknownVirtual253();
    virtual bool IsInCombat() const;   // slot 254

    TESPackage* GetCurrentPackage() const;
    bool HasFactionThatCaresAboutCrime(TESFaction* apFaction);
    bool IsAlarmed();
    bool StartCombat(Actor* apTarget, Actor* apAlly);
    PROCESS_TYPE GetCurrentProcessType() const;

    char padc0[0x68];
    ActorState actorState;        // 0x128
    char pad130[0x1a0];
    unsigned int uiFlags;         // 0x2d0
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;   // 0x300
};

class TESPackage
{
public:
    char pad00[0x24];
    unsigned char cPackType;   // 0x24
};

class Crime;

class AlarmPackage : public TESPackage
{
public:
    bool IsCrimeInList(Crime* apCrime);
};

class Crime
{
public:
    void AddtoActorKnowList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    // The faction whose crime this is.
    TESFaction* GetFaction() const { return pFaction; }

    char pad00[0x10];
    bool bReported;            // 0x10
    char pad11[0x3b];
    bool bGuardsResponding;    // 0x4c
    char pad4d[0x13];
    TESFaction* pFaction;      // 0x60
};


class CombatGroup
{
public:
    void NotifyMemberAttacked(Actor* apAttacked, Actor* apAttacker);
};

float Calendar_GetHour(const Calendar* apCalendar);   // Calendar::GetHour

int Actor_GetProcessLevel(const Actor* apActor);

// src: reasoned (the door list the visitor walks: an array of references at +0x8)
struct DoorRefList
{
    void* pOwner;                                               // 0x0
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> doors;     // 0x8
};

namespace
{
struct FindActorsToRespondCrimeAlarmVisitor
{
    Actor* pAlarmActor;          // 0x0
    Crime* pCrime;               // 0x8
    DoorRefList* pDoorList;      // 0x10
    Actor* pCriminal;            // 0x18
    bool bCrimeReported;         // 0x20

    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hActor);
};

// src: PC_PDB_2019 0x140e6ad20
bool FindActorsToRespondCrimeAlarmVisitor::operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hActor)
{
    bool bContinue = pCriminal != 0;
    if (bContinue)
    {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
        if (spactor)
        {
            if (!bCrimeReported)
            {
                pCrime->bReported = true;
                bCrimeReported = true;
            }
            if (!spactor->IsDead(false) && !spactor->IsDisabled() && !spactor->IsDeleted() && !spactor->IsDead(false))
            {
                TESObjectCELL* pCell = spactor->pParentCell;
                bool bInRange = false;
                TESPackage* pPackage = spactor->GetCurrentPackage();
                if (!pPackage || pPackage->cPackType != 21
                    || !static_cast<AlarmPackage*>(pPackage)->IsCrimeInList(pCrime))
                {
                    int iCriminalLevel = Actor_GetProcessLevel(pCriminal);
                    if (iCriminalLevel == Actor_GetProcessLevel(spactor))
                    {
                        bInRange = spactor->GetDistanceSqFromReference(pCriminal, false, false, true)
                                   <= (float)(iCrimeAlarmRecDistance_uValue_str * iCrimeAlarmRecDistance_uValue_str);
                    }
                    else
                    {
                        for (unsigned int i = 0; i < pDoorList->doors.size && !bInRange; ++i)
                        {
                            TESObjectREFR* pDoor = static_cast<TESObjectREFR**>(pDoorList->doors.data)[i];
                            if (pDoor && pDoor->GetTeleport())
                            {
                                TESObjectCELL* pDoorCell = pDoor->pParentCell;
                                if ((pDoorCell && pDoorCell->IsInterior() && pDoorCell == pCell)
                                    || (pDoor->GetWorldspace() && pDoor->GetWorldspace() == spactor->GetWorldspace()))
                                {
                                    bInRange = spactor->GetDistanceSqFromReference(pDoor, false, false, true)
                                               <= (float)(iCrimeAlarmLowRecDistance_uValue_str * iCrimeAlarmLowRecDistance_uValue_str);
                                }
                            }
                        }
                    }
                    if (bInRange && spactor->pCurrentProcess
                        && spactor->HasFactionThatCaresAboutCrime(pCrime->GetFaction()) && !spactor->IsAlarmed()
                        && spactor->actorState.GetSitSleepState() != 7
                        && (!spactor->IsInCombat() || (pPlayer_2->flags & 4)))
                    {
                        spactor->StartCombat(pCriminal, 0);
                        CombatGroup* pGroup = spactor->GetCombatGroup();
                        if (pGroup)
                            pGroup->NotifyMemberAttacked(pAlarmActor, pCriminal);
                        pCrime->AddtoActorKnowList(hActor);
                        if (spactor->GetCurrentProcessType())
                        {
                            AIProcess* pProcess = spactor->pCurrentProcess;
                            pProcess->SetLastTimeProcessed(Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - real_3f800000, true);
                            bool bIsGuard = (spactor->uiFlags & 0x40000000) != 0;
                            if (bIsGuard)
                                pCrime->bGuardsResponding = true;
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace
}   // namespace ns_FindActorsToRespondCrimeAlarmVisitor_operator_call

// @f4 0x140e6b980  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_AnimationStateAdjustment {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pooled string.  src: f4decomp_symbols.json (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const char* pData;
};

namespace AnimationSpeedInformationTypes {

// One adjustment of an animation state's speed.  src: PC_PDB_2019 AnimationSpeedInformationTypes::AnimationStateAdjustment
struct AnimationStateAdjustment {
    // The value the adjustment holds.
    union Variable {
        float fValue;
        uint32_t uiValue;
    };

    BSFixedString AdjustmentName;
    Variable AdjustmentVariable;
    bool bUseFloat;
    bool bIsVariable;
};

} // namespace AnimationSpeedInformationTypes

// BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140e6b980
class Unknown : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Add: appends a copy of aValue and returns its index.  src: PC_PDB_2019 0x140e6b980
    uint32_t BSTArray_Add_AnimationStateAdjustment(const AnimationSpeedInformationTypes::AnimationStateAdjustment& aValue);
};

uint32_t Unknown::BSTArray_Add_AnimationStateAdjustment(const AnimationSpeedInformationTypes::AnimationStateAdjustment& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(AnimationSpeedInformationTypes::AnimationStateAdjustment));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        AnimationSpeedInformationTypes::AnimationStateAdjustment* slot = static_cast<AnimationSpeedInformationTypes::AnimationStateAdjustment*>(data) + index;
        if (slot) {
            new (slot) AnimationSpeedInformationTypes::AnimationStateAdjustment(aValue);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_AnimationStateAdjustment

// @f4 0x142aa8280  game/ai/AIProcess_High.cpp:335
namespace ns_init_bAllowQueuedEventsSentS {
// src: PC_PDB_2019 0x142aa8280: bAllowQueuedEventsSentS. One definition, two functions: its dynamic initializer 0x142aa8280 and its atexit
// destructor 0x142bdf620.
SettingT<INISettingCollection> bAllowQueuedEventsSentS("bAllowQueuedEventsSent:Animation", true);
}   // namespace ns_init_bAllowQueuedEventsSentS

// @f4 0x142aa82f0  game/ai/AIProcess_High.cpp:339
// src: PC_PDB_2019 0x142aa82f0: fActivateDoorFailedTimer. One definition, two functions: its dynamic initializer 0x142aa82f0 and its atexit
// destructor 0x142bdf670.
SettingT<INISettingCollection> fActivateDoorFailedTimer("fActivateDoorFailedTimer:Pathing", 5.0f);

// @f4 0x142aa87a0  game/ai/AIProcess_High.cpp:342
namespace ns_init_iFlightLandingSearchMaxAttempts {
// src: PC_PDB_2019 0x142aa87a0: iFlightLandingSearchMaxAttempts. One definition, two functions: its dynamic initializer 0x142aa87a0 and its atexit
// destructor 0x142bdf910.
SettingT<INISettingCollection> iFlightLandingSearchMaxAttempts("iFlightLandingSearchMaxAttempts:Pathfinding", 5);
}   // namespace ns_init_iFlightLandingSearchMaxAttempts

// @f4 0x142bdf620
// src: PC_PDB_2019 0x142aa8280: bAllowQueuedEventsSentS. One definition, two functions: its dynamic initializer 0x142aa8280 and its atexit
// destructor 0x142bdf620.
SettingT<INISettingCollection> bAllowQueuedEventsSentS("bAllowQueuedEventsSent:Animation", true);

// @f4 0x142bdf670
namespace ns_atexit_fActivateDoorFailedTimer {
// src: PC_PDB_2019 0x142aa82f0: fActivateDoorFailedTimer. One definition, two functions: its dynamic initializer 0x142aa82f0 and its atexit
// destructor 0x142bdf670.
SettingT<INISettingCollection> fActivateDoorFailedTimer("fActivateDoorFailedTimer:Pathing", 5.0f);
}   // namespace ns_atexit_fActivateDoorFailedTimer

// @f4 0x142bdf6b0
// src: PC_PDB_2019 0x142aa8380: fDeathForceCleared. One definition, two functions: its dynamic initializer 0x142aa8380 and its atexit
// destructor 0x142bdf6b0.
SettingT<INISettingCollection> fDeathForceCleared("fDeathForceCleared:Combat", 1.0f);

// @f4 0x142bdf730
// src: PC_PDB_2019 0x142aa8470: fINIDetectDoorsForPathingTime. One definition, two functions: its dynamic initializer 0x142aa8470 and its atexit
// destructor 0x142bdf730.
SettingT<INISettingCollection> fINIDetectDoorsForPathingTime("fINIDetectDoorsForPathingTime:Pathing", 0.5f);

// @f4 0x142bdf770
// src: PC_PDB_2019 0x142aa8520: fMotionFeedbackMinAngleDelta. One definition, two functions: its dynamic initializer 0x142aa8520 and its atexit
// destructor 0x142bdf770.
SettingT<INISettingCollection> fMotionFeedbackMinAngleDelta("fMotionFeedbackMinAngleDelta:Animation", 20.0f);

// @f4 0x142bdf7b0
// src: PC_PDB_2019 0x142aa8590: fMotionFeedbackMinSpeed. One definition, two functions: its dynamic initializer 0x142aa8590 and its atexit
// destructor 0x142bdf7b0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeed("fMotionFeedbackMinSpeed:Animation", 5.0f);

// @f4 0x142bdf7f0
// src: PC_PDB_2019 0x142aa8600: fMotionFeedbackMinSpeedDelta. One definition, two functions: its dynamic initializer 0x142aa8600 and its atexit
// destructor 0x142bdf7f0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeedDelta("fMotionFeedbackMinSpeedDelta:Animation", 25.0f);

// @f4 0x142bdf830
// src: PC_PDB_2019 0x142aa8670: fMotionFeedbackMinTime. One definition, two functions: its dynamic initializer 0x142aa8670 and its atexit
// destructor 0x142bdf830.
SettingT<INISettingCollection> fMotionFeedbackMinTime("fMotionFeedbackMinTime:Animation", 0.5f);

// @f4 0x142bdf910
// src: PC_PDB_2019 0x142aa87a0: iFlightLandingSearchMaxAttempts. One definition, two functions: its dynamic initializer 0x142aa87a0 and its atexit
// destructor 0x142bdf910.
SettingT<INISettingCollection> iFlightLandingSearchMaxAttempts("iFlightLandingSearchMaxAttempts:Pathfinding", 5);

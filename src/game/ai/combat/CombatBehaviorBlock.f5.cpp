// Functions of game/ai/combat/CombatBehaviorBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/HandleManager.h"
#include "AITimer.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "types/BGSAttackData.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x1410f2020  game/ai/combat/CombatBehaviorBlock.cpp:190
namespace ns_CombatBehaviorBlockAttack_Exit {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESFileArray;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(hAttacker, pAttacker);
    }
    uint8_t pad00[0x68];
    BSPointerHandle<Actor> hAttacker;   // 68
    uint8_t pad6c[0x10c];
    Actor* pAttacker;                   // 178
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;    // 68
};

class CombatBehaviorThread
{
public:
    uint8_t pad00[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class ActionInput
{
public:
    struct Data
    {
        Data() : fValue(0.0f) {}
        float fValue;
    };
};
class CombatAnimation
{
public:
    enum ANIM { };
    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};
extern float real_ff7fffff;
class CombatBehaviorBlockAttack
{
public:
    void Exit();
    AITimer BlockTimer;
    AITimer BashTimer;
};
// src: PC_PDB_2019 0x1410f2020
void CombatBehaviorBlockAttack::Exit()
{
    if (BlockTimer.fTargetTime > real_ff7fffff) {
        ActionInput::Data aData;
        Actor* pAttacker = CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker();
        CombatAnimation::Execute(pAttacker, (CombatAnimation::ANIM)7, aData);
    }
}
}   // namespace ns_CombatBehaviorBlockAttack_Exit

// @f4 0x1410f2430  game/ai/combat/CombatBehaviorBlock.cpp:267
namespace ns_CombatBehaviorBlockThreat_Exit {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESFileArray;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(hAttacker, pAttacker);
    }
    uint8_t pad00[0x68];
    BSPointerHandle<Actor> hAttacker;   // 68
    uint8_t pad6c[0x10c];
    Actor* pAttacker;                   // 178
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;    // 68
};

class CombatBehaviorThread
{
public:
    uint8_t pad00[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class ActionInput
{
public:
    struct Data
    {
        Data() : fValue(0.0f) {}
        float fValue;
    };
};
class CombatAnimation
{
public:
    enum ANIM { };
    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};
extern float real_ff7fffff;
class CombatBehaviorBlockThreat
{
public:
    void Exit();
    AITimer BlockTimer;
    AITimer BashTimer;
};
// src: PC_PDB_2019 0x1410f2430
void CombatBehaviorBlockThreat::Exit()
{
    if (BlockTimer.fTargetTime > real_ff7fffff) {
        ActionInput::Data aData;
        Actor* pAttacker = CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker();
        CombatAnimation::Execute(pAttacker, (CombatAnimation::ANIM)7, aData);
    }
}
}   // namespace ns_CombatBehaviorBlockThreat_Exit

// @f4 0x1410f2590  game/ai/combat/CombatBehaviorBlock.cpp:310
namespace ns_CombatBehaviorBlock_Enter {
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; }; // member name inferred

class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void UnknownVirtual08();  // slot 1, called when the count reaches zero
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            UnknownVirtual08();
    }
};


class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* GetData() const { return this->data; }
    const T& operator[](unsigned int i) const { return GetData()[i]; }
};


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
};

struct OBJ_REFR
{
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    NiPoint3A Location;                 // +10 name guessed
    TESBoundObject* pUnknown20;         // meaning unknown
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;          // +B8
    OBJ_REFR data;                       // +C0
    LOADED_REF_DATA* pLoadedData;        // +F0
    BGSInventoryList* pInventoryList;    // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;           // +108
    unsigned char eModelState;           // +10A
    bool bPredestroyed;                  // +10B
};

class Actor : public TESObjectREFR
{
public:
    bool GetBlocking() const;
};

class HandleManager;

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern SettingT<GameSettingCollection> fCombatBlockMaxTargetRetreatVelocity;
extern SettingT<GameSettingCollection> fCombatAnticipateTime;

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

// Only the member this function reads.
class CombatState
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    bool bUnknown20;       // meaning unknown
    bool bUnknown21;       // meaning unknown
    uint16_t usUnknown22;  // meaning unknown
    uint16_t usUnknown24;  // meaning unknown
    bool bUnknown26;       // meaning unknown; a block starts only when it is set
};

enum COMBAT_STANCE : int;

extern float AITimer_fTimer;  // current AI time (guess)

// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // guess
    float fDuration;   // guess

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea> > CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;        // name inferred
    unsigned uiCapacity;  // name inferred
    unsigned uiUsed;      // name inferred
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
    T Flags;
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class ActionInput
{
public:
    // The value sent with an animation action (member name is a guess).
    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;
    };
};

class CombatAnimation
{
public:
    enum ANIM { kBlock = 6 };  // name is a guess
    static bool Execute(Actor*, ANIM, ActionInput::Data);
};


class CombatUtilities
{
public:
    // Parameter names are guesses.
    static bool IsActorUsingMelee(Actor* apActor);
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData,
                                          float afAngle, float* apAngle, bool abCheck);
    static float CalculateRelativeVelocity(TESObjectREFR* apRef, const NiPoint3& arLocation);
    static float CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef1, TESObjectREFR* apRef2, float afTime);
};

class CombatAIFormulas
{
public:
    // Parameter names are guesses.
    static float CalcBlockStartDistance(Actor* apActor, Actor* apTarget);
    static float CalcBlockTime(Actor* apActor);
};

template <class T> class CombatBehaviorContext {};
class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee> {};
class CombatBehaviorContextBlock : public CombatBehaviorContextMelee {};

class CombatBehaviorBranch {};

template <class Context, class Base>
class CombatBehaviorContextChild {};

template <class Context>
class CombatBehaviorContextBranch : public CombatBehaviorContextChild<Context, CombatBehaviorBranch> {};

class CombatBehaviorBlock : public CombatBehaviorContextBranch<CombatBehaviorContextBlock>
{
public:
    AITimer BlockTimer;          // +00
    AITimer BashTimer;           // +08
    AITimer CheckDistanceTimer;  // +10

    void Enter();
};

// src: PC_PDB_2019 0x1410f2590
void CombatBehaviorBlock::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    if (CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->bUnknown26
        && !sptarget.pPointer->GetBlocking()
        && CombatUtilities::IsActorUsingMelee(sptarget.pPointer)
        && CombatUtilities::IsTargetWithinStrikeAngle(sptarget.pPointer, spattacker.pPointer, 0, 1.0f, 0, false))
    {
        float fMaxRetreatVelocity = fCombatBlockMaxTargetRetreatVelocity.uValue.f;
        if (CombatUtilities::CalculateRelativeVelocity(sptarget.pPointer, spattacker.pPointer->data.Location)
            > -fMaxRetreatVelocity)
        {
            float fDistanceSquared = CombatUtilities::CalculateAnticipatedDistanceSquared(
                spattacker.pPointer, sptarget.pPointer, fCombatAnticipateTime.uValue.f);
            float fStartDistance = CombatAIFormulas::CalcBlockStartDistance(spattacker.pPointer, sptarget.pPointer);
            if (fDistanceSquared <= fStartDistance * fStartDistance)
            {
                CombatAnimation::Execute(spattacker.pPointer, CombatAnimation::kBlock, ActionInput::Data(0.0f));
                BlockTimer.Start(CombatAIFormulas::CalcBlockTime(spattacker.pPointer));
                BashTimer.Start(0.25f);
                CheckDistanceTimer.Start(1.0f);
                return;
            }
        }
    }
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace ns_CombatBehaviorBlock_Enter

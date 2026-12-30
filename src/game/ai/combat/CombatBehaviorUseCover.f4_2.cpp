// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatEventT.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatMember.h"
#include "shared/CombatTarget.h"
#include "shared/CombatState.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatEventSource.h"

// @f4 0x1411bb010  game/ai/combat/CombatBehaviorUseCover.cpp:518
namespace ns_CombatBehaviorContextCover_CalcCoverFlankChance {
class Actor;
class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

template <unsigned int IDBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;

    BSUntypedPointerHandle() : handle(0) {}
    explicit BSUntypedPointerHandle(uint32_t value) : handle(value) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(uint32_t value) : Handle(value) {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<Actor> ActorHandle;

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }

    uint32_t GetQSType() const
    {
        return static_cast<uint32_t>(uiRefCount) >> 11;
    }
};

class Actor
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject refObj;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->refObj.DecRefCount();
        }
    }

    NiPointer& operator=(T* pObject)
    {
        T* pPrevious = m_pObject;
        if (pPrevious != pObject)
        {
            if (pObject)
            {
                pObject->refObj.IncRefCount();
            }
            m_pObject = pObject;
            if (pPrevious)
            {
                pPrevious->refObj.DecRefCount();
            }
        }
        return *this;
    }

    T* Get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

struct BSHandleEntry
{
    uint32_t flagsAndAge;
    uint32_t pad04;
    BSHandleRefObject* object;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& outPtr)
    {
        uint32_t raw = handle.handle;
        if (raw == 0)
        {
            outPtr = 0;
            return outPtr.m_pObject != 0;
        }

        uint32_t index = raw & 0x1FFFFF;
        uint32_t age = raw & 0x3E00000;
        BSHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        BSHandleRefObject* refObj = entry.object;
        T* obj = refObj ? reinterpret_cast<T*>(reinterpret_cast<char*>(refObj) - 0x20) : static_cast<T*>(0);
        outPtr = obj;

        uint32_t entryFlags = entry.flagsAndAge;
        if ((entryFlags & 0x4000000) == 0 ||
            (entryFlags & 0x3E00000) != age ||
            outPtr.m_pObject->refObj.GetQSType() != index)
        {
            outPtr = 0;
        }
        return outPtr.m_pObject != 0;
    }
};

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float fCombatCoverFlankThreatenedBonus_uValue_str;
extern float fCombatCoverFlankInvalidAttackFailedBonus_uValue_str;
extern float real_3f800000;

float Lerp(float a, float b, float t);
float CombatAIFormulas_CalcCoverFlankChance(Actor* attacker);

struct CombatController
{
    uint64_t unk00, SourceFiles_pArray, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    ActorHandle hAttacker;
    uint32_t hTarget_iBits;
    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8;
    uint64_t unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128;
    uint64_t unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168;
    uint64_t unk170;
    Actor* pCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }
};

struct CombatBehaviorController
{
    uint64_t unk00, SourceFiles_pArray, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    CombatController* pCombatController;
};

struct CombatBehaviorThread
{
    uint64_t unk00, SourceFiles_pArray, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CachedActorSource
{
    Actor* pCached;
    ActorHandle hActor;

    CachedActorSource(Actor* cached, const ActorHandle& handle)
        : pCached(cached), hActor(handle)
    {}
};

struct CachedActorPointer
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    CachedActorPointer(const CachedActorSource& source)
        : spActor()
    {
        if (source.hActor.handle)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.hActor, spActor);
            pActor = spActor.Get();
        }
        else
        {
            pActor = source.pCached;
        }
    }

    Actor* Get() const { return pActor; }
};



class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover>
{
public:
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    unsigned char ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;

    float CalcCoverFlankChance() const;
};

static inline CachedActorSource GetCurrentAttacker()
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorHandle handle = controller->GetAttackerHandle();
    Actor* cached = controller->pCachedAttacker;
    return CachedActorSource(cached, cached ? BSUntypedPointerHandle_21_5_hNull : handle);
}

// src: PC_PDB_2019 0x1411bb010
float CombatBehaviorContextCover::CalcCoverFlankChance() const
{
    float flankChance = 0.0f;
    if (spCoverLocation.Get())
    {
        CachedActorPointer spattacker(GetCurrentAttacker());
        flankChance = CombatAIFormulas_CalcCoverFlankChance(spattacker.Get());
        if (flankChance > 0.0f)
        {
            if (bAttackLocationInvalid || ucAttackFromCoverFailedCount > 0)
            {
                flankChance = Lerp(flankChance, real_3f800000, fCombatCoverFlankInvalidAttackFailedBonus_uValue_str);
            }
            else if (bAttackLocationThreatened)
            {
                flankChance = Lerp(flankChance, real_3f800000, fCombatCoverFlankThreatenedBonus_uValue_str);
            }
        }
    }
    return flankChance;
}
}   // namespace ns_CombatBehaviorContextCover_CalcCoverFlankChance

// @f4 0x1411bb1b0  game/ai/combat/CombatBehaviorUseCover.cpp:593
namespace ns_CombatBehaviorContextCover_CalcCoverPairedRushChance {


// Only the members this function needs.
class TESFile;





template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element storage of a small array (N bytes)
    } kData;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class CombatController;
class CombatBehaviorThread;


class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
    };

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    unsigned int eStatus;
    unsigned int eState;
    int Flags;
    unsigned int uiThreadID;
    class CombatBehaviorController* pController;
};

// The current behavior thread of this worker thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController
{
public:
    // ResourceMap (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};


class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
};

class CombatState
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint32_t uiUnknown50;  // meaning unknown
    float fAttackerVisibility;  // guess: mapped through the paired rush visibility settings
};


class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    unsigned int eCurrentStance;
    unsigned int eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    uint64_t UpdateTimer;  // AITimer, not used here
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
    // BehaviorTreeMap (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown140;  // meaning unknown
    uint64_t uiUnknown148;  // meaning unknown
    uint64_t uiUnknown150;  // meaning unknown
    uint64_t uiUnknown158;  // meaning unknown
    uint64_t uiUnknown160;  // meaning unknown
    uint64_t uiUnknown168;  // meaning unknown
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatAIFormulas
{
public:
    static float CalcCoverPairedRushChance(Actor* apAttacker);
    static float Interpolate(float, float, float, float, float);
};

extern SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMin;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMax;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMin;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMax;

class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

class CombatBehaviorContextCover
{
public:
    float CalcCoverPairedRushChance() const;

    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
};

// src: PC_PDB_2019 0x1411bb1b0
float CombatBehaviorContextCover::CalcCoverPairedRushChance() const
{
    float fChance = 0.0f;
    if (spCoverLocation)
    {
        CombatController* pCombatController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        if (pCombatController->pCombatGroup->MemberArray.size > 1)
        {
            CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
                pCombatController->spCachedAttacker, pCombatController->hAttacker));
            fChance = CombatAIFormulas::CalcCoverPairedRushChance(spattacker);
            if (fChance > 0.0f)
            {
                fChance *= CombatAIFormulas::Interpolate(
                    CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->fAttackerVisibility,
                    fCombatCoverPairedRushVisibilityMin.uValue.f, fCombatCoverPairedRushVisibilityMax.uValue.f,
                    fCombatCoverPairedRushVisibilityMultMax.uValue.f, fCombatCoverPairedRushVisibilityMultMin.uValue.f);
            }
        }
    }
    return fChance;
}
}   // namespace ns_CombatBehaviorContextCover_CalcCoverPairedRushChance

// @f4 0x1411bb320  game/ai/combat/CombatBehaviorUseCover.cpp:563
namespace ns_CombatBehaviorContextCover_CalcBlindFireChance {



// Only the members this function needs.
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char pad30[0xa0];
    NiPoint3 Location;  // +D0
};

class Actor : public TESObjectREFR
{
};


template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element storage of a small array (N bytes)
    } kData;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class CombatController;
class CombatBehaviorThread;


class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
    };

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    unsigned int eStatus;
    unsigned int eState;
    int Flags;
    unsigned int uiThreadID;
    class CombatBehaviorController* pController;
};

// The current behavior thread of this worker thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController
{
public:
    // ResourceMap (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};


class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
};

class CombatState
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint16_t uiUnknown18;  // meaning unknown
    bool bUnknown1A;
    bool bUnknown1B;
    uint32_t uiUnknown1C;
    uint16_t uiUnknown20;
    bool bCanBlindFire;    // +22 guess
};


class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    unsigned int eCurrentStance;
    unsigned int eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    uint64_t UpdateTimer;  // AITimer, not used here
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
    // BehaviorTreeMap (a BSTHashMap, 0x30 bytes), not used here.
    uint64_t uiUnknown140;  // meaning unknown
    uint64_t uiUnknown148;  // meaning unknown
    uint64_t uiUnknown150;  // meaning unknown
    uint64_t uiUnknown158;  // meaning unknown
    uint64_t uiUnknown160;  // meaning unknown
    uint64_t uiUnknown168;  // meaning unknown
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }
};

class CombatSharedObject
{
public:
    virtual ~CombatSharedObject();
    unsigned int uiRefCount;   // +08 name is a guess
    unsigned int uiUnknown0C;  // meaning unknown
};

class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    NiPoint3 ThreatLocation;            // +10
    BSPointerHandle<Actor> hSuppressor;            // +1C
    BSPointerHandle<Actor> hRequester;             // +20
};

class CombatCoverLocation;

class CombatAIFormulas
{
public:
    static float CalcCoverBlindFireChance(Actor* apActor);
    static float Approach(float afFrom, float afTo, float afAmount);
};

class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover>
{
public:
    bool CanBlindFire() const;
    float CalcBlindFireChance() const;

    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    unsigned char ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

bool Actor_IsPointInAimCone(Actor* apActor, const NiPoint3& arPoint, float afAngle);  // Actor::IsPointInAimCone

extern const float DEG_30_CombatBehaviorUseCover;  // DEG_30
extern const float fCombatCoverBlindFireThreatenedBonus_uValue_str;
extern const float real_3f800000;

// src: PC_PDB_2019 0x1411bb320
float CombatBehaviorContextCover::CalcBlindFireChance() const
{
    float fChance = 0.0f;
    if (!(ucAttackFromCoverFailedCount > 0 && !bAttackLocationThreatened))
    {
    CombatSuppressiveFireBehavior* pSuppressiveFire = spSuppressiveFireBehavior;
    if ((!pSuppressiveFire || !pSuppressiveFire->hSuppressor.iHandle
         || pSuppressiveFire->uiRefCount < (pSuppressiveFire->hSuppressor.iHandle != pSuppressiveFire->hRequester.iHandle ? 2u : 1u))
        && CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->bCanBlindFire && CanBlindFire())
    {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
        if (Actor_IsPointInAimCone(sptarget.pObject, spattacker.pObject->Location, DEG_30_CombatBehaviorUseCover))
        {
            fChance = CombatAIFormulas::CalcCoverBlindFireChance(spattacker.pObject);
            if (bAttackLocationThreatened)
                fChance = CombatAIFormulas::Approach(fChance, real_3f800000, fCombatCoverBlindFireThreatenedBonus_uValue_str);
        }
    }
    }
    return fChance;
}
}   // namespace ns_CombatBehaviorContextCover_CalcBlindFireChance

// @f4 0x1411bb590  game/ai/combat/CombatBehaviorUseCover.cpp:616
namespace ns_CombatBehaviorContextCover_CalcCoverWaitTime {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};








template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (a value stored next
    // to the smart pointer is read back from the stack after later calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// A handle lookup's smart pointer together with the raw pointer it yields.
template <class T>
struct LookupResult {
    NiPointer<T> spPtr;
    T* pPtr;
};

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    operator T*() const {
        LookupResult<T> result;
        if (hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hHandle, result.spPtr);
            result.pPtr = result.spPtr;
        } else {
            result.pPtr = pPtr;
        }
        return result.pPtr;
    }

    T* pPtr;
    BSPointerHandle<T> hHandle;
};


class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatState* GetCombatState() const { return pCombatState; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    CombatState* pCombatState;                // +0x048
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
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
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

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
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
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
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

// The AI clock read by AI timers (bss, set at runtime).
extern float AITimer_fTimer;


class AITimeStamp {
public:
    float GetElapsedTime() const { return AITimer_fTimer - fTime; }

    float fTime;
};

class CombatAIFormulas {
public:
    static float CalcCoverWaitTime(Actor* apActor);
};

class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover> {
public:
    float CalcCoverWaitTime() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // +0x08
    AITimer UpdateTimer;                                                  // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                   // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                              // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                           // +0x20
    bool bAttackLocationThreatened;                                       // +0x21
    bool bAttackLocationInvalid;                                          // +0x22
};

// src: PC_PDB_2019 0x1411bb590
float CombatBehaviorContextCover::CalcCoverWaitTime() const
{
    if (!(fEnteredCoverTimeStamp.GetElapsedTime() >= 1.0f)) {
        return 0.5f;
    }
    if (ucAttackFromCoverFailedCount > 0) {
        return 2.0f;
    }
    return CombatAIFormulas::CalcCoverWaitTime(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
}
}   // namespace ns_CombatBehaviorContextCover_CalcCoverWaitTime

// @f4 0x1411bb680  game/ai/combat/CombatBehaviorUseCover.cpp:631
namespace ns_CombatBehaviorContextCover_CanBlindFire {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the handle is copied through other
    // registers and the function comes out 3 bytes shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;                  // 08
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: reasoned layout (the members from 30 are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t pSinksA_pBuffer;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pPendingRegistersA_pBuffer;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t pPendingUnregistersA_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t pParentCell;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t data_pObjectReference;                     // e0
    uint64_t unke8;                     // e8
    uint64_t pLoadedData;                     // f0
    uint64_t pInventoryList;                     // f8
    uint64_t spExtraList_pPtr;                    // 100
    uint64_t unk108;                    // 108
};

class AIProcess;

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
// src: reasoned layout (the state flags at 134, bits 11 to 13 the gun state; the current process at 300)
class Actor : public TESObjectREFR
{
public:
    // src: reasoned name (the gun state kept in bits 11 to 13 of the state flags)
    uint32_t GetGunState() const { return (uiStateFlags >> 11) & 7; }

    uint64_t unk110;                    // 110
    uint64_t pPostUpdateDispelList;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint32_t unk130;                    // 130
    uint32_t uiStateFlags;              // 134
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    uint64_t unk178;                    // 178
    uint64_t unk180;                    // 180
    uint64_t unk188;                    // 188
    uint64_t unk190;                    // 190
    uint64_t unk198;                    // 198
    uint64_t unk1a0;                    // 1a0
    uint64_t pPendingUnregistersA_pBuffer;                    // 1a8
    uint64_t unk1b0;                    // 1b0
    uint64_t unk1b8;                    // 1b8
    uint64_t unk1c0;                    // 1c0
    uint64_t unk1c8;                    // 1c8
    uint64_t unk1d0;                    // 1d0
    uint64_t unk1d8;                    // 1d8
    uint64_t unk1e0;                    // 1e0
    uint64_t unk1e8;                    // 1e8
    uint64_t unk1f0;                    // 1f0
    uint64_t unk1f8;                    // 1f8
    uint64_t unk200;                    // 200
    uint64_t unk208;                    // 208
    uint64_t unk210;                    // 210
    uint64_t unk218;                    // 218
    uint64_t unk220;                    // 220
    uint64_t unk228;                    // 228
    uint64_t unk230;                    // 230
    uint64_t unk238;                    // 238
    uint64_t unk240;                    // 240
    uint64_t unk248;                    // 248
    uint64_t unk250;                    // 250
    uint64_t unk258;                    // 258
    uint64_t unk260;                    // 260
    uint64_t unk268;                    // 268
    uint64_t unk270;                    // 270
    uint64_t unk278;                    // 278
    uint64_t pSinksA_pBuffer;                    // 280
    uint64_t unk288;                    // 288
    uint64_t unk290;                    // 290
    uint64_t pPendingRegistersA_pBuffer;                    // 298
    uint64_t unk2a0;                    // 2a0
    uint64_t unk2a8;                    // 2a8
    uint64_t unk2b0;                    // 2b0
    uint64_t unk2b8;                    // 2b8
    uint64_t unk2c0;                    // 2c0
    uint64_t unk2c8;                    // 2c8
    uint64_t unk2d0;                    // 2d0
    uint64_t unk2d8;                    // 2d8
    uint64_t unk2e0;                    // 2e0
    uint64_t unk2e8;                    // 2e8
    uint64_t pEditorLocForm;                    // 2f0
    uint64_t pEditorLocation;                    // 2f8
    AIProcess* pCurrentProcess;         // 300
};


// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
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

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    T* operator->() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t ResourceMap_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t ResourceMap_pTable;                     // 28
    uint64_t ThreadArray_pBuffer;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t CurrentThreadStack_pBuffer;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t pDefaultThread;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t ContextPtr_pThread;                    // 128
    uint64_t unk130;                    // 130
    uint64_t pCurrentNode;                    // 138
    uint64_t pPreviousNode;                    // 140
    uint64_t unk148;                    // 148
    uint32_t uiFlags;                   // 150  state flags
    uint32_t uiThreadID;                    // 154
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// src: PC_PDB_2019 (CombatSharedObject)
// src: reasoned layout (the reference count at 08)
// src: PC_PDB_2019 (CombatCoverLocation)
// src: reasoned layout (the reference count at 08, the cover flags at ac)
class CombatCoverLocation
{
public:
    virtual ~CombatCoverLocation();

    // src: reasoned name (bit 10 of the cover flags: the cover does not allow blind fire)
    bool IsNoBlindFire() const { return ((uiFlags >> 10) & 1) != 0; }

    uint32_t uiRefCount;                // 08
    uint32_t unkc;                      // 0c
    uint64_t CoverEdge_hEdge_pNavMeshInfo;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t CoverEdgeSegment_fOffsetArray;                     // 70
    uint64_t CoverEdgeSegment_fLOSOffsetArray;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint32_t eActorStance;                     // a8
    uint32_t uiFlags;                   // ac
};

class CombatSuppressiveFireBehavior;



// src: reasoned name (what the equipped-weapon visitor in CanBlindFire captures: its result)
struct CanBlindFireCaptures
{
    bool* pbResult;             // 00
};

// src: reasoned name (the visitor object handed to ForEachEquippedItem; it refers to its captures)
struct CanBlindFireVisitor
{
    CanBlindFireCaptures* pCaptures;    // 00
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x1411c8020 (AIProcess::ForEachEquippedItem, the instance for the CanBlindFire visitor)
    void ForEachEquippedItem(unsigned char aucFormType, const CanBlindFireVisitor& arVisitor) const;

    // src: reasoned name (wraps the captures in the visitor object and visits the items)
    void VisitEquippedItems(unsigned char aucFormType, CanBlindFireCaptures& arCaptures) const
    {
        CanBlindFireVisitor visitor = { &arCaptures };
        ForEachEquippedItem(aucFormType, visitor);
    }
};

// src: PC_PDB_2019 (CombatBehaviorContextCover; 0x28 bytes)
class CombatBehaviorContextCover
{
public:
    bool CanBlindFire() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                 // 00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 08
    AITimer UpdateTimer;                                               // 10
    AITimeStamp fEnteredCoverTimeStamp;                                // 18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // 1c
    uint8_t ucAttackFromCoverFailedCount;                              // 20
    bool bAttackLocationThreatened;                                    // 21
    bool bAttackLocationInvalid;                                       // 22
};

// src: PC_PDB_2019 0x1411bb680
bool CombatBehaviorContextCover::CanBlindFire() const
{
    bool bresult = false;
    // The attacker of the combat controller this behavior runs for.
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    // Blind fire needs a cover that allows it and an attacker whose gun is in states 2 to 5.
    if (spCoverLocation && !spCoverLocation->IsNoBlindFire() && spattacker->GetGunState() >= 2 && spattacker->GetGunState() <= 5) {
        // Any equipped weapon that can blind fire sets the result.
        CanBlindFireCaptures captures = { &bresult };
        spattacker->pCurrentProcess->VisitEquippedItems(0x2b, captures);
    }
    return bresult;
}
}   // namespace ns_CombatBehaviorContextCover_CanBlindFire

// @f4 0x1411bbf50  game/ai/combat/CombatBehaviorUseCover.cpp:765
namespace ns_CombatBehaviorContextCover_CheckSuppressiveFireAvailable {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};








template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatState {
public:
    const NiPoint3& GetTargetLocation() const;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatState* GetCombatState() const { return pCombatState; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    CombatState* pCombatState;                // +0x048
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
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
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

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
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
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
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (not declared in BSTArray.h yet).
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (Allocator::data) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<BSTArrayBase*>(&this->size));
        BSTArrayHeapAllocator_dtor(this);
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT(T aFlags = 0) : Flags(aFlags) {}

    T Flags;
};

class CombatSuppressiveFireBehavior : public NiRefObject {
public:
    enum TYPE {
    };
};

class CombatSuppressiveFireRequest : public CombatEventT<CombatSuppressiveFireRequest> {
public:
    CombatSuppressiveFireRequest(Actor& arActor, const NiPoint3& arLocation, const NiPoint3& arThreatLocation, CombatFlagsT<int> aFlags = 0);

    BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> SuppressorArray;   // +0x00
    Actor* pActor;                                                                       // +0x18
    NiPoint3 ActorLocation;                                                              // +0x20
    NiPoint3 ThreatLocation;                                                             // +0x2c
    float fActorThreatAngle;                                                             // +0x38
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;                                 // +0x40
    CombatSuppressiveFireBehavior::TYPE eType;                                           // +0x48
    CombatFlagsT<int> Flags;                                                             // +0x4c
};

class CombatTacticalUtilities {
public:
    static bool CanRequestSuppressiveFire(Actor* apActor);
    static bool CheckSuppressiveFireAvailable(CombatSuppressiveFireRequest& arRequest);
};

// A global point in uninitialized data (set at run time).
extern NiPoint3 NiPoint3_ZERO;

class CombatCoverLocation;



class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover> {
public:
    bool CheckSuppressiveFireAvailable() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // +0x08
    AITimer UpdateTimer;                                                  // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                   // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                              // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                           // +0x20
    bool bAttackLocationThreatened;                                       // +0x21
    bool bAttackLocationInvalid;                                          // +0x22
};

// src: PC_PDB_2019 0x1411bbf50
bool CombatBehaviorContextCover::CheckSuppressiveFireAvailable() const
{
    bool bAvailable = false;
    CombatHandlePtr<Actor> spattacker = CombatBehaviorController::GetCurrentCombatController()->GetAttacker();
    if (CombatTacticalUtilities::CanRequestSuppressiveFire(spattacker)) {
        CombatSuppressiveFireRequest request(*spattacker, CombatBehaviorController::GetCurrentCombatController()->GetCombatState()->GetTargetLocation(),
                                             NiPoint3_ZERO);
        bAvailable = CombatTacticalUtilities::CheckSuppressiveFireAvailable(request);
    }
    return bAvailable;
}
}   // namespace ns_CombatBehaviorContextCover_CheckSuppressiveFireAvailable

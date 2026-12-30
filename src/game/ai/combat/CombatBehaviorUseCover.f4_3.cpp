// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "AITimeStamp.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <float.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "AITimer.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <math.h>
#include "shared/HandleManager.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

// @f4 0x1411bc330  game/ai/combat/CombatBehaviorUseCover.cpp:813
namespace ns_CombatBehaviorContextCover_CalculateSuppressiveFireScore {
class HandleManager;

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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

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
    NiPointer& operator=(T* apObject)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
enum ACTOR_STANCE : int;
class ActorStance {
public:
    // Accessor name inferred from the enum comparison.
    ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(ucStance); }
    unsigned char ucStance, ucStanceModifier;
    bool bMirrored;
};

class Actor : public TESObjectREFR {
public:
    ActorStance GetFullStance() const;
};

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
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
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

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    operator T*() const { return pPointer; }
    T* operator->() const { return pPointer; }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N]; // inline element storage
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key                                       key_type;
    typedef Value                                     value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy                                hash_policy_type;
    typedef Allocator                                 allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type   key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;      // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0C
    entry_type*  pTerminator; // 10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    typename Traits::entry_type* pTable;  // 20

};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key   key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned uiRegisteredEvents;
    unsigned uiModifiedCount;
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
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
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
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
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:

    bool IsSet(unsigned bit) const { return ((static_cast<unsigned>(Flags) >> bit) & 1) != 0; }
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        size_t uiStackPosition;         // name inferred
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
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BSNavmeshTriHandle {
public:
    const class BSNavmeshInfo* pMesh; // inferred
    unsigned short usTriangle; // inferred
};

class BSNavmeshEdgeHandle : public BSNavmeshTriHandle {
public:
    unsigned int uiEdge; // inferred
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2]; // two edge indices in the layout
};

// Field names of CombatCoverData are guesses: only the offsets and widths are known.
class CombatCoverData
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    uint8_t ucHeight;       // guess: cover height
    uint8_t uiUnknown05;    // meaning unknown
    CombatFlagsT<short> Flags;   // guess
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatObject : public NiRefObject {};
class CombatCoverLocation : public CombatObject {
public:
    CombatCoverEdge CoverEdge;
    CombatCoverEdgeSegment CoverEdgeSegment;
    NiPoint3 CoverLocation, AttackLocation, ThreatLocation;
    BSPointerHandle<Actor> hActor;
    ACTOR_STANCE eActorStance;
    CombatFlagsT<int> Flags;
};

class CombatState {
public:
    const NiPoint3& GetTargetLocation() const;
};

class CombatCoverUtilities {
public:
    static bool CheckCoverAngle(const CombatCoverEdge&, const NiPoint3&, const NiPoint3&, bool, unsigned int, float);
};

class CombatSuppressiveFireRequest {
public:
    BSTArray<BSTTuple<float, CombatController*> > SuppressorArray;
    Actor* pActor;
    NiPoint3 ActorLocation, ThreatLocation;
    float CalculateSuppressorScore(Actor*, const NiPoint3&) const;
};

class CombatBehaviorContextCover {
public:
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<class CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    bool CheckCoverLocation(const CombatCoverLocation*) const;
    float CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest& arRequest) const;
};

extern SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressingScoreMult;

// src: PC_PDB_2019 0x1411bc330
float CombatBehaviorContextCover::CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest& arRequest) const
{
    float score = 0.0f;
    if (spCoverLocation && spCoverLocation->Flags.IsSet(13)) {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        CombatState* pState = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState;
        float suppressorScore = arRequest.CalculateSuppressorScore(spattacker, pState->GetTargetLocation());
        if (suppressorScore > 0.0f) {
            ActorStance stance = spattacker->GetFullStance();
            if (CombatCoverUtilities::CheckCoverAngle(spCoverLocation->CoverEdge, spCoverLocation->AttackLocation,
                    arRequest.ThreatLocation, stance.GetStance() >= 4, !stance.bMirrored, 0.0f)
                    && CheckCoverLocation(spCoverLocation)) {
                score = (spSuppressiveFireBehavior ? fCombatCoverSuppressiveFireSuppressingScoreMult.uValue.f : 1.0f) * suppressorScore;
            }
        }
    }
    return score;
}
}   // namespace ns_CombatBehaviorContextCover_CalculateSuppressiveFireScore

// @f4 0x1411bc520  game/ai/combat/CombatBehaviorUseCover.cpp:846
namespace ns_CombatBehaviorContextCover_StartSuppressiveFireBehavior {
class HandleManager;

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

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();                 // 00

    TESFileArray* sourceFiles;                  // 08  container of the files that define or change the form
    uint32_t formFlags;                 // 10
    uint32_t formID;                    // 14
    uint16_t inGameFormFlags;           // 18
    uint8_t formType;                   // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<T>)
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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPointer) { return *this = arPointer.m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)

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

    // src: reasoned name (the object the proxy stands for)
    operator T*() const { return pObject; }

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
// src: reasoned layout (DeleteThis in virtual slot 1, the reference count at 08)
class CombatSharedObject
{
public:
    virtual ~CombatSharedObject();
    virtual void DeleteThis();

    // src: reasoned name (takes one reference)
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    // src: reasoned name (drops one reference and deletes the object with the last one)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis();
    }

    long iRefCount;                     // 08
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (BSTTuple<float,CombatController*>)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (CombatSuppressiveFireRequest; 0x50 bytes)
class CombatSuppressiveFireRequest
{
public:
    // src: PC_PDB_2019 0x1409b5a70
    const NiPointer<CombatSuppressiveFireBehavior>& CreateSuppressiveFireBehavior(Actor* apSuppressor);

    BSTArray<BSTTuple<float, CombatController*> > SuppressorArray;     // 00
    Actor* pActor;                                                      // 18
    NiPoint3 ActorLocation;                                             // 20
    NiPoint3 ThreatLocation;                                            // 2c
    float fActorThreatAngle;                                            // 38
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;                // 40
    uint32_t eType;                                                     // 48
    uint32_t Flags;                                                     // 4c
};



class CombatCoverLocation;

// src: PC_PDB_2019 (CombatBehaviorContextCover; 0x28 bytes)
class CombatBehaviorContextCover
{
public:
    bool StartSuppressiveFireBehavior(CombatSuppressiveFireRequest& arRequest);

    NiPointer<CombatCoverLocation> spCoverLocation;                 // 00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 08
    AITimer UpdateTimer;                                               // 10
    AITimeStamp fEnteredCoverTimeStamp;                                // 18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // 1c
    uint8_t ucAttackFromCoverFailedCount;                              // 20
    bool bAttackLocationThreatened;                                    // 21
    bool bAttackLocationInvalid;                                       // 22
};

// src: PC_PDB_2019 0x1411bc520
bool CombatBehaviorContextCover::StartSuppressiveFireBehavior(CombatSuppressiveFireRequest& arRequest)
{
    bool bStarted = false;
    if (!spSuppressiveFireBehavior) {
        Actor* pAttacker = CombatHandlePtr<Actor>(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        spSuppressiveFireBehavior = arRequest.CreateSuppressiveFireBehavior(pAttacker);
        bStarted = true;
    } else {
        arRequest.spBehavior = spSuppressiveFireBehavior;
    }
    return bStarted;
}
}   // namespace ns_CombatBehaviorContextCover_StartSuppressiveFireBehavior

// @f4 0x1411bd670  game/ai/combat/CombatBehaviorUseCover.cpp:1069
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFindCover_QueuePath {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1411bd670 (function name and the local)
// src: PDB 1.10.155 (class, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class HandleManager;

template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle;

template <>
class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int aiVal);

    static const BSUntypedPointerHandle<21, 5> hNull;

    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiVal);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char unknown030[0xe0];
};

class ActorState
{
public:
    unsigned char unknown000[8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};


class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    float GetRadius() const;

    unsigned char unknown138[0x490 - 0x138];
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject) { m_pObject = Acquire(m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned int iHandleEntryBits;                  // 0x0
        NiPointer<BSHandleRefObject> spPointer;         // 0x8
    };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        const unsigned int uiBits = aHandle.iBits;
        if (uiBits) {
            const unsigned int uiIndex = uiBits & 0x1FFFFF;
            const unsigned int uiAge = uiBits & 0x3E00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3E00000) != uiAge
                || (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
                spSmartPointerOut = 0;
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, ActorHandle ahObject) : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle<21, 5>::hNull : ahObject) {}
    T* pObject;                // 0x0
    ActorHandle hObject;    // 0x8
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    NiPointer<T> spObject;     // 0x0
    T* pObject;                // 0x8
};

class CombatAimController;

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget.getPtr(), hTarget); }

    unsigned char unknown000[0x68];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    unsigned char unknown070[0xb0 - 0x70];
    CombatAimController* pActiveAimController;
    unsigned char unknown0b8[0x178 - 0xb8];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    unsigned char unknown188[0x190 - 0x188];
};

class CombatBehaviorController {
public:
    unsigned char unknown000[0x68];
    CombatController* pCombatController;
    unsigned char unknown070[8];
};

class CombatBehaviorThread {
public:
    unsigned char unknown000[0x158];
    CombatBehaviorController* pController;
    unsigned char unknown160[0x198 - 0x160];
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // CombatBehaviorController::pCurrentThread (src: PDB 1.10.155)

class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0,
        AVOID_NODE_CYLINDER = 1,
        AVOID_NODE_SPHERE_ACTOR = 2,
        AVOID_NODE_SPHERE_TARGET = 3,
        AVOID_NODE_SPHERE_THREAT = 4,
        AVOID_NODE_SPHERE_OBSTACLE = 5
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType) : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType) {}

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

class BSPathingSearchParameters
{
public:
    enum FLAGS
    {
        ALLOW_INCOMPLETE_PATH = 1,
        GO_DIRECT_IF_PATHING_FAILS = 2,
        IGNORE_SMOOTHING_IF_FAILS = 4,
        USE_PREFERRED_PATH = 8,
        REQUIRES_HAVOK = 0x10,
        AVOID_PREFERRED_PATH = 0x20,
        MUST_QUEUE = 0x40,
        CAN_SHORTCUT = 0x80,
        ALLOW_UNATTACHED_CELL = 0x100,
        PROCESS_SYNCHRONOUSLY = 0x200,
        RESOLVE_GOAL_TO_CLOSEST = 0x400
    };

    void SetFlag(FLAGS aeFlag) { uiFlags |= aeFlag; }

    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

class CombatPathingRequest
{
public:
    unsigned char unknown000[0xb0];
    BSPathingSearchParameters SearchParameters;
    unsigned char unknown0bc[0x168 - 0xbc];
};

class BSPathingLocation;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatPath
{
public:
    enum SPEED
    {
        SPEED_NONE = 0,
        SPEED_WALK = 1,
        SPEED_FAST_WALK = 2,
        SPEED_JOG = 3,
        SPEED_SLOW_RUN = 4,
        SPEED_RUN = 5,
        SPEED_FAST_RUN = 6,
        SPEED_SPRINT = 7,
        SPEED_COUNT = 8
    };

    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void* GetPathDestination(unsigned int auiIndex) = 0;
    virtual bool GetPathDistance(float& arfPathDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arPathLocation) const;
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiIndex) = 0;
    virtual CombatPathingRequest* GetRequest() const = 0;

    void AddAvoidNode(const BSPathingAvoidNode& arAvoidNode);

    static const float DEFAULT_RADIUS;
    static const float SMALL_RADIUS;

    unsigned char unknown008[0x40 - 0x8];
};


template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    bool Check(int aFlags) const { return (Flags & aFlags) != 0; }
    void Set(int aFlags, bool abValue)
    {
        if (abValue)
            Flags |= (1 << aFlags);
        else
            Flags &= ~(1 << aFlags);
    }

    T Flags;
};

class CombatRange
{
public:
    static const CombatRange ZERO;
    static const CombatRange INFINITE_RANGE;

    float fMinRange;
    float fMaxRange;
};

class CombatCoverSearchData
{
public:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    CombatFlagsT<int> Flags;
    unsigned char unknown008[8];
    CombatRange MaximumRange;
    unsigned char unknown018[0x3c - 0x18];
    NiPoint3 ThreatLocation;
    unsigned char unknown048[0x78 - 0x48];
};

class CombatCoverSearch {
public:
    unsigned char unknown000[0x10];
    CombatCoverSearchData SearchData;
    unsigned char unknown088[0x178 - 0x88];
};

extern SettingT<GameSettingCollection> fCombatCoverAvoidTargetUnknownRadius;
extern SettingT<GameSettingCollection> fCombatCoverAvoidTargetRadius;

class CombatCoverSearchResult;
class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

class CombatBehaviorFindCover {
protected:
    void QueuePath();

public:
    NiPointer<CombatPath> spPath;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CheckCoverLocationTimer;
    float fSearchRadius;
};

// src: PC_PDB_2019 0x1411bd670
void CombatBehaviorFindCover::QueuePath()
{
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    CombatCoverSearchData& rSearchData = spCoverSearch->SearchData; // the cover search data, a reference read by the margin, the minimum range and the avoidance node (the PDB lists no such local)
    const float fExtra = rSearchData.QFlag(1 << 17) ? fCombatCoverAvoidTargetUnknownRadius.Float() : fCombatCoverAvoidTargetRadius.Float(); // Q14: the radius margin, kept for the bytes (the PDB lists no such local); 393 B with it (exact), 388 B with the expression written inline in the radius sum
    float fMax = rSearchData.MaximumRange.fMinRange; // the clamped minimum range (the PDB lists no such local)
    if (!(fMax > fCombatCoverAvoidTargetUnknownRadius.Float()))
        fMax = fCombatCoverAvoidTargetUnknownRadius.Float();
    float fRadius = sptarget->GetRadius() + fExtra; // the avoidance radius, clamped by the range below (the PDB lists no such local)
    if (fRadius >= fMax)
        fRadius = fMax;
    spPath->AddAvoidNode(BSPathingAvoidNode(rSearchData.ThreatLocation, fRadius, FLT_MAX, BSPathingAvoidNode::AVOID_NODE_SPHERE));
    spPath->GetRequest()->SearchParameters.SetFlag(BSPathingSearchParameters::REQUIRES_HAVOK);
    spPath->Queue();
}
}   // namespace ns_CombatBehaviorFindCover_QueuePath
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1411bd800  game/ai/combat/CombatBehaviorUseCover.cpp:1082
namespace ns_CombatBehaviorFindCover_StartPath {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern float real_ff7fffff;
extern long NiRefObject_ms_uiObjects;

struct MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    NiPointer& operator=(T* ptr) {
        if (m_pObject != ptr) {
            T* old = m_pObject;
            m_pObject = ptr;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class CombatObjectBase : public NiRefObject {
};

class CombatCoverLocation : public CombatObjectBase {
public:
    void UnreserveCoverLocation();
};

class CombatAimController : public CombatObjectBase {
public:
    enum PRIORITY {
        kPriorityDisable = 6
    };
};

template <class T>
class CombatFlagsT {
public:
    struct Storage {
        T m_flags;
    };

    CombatFlagsT(T value = 0) {
        m_storage.m_flags = value;
    }

    Storage m_storage;
};

class CombatController;
void CombatController_ClearStance(CombatController* controller);

class CombatDisableAimController : public CombatAimController {
public:
    CombatDisableAimController(CombatController* controller, CombatAimController::PRIORITY priority, CombatFlagsT<int> flags);
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
};

class CombatPathController : public CombatObjectBase {
};

class CombatEnterCoverPathController : public CombatPathController {
public:
    CombatEnterCoverPathController(CombatCoverLocation* coverLocation, float a, float b, float c, float d);
    void SetDisableAimController(CombatAimController* aimController);
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
};

class CombatPath;

class CombatFindCoverPathSpeedController : public CombatPathController {
public:
    CombatFindCoverPathSpeedController() : m_unk10(0) {}
    virtual void Update(CombatPath* path);

    CombatPathController* m_unk10;
};

class CombatPath : public CombatObjectBase {
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void VFunc0D();
    virtual void SetSpeed(int speed);

    void AddPathController(CombatPathController* controller);
};

class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatSuppressiveFireBehavior;

struct AITimeStamp {
    union {
        float fTimeStamp;
        struct {
            uint16_t lowWord;
            uint16_t highWord;
        };
    };

    // Invalid timestamp sentinel (-FLT_MAX, 0xff7fffff).
    AITimeStamp() {
        lowWord = 0xffffu;
        highWord = 0xff7fu;
    }
};


struct CombatBehaviorContextCover {
    NiPointer<CombatCoverLocation> spCoverLocation;
    CombatSuppressiveFireBehavior* spSuppressiveFireBehavior_m_pObject;
    void* unk10;
    AITimeStamp invalidTimeStamp;
};

struct CombatBehaviorStackEntry {
    void* typeInfo;
    uint32_t offset;
    uint32_t pad;
};

struct CombatBehaviorStack {
    char* buffer;
    uint64_t bufferSize;
    uint32_t capacity;
    uint32_t pad14;
    union {
        CombatBehaviorStackEntry* heap;
        CombatBehaviorStackEntry local[1];
    };

    CombatBehaviorStackEntry* GetEntries() {
        return (capacity & 0x80000000u) ? local : heap;
    }

    CombatBehaviorContextCover* GetCoverContext(uint32_t index) {
        uint32_t offset = GetEntries()[index].offset;
        return reinterpret_cast<CombatBehaviorContextCover*>(buffer + offset);
    }
};

struct CombatBehaviorController {
    uint64_t unk00, spSuppressiveFireBehavior_m_pObject, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    CombatController* pCombatController;
};

struct CombatBehaviorThread {
    uint64_t unk00, spSuppressiveFireBehavior_m_pObject, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120;
    CombatBehaviorStack* pStack;
    uint32_t uiContextIndex;
    uint32_t unk134;
    uint64_t unk138, unk140, unk148, unk150;
    CombatBehaviorController* pController;

    CombatController* GetCombatController() const {
        return pController->pCombatController;
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class Context>
class CombatBehaviorContextAction {
};

class CombatBehaviorFindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
protected:
    void StartPath();

    NiPointer<CombatPath> spPath;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CheckCoverLocationTimer;
    float fSearchRadius;
};

// src: PC_PDB_2019 0x1411bd800
void CombatBehaviorFindCover::StartPath() {
    void* enterMem = MemoryManager::GetSingleton()->Allocate(sizeof(CombatEnterCoverPathController), 0, false);
    float defaultParam = real_ff7fffff;
    CombatEnterCoverPathController* enterController = enterMem
        ? ::new (enterMem) CombatEnterCoverPathController(
            spCoverLocation,
            defaultParam,
            defaultParam,
            defaultParam,
            defaultParam)
        : 0;
    spPath->AddPathController(enterController);

    CombatFindCoverPathSpeedController* speedController = new CombatFindCoverPathSpeedController();
    spPath->AddPathController(speedController);

    if (spSuppressiveFireBehavior) {
        spPath->SetSpeed(7);
        CombatDisableAimController* disableAim = new CombatDisableAimController(
            CombatBehaviorController_pCurrentThread->GetCombatController(),
            CombatAimController::kPriorityDisable,
            CombatFlagsT<int>(static_cast<int>(0x80000000u)));
        enterController->SetDisableAimController(disableAim);
    }

    CombatBehaviorContextCover* coverContext = CombatBehaviorController_pCurrentThread->pStack->GetCoverContext(CombatBehaviorController_pCurrentThread->uiContextIndex);
    if (coverContext->spCoverLocation) {
        coverContext->spCoverLocation->UnreserveCoverLocation();
        coverContext->spCoverLocation = 0;
    }
    coverContext->invalidTimeStamp = AITimeStamp();

    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->GetCombatController());
    spPath->Start();
}
}   // namespace ns_CombatBehaviorFindCover_StartPath

// @f4 0x1411bf350  game/ai/combat/CombatBehaviorUseCover.cpp:1496
namespace ns_CombatBehaviorCoverPairedRush_Enter {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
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
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer &operator=(T *value) throw() {
    if (ptr != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      T *old = ptr;
      ptr = value;
      if (old)
        old->Release();
    }
    return *this;
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct CombatPathRequest {
  char state[0x83];
  unsigned char bA : 1;
  unsigned char bB : 1;
};
class CombatPath {
public:
  virtual ~CombatPath() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!count)
      DeleteThis();
  }
  virtual void GetObjectType() throw();
  virtual void SaveGame() throw();
  virtual void LoadGame() throw();
  virtual void Update() throw();
  virtual void Start() throw();
  virtual void v7() throw();
  virtual void v8() throw();
  virtual void v9() throw();
  virtual void GetPathDistance() throw();
  virtual void CheckFinalPathSegment() throw();
  virtual void CalculatePathLocation() throw();
  virtual void v13() throw();
  virtual void v14() throw();
  virtual void SetAccelerationDecelerationMult() throw();
  virtual void GetPathRequest() throw();
  virtual CombatPathRequest *GetRequest() throw();
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(const T &aFlags) : Flags(aFlags) {}
};
class CombatPathUtilities {
public:
  static CombatPath *CreatePath(Actor *apActor, Actor *apTarget, float afRadius,
                                CombatFlagsT<__int64> aParameters) throw();
};
extern float fCombatCoverPairedRushDestinationRadius_uValue_str, fCombatCoverPairedRushFindPartnerDistance_uValue_str;
class CombatBehaviorCoverPairedRush {
public:
  NiPointer<CombatPath> spPath;
  void Enter();
};
// src: PC_PDB_2019 0x1411bf350
void CombatBehaviorCoverPairedRush::Enter() {
  CombatController *controller = GetController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  controller = GetController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));
  float fbuffer = fCombatCoverPairedRushDestinationRadius_uValue_str;
  float fradius =
      spattacker.actor->GetRadius() + sptarget.actor->GetRadius() + fbuffer;
  spPath.Set(CombatPathUtilities::CreatePath(
      spattacker.actor, sptarget.actor, fradius,
      CombatFlagsT<__int64>(
          0xf00008405 |
          (static_cast<unsigned __int64>(static_cast<unsigned>(fCombatCoverPairedRushFindPartnerDistance_uValue_str))
           << 48))));
  CombatPathRequest *request = spPath.ptr->GetRequest();
  request->bA = false;
  request->bB = true;
  spPath.ptr->Start();
}
}   // namespace ns_CombatBehaviorCoverPairedRush_Enter

// @f4 0x1411c0540  game/ai/combat/CombatBehaviorUseCover.cpp:1714
namespace ns_CombatBehaviorChangeCoverPosition_Update {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm
{
};

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

enum ACTOR_STANCE
{
	ACTOR_STANCE_4 = 4,
	ACTOR_STANCE_5 = 5
};

class ActorStance
{
public:
	ActorStance(ACTOR_STANCE aeStance, bool abFlag, bool abMirrored) : ucStance((uint8_t)aeStance), bFlag(abFlag), bMirrored(abMirrored) {}

	uint8_t ucStance;
	bool bFlag;
	bool bMirrored;
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	float GetStanceHeight(const ActorStance& arStance) const;

	uint8_t pad30[0x134 - 0x30];
	uint32_t uiPad134 : 11;
	uint32_t uiSitSleepState : 3;
	uint32_t uiPad134b : 18;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	__forceinline NiPointer& operator=(T* apObject)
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
	NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};


struct CombatBehaviorStackFrame
{
	uint64_t unk00;
	uint32_t uiDataOffset;
	uint32_t unk0c;
};

struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unk08;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unk14;
	union
	{
		CombatBehaviorStackFrame* pHeap;
		CombatBehaviorStackFrame kLocal[1];
	};

	CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
	template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

	struct ObjectPtr
	{
		CombatBehaviorStack* pStack;
		uint32_t uiIndex;

		template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
	};
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();
	CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return kCurrentObject; }
	CombatController* GetCombatController() const { return pTree->pController; }

	uint8_t pad00[0x128];
	CombatBehaviorStack::ObjectPtr kCurrentObject;
	uint8_t pad138[0x158 - 0x138];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class RefCounted : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
		if (!uiCount)
			DeleteThis();
	}
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern float AITimer_fTimer;


class CombatObject : public RefCounted
{
public:
	__forceinline void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
};

class CombatCoverEdge
{
public:
	uint8_t pad00[0x10];
};

class CombatCoverLocation : public RefCounted
{
public:
	void UnreserveCoverLocation();
	bool QFlag6e(uint32_t n) const { return ((uint32_t)sFlags6e >> n) & 1; }

	CombatCoverEdge kEdge;
	uint8_t pad20[0x6e - 0x20];
	int16_t sFlags6e;
	uint8_t pad70[0xb0 - 0x70];
	float fHeight;
};

class CombatCoverSearch : public RefCounted
{
};

class CombatCoverSearchResult : public RefCounted
{
public:
	bool GetResult(NiPointer<CombatCoverLocation>& arspLocation);
};

class CombatPathController : public CombatObject
{
};

class CombatEnterCoverPathController : public CombatPathController
{
public:
	CombatEnterCoverPathController(CombatCoverLocation* apLocation, float af1, float af2, float af3, float af4);

	uint8_t pad10[0x40 - 0x10];
};

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT() { kFlags = 0; }

	struct Value
	{
		Value& operator=(T aValue) { iValue = aValue; return *this; }
		T iValue;
	};
	Value kFlags;
};

class CombatAimController : public CombatObject
{
public:
	enum PRIORITY
	{
		PRIORITY_5 = 5
	};

	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf10();
	virtual void CheckExactAim();
	virtual void GetTargetLocation();
	virtual void Update();

	bool QFlag(uint32_t n) const { return (uiFlags >> n) & 1; }
	bool IsNotFlag1() const { return !((uiFlags >> 1) & 1); }

	uint8_t pad10[0x34 - 0x10];
	uint32_t uiFlags;
	AITimer Timer;
};

class CombatDisableAimController : public CombatAimController
{
public:
	CombatDisableAimController(CombatController* apController, PRIORITY aePriority, CombatFlagsT<int> aFlags);

};

class CombatPath : public CombatObject
{
public:
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void Update();
	virtual void Queue();
	virtual void Start();

	void AddPathController(CombatPathController* apController);
	bool IsDoneState() const { return eState == 5 || eState == 6; }
	bool IsDone() const { return eState == 5 || eState == 6; }
	bool IsFailed() const { return eState == 6; }

	uint32_t hActor_iBits;
	uint32_t eState;
	uint32_t eLastState;
};


class CombatCoverUtilities
{
public:
	static void GetConnectedCoverHeight(const CombatCoverEdge& arEdge, float afHeight, const CombatCoverEdge& arConnectedEdge, float afConnectedHeight, unsigned int auiDirection, unsigned char& arucMaxHeight, unsigned char& arucMinHeight);
};

class BSNavmeshCoverEdge
{
public:
	static unsigned char GetCoverHeight(float afHeight, bool abFlag1, bool abFlag2);
};

class AITimeStamp
{
public:
	AITimeStamp() { kValue.f = -3.402823466e+38F; }
	struct { float f; } kValue;
};

class CombatBehaviorContextCover
{
public:
	void ChangeCoverStance(ACTOR_STANCE aeStance, bool abMirrored);
	void StopAttackFromCover();
	bool CheckCoverLocation(const CombatCoverLocation* apLocation) const;

	NiPointer<CombatCoverLocation> spCoverLocation;
	uint8_t pad08[0x18 - 0x08];
	AITimeStamp kStamp18;
};

class CombatBehaviorAccessors
{
public:
	static void Fail();
};

class AITimer
{
public:
	bool IsExpired() const { return AITimer_fTimer - fStartTime >= fEnd; }
	void Start(float afTime) { fStartTime = AITimer_fTimer; fEnd = afTime; }

	float fStartTime;
	float fEnd;
};

extern const float real_ff7fffff;
extern const float fCombatCoverChangePositionNarrowEnterDistance_uValue_str;
extern const float fCombatCoverChangePositionEnterDistance_uValue_str;
extern const float fCombatCoverChangePositionEnterTime_uValue_str;
extern const float fCombatCoverCheckCoverLocationInitialTime_uValue_str;
extern const float fCombatCoverCheckCoverLocationUpdateTime_uValue_str;

class CombatBehaviorChangeCoverPosition
{
public:
	void Update();
	CombatBehaviorContextCover* CombatBehaviorContextChild_GetContext_CombatBehaviorContextCover();   // the context of this behaviour's thread frame (folded, unbound)

	NiPointer<CombatPath> spPath;
	NiPointer<CombatCoverLocation> spCoverLocation;
	unsigned int uiConnectedCoverDirection;
	AITimer CheckCoverLocationTimer;
};

// src: PC_PDB_2019 0x1411c0540
void CombatBehaviorChangeCoverPosition::Update()
{
	spPath->Update();
	if (spPath->eState == 8)
	{
		ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
		CombatBehaviorContextCover* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextCover>();
		if (spattacker.pPointer->uiSitSleepState == 5)
		{
			unsigned char ucminHeight = 0;
			unsigned char ucmaxHeight = 0;
			CombatBehaviorContextCover* pCurrent = CombatBehaviorController_pCurrentThread->kCurrentObject.Get<CombatBehaviorContextCover>();
			CombatCoverUtilities::GetConnectedCoverHeight(pCurrent->spCoverLocation->kEdge, pCurrent->spCoverLocation->fHeight, spCoverLocation->kEdge, spCoverLocation->fHeight, uiConnectedCoverDirection, ucminHeight, ucmaxHeight);
			if (ucminHeight < BSNavmeshCoverEdge::GetCoverHeight(spattacker.pPointer->GetStanceHeight(ActorStance(ACTOR_STANCE_5, false, false)), true, false))
				pContext->ChangeCoverStance(ACTOR_STANCE_4, uiConnectedCoverDirection == 0);
		}
		pContext->StopAttackFromCover();
		spPath->AddPathController(new CombatEnterCoverPathController(spCoverLocation, spCoverLocation->QFlag6e(2) ? fCombatCoverChangePositionNarrowEnterDistance_uValue_str : fCombatCoverChangePositionEnterDistance_uValue_str, fCombatCoverChangePositionEnterTime_uValue_str, -3.402823466e+38F, -3.402823466e+38F));
		if (pContext->spCoverLocation)
		{
			pContext->spCoverLocation->UnreserveCoverLocation();
			pContext->spCoverLocation = 0;
		}
		pContext->kStamp18 = AITimeStamp();
		spPath->Start();
		CheckCoverLocationTimer.Start(fCombatCoverCheckCoverLocationInitialTime_uValue_str);
	}
	else if (spPath->IsDoneState())
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(spPath->IsFailed());
		pThread->Ascend();
	}
	else if (!(real_ff7fffff >= CheckCoverLocationTimer.fEnd) && CheckCoverLocationTimer.IsExpired())
	{
		CombatBehaviorContextCover* pCover = CombatBehaviorContextChild_GetContext_CombatBehaviorContextCover();
		if (!pCover->CheckCoverLocation(spCoverLocation))
			CombatBehaviorAccessors::Fail();
		CheckCoverLocationTimer.Start(fCombatCoverCheckCoverLocationUpdateTime_uValue_str);
	}
}
}   // namespace ns_CombatBehaviorChangeCoverPosition_Update

// @f4 0x1411c1780  game/ai/combat/CombatBehaviorUseCover.cpp:2024
namespace ns_CombatBehaviorBlindFireFromCover_Update {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_15 = 15
};

class BGSEquipIndex
{
public:
	uint32_t uiIndex;
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool IsAttacking(BGSEquipIndex aEquipIndex) const;

	uint8_t pad30[0x134 - 0x30];
	uint32_t uiPad134 : 14;
	uint32_t uiLifeState : 4;
	uint32_t uiPad134b : 14;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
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
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

class CombatState;

struct CombatController
{
	uint8_t pad00[0x48];
	CombatState* pState;
	uint8_t pad50[0x68 - 0x50];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

struct CombatBehaviorStackFrame
{
	uint64_t unk00;
	uint32_t uiDataOffset;
	uint32_t unk0c;
};

struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unk08;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unk14;
	union
	{
		CombatBehaviorStackFrame* pHeap;
		CombatBehaviorStackFrame kLocal[1];
	};

	CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
	template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct ObjectPtr
{
	CombatBehaviorStack* pStack;
	uint32_t uiIndex;

	template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
	bool GetInitialUpdate() const;
	void Ascend();
	ObjectPtr GetCurrentObject() const { return kCurrentObject; }

	uint8_t pad00[0x128];
	ObjectPtr kCurrentObject;
	uint8_t pad138[0x20];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;
extern const float real_ff7fffff;
extern const float fCombatCoverBlindFireSuppressUpdateTime_uValue_str;
extern const BGSEquipIndex BGSEquipIndex_INVALID;

class AITimeStamp
{
public:
	float GetElapsedTime() const { return AITimer_fTimer - fTime; }
	float fTime;
};

class CombatState
{
public:
	AITimeStamp GetLastStamp() const { return kStamp58; }
	uint8_t pad00[0x58];
	AITimeStamp kStamp58;
};

class AITimer
{
public:
	float GetElapsedTime() const { return AITimer_fTimer - fStart; }
	bool IsExpired() const { return GetElapsedTime() >= fDuration; }
	void SetEndTime(float afTime) { fDuration = afTime - fStart; }
	void Start(float afDuration) { fStart = AITimer_fTimer; fDuration = afDuration; }

	float fStart;
	float fDuration;
};

class CombatAIFormulas
{
public:
	static float CalcCoverBlindFireTime();
};

struct CombatSuppressiveFireBehavior
{
	uint64_t unk00;
	uint32_t m_uiRefCount;
	uint8_t pad0c[0x1c - 0xc];
	uint32_t hSuppressor;
	uint32_t hRequester;
};

class CombatBehaviorContextCover
{
public:
	uint64_t spCoverLocation_m_pObject;
	CombatSuppressiveFireBehavior* pData;
};

class CombatBehaviorBlindFireFromCover
{
public:
	void Update();

	uint32_t unk00;
	AITimer kTimer;
	AITimer kBlindFireTimer;
};

// src: PC_PDB_2019 0x1411c1780
void CombatBehaviorBlindFireFromCover::Update()
{
	if (!(real_ff7fffff >= kBlindFireTimer.fDuration))
	{
		ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
		if (kBlindFireTimer.IsExpired())
		{
			CombatBehaviorContextCover* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextCover>();
			if (pContext->pData && pContext->pData->hSuppressor && pContext->pData->m_uiRefCount >= (uint32_t)(pContext->pData->hSuppressor != pContext->pData->hRequester) + 1)
				kBlindFireTimer.SetEndTime(AITimer_fTimer + fCombatCoverBlindFireSuppressUpdateTime_uValue_str);
			else
				CombatBehaviorController_pCurrentThread->Ascend();
		}
		else if (spattacker.pPointer->uiLifeState == 4 || !spattacker.pPointer->IsAttacking(BGSEquipIndex_INVALID))
		{
			CombatBehaviorController_pCurrentThread->Ascend();
		}
	}
	else if (kTimer.IsExpired())
	{
		CombatBehaviorController_pCurrentThread->Ascend();
	}
	else if (!(CombatBehaviorController_pCurrentThread->pTree->pController->pState->GetLastStamp().GetElapsedTime() > kTimer.GetElapsedTime()))
	{
		kBlindFireTimer.Start(CombatAIFormulas::CalcCoverBlindFireTime());
	}
}
}   // namespace ns_CombatBehaviorBlindFireFromCover_Update

// @f4 0x1411c2150  game/ai/combat/CombatBehaviorUseCover.cpp:2200
namespace ns_CombatBehaviorChangeCoverStance_Enter {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm
{
};

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

enum ACTOR_STANCE
{
	ACTOR_STANCE_2 = 2,
	ACTOR_STANCE_3 = 3,
	ACTOR_STANCE_4 = 4,
	ACTOR_STANCE_5 = 5,
	ACTOR_STANCE_6 = 6
};

class ActorStance
{
public:
	ActorStance(ACTOR_STANCE aeStance, bool abFlag, bool abMirrored) : ucStance((uint8_t)aeStance), bFlag(abFlag), bMirrored(abMirrored) {}

	uint8_t ucStance;
	bool bFlag;
	bool bMirrored;
};

class ActorState
{
public:
	bool IsAttackingFromCover() const;

	void* pVtbl;
	uint32_t uiPad08;
	uint32_t uiPad134 : 11;
	uint32_t uiStance : 3;
	uint32_t uiPad134b : 18;
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool IsMirrored() const;
	float GetStanceHeight(const ActorStance& arStance) const;

	uint8_t pad30[0xd0 - 0x30];
	NiPoint3 kLocation;
	uint8_t padDC[0x128 - 0xdc];
	ActorState kActorState;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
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
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};


struct CombatBehaviorStackFrame
{
	uint64_t unk00;
	uint32_t uiDataOffset;
	uint32_t unk0c;
};

struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unk08;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unk14;
	union
	{
		CombatBehaviorStackFrame* pHeap;
		CombatBehaviorStackFrame kLocal[1];
	};

	CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
	template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

	struct ObjectPtr
	{
		CombatBehaviorStack* pStack;
		uint32_t uiIndex;

		template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
	};
};

class CombatState
{
public:
	uint8_t pad00[0x22];
	bool bFlag22;
};

class CombatAimController
{
public:
	virtual void vf00();
	virtual void DeleteThis();
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void vf05();
	virtual void vf06();
	virtual bool vf07(const ActorStance& arStance, const NiPoint3& arLocation);   // +0x38

	bool QFlag(uint32_t n) const { return (Flags >> n) & 1; }

	uint8_t pad08[0x34 - 0x8];
	uint32_t Flags;
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0xb0 - 0x70];
	CombatAimController* pCoverSearch;
	uint8_t padb8[0x178 - 0xb8];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();
	CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return kCurrentObject; }

	uint8_t pad00[0x128];
	CombatBehaviorStack::ObjectPtr kCurrentObject;
	uint8_t pad138[0x158 - 0x138];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatCoverEdge
{
public:
	uint8_t pad00[0x10];
};

class CombatCoverLocation
{
public:
	uint8_t pad00[0x10];
	CombatCoverEdge kEdge;
	uint8_t pad20[0x8c - 0x20];
	NiPoint3 kLocation;
	uint8_t pad98[0xa8 - 0x98];
	bool QFlag(uint32_t n) const { return (uiFlags >> n) & 1; }

	uint32_t eStance;
	uint32_t uiFlags;
};

class CombatCoverUtilities
{
public:
	static bool CheckCoverAngle(const CombatCoverEdge& arEdge, const NiPoint3& arLocation, const NiPoint3& arTarget, bool abHigh, unsigned int auiSide, float afAngle);
};

class CombatBehaviorContextCover
{
public:
	void ChangeCoverStance(ACTOR_STANCE aeStance, bool abMirrored);

	CombatCoverLocation* pCoverLocation;
};

class CombatBehaviorChangeCoverStance
{
public:
	void Enter();
	CombatBehaviorContextCover* CombatBehaviorContextChild_GetContext_CombatBehaviorContextCover();   // the context of this behaviour's thread frame (folded, unbound)
};

// src: PC_PDB_2019 0x1411c2150
void CombatBehaviorChangeCoverStance::Enter()
{
	bool bResult;
	CombatBehaviorContextCover* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextCover>();
	if (pContext->pCoverLocation->QFlag(8))
	{
		ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
		ActorSmartPtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pTree->pController->GetTarget());
		ACTOR_STANCE eStance = (ACTOR_STANCE)spattacker.pPointer->kActorState.uiStance;
		CombatAimController* pSearch = CombatBehaviorController_pCurrentThread->pTree->pController->pCoverSearch;
		const NiPoint3& kTargetLocation = sptarget.pPointer->kLocation;
		if (eStance >= ACTOR_STANCE_2 && eStance <= ACTOR_STANCE_5 && pSearch && pSearch->QFlag(7)
			&& (!spattacker.pPointer->kActorState.IsAttackingFromCover() || pContext->pCoverLocation->QFlag(10)))
		{
			ACTOR_STANCE eNewStance = (ACTOR_STANCE)pContext->pCoverLocation->eStance;
			if (eStance == eNewStance)
			{
				if (eStance == ACTOR_STANCE_4)
				{
					if (pContext->pCoverLocation->QFlag(5))
						eNewStance = ACTOR_STANCE_2;
					else
						eNewStance = pContext->pCoverLocation->QFlag(6) ? ACTOR_STANCE_3 : ACTOR_STANCE_5;
				}
				else
				{
					eNewStance = ACTOR_STANCE_4;
				}
			}
			bool bMirrored = spattacker.pPointer->IsMirrored();
			if (spattacker.pPointer->GetStanceHeight(ActorStance(eNewStance, false, bMirrored)) > 0.0f
				&& CombatCoverUtilities::CheckCoverAngle(pContext->pCoverLocation->kEdge, pContext->pCoverLocation->kLocation, kTargetLocation, eNewStance != ACTOR_STANCE_3, !bMirrored, 0.0f)
				&& ((eNewStance == pContext->pCoverLocation->eStance && bMirrored != pContext->pCoverLocation->QFlag(3))
					|| pSearch->vf07(ActorStance(eNewStance, true, bMirrored), pContext->pCoverLocation->kLocation))
				&& eNewStance != ACTOR_STANCE_6)
			{
				CombatBehaviorContextChild_GetContext_CombatBehaviorContextCover()->ChangeCoverStance(eNewStance, bMirrored);
				bResult = true;
			}
			else
				bResult = false;
		}
		else
			bResult = false;
	}
	else
		bResult = false;
	if (!bResult)
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace ns_CombatBehaviorChangeCoverStance_Enter

// @f4 0x1411c24d0  game/ai/combat/CombatBehaviorUseCover.cpp:2248
namespace ns_CombatBehaviorChangeCoverStance_Update {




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
};

// Combat state of one actor (the names are from the symbols).
class CombatController
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    BSPointerHandle<Actor> hAttacker;  // +068
    BSPointerHandle<Actor> hTarget;    // +06C
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    uint64_t uiUnknown128;  // meaning unknown
    uint64_t uiUnknown130;  // meaning unknown
    uint64_t uiUnknown138;  // meaning unknown
    uint64_t uiUnknown140;  // meaning unknown
    uint64_t uiUnknown148;  // meaning unknown
    uint64_t uiUnknown150;  // meaning unknown
    uint64_t uiUnknown158;  // meaning unknown
    uint64_t uiUnknown160;  // meaning unknown
    uint64_t uiUnknown168;  // meaning unknown
    uint64_t uiUnknown170;  // meaning unknown
    NiPointer<Actor> spCachedAttacker; // +178

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
};

class CombatBehaviorController
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    CombatController* pCombatController;  // +068
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    uint64_t uiUnknown128;  // meaning unknown
    uint64_t uiUnknown130;  // meaning unknown
    uint64_t uiUnknown138;  // meaning unknown
    uint64_t uiUnknown140;  // meaning unknown
    uint64_t uiUnknown148;  // meaning unknown
    uint64_t uiUnknown150;  // meaning unknown
    CombatBehaviorController* pController;          // +158

    void Ascend();
    bool GetInitialUpdate() const;
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class CombatBehaviorChangeCoverStance : public CombatBehaviorAction
{
public:
    void Update();
};

// src: PC_PDB_2019 0x1411c24d0
void CombatBehaviorChangeCoverStance::Update()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());

    if (!CombatBehaviorController_pCurrentThread->GetInitialUpdate() && !spattacker.pObject->IsMovementAnimationDriven())
        CombatBehaviorController_pCurrentThread->Ascend();
}
}   // namespace ns_CombatBehaviorChangeCoverStance_Update

// @f4 0x1411c25b0  game/ai/combat/CombatBehaviorUseCover.cpp:2258
namespace ns_CombatBehaviorChangeCoverDirection_Enter {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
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
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class NiPoint3 {
public:
  float x, y, z;
};
class Actor : public TESObjectREFR {
public:
  char refState[0x134 - sizeof(TESObjectREFR)];
  unsigned movementFlags;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class NiPoint3;
struct CombatState;
struct CombatState {
  bool GetTargetLastSuspectedLocation(NiPoint3 &) const;
  char targetInformation[0x58];
  AITimeStamp fLastAttackTimeStamp;
};
struct CombatAimController;
struct CombatController {
  char behaviorState[0x48];
  CombatState *pCombatState;
  CombatState *GetState() const { return pCombatState; }
  char steering[0x18];
  unsigned hAttacker, hTarget;
  char aimState[0x40];
  CombatAimController *pActiveAimController;
  char actorState[0xc0];
  struct ActorPointer {
    Actor *ptr;
    operator Actor *() const { return ptr; }
  };
  ActorPointer spCachedAttacker, spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
  CombatController *GetCombatController() const { return pCombatController; }
};
template <uint32_t N> class BSTSmallArrayHeapAllocator {
public:
  void *GetBuffer() const { return bLocal ? (void *)&acLocal : pHeap; }

  uint32_t uiCapacity : 31;
  uint32_t bLocal : 1;
  union {
    void *pHeap;
    char acLocal[N];
  };
};

struct CombatBehaviorStack {
  char *pBuffer;
  unsigned uiBufferSize, uiSize;
};
class CombatBehaviorTreeNode;
struct CombatBehaviorThread {
  struct StackFrame {
    const CombatBehaviorTreeNode *node;
    unsigned offset;
  };
  struct ObjectPtr {
    CombatBehaviorThread *pThread;
    unsigned uiStackIndex;
    template <class T> T *GetObject() const {
      return reinterpret_cast<T *>(pThread->GetStackObject(uiStackIndex));
    }
  };
  CombatBehaviorStack Stack;
  struct FrameArray : BSTSmallArrayHeapAllocator<0x100> {
    unsigned uiSize;
    const StackFrame &operator[](unsigned i) const {
      return static_cast<const StackFrame *>(GetBuffer())[i];
    }
  };
  FrameArray StackFrameArray;
  unsigned uiStackPosition;
  ObjectPtr ContextPtr;
  ObjectPtr GetContext() const { return ContextPtr; }
  const StackFrame &GetFrame(unsigned i) const { return StackFrameArray[i]; }
  char *GetStackObject(unsigned i) const {
    return Stack.pBuffer + GetFrame(i).offset;
  }
  char executionState[0x20];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
void CombatBehaviorThread_Ascend(CombatBehaviorThread *);

struct AITimer {
  float fStartTime, fTargetTime;
  void start(float interval) {
    fStartTime = AITimer_fTimer;
    fTargetTime = interval;
  }
};

struct CombatCoverEdge {
  char data[0x70];
};
struct CombatCoverLocation {
  char base[16];
  CombatCoverEdge CoverEdge;
  NiPoint3 CoverLocation, AttackLocation;
  char angles[16];
  int eActorStance;
  bool attacking() const {
    switch (eActorStance) {
    case 2:
    case 3:
    case 4:
    case 5:
      return true;
    default:
      return false;
    }
  }
};
struct CombatBehaviorContextCover {
  CombatCoverLocation *spCoverLocation;
};
struct CoverStance {
  unsigned char stance;
  bool attack, mirrored;
};
struct CombatAimController {
  struct Methods {
    void *methods[7];
    bool (*change)(CombatAimController *, const CoverStance &,
                   const NiPoint3 &);
  } *methods;
  char state[0x2c];
  unsigned flags;
  bool canChange() const { return !!((flags >> 7) & 1); }
};
extern const float real_bf800000, real_3f800000;
extern const float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z, fCombatCoverChangeDirectionAngle_uValue_str,
    DEG_1_CombatBehaviorUseCover, fCombatCoverChangeDirectionWaitTime_uValue_str;
extern bool Actor_IsMirrored(const Actor *);
extern float CombatCoverEdge_GetHeadingDelta(const CombatCoverEdge *, const NiPoint3 &,
                           const NiPoint3 &);
extern CombatBehaviorContextCover *CombatBehaviorContextChild_GetContext_CombatBehaviorContextCover(void *);
extern void CombatBehaviorContextCover_ChangeCoverStance(CombatBehaviorContextCover *, int, bool);
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
class CombatBehaviorChangeCoverDirection {
public:
  CombatBehaviorContextCover *GetContext() const {
    return CombatBehaviorController_pCurrentThread->GetContext().GetObject<CombatBehaviorContextCover>();
  }
  AITimer WaitTimer;
  void Enter();
};
// src: PC_PDB_2019 0x1411c25b0
void CombatBehaviorChangeCoverDirection::Enter() {
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));

  Actor *attacker = spattacker.actor;
  CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
  CombatBehaviorContextCover *context = GetContext();
  NiPoint3 targetLocation = {NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z};
  unsigned stance = (attacker->movementFlags >> 11) & 7;
  bool changed = false;
  if (stance >= 2 && stance <= 3 && context->spCoverLocation &&
      thread->pController->GetCombatController()
          ->GetState()
          ->GetTargetLastSuspectedLocation(targetLocation)) {
    bool mirrored = Actor_IsMirrored(attacker);
    float sign = mirrored ? real_bf800000 : real_3f800000;
    CombatCoverLocation *cover = context->spCoverLocation;
    float angle = CombatCoverEdge_GetHeadingDelta(&cover->CoverEdge,
                                cover->attacking() ? cover->AttackLocation
                                                   : cover->CoverLocation,
                                targetLocation);
    if (angle * sign > DEG_1_CombatBehaviorUseCover * fCombatCoverChangeDirectionAngle_uValue_str) {
      CombatAimController *aim =
          CombatBehaviorController_pCurrentThread->pController->pCombatController->pActiveAimController;
      if (aim && aim->canChange()) {
        CoverStance next = {static_cast<unsigned char>(stance), true,
                            !mirrored};
        if (aim->methods->change(aim, next,
                                 context->spCoverLocation->AttackLocation)) {
          CombatBehaviorContextCover_ChangeCoverStance(CombatBehaviorContextChild_GetContext_CombatBehaviorContextCover(this), stance, !mirrored);
          WaitTimer.start(fCombatCoverChangeDirectionWaitTime_uValue_str);
          changed = true;
        }
      }
    }
  }
  if (!changed) {
    CombatBehaviorThread *current = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(current, true);
    CombatBehaviorThread_Ascend(current);
  }
}
}   // namespace ns_CombatBehaviorChangeCoverDirection_Enter

// @f4 0x1411c2860  game/ai/combat/CombatBehaviorUseCover.cpp:2291
namespace ns_CombatBehaviorChangeCoverDirection_Update {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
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
    TESObjectCELL* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    TESBoundObject* pUnknown0E0;
    void* pUnknown0E8;
    LOADED_REF_DATA* pUnknown0F0;
    BGSInventoryList* pUnknown0F8;
    ExtraDataList* pUnknown100;
    void* pUnknown108;
};


class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
public:
    // Bits 25-27 of the first flags word.
    unsigned int GetFlags1Bits25() const { return (uiFlags1 >> 25) & 7; }

    unsigned int uiFlags1;    // +0x08
    unsigned int uiFlags2;    // +0x0c
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    bool IsMovementAnimationDriven() const;
};

class HandleManager;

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

class CombatState;

class CombatGroup;
class CombatInventory;
class CombatBlackboard;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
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
    CombatGroup* pUnknown040;
    CombatState* pCombatState;                // +0x048
    CombatInventory* pUnknown050;
    CombatBlackboard* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    TESCombatStyle* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    CombatAimController* pUnknown0B0;
    CombatAimController* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    CombatViewController* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    CombatArea* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    CombatTargetSelector* pUnknown118;
    CombatTargetSelector* pUnknown120;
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
    CombatBehaviorThread* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    void Ascend();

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
    CombatBehaviorThread* pUnknown128;
    void* pUnknown130;
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimer {
public:
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }

    float fStartTime;
    float fDuration;
};

class CombatBehaviorContextCover;

template <class T>
class CombatBehaviorContextAction {
};

class CombatBehaviorChangeCoverDirection : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void Update();

    AITimer WaitTimer;    // +0x00
};

// src: PC_PDB_2019 0x1411c2860
void CombatBehaviorChangeCoverDirection::Update()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    if (WaitTimer.IsExpired() && !spattacker->IsMovementAnimationDriven()) {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorChangeCoverDirection_Update

// @f4 0x1411c2b60  game/ai/combat/CombatBehaviorUseCover.cpp:160
namespace ns_CombatBehaviorTreeUseCover_Initialize {
// Builds the cover behavior tree (find cover, wait, attack from cover).
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& BSFixedString_operator_assign_2(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

class CombatBehaviorContextCover {
public:
    bool CheckShouldFail() const;
    bool CheckAtCoverLocation() const;
    float CalcBlindFireChance() const;
    float GetTimeInCover() const;
};

class GameSettingCollection;
template <class T> class SettingT {
public:
    void* vtable;
    float value;
};
float GetGameSettingValue_float(SettingT<GameSettingCollection>* setting);
extern SettingT<GameSettingCollection> fCombatCoverWaitTimeShort;
extern float fCombatCoverEnteredCoverRecentlyTime_uValue_str;
class CombatBehaviorTreeNode_ctor_;
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode_ctor_* parent, CombatBehaviorTreeNode_ctor_* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_ctor_ {
public:
    CombatBehaviorTreeNode_ctor_() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_ctor_* parent;
    CombatBehaviorTreeNode_ctor_** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_ctor_ TreeNode;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
};

class CombatBehaviorForceFail;
class CombatBehaviorBlindFireFromCover;
class CombatBehaviorAttackFromCover;
class CombatBehaviorWaitBehindCover;
class CombatBehaviorLoop;
class CombatBehaviorFindCover;
class CombatBehaviorSequence;
class RandomChoiceChildSelector;
template <class S> class CombatBehaviorChildSelector;
struct OpLessThan {};
struct OpNot {};
template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F>
class CombatBehaviorFunc {
public:
    CombatBehaviorFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f) : func(f) {}
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class A, class B, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const A& a, const B& b) : left(a), right(b) {}
    A left;
    B right;
};
template <class A, class Op>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const A& a) : arg(a) {}
    A arg;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A>
class CombatBehaviorTreeNodeObject1 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject1(A a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class C>
class CombatBehaviorTreeCreateContextNode : public TreeNode {
public:
    CombatBehaviorTreeCreateContextNode() {}
    virtual void Unk00();
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_CombatBehaviorTree_AddNode {
public:
    TreeBuilder_CombatBehaviorTree_AddNode(const char* name, TreeNode* node) throw();
    ~TreeBuilder_CombatBehaviorTree_AddNode() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_comma(const TreeBuilder_CombatBehaviorTree_AddNode& sibling) throw();
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_index(const TreeBuilder_CombatBehaviorTree_AddNode& children) throw();
    TreeNode* CombatBehaviorTree_TreeBuilder_GetNode() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_CombatBehaviorTree_AddNode TreeBuilder;
void CombatBehaviorTree_CreateTree(CombatBehaviorTree* tree, TreeNode* root) throw();
TreeNode* CombatBehaviorTree_CreateLink(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class C>
inline TreeNode* CreateContext() {
    return new CombatBehaviorTreeCreateContextNode<C>;
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A>
inline NodeHolder CreateHeld1(A arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateConditional(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    node->name.BSFixedString_operator_assign_2(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

template <class T, class A>
inline TreeNode* CreateObject1(const A& arg) {
    return new CombatBehaviorTreeNodeObject1<T, A>(arg);
}

template <class T, class E, class A, class B>
inline TreeBuilder CreateConditional2(const char* name, const A& a, B b, bool flag, TreeNode* child) {
    E e(a, b);
    TreeNode* node = new CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<E> >(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    node->name.BSFixedString_operator_assign_2(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

template <class T, class F, class A>
inline TreeNode* CreateObjectFunc1(F f, A a) {
    CombatBehaviorFunc1<F, A> e(f, a);
    return new CombatBehaviorTreeNodeObject1<T, CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > >(e);
}

typedef bool (CombatBehaviorContextCover::*CoverTestFunc)() const;
typedef float (CombatBehaviorContextCover::*CoverValueFunc)() const;
typedef CombatBehaviorMemberFunc<CombatBehaviorContextCover, CoverTestFunc> CoverTest;
typedef CombatBehaviorMemberFunc<CombatBehaviorContextCover, CoverValueFunc> CoverValue;
typedef CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*> SettingFunc;
typedef CombatBehaviorExpression<SettingFunc> SettingValue;
typedef CombatBehaviorBinaryExpression<CoverValue, float, OpLessThan> CoverLess;
typedef CombatBehaviorUnaryExpression<CoverTest, OpNot> CoverNot;

void CombatBehaviorTreeUseCover_Initialize(CombatBehaviorTree* tree) {
    float waitTime = fCombatCoverEnteredCoverRecentlyTime_uValue_str;
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Cover Context", CreateContext<CombatBehaviorContextCover>()).CombatBehaviorTree_TreeBuilder_operator_index(
            TreeBuilder("Find Cover Sequence", CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                CreateConditional<CombatBehaviorFindCover, CombatBehaviorExpression<CoverNot> >("Find Cover", CoverNot(CoverTest(&CombatBehaviorContextCover::CheckAtCoverLocation)), false, CreateObject<CombatBehaviorFindCover>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                    TreeBuilder("Use Cover Loop", CreateObject<CombatBehaviorLoop>()).CombatBehaviorTree_TreeBuilder_operator_index(
                        TreeBuilder("Wait Behind Cover", CreateObject<CombatBehaviorWaitBehindCover>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                            TreeBuilder("Move In Cover After Wait Link", CombatBehaviorTree_CreateLink("MoveInCover"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                            CreateConditional2<CombatBehaviorWaitBehindCover, CoverLess>("Wait Before Attack", CoverValue(&CombatBehaviorContextCover::GetTimeInCover), waitTime, false, CreateObjectFunc1<CombatBehaviorWaitBehindCover>(GetGameSettingValue_float, &fCombatCoverWaitTimeShort))).CombatBehaviorTree_TreeBuilder_operator_comma(
                            CreateValueNode<CombatBehaviorChildSelector<RandomChoiceChildSelector>, float, CombatBehaviorExpression<CoverValue> >("Cover Attack Selector", CoverValue(&CombatBehaviorContextCover::CalcBlindFireChance), CreateObject<CombatBehaviorChildSelector<RandomChoiceChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                                TreeBuilder("Attack From Cover", CreateObject<CombatBehaviorAttackFromCover>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                    TreeBuilder("Blindfire From Cover", CreateObject<CombatBehaviorBlindFireFromCover>())))).CombatBehaviorTree_TreeBuilder_operator_comma(
                            TreeBuilder("Move In Cover After Attack Link", CombatBehaviorTree_CreateLink("MoveInCover"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                            CreateConditional<CombatBehaviorForceFail, CombatBehaviorExpression<CoverTest> >("Check Should Fail", CoverTest(&CombatBehaviorContextCover::CheckShouldFail), false, CreateObject<CombatBehaviorForceFail>()))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeUseCover_Initialize

// @f4 0x1411c56b0  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_float {
// CombatBehaviorTree_AddConditionalSequenceNode_float: creates a node with CombatBehaviorTree_CreateConditionalNode_OpLessThan, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that CombatBehaviorTree_AddNode fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void BSFixedString_operator_assign_2(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct Node
{
    uint8_t unknown000[0x8];
    BSFixedString name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_ConditionalNode_s[];   // "ConditionalNode - %s"
Node* CombatBehaviorTree_CreateConditionalNode_OpLessThan(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(Node* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode_float(Result* result, const char* apName, Creator* arCondition, Context* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_OpLessThan(arCondition, 0);
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ConditionalNode_s, apName);
    node->name.BSFixedString_operator_assign_2(BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_float

// @f4 0x1411c5760  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover {
// CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover: creates a node with CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that CombatBehaviorTree_AddNode fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void BSFixedString_operator_assign_2(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct Node
{
    uint8_t unknown000[0x8];
    BSFixedString name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_ConditionalNode_s[];   // "ConditionalNode - %s"
Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(Node* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover(Result* result, const char* apName, Creator* arCondition, Context* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover(arCondition, 0);
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ConditionalNode_s, apName);
    node->name.BSFixedString_operator_assign_2(BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover

// @f4 0x1411c5810  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorUnaryExpression {
// CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorUnaryExpression: creates a node with CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorContextCover, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that CombatBehaviorTree_AddNode fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void BSFixedString_operator_assign_2(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct Node
{
    uint8_t unknown000[0x8];
    BSFixedString name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_ConditionalNode_s[];   // "ConditionalNode - %s"
Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorContextCover(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(Node* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorUnaryExpression(Result* result, const char* apName, Creator* arCondition, Context* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorContextCover(arCondition, 0);
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ConditionalNode_s, apName);
    node->name.BSFixedString_operator_assign_2(BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorUnaryExpression

// @f4 0x1411c6750  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorUseCover {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
class CombatPathingGoalPolicyFindFlankCover {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorUseCover(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorUseCover

// @f4 0x1411c6840  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorUseCover_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
class CombatPathingGoalPolicyStandard {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorUseCover_2(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorUseCover_2

// @f4 0x1411c6d70  game/ai/combat/CombatPathUtilities.h:56
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindFlankCover_CombatBehaviorUseCover {
struct Flags {
    int64_t val;
};

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags);
    long uiRefCount;
};

struct SmartPtr {
    CombatPathingRequest* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct CombatCoverSearch {
    virtual void V0();
    virtual void ReleaseThis();
    long m_uiRefCount;
};

struct SmartPtr2 {
    CombatCoverSearch* ptr;
    SmartPtr2(const SmartPtr2& o) {
        CombatCoverSearch* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->m_uiRefCount);
        }
        ptr = p;
    }
    ~SmartPtr2() {
        if (ptr && _InterlockedDecrement(&ptr->m_uiRefCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStd {
    uint64_t u00;
    uint64_t u08;
    uint32_t f0;
    uint8_t f4;
    SearchStd() : u00(0), u08(0), f0(0x10000), f4(0) {}
};

struct DestNone {
    DestNone() {}
};

struct CombatPathingGoalPolicyFindFlankCover {
    uint64_t u00;
    SmartPtr2 sp08;
    float fThreatHeading;
    CombatPathingGoalPolicyFindFlankCover(const CombatPathingGoalPolicyFindFlankCover& o) : u00(o.u00), sp08(o.sp08), fThreatHeading(o.fThreatHeading) {}
};
struct Req {
    SmartPtr sp;
    CombatPathingGoalPolicyFindFlankCover goal;
    SearchStd search;
    Req(const CombatPathingGoalPolicyFindFlankCover& g, const SearchStd& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover(void* actor, const Req& req, const DestNone& dest, Flags flags);
// src: PC_PDB_2019 0x1411c6d70
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindFlankCover_CombatBehaviorUseCover(void* apActor, const CombatPathingGoalPolicyFindFlankCover& arGoalPolicy, Flags aParameters) {
    Req req(arGoalPolicy, SearchStd());
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover(apActor, req, DestNone(), aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindFlankCover_CombatBehaviorUseCover

// @f4 0x1411c81c0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_8f78da28 {
struct Flagged {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Object {
    uint8_t unk00[0x94];
    float value;               // +0x94
};

struct Target {
    uint8_t unk00[0x20];
    Object* object;  // +0x20
};

struct Entry {
    Flagged* owner;  // +0x00
    uint8_t unk08[0x18];
    Target* target;  // +0x20
};

extern float fCombatCoverAttackLocationThreatenedLastAttackTime_uValue_str;

template <class T>
class Iter {
public:
    explicit Iter(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray {
    Iter<Entry> begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return Iter<Entry>(first);
    }
    Iter<Entry> end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter<Entry>(last);
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor {
    uint32_t operator()(Entry& a_entry) const
    {
        Object* object = a_entry.target->object;
        if (!object) {
            return 1;
        }
        return !(object->value < fCombatCoverAttackLocationThreatenedLastAttackTime_uValue_str * 1000.0f);
    }
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock();
    EntryArray* GetEquippedItemArray();
    uint32_t ForEachEquippedItem(uint8_t a_kind, const Functor& a_functor);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Runs the functor on every equipped item of that form type until it says stop, under the process lock;
// the functor stops at the first item whose object's value is below the game setting at fCombatCoverAttackLocationThreatenedLastAttackTime_uValue_str times 1000.
uint32_t AIProcess::ForEachEquippedItem(uint8_t aeFormType, const Functor& arFunctor)
{
    BSAutoLock<BSSpinLock> guard(GetEquippedItemArrayLock());
    EntryArray* entries = GetEquippedItemArray();
    uint32_t result;
    if (entries) {
        result = 1;
        for (Entry& entry : *entries) {
            if (entry.owner->kind == aeFormType) {
                result = arFunctor(entry);
            } else {
                result = 1;
            }
            if (result != 1) {
                break;
            }
        }
    } else {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_8f78da28

// @f4 0x1411c8920  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatMovementEvent {
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray_CombatDelegateBase(void* object, void* argument);

extern uint32_t CombatEventT_CombatMovementEvent_uiEventID;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock {
    ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~ScopedSpinLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct CombatEventSource {
    uint64_t header;
    uint32_t unk08;
    uint32_t Map_uiSize;
    uint32_t Map_uiFree;
    uint32_t Map_uiLastFree;
    HashEntry* Map_pTerminator;
    uint64_t unk20;
    HashEntry* Map_pTable;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        HashEntry* result = 0;
        if (Map_pTable) {
            HashEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
};

bool CombatEventSource_IsRegistered_CombatMovementEvent(CombatEventSource* table, void* arDelegate)
{
    ScopedSpinLock guard(&table->lock);
    uint32_t key = CombatEventT_CombatMovementEvent_uiEventID;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    }
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatMovementEvent

// @f4 0x1411c8a20  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatMovementEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatMovementEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatMovementEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    TableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    TableEntry* Map_pTable;
    BSSpinLock lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (Map_pTable) {
            TableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatMovementEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatMovementEvent_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(list, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                Callback* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatMovementEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatMovementEvent

// @f4 0x1411cbab0
namespace ns_CombatBehaviorAttackFromCover_dtor {
class CombatBehaviorThread;
class CombatPtr { public: const void* pPointer; unsigned int uiOffset; };
CombatPtr* CombatPtr_ctor_CombatBehaviorThread(CombatPtr*,CombatBehaviorThread*,const void*);
template<class T,class Event> struct CombatBehaviorEventSink;
class CombatEventSource {
    template<class T,class Event> friend struct CombatBehaviorEventSink;
protected:
    void Unregister(unsigned int,const CombatPtr&);
};
class CombatController : public CombatEventSource {};
struct CombatBehaviorController {
    unsigned char state[104];
    CombatController* pCombatController;
};
class CombatBehaviorThread {
public:
    unsigned char state[344];
    CombatBehaviorController* pController;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern unsigned int CombatEventT_CombatActorHitEvent_uiEventID,CombatEventT_CombatSuppressiveFireRequest_uiEventID;
struct CombatSuppressiveFireRequest;
struct CombatActorHitEvent;
template<class Event> struct CombatEventID;
template<> struct CombatEventID<CombatSuppressiveFireRequest> { static unsigned int Get() { return CombatEventT_CombatSuppressiveFireRequest_uiEventID; } };
template<> struct CombatEventID<const CombatActorHitEvent> { static unsigned int Get() { return CombatEventT_CombatActorHitEvent_uiEventID; } };
template<class T,class Event> struct CombatBehaviorEventSink {
    __forceinline ~CombatBehaviorEventSink() {
        CombatBehaviorThread* thread=CombatBehaviorController_pCurrentThread;
        T* owner=static_cast<T*>(this);
        CombatEventSource* source=thread->pController->pCombatController;
        CombatPtr pointer;
        const CombatPtr& value=*CombatPtr_ctor_CombatBehaviorThread(&pointer,thread,owner);
        source->Unregister(CombatEventID<Event>::Get(),value);
    }
};
class CombatBehaviorContextCover;
template<class Context> struct CombatBehaviorContextAction {};
class CombatPath {
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    volatile long refCount;
};
template<class T> struct NiPointer {
    ~NiPointer() {
        T* value=pointer;
        if(value) {
            uint32_t count=_InterlockedDecrement(&value->refCount);
            if(count==0) value->DeleteThis();
        }
    }
    T* pointer;
};
struct AITimer { float fStartTime,fTargetTime; };
class CombatBehaviorAttackFromCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
    public CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatSuppressiveFireRequest>,
    public CombatBehaviorEventSink<CombatBehaviorAttackFromCover,const CombatActorHitEvent> {
public:
    ~CombatBehaviorAttackFromCover();
    AITimer WaitTimer,AttackTimer;
    NiPointer<CombatPath> spPath;
};
// src: PC_PDB_2019 0x1411cbab0
CombatBehaviorAttackFromCover::~CombatBehaviorAttackFromCover() {}

}   // namespace ns_CombatBehaviorAttackFromCover_dtor

// @f4 0x1411cef00  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class BSPathingRequest {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            Unk00(1);
    }

    uint32_t uiRefCount;                 // 0x08  reference count
};

// Owning reference to a Shared.
struct SharedRef {
    SharedRef(BSPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    BSPathingRequest* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct BSPathingSolution {
    uint32_t uiRefCount;                 // 0x00  reference count
};

BSPathingSolution* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(BSPathingSolution* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(BSPathingSolution* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->uiRefCount));
    }
    ~RequestRef()
    {
        BSPathingSolution* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    BSPathingSolution* request;
};

// The object whose first field the request is made for.
struct Source {
    BSPathingRequest* target;       // 0x00
};

struct Queue;
struct Handler;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf070  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindFlankCover {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct BSPathingSolution {
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(BSPathingSolution* object);

inline void BSPathingSolution::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    BSPathingSolution* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct BSPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    BSPathingRequest* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindFlankCover(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf3d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class __declspec(novtable) CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    unsigned refCount;
};
class CombatPathController;
class __declspec(novtable) CombatPath : public CombatObjectBase {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    CombatPathController* spPathController;
    int Flags;
};
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatAimController;
class CombatSuppressiveFireBehavior;
class __declspec(novtable) CombatCoveredPath : public CombatPath {
    int eInternalState;
    CombatPath* spCoveredPath;
    CombatCoverLocation* spCoverLocation;
    CombatCoverSearchResult* spCoverSearchResult;
    CombatAimController* spAimController;
    CombatSuppressiveFireBehavior* spSuppressiveFireBehavior;
    AITimer CoverTimer;
};
extern void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(void*);
template<class Path> class __declspec(novtable) CombatSharedPathT : public Path {
    void* spPath;
    Path* spMeetPartnerPath;
    Path* spPartnerPath;
    Path* spPartnerFollowPath;
    void* spMovementRequest;
    struct { BSTArrayHeapAllocator storage; BSTArrayBase count; } PartnerArray;
    int eInternalState, InternalFlags;
    AITimer UpdateTimer;
    float fPathLength, fFollowPathLength;
public:
    CombatSharedPathT() { CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();
};
class CombatPathingRequest;
class CombatCoverSearch;
class CombatPathingGoalPolicyFindFlankCover {
public:
    CombatPathingGoalPolicyFindFlankCover() : pRequest(0), pCover(0) {}
    CombatPathingRequest* pRequest;
    CombatCoverSearch* pCover;
    unsigned char flankState[8];
};
class CombatNavmeshSearch;
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatNavmeshSearch* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template<class Goal, class Search>
class CombatPathRequestGeneric {
    CombatPathingRequest* pRequest;
    Goal GoalData;
    Search SearchData;
public:
    CombatPathRequestGeneric() : pRequest(nullptr) {}
};
class CombatPathDestinationNone {};

template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SharedPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1411cf3d0
CombatObjectBase* BSTDerivedCreator<SharedPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(SharedPath), 0, false);
    return new (storage) SharedPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411cf660  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
class MemoryManager;
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

class CombatPathingRequest;
extern void CombatPathingRequest_ctor(CombatPathingRequest*);

class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    char pathingState[0x138];
};
class __declspec(novtable) CombatPathingRequest : public BSPathingRequest {
public:
    CombatPathingRequest() { CombatPathingRequest_ctor(this); }
    char combatState[0x28];
};

class CombatCoverSearch;
class CombatPathingGoalPolicyFindFlankCover {
public:
    CombatPathingGoalPolicyFindFlankCover() : pRequest(0), pCover(0) {}
    CombatPathingRequest* pRequest;
    CombatCoverSearch* pCover;
    unsigned char flankState[8];
};
class CombatNavmeshSearch;
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatNavmeshSearch* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template<class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual ~CombatPathingRequestGeneric();
    Goal GoalData;
    Search SearchData;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover,
                                    CombatPathingSearchPolicyStandard> FlankRequest;
template<class Derived, class Base> class BSTDerivedCreator;
template<> class BSTDerivedCreator<FlankRequest, BSPathingRequest> {
public:
    virtual BSPathingRequest* Create() const;
};

// src: PC_PDB_2019 0x1411cf660
BSPathingRequest* BSTDerivedCreator<FlankRequest, BSPathingRequest>::Create() const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(FlankRequest), 0, false);
    return new (storage) FlankRequest;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d0580  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorFindCover {
// Serialized behavior-tree node stream: grows by the node size, then the new record is built in place.
struct CombatBehaviorThread
{
    char* Stack_pBuffer;                     // 0x00
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;                   // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t uiStackPosition;          // 0x120

    void CombatBehaviorStack_CheckBuffer(uint32_t size) throw();
};

void CombatBehaviorFindCover_Enter(void* p) throw();

struct Quad_1411d0580
{
    Quad_1411d0580() throw() : a(0), b(0), c(0), d(0) {}
    void* a;                        // 0x00
    void* b;                        // 0x08
    void* c;                        // 0x10
    void* d;                        // 0x18
};

struct Range_1411d0580
{
    Range_1411d0580() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
    float lo;
    float hi;
};

struct State_1411d0580
{
    State_1411d0580() throw() : e(0) {}
    Quad_1411d0580 quad;            // 0x00
    void* e;                        // 0x20
    Range_1411d0580 range;          // 0x28
};

// CombatBehaviorFindCover-style record (0x38 bytes) built from the evaluated expression value.
struct Record_1411d0580
{
    explicit Record_1411d0580(float f) throw() { value = f; }
    State_1411d0580 state;          // 0x00
    float value;                    // 0x30
    char pad34[4];
};

// CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<...>>>
struct Node_1411d0580
{
    char pad00[0x28];
    float (*func)(void*) throw();   // 0x28
    void* obj;                      // 0x30

    void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorFindCover(CombatBehaviorThread* s);
};

void Node_1411d0580::CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorFindCover(CombatBehaviorThread* apThread)
{
    uint32_t newPos = apThread->Stack_uiSize + 0x38;
    apThread->CombatBehaviorStack_CheckBuffer(newPos);
    uint32_t old = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newPos;
    new (apThread->Stack_pBuffer + old) Record_1411d0580(func(obj));
    CombatBehaviorFindCover_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorFindCover

// @f4 0x1411d0c10  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: RTTI (class key)
class CombatSuppressiveFireRequest;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float AITimer_fTimer;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover(); }

    // CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,CombatSuppressiveFireRequest>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover();
};

// A behavior that waits behind cover.  src: RTTI (name); layout src: reasoned
class CombatAimController;
class CombatPath;
class CombatBehaviorWaitBehindCover : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest> {
public:
    CombatBehaviorWaitBehindCover() : first(0), second(0), startTime(AITimer_fTimer), doneTime(-FLT_MAX) {}

    // CombatBehaviorWaitBehindCover::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorWaitBehindCover_Enter();
    void Enter() { CombatBehaviorWaitBehindCover_Enter(); }

    CombatAimController* first;
    CombatPath* second;
    float startTime;  // src: reasoned (now)
    float doneTime;  // src: reasoned (-FLT_MAX: never)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorWaitBehindCover>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorWaitBehindCover))) CombatBehaviorWaitBehindCover;
    thread->GetObject<CombatBehaviorWaitBehindCover>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_Enter

// @f4 0x1411d1190  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Exit {

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorCoverRush {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        NiPointer<NiRefObject> object08;
        uint8_t pad10[0x8];
    };
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::Exit(CombatBehaviorThread* apThread)
{
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorCoverRush::Context) + 3) & ~3u;
    CombatBehaviorCoverRush::Context* context = reinterpret_cast<CombatBehaviorCoverRush::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Exit

// @f4 0x1411d3ef0  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_LoadGame {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion();
    void LoadDataEndian(void* apDst, uint32_t auiSize, uint32_t auiElemSize);
    bool LoadFormID(uint32_t& aruiFormID);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class CombatBehaviorTreeNode;

class CombatBehaviorContextBase {};

template <class DerivedT, class BaseT>
class CombatBehaviorStaticBlackboardBase {};

template <class T>
class CombatStaticBlackboardMemberArray {
public:
    uint64_t aBase[3];
    uint32_t uiDataSize;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};

class BGSSaveGameBuffer;
class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;

class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                long c = _InterlockedDecrement(&pOld->uiRefCount);
                if (c == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray* GetSingletonArray();
struct CoverDistanceRange {
    __forceinline CoverDistanceRange() : fMin(-3.402823466e+38f), fMax(-3.402823466e+38f) {}
    float fMin;
    float fMax;
};

class CombatBehaviorContextCover : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase> > {
public:
    __forceinline CombatBehaviorContextCover() : usFlags(0), ucFlags(0) {}
    void LoadGame(BGSLoadFormBuffer* apBuffer);

    CombatSmartPtr<CombatObject> spCoverLocation;
    CombatSmartPtr<CombatObject> spCoverPoint;
    CoverDistanceRange kRangeA;
    CoverDistanceRange kRangeB;
    uint16_t usFlags;
    uint8_t ucFlags;
};

class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CheckBuffer(uint32_t auiNewSize);
};

class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1411d3ef0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + ((static_cast<uint32_t>(sizeof(CombatBehaviorContextCover)) + 3) & ~3U)) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextCover();
    reinterpret_cast<CombatBehaviorContextCover*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apLoadGameBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_LoadGame

// @f4 0x1411d4430  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;


// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown1411d4430FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown1411d4430FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown1411d4430FrameTuple* heap;
        Unknown1411d4430FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown1411d4430FrameArray StackFrameArray;
    uint32_t uiStackPosition;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A timer of the combat AI; a new timer has not started.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (CombatBehaviorContextCover)
class CombatBehaviorContextCover;

// The action base of a behavior with a context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// Rushes to cover together with a partner.  src: PC_PDB_2019 CombatBehaviorCoverPairedRush
class CombatBehaviorCoverPairedRush : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
        CheckPathTimer.LoadGame(apLoadGameBuffer);
    }

    NiPointer<CombatPath> spPath;
    AITimer CheckPathTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x1411d4430
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorCoverPairedRush>();
    apThread->GetCurrentObject<CombatBehaviorCoverPairedRush>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_LoadGame

// @f4 0x1411d4650  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_LoadGame {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI
class BGSLoadFormBuffer;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: RTTI (class key)
class CombatSuppressiveFireRequest;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float AITimer_fTimer;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover(); }

    // CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,CombatSuppressiveFireRequest>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover();
};

// A behavior that waits behind cover.  src: RTTI (name); layout src: reasoned
class CombatAimController;
class CombatPath;
class CombatBehaviorWaitBehindCover : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest> {
public:
    CombatBehaviorWaitBehindCover() : first(0), second(0), startTime(AITimer_fTimer), doneTime(-FLT_MAX) {}

    // CombatBehaviorWaitBehindCover::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorWaitBehindCover_Enter();
    void Enter() { CombatBehaviorWaitBehindCover_Enter(); }
    // CombatBehaviorWaitBehindCover::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorWaitBehindCover_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorWaitBehindCover_LoadGame(buffer); }

    CombatAimController* first;
    CombatPath* second;
    float startTime;  // src: reasoned (now)
    float doneTime;  // src: reasoned (-FLT_MAX: never)
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorWaitBehindCover))) CombatBehaviorWaitBehindCover;
    thread->GetObject<CombatBehaviorWaitBehindCover>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_LoadGame

// @f4 0x1411d46d0  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindFlankCover {
struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindFlankCover(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d57d0  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buf, uint32_t req);

class BGSSaveGameBuffer {
public:
    uint8_t unk00[0x08];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
    __forceinline void WriteFloat(float v) {
        uint32_t nextPos = pos + sizeof(float);
        if (nextPos > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(this, nextPos);
        }
        *reinterpret_cast<float*>(data + pos) = v;
        pos = nextPos;
    }
};

struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
};

struct BSPathingRequest : public BSIntrusiveRefCounted {};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    __forceinline ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

extern "C" void PathingStreamSaveGame_ctor(void* w, BGSSaveGameBuffer* b);
extern "C" void PathingStreamSaveGame_dtor(void* w);
extern "C" void CombatPathingGoalPolicyFindCover_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

struct SaveWrapper {
    struct Vtbl {
        void* f[12];
        void (*SaveRequest)(SaveWrapper*, const BSTSmartPointer<BSPathingRequest>&);
    };
    Vtbl* vtbl;
    BGSSaveGameBuffer* buf;
    __forceinline SaveWrapper(BGSSaveGameBuffer* b) { PathingStreamSaveGame_ctor(this, b); }
    __forceinline ~SaveWrapper() { PathingStreamSaveGame_dtor(this); }
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t base[0x10];
    float dist;
    uint32_t unk14;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindCover_SaveGame(base, buf);
        buf->WriteFloat(dist);
    }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t base[0x18];
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
    }
};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    GoalT goalPolicy;
    SearchT searchPolicy;

    void LocalSaveGame(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::LocalSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    {
        SaveWrapper w(apSaveGameBuffer);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(apSaveGameBuffer);
    searchPolicy.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6720  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover {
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
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};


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
    NiPointer& operator=(T* apObject)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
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


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x1411d6720
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6d80  game/ai/combat/CombatBehaviorUseCover.cpp:931
namespace ns_CombatFindCoverPathSpeedController_Update {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    float GetDirection() throw();   // Actor::GetPitch (the map binds the name to another overload)
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (CombatPath, 64 bytes: hActor at 0x10, eSpeed at 0x1c; slot 14 sets the speed)
class CombatPath
{
public:
    enum SPEED
    {
        SPEED_WALK = 2,
        SPEED_RUN = 5,
        SPEED_NONE = 7,
    };

    virtual ~CombatPath();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void SetSpeed(SPEED aeSpeed) throw();   // slot 14 (+0x70)

    char cPathData[0x10 - 8];
    BSPointerHandle<Actor> hActor;   // 0x10
    int eState;                      // 0x14 CombatPath::STATE
    int eLastState;                  // 0x18 CombatPath::STATE
    SPEED eSpeed;                    // 0x1c
};

// src: Gamebryo (NiAbs)
inline float NiAbs(float afValue)
{
    return afValue < 0.0f ? -afValue : afValue;
}

// An actor looked up from its handle, held for the scope.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

extern const float fCombatCoverFindCoverWalkAngle_uValue_str;   // 135.0, the largest pitch for running (degrees)
extern const float DEG_1_CombatBehaviorUseCover;   // DEG_1, one degree in radians

// src: PC_PDB_2019 (CombatFindCoverPathSpeedController)
class CombatFindCoverPathSpeedController
{
public:
    virtual void Update(CombatPath* apPath);
};

// Picks the run speed while the actor looks less than 135 degrees up or down, else the walk speed.
// src: PC_PDB_2019 0x1411d6d80
void CombatFindCoverPathSpeedController::Update(CombatPath* apPath)
{
    ActorPtr spactor(apPath->hActor);
    if (spactor)
    {
        if (apPath->eSpeed != CombatPath::SPEED_NONE)
            apPath->SetSpeed(DEG_1_CombatBehaviorUseCover * fCombatCoverFindCoverWalkAngle_uValue_str > NiAbs(spactor->GetDirection()) ? CombatPath::SPEED_RUN : CombatPath::SPEED_WALK);
    }
}
}   // namespace ns_CombatFindCoverPathSpeedController_Update

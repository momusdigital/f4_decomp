// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "AITimer.h"
#include "BSTArray_inst.h"
#include <new>
#include "Actor.h"
#include <stdint.h>
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include <float.h>
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/NodeData.h"
#include "shared/HandleManager.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/TESObjectWEAP.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "ActorState.h"
#include "IMovementState.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "shared/CombatViewController.h"
#include "shared/CombatBehaviorStack.h"
#include "BSTSingletonSDM.h"
#include "shared/BSSemaphore.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/TESCombatStyle.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "shared/CombatBehaviorContextChild.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/PositionPlayerEvent.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatBehaviorTree.h"

// @f4 0x14114ea40  game/ai/combat/CombatBehaviorFlight.cpp:119
namespace ns_CombatBehaviorTakeoff_Enter {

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

class Actor : public TESForm, public BSHandleRefObject
{
public:
	void RequestFlight();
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
	T* operator->() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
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

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTakeoff
{
public:
	void Enter();
	void Update();
};

// src: PC_PDB_2019 0x14114ea40
void CombatBehaviorTakeoff::Enter()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	spattacker->RequestFlight();
}
}   // namespace ns_CombatBehaviorTakeoff_Enter

// @f4 0x14114eb10  game/ai/combat/CombatBehaviorFlight.cpp:126
namespace ns_CombatBehaviorTakeoff_Update {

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

class Actor : public TESForm, public BSHandleRefObject
{
public:
	enum FLY_STATE
	{
		FLY_NONE = 0,
		FLY_TAKING_OFF = 1,
		FLY_CRUISING = 2,
		FLY_HOVERING = 3,
		FLY_LANDING = 4,
		FLY_PERCHING = 5,
		FLY_ACTION = 6
	};

	FLY_STATE GetFlyState() const { return (FLY_STATE)uiFlyState; }

	uint8_t pad30[0x100];
	uint32_t uiStateBits : 14;
	uint32_t uiFlyState : 3;
	uint32_t uiStateBits2 : 15;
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
	T* operator->() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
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

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTakeoff
{
public:
	void Enter();
	void Update();
};

// src: PC_PDB_2019 0x14114eb10
void CombatBehaviorTakeoff::Update()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	Actor::FLY_STATE eState = spattacker->GetFlyState();
	if (eState != Actor::FLY_NONE && eState != Actor::FLY_TAKING_OFF && eState != Actor::FLY_PERCHING)
		CombatBehaviorController_pCurrentThread->Ascend();
}
}   // namespace ns_CombatBehaviorTakeoff_Update

// @f4 0x141150030  game/ai/combat/CombatBehaviorFlight.cpp:464
namespace ns_CombatBehaviorOrbit_Enter {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
};
class Actor : public TESObjectREFR {};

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
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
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
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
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
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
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

// Scatter table field names are guesses from their use here; offsets are the real ones.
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

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;
extern float AITimer_fTimer;  // current AI time (guess)

struct AITimer
{
    void Start(float afDuration)  // inline in the source; name is a guess
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }

    float fStartTime, fDuration; // names inferred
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
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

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


class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
};


class CombatPathUtilities
{
public:
    static CombatPath* CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arLocation, float afRadius,
                                       CombatFlagsT<__int64> aParameters);
};

class CombatAIFormulas
{
public:
    static float CalcOrbitTime(Actor* apActor);
};

extern SettingT<GameSettingCollection> fCombatOrbitDistance;

class CombatBehaviorOrbit : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;
    AITimer OrbitTimer;
};

// src: PC_PDB_2019 0x141150030
void CombatBehaviorOrbit::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    spPath = CombatPathUtilities::CreateOrbitPath(spattacker.pPointer, sptarget.pPointer->GetWorldLocation(),
                                                  fCombatOrbitDistance.uValue.f, 5);
    spPath->Start();
    OrbitTimer.Start(CombatAIFormulas::CalcOrbitTime(spattacker.pPointer));
}
}   // namespace ns_CombatBehaviorOrbit_Enter

// @f4 0x1411501e0  game/ai/combat/CombatBehaviorFlight.cpp:477
namespace ns_CombatBehaviorOrbit_Update {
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

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatState;
class CombatInventory;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    CombatGroup* pUnknown040;
    CombatState* pUnknown048;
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

class CombatBehaviorController {
public:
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
    CombatController* pCombatController;    // +0x68

    static CombatController* GetCurrentCombatController();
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
    CombatBehaviorThread* pUnknown128;
    void* pUnknown130;
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158

    void Ascend();
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}


class CombatPath : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();

    bool IsStateActive() const { return uiState >= 1 && uiState <= 4; }

    uint32_t uiUnknown10;
    uint32_t uiState;           // +0x14
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimer {
public:
    float GetElapsedTime() const { return AITimer_fTimer - fStartTime; }
    bool IsExpired() const { return GetElapsedTime() >= fDuration; }

    float fStartTime;
    float fDuration;
};

class CombatBehaviorOrbit : public CombatBehaviorAction {
public:
    void Update();

    NiPointer<CombatPath> spPath;    // +0x00
    AITimer OrbitTimer;              // +0x08
};

// src: PC_PDB_2019 0x1411501e0
void CombatBehaviorOrbit::Update()
{
    spPath->Update();
    if (!spPath->IsStateActive()) {
        CombatBehaviorController_pCurrentThread->Ascend();
    } else if (OrbitTimer.IsExpired()) {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
        if (!spattacker->IsMidAction()) {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    }
}
}   // namespace ns_CombatBehaviorOrbit_Update

// @f4 0x1411510a0  game/ai/combat/CombatBehaviorFlight.cpp:909
namespace ns_CombatBehaviorLand_Update {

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
    // registers and the function comes out 1 byte shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};




// src: RTTI (ActorState)
// src: modding-community layout (the state flags at 08)
class ActorState
{
public:
    virtual ~ActorState();

    uint32_t uiFlags01;                 // 08
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: reasoned name (the flight state kept in bits 14 to 16 of the state flags)
    uint32_t GetFlyState() const { return (uiFlags01 >> 14) & 7; }
};


// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    // src: reasoned name (holds the new object and drops the old one)
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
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

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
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

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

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
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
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
    uint32_t Flags_Flags;                    // 150
    uint32_t uiThreadID;                    // 154
    CombatBehaviorController* pController;  // 158

    // src: PC_PDB_2019 0x1410c7fd0
    void SetFailed(bool abFailed);
    // src: PC_PDB_2019 0x1410c7be0
    void Ascend();
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatPath)
// src: reasoned layout (Update in virtual slot 5, the state at 14)
class CombatPath : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();

    // src: reasoned name (true while the path is still being worked on)
    // Q14: the range test is a member of its own; written out in the caller, the state read for the failure
    // test is reused and the function comes out 1 byte shorter.
    bool IsRunning() const { return eState >= 1 && eState <= 4; }

    uint32_t hActor;                    // 10
    int32_t eState;                     // 14
};

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController;

// src: PC_PDB_2019 (CombatBehaviorLand; 0x18 bytes)
class CombatBehaviorLand
{
public:
    void Update();

    NiPointer<CombatPath> spPath;                                       // 00
    NiPointer<CombatDisableActionController> spDisableActionController; // 08
    float fDistance;                                                    // 10
};

// src: PC_PDB_2019 0x1411510a0
void CombatBehaviorLand::Update()
{
    if (spPath) {
        // Run the path; a failed path fails the behavior, a finished one is dropped.
        spPath->Update();
        if (spPath->eState == 6) {
            CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
            pThread->SetFailed(true);
            pThread->Ascend();
        } else if (!spPath->IsRunning()) {
            spPath = 0;
        }
    } else {
        // Without a path, leave once the attacker is on the ground or landing.
        CombatHandlePtrProxy<Actor> attacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        // Q14: the looked-up reference is handed to a separate owning holder; with the proxy owning it, the
        // pointer is kept in other registers and the function is 9 bytes shorter.
        BSScopedHandleRef<Actor> spattacker(attacker.spObject);
        uint32_t uiFlyState = attacker.GetPointer()->GetFlyState();
        if (uiFlyState == 0 || uiFlyState == 5)
            CombatBehaviorController_pCurrentThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorLand_Update

// @f4 0x141151370  game/ai/combat/CombatBehaviorFlight.cpp:974
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorLandNearby_Enter {
// src: PC_PDB_2019 0x141151370
// CombatBehaviorLandNearby::Enter
// Unit: Game/AI/Combat/CombatBehaviorFlight.cpp (CombatBehaviorFlight.obj)
//
// Entering the land-nearby behaviour: take the combat attacker (the controller's cached pointer when
// it has one, otherwise resolved from its actor handle into a smart pointer held for the length of
// the step).  While the two flight guards allow it, build the landing path: an injured actor lands at
// the player's world location, anybody else lands on the closest navmesh triangle under its own
// pathing location.  Then, if a path was built, keep the other high-process actors (and the player)
// out of the way by adding an avoid node around each of them, and start the path; with no path the
// behaviour thread fails and ascends.
#define BSTARRAY_SPECIAL_MEMBERS



// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    // A pointer that adopts a reference its caller has already counted.
    enum AdoptReference { ADOPT_REFERENCE };

    NiPointer(T* apObject, AdoptReference) : m_pObject(apObject) { }

    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class BGSWorldLocation;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;            // 0x14040bcb0
    TESForm* GetSpace() const;                            // 0x14040f1d0

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    NiPoint3 Position;                   // +0x0d0  the reference's own location
    unsigned int unk0dc;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};


class IMovementState
{
public:
    virtual ~IMovementState();
};


class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool GetInjured() const;                              // 0x140d71d40
    float GetRadius() const;                              // 0x140d864d0
};

class PlayerCharacter : public Actor
{
};

// The player, kept by the game in a pointer of its own.
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder name
// the pack resolves by address: the resolve only reads the handle it is given and writes the smart
// pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};


// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 BSPathingAvoidNode  (bspathfinding/bspathingavoidnode.h)
class BSPathingAvoidNode
{
public:
    // The node shapes; only the first one (one point and a radius) is used here.
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_TYPE_POINT = 0,
        AVOID_NODE_TYPE_SEGMENT = 1
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType)
    {
    }

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                         // 0x1411d91a0

    void AddAvoidNode(const BSPathingAvoidNode& arNode);          // 0x1411da540
};

// NiPointer<CombatTargetLocation>::operator= under the placeholder name the pack resolves by
// address: the instantiation the linker shares with NiPointer<CombatPath>::operator=.
NiPointer<CombatPath>& NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath>& arPointer, CombatPath* apObject);

// src: PC_PDB_2019 BGSWorldLocation  (shared/tesforms/world/bgsworldlocation.h)
class BGSWorldLocation
{
public:
    BGSWorldLocation(const NiPoint3& arPoint, TESForm* apSpace) : Point(arPoint), pSpace(apSpace) { }

    NiPoint3 Point;
    unsigned int unk00c;
    TESForm* pSpace;
};


// src: PC_PDB_2019 FindTriangleForLocationFilter  (bspathfinding/bspathfind.h)
struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() { }
};

// src: PC_PDB_2019 FindTriangleForLocationFilterCheckDeltaZ  (bspathfinding/bspathfind.h)
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter
{
    FindTriangleForLocationFilterCheckDeltaZ(float afMaxDistAbove, float afMaxDistBelow)
        : fMaxDistAbove(afMaxDistAbove), fMaxDistBelow(afMaxDistBelow)
    {
    }

    float fMaxDistAbove;
    float fMaxDistBelow;
};

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    ~BSPathingLocation();                                                          // 0x1424891c0

    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);   // 0x142489fb0

    NiPoint3 Location;
    unsigned int unk00c;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;              // const BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator>*
    uint64_t spCell;                     // BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 Pathing  (bspathfinding/pathing.h)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);                    // 0x140768570
};

// Pathing::pinstanceS, the pathing singleton (a static of its own unit, so it keeps its
// placeholder name).  src: PC_PDB_2019 0x1458cd038
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// The element count and the inline block of a BSTSmallArray: the count's low 31 bits are the
// capacity, the top bit says the block is the array's own storage.  src: RTTI (class key)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();                                                             // 0x141b11be0

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* QBuffer() { return bLocal ? aLocal : pHeap; }

    union
    {
        void* pHeap;
        char aLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->bLocal || this->pHeap != 0)
        {
            this->Deallocate();
            size = 0;
        }
    }

    template <class U> uint32_t Add(U aItem);

    uint32_t QSize() const { return size; }

    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }

    T& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }
};

// src: PC_PDB_2019 BSTSmallArray<T,N>  (bscore/bstarray.h)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
};

// src: PC_PDB_2019 FindLandingAvoidActorsFunctor  (game/ai/combat/combatbehaviorflight.cpp)
struct FindLandingAvoidActorsFunctor
{
    BSTSmallArray<Actor*, 128> Array;
};

// src: PC_PDB_2019 ProcessLists  (game/ai/processlists.h)
class ProcessLists
{
public:
    template <class T> void ForHighProcessArray(T& arFunctor) const;               // 0x141156890
};

// ProcessLists::pinstanceS, the process list singleton (a static of its own unit, so it keeps its
// placeholder name).  src: PC_PDB_2019 0x1458cee98
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;


// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;
    uint64_t unk078;
    uint64_t pCurrentCombatStyle;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

// The landing spots a landing path may aim for.
enum LANDING_TYPE
{
    LANDING_TYPE_NEAR = 0,
    LANDING_TYPE_MARKER = 1
};

class CombatPathUtilities
{
public:
    // src: PC_PDB_2019 0x1411f8800
    static CombatPath* CreateLandingPath(Actor* apActor, const BGSWorldLocation& arLocation,
                                         float afMinDistance, float afMaxDistance,
                                         LANDING_TYPE aeType, CombatFlagsT<__int64> aFlags);
};

// The two flight guards every flight behaviour reads before it builds a path.
extern unsigned int CombatBehaviorTrackedFlightAction_uiActiveCount;
extern unsigned int CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;


template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatBehaviorContextFlight;

template <class TAction>
class CombatBehaviorTrackedFlightAction
    : public CombatBehaviorContextAction<CombatBehaviorContextFlight>
{
};

class CombatDisableActionController;

// src: PC_PDB_2019 CombatBehaviorLand  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorLand : public CombatBehaviorTrackedFlightAction<CombatBehaviorLand>
{
public:
    NiPointer<CombatPath> spPath;                                           // +0x00
    NiPointer<CombatDisableActionController> spDisableActionController;     // +0x08
    float fDistance;                                                       // +0x10
};

// src: PC_PDB_2019 CombatBehaviorLandNearby  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorLandNearby : public CombatBehaviorLand
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x141151370
void CombatBehaviorLandNearby::Enter()
{
    CombatBehaviorController* const pController =
        CombatBehaviorThread::GetCurrentThread()->pController;
    CombatController* const pCombatController = pController->pCombatController;
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
    CombatActorPtr spattacker;
    Actor* pAttacker = kRef.pActor;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, spattacker.spActor);
        pAttacker = spattacker.spActor.m_pObject;
    }
    spattacker.pActor = pAttacker;

    if (CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount <= 1 && CombatBehaviorTrackedFlightAction_uiActiveCount <= 1)
    {
        if (pAttacker->GetInjured())
        {
            // The injured actor lands at the player's location.  The holder takes the new path and
            // drops the old one; the attacker is read from its holder again after each reference
            // count, the state the counts leave the step's own pointer in.
            CombatPath* const pNewPath = CombatPathUtilities::CreateLandingPath(
                pAttacker, pPlayer_2->GetWorldLocation(), 0.0f, fDistance, LANDING_TYPE_NEAR, 5);
            CombatPath* const pOldPath =
                (reinterpret_cast<uintptr_t>(pAttacker) & 1) != 0
                    ? ((reinterpret_cast<uintptr_t>(pAttacker) & 2) != 0 ? spPath.m_pObject
                                                                         : spPath.m_pObject)
                    : spPath.m_pObject;
            if (pOldPath != pNewPath)
            {
                if (pNewPath != 0)
                {
                    pNewPath->IncRefCount();
                    pAttacker = spattacker.pActor;
                }

                spPath.m_pObject = pNewPath;

                if (pOldPath != 0)
                {
                    pOldPath->DecRefCount();
                    pAttacker = spattacker.pActor;
                }
            }
        }
        else
        {
            BSPathingLocation location = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pAttacker);
            FindTriangleForLocationFilterCheckDeltaZ filter(3.402823466e+38f, 3.402823466e+38f);
            if (location.ResolveToClosestNavmeshAndTriangle(filter))
            {
                NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(spPath,
                              CombatPathUtilities::CreateLandingPath(
                                  pAttacker,
                                  BGSWorldLocation(location.Location, pAttacker->GetSpace()),
                                  0.0f, fDistance, LANDING_TYPE_NEAR, 5));
            }
        }
    }

    if (spPath.m_pObject != 0)
    {
        const float fRadius = pAttacker->GetRadius();
        FindLandingAvoidActorsFunctor functor;
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ForHighProcessArray(functor);
        // The player is kept out of the way too: its reference is counted here, and the attacker
        // is read from its holder again after the count.
        PlayerCharacter* const pPlayer = pPlayer_2;
        if (pPlayer != 0)
        {
            pPlayer->IncRefCount();
            pAttacker = spattacker.pActor;
        }

        functor.Array.Add(
            NiPointer<PlayerCharacter>(pPlayer, NiPointer<PlayerCharacter>::ADOPT_REFERENCE));

        for (uint32_t i = 0; i < functor.Array.QSize(); ++i)
        {
            if (functor.Array[i] != pAttacker)
            {
                Actor* const pAvoidActor = functor.Array[i];
                const BSPathingAvoidNode kAvoidNode(
                    pAvoidActor->Position, functor.Array[i]->GetRadius() + fRadius, 1000.0f,
                    BSPathingAvoidNode::AVOID_NODE_TYPE_POINT);
                spPath->AddAvoidNode(kAvoidNode);
            }
        }

        spPath->Start();
    }
    else
    {
        CombatBehaviorAccessors::Fail();
    }
}
}   // namespace ns_CombatBehaviorLandNearby_Enter
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141151da0  game/ai/combat/CombatBehaviorFlight.cpp:809
namespace ns_CombatBehaviorPerchAttack_Exit {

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


// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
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

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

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
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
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
    uint32_t Flags_Flags;                    // 150
    uint32_t uiThreadID;                    // 154
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: reasoned name (the current game time the combat timers compare against)
extern float real_ff7fffff;

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    // src: reasoned name (true once the current time has reached the target time)
    bool IsExpired() const { return real_ff7fffff >= fTargetTime; }

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath;

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController;

// src: PC_PDB_2019 (CombatBehaviorPerchAttack; 0x20 bytes)
class CombatBehaviorPerchAttack
{
public:
    void Exit();

    NiPointer<CombatPath> spPath;                                       // 00
    NiPointer<CombatDisableActionController> spDisableActionController; // 08
    AITimer WaitTimer;                          // 10
    AITimer CheckTargetTimer;                   // 18
};

// src: PC_PDB_2019 0x141151da0
void CombatBehaviorPerchAttack::Exit()
{
    // Once the wait is over and the target check is still running, get the attacker off its furniture.
    if (WaitTimer.IsExpired() && !CheckTargetTimer.IsExpired()) {
        CombatHandlePtrProxy<Actor> attacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        // Q14: the looked-up reference is handed to a separate owning holder; with the proxy owning it, the
        // registers are assigned differently and the function is 5 bytes shorter.
        BSScopedHandleRef<Actor> spattacker(attacker.spObject);
        Actor* pAttacker = attacker.GetPointer();
        if (pAttacker)
            pAttacker->ClearFurniture();
    }
}
}   // namespace ns_CombatBehaviorPerchAttack_Exit

// @f4 0x141152000  game/ai/combat/CombatBehaviorFlight.cpp:1012
namespace ns_CombatBehaviorFlyingAttack_Enter {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};



class HandleManager;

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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// One slot of the global reference handle table (names are guesses).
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
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;   // 21 index bits
            uint32_t uiAge = uiHandle & 0x3e00000;    // 5 age bits
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;  // an empty handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }

    T* pObject;                                                // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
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
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatController;

class CombatObject : public NiRefObject
{
public:
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    virtual int GetObjectType() const;
    virtual void SaveGame(void* apBuffer) const;
    virtual void LoadGame(void* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatPath : public CombatObject
{
public:
    virtual void Start();
};

class CombatTargetSelectorFixed : public CombatObject
{
public:
    CombatTargetSelectorFixed(void* apCombatController, void* apTarget, int aiPriority);

    CombatController* pCombatController;  // +0x10 name is a guess
    int iPriority;                        // +0x18 name is a guess
    ActorHandle hTarget;                  // +0x1c name is a guess
    Actor* pTarget;                       // +0x20 name is a guess
};

class CombatDisableActionController : public CombatObject
{
public:
    CombatDisableActionController(Actor* apActor);

    ActorHandle hActor;  // +0x10 name is a guess
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateFlyingAttackPath(Actor* apAttacker, TESObjectREFR* apTarget, CombatFlagsT<__int64> aFlags);
};

bool Actor_IsRunning(const Actor* apActor);                 // Actor::IsRunning
bool Actor_ShouldAttackKillActor(Actor* apActor, Actor* apTarget);      // Actor::ShouldAttackKillActor

extern float AITimer_fTimer;  // the AI clock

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
struct BSTDefaultScatterTable : public BSTScatterTableBase<Key, Value>
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public Table<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
struct CombatBehaviorThread;
class CombatBehaviorController;
// Member names in the combat state and behavior layouts are inferred.
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget); }
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*, BSTDefaultScatterTable> delegates;
    uint32_t uiUnknown30; // meaning unknown
    uint32_t uiUnknown34; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    class CombatGroup* group;
    class CombatState* state;
    class CombatInventory* inventory;
    class CombatBlackboard* blackboard;
    CombatBehaviorController* behavior;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    uint32_t uiUnknown70; // meaning unknown
    uint32_t uiUnknown74; // meaning unknown
    uint32_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    float uiUnknown88; // meaning unknown
    float uiUnknown8C; // meaning unknown
    uint32_t uiUnknown90; // meaning unknown
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> aimControllers;
    class CombatAimController* aimController;
    uint64_t uiUnknownB8; // meaning unknown
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> viewControllers;
    class CombatViewController* viewController;
    BSTArray<class CombatArea*, BSTArrayHeapAllocator> areas;
    class CombatArea* area;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> selectors;
    NiPointer<class CombatTargetSelector> targetSelector;
    uint64_t uiUnknown120; // meaning unknown
    BSTArray<class CombatObject*, BSTArrayHeapAllocator> objects;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*, BSTDefaultScatterTable> behaviorTrees;
    uint32_t uiUnknown170; // meaning unknown
    Actor* pCachedAttacker;
    Actor* pCachedTarget;
};

class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*, BSTDefaultScatterTable> resources;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> threads;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> queuedThreads;
    uint64_t uiUnknown60; // meaning unknown
    CombatController* pCombatController;
};

struct CombatContextEntry
{
    const CombatBehaviorTreeNode* node;
    unsigned int contextOffset;
};

struct CombatBehaviorContextStack
{
    char* buffer;
    uint64_t uiUnknown08; // meaning unknown
    uint32_t entryCapacity;
    union {
        CombatContextEntry* heapEntries;
        // The small-array allocator holds 256 bytes of node/offset pairs locally.
        CombatContextEntry localEntries[16];
    };
    uint32_t entryCount;
};

struct CombatBehaviorThread
{
    CombatBehaviorContextStack stack;
    uint32_t uiUnknown120; // meaning unknown
    CombatBehaviorContextStack* contextStack;
    uint32_t contextIndex;
    const CombatBehaviorTreeNode* currentNode;
    const CombatBehaviorTreeNode* previousNode;
    uint32_t uiUnknown148; // meaning unknown
    uint32_t uiUnknown14C; // meaning unknown
    uint32_t uiUnknown150; // meaning unknown
    uint32_t threadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorAccessors
{
public:
    // @f4-second-body 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

// src: PC_PDB_2019 CombatBehaviorFlyingAttack
class CombatBehaviorFlyingAttack : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                        // +0x00
    NiPointer<CombatTargetSelectorFixed> spTargetSelector;               // +0x08
    NiPointer<CombatDisableActionController> spDisableActionController;  // +0x10
    NiPoint3 TargetLocation;                                             // +0x18
    AITimer CheckTargetTimer;                                            // +0x24
};

static_assert(sizeof(CombatTargetSelectorFixed) == 0x28, "size");
static_assert(sizeof(CombatDisableActionController) == 0x18, "size");
static_assert(offsetof(CombatController, hAttacker) == 0x68, "layout");
static_assert(offsetof(CombatController, pCachedTarget) == 0x180, "layout");
static_assert(offsetof(CombatBehaviorController, pCombatController) == 0x68, "layout");
static_assert(offsetof(CombatBehaviorThread, pController) == 0x158, "layout");

// src: PC_PDB_2019 0x141152000
void CombatBehaviorFlyingAttack::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());

    if (!Actor_IsRunning(sptarget) && Actor_ShouldAttackKillActor(spattacker, sptarget))
    {
        TargetLocation = sptarget->data.Location;

        spPath = CombatPathUtilities::CreateFlyingAttackPath(spattacker, sptarget, 5);
        spPath->Start();

        spTargetSelector = new CombatTargetSelectorFixed(CombatBehaviorController_pCurrentThread->pController->pCombatController, sptarget, 3);
        spTargetSelector->Update();

        spDisableActionController = new CombatDisableActionController(spattacker);

        CheckTargetTimer.fStartTime = AITimer_fTimer;
        CheckTargetTimer.fTargetTime = 0.5f;
    }

    if (!spPath)
    {
        CombatBehaviorAccessors::Fail();
    }
}
}   // namespace ns_CombatBehaviorFlyingAttack_Enter

// @f4 0x1411526f0  game/ai/combat/CombatBehaviorFlight.cpp:1107
namespace ns_CombatBehaviorOrbitDistant_Enter {
// src: PC_PDB_2019 0x1411526f0
// CombatBehaviorOrbitDistant::Enter
// Unit: Game/AI/Combat/CombatBehaviorFlight.cpp (CombatBehaviorFlight.obj)
//
// Entering the distant orbit behaviour: take the combat attacker (the controller's cached pointer
// when it has one, otherwise resolved from its actor handle into a smart pointer held for the
// length of the step) and start an orbit path for it.  The orbit is centred on the active combat
// area when the controller has one; without an area it is centred on a point scattered around the
// target, in the target's space.




// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) { }

    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h)
// The sixteen byte aligned point: the vector operations work on all four lanes at once.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() { }
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) { }

    NiPoint3A operator+(const NiPoint3A& arPoint) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x)));
        return kResult;
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESBoundObject;
class TESObjectCELL;

// src: PC_PDB_2019 OBJ_REFR  (shared/tesforms/world/tesobjectrefr.h)
struct OBJ_REFR
{
    NiPoint3A Angle;                     // +0x00
    NiPoint3A Location;                  // +0x10
    TESBoundObject* pObjectReference;    // +0x20
};

// src: PC_PDB_2019 TESObjectREFR  (shared/tesforms/world/tesobjectrefr.h)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f1d0
    TESForm* GetSpace() const;

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* pParentCell;          // +0x0b8
    OBJ_REFR data;                       // +0x0c0
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};




class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 BGSWorldLocation  (shared/tesforms/world/bgsworldlocation.h)
class BGSWorldLocation
{
public:
    BGSWorldLocation(TESForm* apSpace, const NiPoint3& arPoint) : pSpace(apSpace)
    {
        Point = arPoint;
    }

    NiPoint3 Point;        // +0x00
    TESForm* pSpace;       // +0x10
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes the
// smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// The distant orbit radius, and the range the orbit centre is scattered over when the orbit has
// no combat area to centre on.
extern float fCombatOrbitDistance_uValue_str;

namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12e50
    float Float(float afMin, float afMax);
}

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                  // +0x038
};

class CombatController;

// src: PC_PDB_2019 CombatArea  (game/ai/combat/combatarea.h)
class CombatArea : public CombatObject
{
public:
    virtual void Unk038();
    virtual void CheckStraightLine();
    virtual BGSWorldLocation GetWorldLocation() const;     // +0x048

    CombatController* pCombatController;                   // +0x010
    TESForm* pOwner;                                       // +0x018
    float fUpdateStartTime;                                // +0x020
    float fUpdateTargetTime;                               // +0x024
    int ePriority;                                         // +0x028
    bool bEnabled;                                         // +0x02c
    bool bActive;                                          // +0x02d
};

class CombatBehaviorController;
class CombatGroup;
class CombatBlackboard;
class TESCombatStyle;
class CombatAimController;
class CombatTargetSelector;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;                       // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    float fUpdateStartTime;                          // +0x088
    float fUpdateTargetTime;                         // +0x08c
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    CombatAimController* pActiveAimController;       // +0x0b0
    CombatAimController* pCurrentAimController;      // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    CombatViewController* pActiveViewController;     // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    CombatArea* pActiveCombatArea;                   // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;   // +0x118
    CombatTargetSelector* pActiveTargetSelector;     // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
    bool bStopCombat;                                // +0x189
    bool bStoppingCombat;                            // +0x18a
    bool bPaused;                                    // +0x18b
    bool bInactive;                                  // +0x18c
};


// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
};

class CombatPathUtilities
{
public:
    // src: PC_PDB_2019 0x1411f8670
    static CombatPath* CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc,
                                       float afOrbitRadius, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 CombatBehaviorOrbitDistant  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorOrbitDistant : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;            // +0x00
};

// src: PC_PDB_2019 0x1411526f0
void CombatBehaviorOrbitDistant::Enter()
{
    CombatActorPtr spattacker;

    CombatController* const pAttackerController = CombatBehaviorAccessors::GetCombatController();
    const ActorHandle hContext = pAttackerController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pAttackerController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
    Actor* pAttacker = (reinterpret_cast<uintptr_t>(kRef.pActor) & 1) != 0 ? kRef.pActor
                                                                            : kRef.pActor;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, spattacker.spActor);
        pAttacker = spattacker.spActor.m_pObject;
    }
    spattacker.pActor = pAttacker;

    CombatController* const pController = CombatBehaviorAccessors::GetCombatController();
    CombatArea* const pArea = pController->pActiveCombatArea;
    if (pArea)
    {
        spPath = CombatPathUtilities::CreateOrbitPath(pAttacker, pArea->GetWorldLocation(),
                                                      fCombatOrbitDistance_uValue_str, 5);
        spPath->Start();
    }
    else
    {
        const ActorHandle hTargetContext = pController->hTarget;
        CombatActorRef kTargetRef;
        kTargetRef.pActor = pController->spCachedTarget.m_pObject;
        CombatActorPtr sptarget;
        kTargetRef.hActor = kTargetRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hTargetContext;
        Actor* pTarget = (reinterpret_cast<uintptr_t>(kTargetRef.pActor) & 1) != 0
                             ? kTargetRef.pActor
                             : kTargetRef.pActor;
        if (kTargetRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kTargetRef.hActor, sptarget.spActor);
            pTarget = sptarget.spActor.m_pObject;
        }
        sptarget.pActor = pTarget;

        const float fScatterRange = fCombatOrbitDistance_uValue_str;
        const NiPoint3A kOffset(BSRandom::Float(-fScatterRange, fScatterRange),
                                BSRandom::Float(-fScatterRange, fScatterRange), 0.0f);
        const NiPoint3A kLocation =
            ((reinterpret_cast<uintptr_t>(pTarget) & 1) != 0
                 ? ((reinterpret_cast<uintptr_t>(pAttacker) & 1) != 0
                        ? ((reinterpret_cast<uintptr_t>(pAttacker) & 2) != 0
                               ? pTarget->data.Location
                               : pTarget->data.Location)
                        : ((reinterpret_cast<uintptr_t>(pTarget) & 2) != 0
                               ? pTarget->data.Location
                               : pTarget->data.Location))
                 : ((reinterpret_cast<uintptr_t>(pTarget) & 4) != 0 ? pTarget->data.Location
                                                                    : pTarget->data.Location)) +
            kOffset;
        spPath = CombatPathUtilities::CreateOrbitPath(
            pAttacker, BGSWorldLocation(pTarget->GetSpace(), kLocation), fScatterRange, 5);
        spPath->Start();
    }
}
}   // namespace ns_CombatBehaviorOrbitDistant_Enter

// @f4 0x141154f90  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_FLY_STATE {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode_FLY_STATE(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_FLY_STATE(void* result, void* apName, void* arCondition, void* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_FLY_STATE(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_FLY_STATE

// @f4 0x141155040  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorFunc2 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorFunc2(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorFunc2(void* result, void* apName, void* arCondition, void* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorFunc2(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorFunc2

// @f4 0x1411550f0  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorFunc1 {
// CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorFunc1: creates a node with CombatBehaviorTree_CreateConditionalNode_Actor_CombatBehaviorAttacker, names it "ConditionalNode - <name>", hands it the context, and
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
Node* CombatBehaviorTree_CreateConditionalNode_Actor_CombatBehaviorAttacker(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(Node* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorFunc1(Result* result, const char* apName, Creator* arCondition, Context* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_Actor_CombatBehaviorAttacker(arCondition, 0);
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ConditionalNode_s, apName);
    node->name.BSFixedString_operator_assign_2(BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorFunc1

// @f4 0x141155200  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_FLY_STATE_OpEquals {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_FLY_STATE_OpEquals;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_FLY_STATE_OpEquals(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_FLY_STATE_OpEquals;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_FLY_STATE_OpEquals

// @f4 0x141155300  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_Actor_bool {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_Actor_bool;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_Actor_bool(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_Actor_bool;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_Actor_bool

// @f4 0x141156460  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFlyingAttack {


class CombatBehaviorFlyingAttack {
public:
    NiPointer<NiRefObject> unk00;
    NiPointer<NiRefObject> unk08;
    NiPointer<NiRefObject> unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct BehaviorStack {
    char* data;
    uint32_t capacity;
    uint32_t size;

    template <class T>
    void Pop();
};

// src: reasoned
template <class T>
void BehaviorStack::Pop() {
    T* entry = reinterpret_cast<T*>(data + (size - static_cast<uint32_t>(sizeof(T))));
    entry->~T();
    size -= static_cast<uint32_t>(sizeof(T));
}

template void BehaviorStack::Pop<CombatBehaviorFlyingAttack>();
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFlyingAttack

// @f4 0x141156890  game/ai/ProcessLists.h:413
namespace ns_ProcessLists_ForHighProcessArray_FindLandingAvoidActorsFunctor {
// src: PC_PDB_2019 (NiPointer<Actor>, the one member); the special members are the engine's usual intrusive
// reference counting, written out here.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther)
    {
        if (arOther.m_pObject)
        {
            arOther.m_pObject->IncRefCount();
        }
        m_pObject = arOther.m_pObject;
    }
    NiPointer(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        m_pObject = apObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
};

// One entry of the handle manager's table. src: reasoned from GetSmartPointer.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle manager's entry table


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (name and parameters). Body reasoned from that function: it resolves a handle
    // to a counted pointer and clears a handle that has gone stale. It is defined here, not only declared,
    // because the caller below is compiled differently when the compiler can see what it does with the two
    // references it is handed; at this size it stays out of line, as in the game.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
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
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.iBits = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};





typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern SettingT<GameSettingCollection> fCombatLandingAvoidActorRadius; // src: PC_PDB_2019

// src: PC_PDB_2019 0x140d864d0, Actor::GetRadius
float Actor_GetRadius(const Actor* apActor);

// src: PC_PDB_2019 (name); a counted pointer kept next to the plain one. Layout and constructors reasoned from
// 0x141156890: the copy handed to the array is 16 bytes, both halves filled from the counted pointer.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() {}
    CombatHandlePtr(const NiPointer<T>& arspObject) : spObject(arspObject), pObject(arspObject) {}

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 0x141154d20, BSTArray<Actor*, BSTSmallArrayHeapAllocator<1024> >::Add<CombatHandlePtr<Actor> >
uint32_t BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_Add_CombatHandlePtr_Actor(void* apArray, CombatHandlePtr<Actor> aItem);

// src: PC_PDB_2019 (name, the one member, the size). The call operator is reasoned from 0x141156890.
struct FindLandingAvoidActorsFunctor
{
    bool operator()(const CombatHandlePtr<Actor>& arActor)
    {
        const float fMinRadius = fCombatLandingAvoidActorRadius.Float();
        if (fMinRadius < Actor_GetRadius(arActor.pObject))
        {
            BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_Add_CombatHandlePtr_Actor(Array, CombatHandlePtr<Actor>(arActor.spObject));
        }
        return true;
    }

    char Array[1040];
};

// src: PC_PDB_2019 (bases and members up to the high-process array, at their offsets)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class Visitor>
    void ForHighProcessArray(Visitor& aVisitor) const;

private:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 0x141156890
template <>
void ProcessLists::ForHighProcessArray<FindLandingAvoidActorsFunctor>(FindLandingAvoidActorsFunctor& aVisitor) const
{
    // Q14: the visitor's answer is kept in a continue flag and tested in the loop condition; this visitor always
    // answers true, so no test is left, but the flag and this way of updating it are what give the game's code
    // (the same form matches the instances of this template at 0x1413bc0c0 and 0x140c5bce0). In this instance
    // the looked-up actor is held as a counted and plain pointer pair, which is where the game's second store
    // after the lookup comes from.
    bool bContinue = true;
    for (uint32_t uiIndex = 0; uiIndex < HighActorHandleArray.size && bContinue; ++uiIndex)
    {
        ActorHandle hActor = static_cast<const ActorHandle*>(HighActorHandleArray.data)[uiIndex];
        CombatHandlePtr<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, actor.spObject);
        actor.pObject = actor.spObject;
        bContinue = !actor.pObject || aVisitor(actor);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_FindLandingAvoidActorsFunctor

// @f4 0x141158070  game/ai/combat/CombatBehaviorFlight.cpp:527
namespace ns_FindLandingAvoidActorsFunctor_operator_call {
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
    NiPointer(const NiPointer& arPointer)
    {
        if (arPointer.m_pObject)
            arPointer.m_pObject->IncRefCount();
        m_pObject = arPointer.m_pObject;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// An actor looked up from its handle, held while the holder lives.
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

extern const float fCombatLandingAvoidActorRadius_uValue_str;   // 64.0, the smallest radius worth avoiding

// src: PC_PDB_2019 (CombatHandlePtr<T>: a held object and its pointer, 16 bytes)
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(const NiPointer<T>& arspObject) : spObject(arspObject), pObject(arspObject) {}

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    unsigned int Add(U akItem);
};

// src: PC_PDB_2019 (FindLandingAvoidActorsFunctor, 1040 bytes: Array, a BSTSmallArray<Actor*, 128>)
class FindLandingAvoidActorsFunctor
{
public:
    bool operator()(BSPointerHandle<Actor> ahActor);

    BSTArray<Actor*, BSTSmallArrayHeapAllocator<0x400> > Array;
};

// Collects the actors large enough to avoid when landing.
// src: PC_PDB_2019 0x141158070
bool FindLandingAvoidActorsFunctor::operator()(BSPointerHandle<Actor> ahActor)
{
    ActorPtr spactor(ahActor);
    if (spactor)
    {
        const float fMinRadius = fCombatLandingAvoidActorRadius_uValue_str;
        if (fMinRadius < spactor->GetRadius())
            Array.Add(CombatHandlePtr<Actor>(spactor.spActor));
    }
    return true;
}
}   // namespace ns_FindLandingAvoidActorsFunctor_operator_call

// @f4 0x141159590  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_Add {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A position on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path should end.  src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTArray<BSPathingGoal, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_Array {
    // Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
    // src: PC_PDB_2019 0x141159590 (BSTArray<BSPathingGoal,BSScrapArrayAllocator>::Add)
    uint32_t BSTArray_BSPathingGoal_BSScrapArrayAllocator_Add(const BSPathingGoal& aValue);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown_Array::BSTArray_BSPathingGoal_BSScrapArrayAllocator_Add(const BSPathingGoal& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSPathingGoal));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<BSPathingGoal*>(allocator.data) + index) BSPathingGoal(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_Add

// @f4 0x14115b060  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_LoadGame {





// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatTrackTargetAimController)
class CombatTrackTargetAimController : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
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
struct Unknown_FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown_FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown_FrameTuple* heap;
        Unknown_FrameTuple local[16];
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
    Unknown_FrameArray StackFrameArray;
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

    float fStartTime;
    float fTargetTime;
};

// CombatBehaviorTrackedFlightAction<CombatBehaviorHover>::uiActiveCount.  src: PC_PDB_2019 (static member)
extern uint32_t CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;

// A flight action that counts how many of its kind are running.  src: PC_PDB_2019 CombatBehaviorTrackedFlightAction
template <class T>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction {
public:
    CombatBehaviorTrackedFlightAction() { ++CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount; }
};

// Hovers in the air near the target.  src: PC_PDB_2019 CombatBehaviorHover
class CombatBehaviorHover : public CombatBehaviorTrackedFlightAction<CombatBehaviorHover> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatTrackTargetAimController> spAimController;
    AITimer HoverTimer;
    AITimer StrafeTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x14115b060
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorHover>();
    apThread->GetCurrentObject<CombatBehaviorHover>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_LoadGame

// @f4 0x14115b260  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_LoadGame {





// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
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
struct Unknown_FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown_FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown_FrameTuple* heap;
        Unknown_FrameTuple local[16];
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
    Unknown_FrameArray StackFrameArray;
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

// Circles a target from far away.  src: PC_PDB_2019 CombatBehaviorOrbitDistant
class CombatBehaviorOrbitDistant {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatPath> spPath;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x14115b260
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorOrbitDistant>();
    apThread->GetCurrentObject<CombatBehaviorOrbitDistant>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_LoadGame

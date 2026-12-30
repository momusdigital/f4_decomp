// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include <float.h>
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <stdint.h>
#include <stddef.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorContextChild.h"
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatInventory.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/OwnedObject.h"
#include "shared/Handler.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSFixedString.h"
#include "shared/CombatBehaviorTree.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/BGSEquipIndex.h"
#include "shared/CombatPathController.h"
#include "shared/BSTScatterTableEntry.h"
#include "Actor.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "TESFileContainer.h"
#include "types/CombatDelegateBase.h"
#include "shared/TESObjectWEAP.h"
#include "types/BGSWorldLocation.h"
#include "types/ActionInput.h"
#include "types/CombatBehaviorContextFlee.h"
#include "types/CombatBlackboardFlag.h"
#include "types/BSPathingSolution.h"
#include "enums/BSContainer.h"

// @f4 0x14113a6e0  game/ai/combat/CombatBehaviorFlee.cpp:138
namespace ns_CombatBehaviorContextFlee_CheckShouldFlee {




enum PROCESS_TYPE { kHigh }; // high process level is zero
class Actor : public TESObjectREFR
{
public:
    PROCESS_TYPE GetCurrentProcessType() const;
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
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;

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


template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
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

class CombatBehaviorContextFlee : public CombatBehaviorContext<CombatBehaviorContextFlee>
{
public:
    bool CheckShouldFlee() const;
};

// src: PC_PDB_2019 0x14113a6e0
bool CombatBehaviorContextFlee::CheckShouldFlee() const
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    return spattacker.pPointer->GetCurrentProcessType() == kHigh
        || spattacker.pPointer->GetSpace() == sptarget.pPointer->GetSpace();
}
}   // namespace ns_CombatBehaviorContextFlee_CheckShouldFlee

// @f4 0x14113a900  game/ai/combat/CombatBehaviorFlee.cpp:171
namespace ns_CombatBehaviorContextFlee_AddFleeAvoidNodes {
// CombatBehaviorContextFlee::AddFleeAvoidNodes (0x14113a900). Built on our own 2026-12-02 port (best_1).
// Q14: __declspec(noalias) on the out-of-line GetSmartPointer (BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange): the game keeps the resolved member
// pointer in a register through the loop body and releases it with no reload and no second null test.
// The avoid node lives at function scope (its address escapes to AddAvoidNode every iteration), which gives the
// game's load/store interleave of the node fields; Set is a stand-in name for the field writes.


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



class TESObjectREFR : public TESForm
{
public:
	BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	float GetRadius() const;
	const NiPoint3& GetPosition() const { return data.location; }

	uint8_t pad30[0xd0 - 0x30];
	struct { NiPoint3 location; } data;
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
	// Q14: noalias on GetSmartPointer keeps the resolved pointer in a register through the loop body (no reload, no null test before the release).
	__declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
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

class CombatController
{
public:
	uint8_t pad00[0x40];
	class CombatGroup* pGroup;
	uint8_t pad48[0x50 - 0x48];
	CombatInventory* pInventory;
	uint8_t pad58[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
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

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;



extern const float fCombatFleeTargetGatherRadius_uValue_str;
extern const float fCombatFleeTargetAvoidRadius_uValue_str;

class CombatGroupMember
{
public:
	BSPointerHandle<Actor> hMember;
	uint8_t pad04[0xd0 - 0x4];
};

template <class T>
class BSTArray
{
public:
	T& operator[](uint32_t i) { return pData[i]; }
	T* pData;
	uint32_t uiCapacity;
	uint32_t pad0c;
	uint32_t uiSize;
	uint32_t pad14;
};

class CombatGroup
{
public:
	uint64_t unk00;
	BSTArray<CombatGroupMember> Members;
};

class BSPathingAvoidNode
{
public:
	BSPathingAvoidNode() {}
	void Set(const NiPoint3& arCenter, float afRadius, float afCost)
	{
		kCenter = arCenter;
		fRadius = afRadius;
		fCost = afCost;
		eType = 0;
	}

	NiPoint3 kCenter;
	NiPoint3 kOther;
	float fRadius;
	float fCost;
	uint32_t eType;
};

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef, const BGSWorldLocation& arLocation);
};

class CombatPath
{
public:
	void AddAvoidNode(const BSPathingAvoidNode& arNode);
};

// A member's reference resolved from its handle for the scope of the local; stand-in name.
template <class T>
struct HandleSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	HandleSmartPtr(BSPointerHandle<T> ahHandle)
	{
		BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
		pPointer = spPointer;
	}
};

class CombatBehaviorContextFlee
{
public:
	static void AddFleeAvoidNodes(CombatPath* apPath, float afCost);
};

// src: PC_PDB_2019 0x14113a900
void CombatBehaviorContextFlee::AddFleeAvoidNodes(CombatPath* apPath, float afCost)
{
	if (afCost > 0.0f)
	{
		ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
		BGSWorldLocation attackerWorldLoc = spattacker.pPointer->GetWorldLocation();
		CombatGroup* pGroup = CombatBehaviorController_pCurrentThread->pTree->pController->pGroup;
		BSPathingAvoidNode kNode;   // reused by every member below
		for (uint32_t i = 0; i < pGroup->Members.uiSize; ++i)
		{
			HandleSmartPtr<Actor> sptarget(pGroup->Members[i].hMember);
			if (Actor* pMember = sptarget.pPointer)
			{
				float fMaxDistance = fCombatFleeTargetGatherRadius_uValue_str;
				if (!(CombatUtilities::CalculateDistanceSquared(pMember, attackerWorldLoc) >= fMaxDistance * fMaxDistance))
				{
					float fExtra = fCombatFleeTargetAvoidRadius_uValue_str;
					kNode.Set(pMember->GetPosition(), pMember->GetRadius() + fExtra, afCost);
					apPath->AddAvoidNode(kNode);
				}
			}
		}
	}
}
}   // namespace ns_CombatBehaviorContextFlee_AddFleeAvoidNodes

// @f4 0x14113ac90  game/ai/combat/CombatBehaviorFlee.cpp:232
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFleeToAlly_Enter {
#define BSTARRAY_SPECIAL_MEMBERS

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
public:
	BGSWorldLocation GetWorldLocation() const;
};

enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool DoesSwim() const;   // a flag of the actor's race/process data (unbound in the map)
	float GetRadius() const;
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

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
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

class AITimer
{
public:
	bool IsExpired() const { return AITimer_fTimer - fStart >= fEnd; }

	float fStart;
	float fEnd;
};

class CombatObject : public RefCounted
{
public:
	__forceinline void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
};

class CombatCoverLocation : public RefCounted
{
};

class CombatCoverSearch : public RefCounted
{
};

class CombatCoverSearchResult : public RefCounted
{
public:
	bool GetResult(NiPointer<CombatCoverLocation>& arspLocation);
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
	CombatFlagsT(T aValue) : kFlags(aValue) {}

	struct Value
	{
		Value() {}
		Value(T aValue) : iValue(aValue) {}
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

class CombatPathingRequestStandIn
{
public:
	void SetFlag2(bool abSet) { if (abSet) ucFlagsDC |= 2; else ucFlagsDC &= ~2; }

	uint8_t pad00[0xba];
	uint16_t usFlagsBA;
	uint8_t padbc[0xdc - 0xbc];
	uint8_t ucFlagsDC;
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
	virtual void vf08();
	virtual void vf09();
	virtual void GetPathDistance();
	virtual void CheckFinalPathSegment();
	virtual void CalculatePathLocation();
	virtual void vf0d();
	virtual void vf0e();
	virtual void SetAccelerationDecelerationMult();
	virtual void GetPathRequest();
	virtual CombatPathingRequestStandIn* GetRequest();   // slot 17 (+0x88)

	enum SPEED
	{
		SPEED_5 = 5
	};
	static float CalculateSpeed(Actor* apActor, SPEED aeSpeed);
	void AddPathController(CombatPathController* apController);
	bool IsDone() const { return eState == 5 || eState == 6; }
	bool IsFailed() const { return eState == 6; }

	uint32_t hActor_iBits;
	uint32_t eState;
	uint32_t eLastState;
};

class CombatBehaviorFleeBase
{
public:
	NiPointer<CombatPath> spPath;
	NiPointer<CombatDisableAimController> spAimController;
};


class BSAutoReadLock
{
public:
	BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
	~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

	BSReadWriteLock* pLock;
};


template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class E, unsigned int N>
struct BSTScatterTableHeapAllocator
{
};

template <class K, class V, class S, class H, class A>
struct BSTScatterTableTraits
{
};

template <class TRAITS>
class BSTScatterTableBase
{
public:
	// ForEachImpl<VisitReferenceHandle> (0x141141eb0); the map's decorated name for it is malformed
	// (two '@' short, no compiler can emit it), so the call binds by its address placeholder.
	void ForEachImpl(const struct VisitReferenceHandle& arFunctor) const;

	uint8_t pad00[0x30];
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, ObjectRefHandle, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, ObjectRefHandle, BSTScatterTableDefaultKVStorage>, 8> > > ReferenceHandleTable;

// The singleton at pLoadedReferenceCollection holds a read-write lock and a table of reference handles at +0xe0 (stand-in layout).
class ReferenceHandleRegistry
{
public:
	struct LockedTable
	{
		BSReadWriteLock kLock;
		uint8_t pad08[0x10 - 0x08];
		ReferenceHandleTable kTable;
	};

	uint8_t pad00[0xe0];
	LockedTable kReferences;
};

extern ReferenceHandleRegistry* pLoadedReferenceCollection;

template <class T1, class T2>
struct BSTTuple
{
	T1 first;
	T2 second;
};

class BSScrapArrayAllocatorInit : public BSScrapArrayAllocator
{
public:
	BSScrapArrayAllocatorInit()
	{
		heap = 0;
		data = 0;
		capacity = 0;
	}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSTArray() {}
	~BSTArray()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocatorInit>
{
};

class CombatBehaviorContextFlee
{
public:
	static void AddFleeAvoidNodes(CombatPath* apPath, float afCost);
};

class CombatPathUtilities
{
public:
	static CombatPath* CreatePath(Actor* apActor, const BSScrapArray<BSTTuple<BGSWorldLocation, float> >& arLocations, CombatFlagsT<__int64> aFlags);
};

class CombatPathSpeed
{
};

// The reference visitor's captures (stand-in for the game's lambda).
struct FleeToAllyVisitor
{
	ActorSmartPtr<Actor>* pAttacker;
	ActorSmartPtr<Actor>* pTarget;
	BGSWorldLocation* pAttackerLocation;
	BGSWorldLocation* pTargetLocation;
	float* pRadius;
	float* pSpeed;
	BSScrapArray<BSTTuple<BGSWorldLocation, float> >* pLocations;
};

struct VisitReferenceHandle
{
	const FleeToAllyVisitor* pVisitor;
};

extern const float real_7f7fffff;

class CombatBehaviorFleeToAlly : public CombatBehaviorFleeBase
{
public:
	void Enter();
};

// src: PC_PDB_2019 0x14113ac90
void CombatBehaviorFleeToAlly::Enter()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	ActorSmartPtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pTree->pController->GetTarget());
	if (sptarget.pPointer)
	{
		BGSWorldLocation attackerWorldLoc = spattacker.pPointer->GetWorldLocation();
		BGSWorldLocation targetWorldLoc = sptarget.pPointer->GetWorldLocation();
		float fspeed = CombatPath::CalculateSpeed(spattacker.pPointer, CombatPath::SPEED_5);
		BSScrapArray<BSTTuple<BGSWorldLocation, float> > allyLocationArray;
		float fattackerRadius = spattacker.pPointer->GetRadius();
		FleeToAllyVisitor kVisitor = { &spattacker, &sptarget, &attackerWorldLoc, &targetWorldLoc, &fattackerRadius, &fspeed, &allyLocationArray };
		{
			ReferenceHandleRegistry::LockedTable& kReferences = pLoadedReferenceCollection->kReferences;
			BSAutoReadLock kLock(&kReferences.kLock);
			VisitReferenceHandle kVisit = { &kVisitor };
			kReferences.kTable.ForEachImpl(kVisit);
		}
		if (allyLocationArray.size)
		{
			spPath = CombatPathUtilities::CreatePath(spattacker.pPointer, allyLocationArray, CombatFlagsT<__int64>(7));
			spPath->GetRequest()->SetFlag2(spattacker.pPointer->DoesSwim());
			CombatBehaviorContextFlee::AddFleeAvoidNodes(spPath, real_7f7fffff);
			spPath->Start();
			spAimController = new CombatDisableAimController(CombatBehaviorController_pCurrentThread->GetCombatController(), CombatAimController::PRIORITY_5, CombatFlagsT<int>());
			if (spAimController->Timer.IsExpired() && spAimController->IsNotFlag1())
				spAimController->Update();
		}
	}
	if (!spPath)
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace ns_CombatBehaviorFleeToAlly_Enter
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14113b830  game/ai/combat/CombatBehaviorFlee.cpp:406
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFleeToCover_Enter {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);

extern SettingT<GameSettingCollection> fCombatFleeCoverDistanceMin;
extern SettingT<GameSettingCollection> fCombatFleeCoverDistanceMax;
extern SettingT<GameSettingCollection> fCombatFleeCoverSearchRadius;
extern SettingT<GameSettingCollection> fCombatFleeCoverSearchDistance;
extern SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax;

struct EngineHeap {
    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}
};

class NiRefObject : public EngineHeap {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects)); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long c = _InterlockedDecrement(&m_uiRefCount);
        if (c == 0)
            DeleteThis();
    }

    long m_uiRefCount;                  // 0x08

    static unsigned int ms_uiObjects;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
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


class Actor {
public:
    bool DoesSwim();

    char m_unk00[0x20];
    BSHandleRefObject m_handleRef;      // 0x20
    char m_unk30[0x2d0 - 0x30];
    bool IsPlayerTeammate() const { return (uiBoolBits >> 26) & 1; }

    unsigned int uiBoolBits;            // 0x2d0
};

template <>
class NiPointer<Actor> {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->m_handleRef.DecRefCount();
    }
    Actor* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspOut);
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }
    NiPointer<T> spObject;
    T* pObject;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    char m_unk00[0x68];
    BSPointerHandle<Actor> hAttacker;   // 0x68
    char m_unk6C[0x178 - 0x6c];
    Actor* pCachedAttacker;             // 0x178
};

struct CombatBehaviorTreeData {
    char m_unk00[0x68];
    CombatController* pController;      // 0x68
};

struct CombatBehaviorThreadData {
    char m_unk00[0x158];
    CombatBehaviorTreeData* pTreeData;  // 0x158
};

extern "C" __declspec(thread) CombatBehaviorThreadData* CombatBehaviorController_pCurrentThread;

inline CombatController* GetCurrentCombatController() { return CombatBehaviorController_pCurrentThread->pTreeData->pController; }

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    T Flags;
};

template <class T>
__forceinline CombatFlagsT<T> MakeFlags(T aFlags)
{
    CombatFlagsT<T> k(aFlags);
    CombatFlagsT<T>* ap[1] = { &k };
    ap[0]->Flags = aFlags;
    return k;
}

class CombatRange {
public:
    CombatRange(float afMin, float afMax) : fMin(afMin), fMax(afMax) {}
    float fMin;
    float fMax;
};

class CombatCoverSearchData {
public:
    CombatCoverSearchData(CombatController* apController, CombatFlagsT<int> aFlags, const CombatRange& arRange,
                          const CombatRange& arDistanceRange);
    ~CombatCoverSearchData();

    char m_unk00[0x78];
};

class CombatPathingSearchArea;

class CombatCoverSearch : public NiRefObject {
public:
    CombatCoverSearch(const CombatCoverSearchData& arData);
    void SetSearchArea(CombatPathingSearchArea* apArea);

    char m_unk10[0x178 - 0x10];
};

class CombatCoverSearchResult : public NiRefObject {
public:
    CombatCoverSearchResult(CombatCoverSearch* apSearch);

    char m_unk10[0x20 - 0x10];
};

extern "C" unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

namespace CombatMathUtilities {
struct Sphere {
    Sphere(const float* apCenter, float afRadius) : usFlags(0), ucType(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), bInverted(false)
    {
        fCenter[0] = apCenter[0];
        fCenter[1] = apCenter[1];
        fCenter[2] = apCenter[2];
        fRadius = afRadius;
    }

    unsigned short usFlags;
    unsigned char ucType;
    bool bInverted;
    float fCenter[3];
    float fRadius;
};

class GenericShape {
public:
    GenericShape(const Sphere& arSphere) { memcpy_s(Data, sizeof(Data), &arSphere, sizeof(arSphere)); }
    char Data[0xa0];
};
} // namespace CombatMathUtilities

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0), bLocal(1) {}
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    void ConstructItems(unsigned int auiIndex, unsigned int auiCount, U aItem);

    void push_back(const T& arItem)
    {
        unsigned int index =
            AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->uiCapacity, sizeof(T));
        if (index != 0xffffffff)
            ConstructItems<const T&>(index, 1, arItem);
    }
};

class CombatObject : public NiRefObject {
public:
};

struct CombatPathingSearchAreaShapes {
    BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > Shapes;   // 0x10
};

class CombatPathingSearchArea : public CombatObject, public CombatPathingSearchAreaShapes {
public:
    __forceinline CombatPathingSearchArea(const CombatMathUtilities::GenericShape& arShape) { Shapes.push_back(arShape); }
    virtual ~CombatPathingSearchArea();
};

struct PathingRequestData {
    char m_unk00[0xdc];
    unsigned char ucFlags;              // 0xdc

    void SetAllowWalk(bool abWalk)
    {
        if (abWalk)
            ucFlags |= 2;
        else
            ucFlags &= ~2;
    }
};

class CombatPath : public NiRefObject {
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Start();                       // 0x30
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual PathingRequestData* GetRequestData();   // 0x88

    void SetSearchRadius(float afDistance);
    void SetSearchDistance(float afDistance);
};

class CombatNavmeshSearch;
class CombatPathingGoalPolicyFindCover {
public:
    CombatPathingGoalPolicyFindCover(CombatCoverSearch* apSearch) : pUnk00(0), spCoverSearch(apSearch) {}

    CombatNavmeshSearch* pUnk00;
    NiPointer<CombatCoverSearch> spCoverSearch;
};

class CombatPathUtilities {
public:
    template <class T>
    static CombatPath* CreateGenericPath(Actor* apActor, const T& arGoal, CombatFlagsT<__int64> aFlags);
};

class CombatBehaviorContextFlee {
public:
    static void AddFleeAvoidNodes(CombatPath* apPath, float afDistance);
};

extern "C" char* pPlayer_2;
extern "C" unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class CombatBehaviorFleeBase {
public:
    NiPointer<CombatPath> spCombatPath;     // 0x00
    char m_unk08[8];
};

class CombatCoverLocation : public NiRefObject {
};

class CombatBehaviorFleeToCover : public CombatBehaviorFleeBase {
public:
    void Enter();

    NiPointer<CombatCoverLocation> spCoverLocation;             // 0x10
    NiPointer<CombatCoverSearch> spCoverSearch;                 // 0x18
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;     // 0x20
};

__forceinline CombatController* StoreFlagAfterCtrl(CombatController* pCtrl)
{
    CombatFlagsT<int> k(0x102);
    CombatFlagsT<int>* ap[1] = { &k };
    ap[0]->Flags = 0x102;
    return pCtrl;
}
// src: PC_PDB_2019 0x14113b830
void CombatBehaviorFleeToCover::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCurrentCombatController()->GetAttacker());

    spCoverSearch = new CombatCoverSearch(CombatCoverSearchData(
        StoreFlagAfterCtrl(GetCurrentCombatController()), CombatFlagsT<int>(0x102),
        CombatRange(fCombatFleeCoverDistanceMax.uValue.f, FLT_MAX),
        CombatRange(fCombatFleeCoverDistanceMin.uValue.f, FLT_MAX)));
    spCoverSearchResult = new CombatCoverSearchResult(spCoverSearch);

    CombatPathingGoalPolicyFindCover findCoverGoal(spCoverSearch);
    if (spattacker.pObject->IsPlayerTeammate()) {
        spCoverSearch->SetSearchArea(new CombatPathingSearchArea(CombatMathUtilities::GenericShape(
            CombatMathUtilities::Sphere(reinterpret_cast<const float*>(pPlayer_2 + 0xd0),
                                        fCombatHidePlayerTeammateDistanceMax.uValue.f))));
    }

    spCombatPath = CombatPathUtilities::CreateGenericPath(spattacker.pObject, findCoverGoal, CombatFlagsT<__int64>(7));
    spCombatPath->SetSearchRadius(fCombatFleeCoverSearchRadius.uValue.f);
    spCombatPath->SetSearchDistance(fCombatFleeCoverSearchDistance.uValue.f);
    CombatPath* ppath = spCombatPath;
    ppath->GetRequestData()->SetAllowWalk(spattacker.pObject->DoesSwim());
    CombatBehaviorContextFlee::AddFleeAvoidNodes(spCombatPath, FLT_MAX);
    spCombatPath->Start();
}
}   // namespace ns_CombatBehaviorFleeToCover_Enter
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14113bcc0  game/ai/combat/CombatBehaviorFlee.cpp:427
namespace ns_CombatBehaviorFleeToCover_Update {
class TESObjectWEAP;



enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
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

class AITimer
{
public:
	bool IsExpired() const { return AITimer_fTimer - fStart >= fEnd; }

	float fStart;
	float fEnd;
};

class CombatObject : public RefCounted
{
public:
	__forceinline void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
};

class CombatCoverLocation : public RefCounted
{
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
	bool IsDone() const { return eState == 5 || eState == 6; }
	bool IsFailed() const { return eState == 6; }

	uint32_t hActor_iBits;
	uint32_t eState;
	uint32_t eLastState;
};

class CombatBehaviorFleeBase
{
public:
	NiPointer<CombatPath> spPath;
	NiPointer<CombatDisableAimController> spAimController;
};

class CombatBehaviorFleeToCover : public CombatBehaviorFleeBase
{
public:
	void Update();

	NiPointer<CombatCoverLocation> spCoverLocation;
	NiPointer<CombatCoverSearch> spCoverSearch;
	NiPointer<CombatCoverSearchResult> spCoverSearchResult;
};

extern const float real_ff7fffff;

// src: PC_PDB_2019 0x14113bcc0
void CombatBehaviorFleeToCover::Update()
{
	spPath->Update();
	if (spCoverSearch && (spPath->eLastState == 1 || spPath->eLastState == 7)
		&& !(spPath->eState == 1 || spPath->eState == 3 || spPath->eState == 7 || spPath->eState == 9)
		&& spCoverSearchResult->GetResult(spCoverLocation))
	{
		spCoverSearch = 0;
		spCoverSearchResult = 0;
		spPath->AddPathController(new CombatEnterCoverPathController(spCoverLocation, real_ff7fffff, real_ff7fffff, real_ff7fffff, real_ff7fffff));
		spPath->Start();
		spAimController = new CombatDisableAimController(CombatBehaviorController_pCurrentThread->GetCombatController(), CombatAimController::PRIORITY_5, CombatFlagsT<int>());
		if (spAimController->Timer.IsExpired() && spAimController->IsNotFlag1())
			spAimController->Update();
	}
	if (spPath->IsDone())
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(spPath->IsFailed());
		pThread->Ascend();
	}
}
}   // namespace ns_CombatBehaviorFleeToCover_Update

// @f4 0x14113c4a0  game/ai/combat/CombatBehaviorFlee.cpp:577
namespace ns_CombatBehaviorPanic_Enter {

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

    // src: PC_PDB_2019 0x1410c7be0
    void Ascend();
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    // src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data() : fValue(0.0f) {}

        float fValue;
    };
};

// src: PC_PDB_2019 (CombatAnimation)
class CombatAnimation
{
public:
    // src: PC_PDB_2019 (CombatAnimation::ANIM)
    enum ANIM
    {
    };

    // src: PC_PDB_2019 0x140ffa0d0
    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

// src: PC_PDB_2019 (CombatBehaviorPanic)
class CombatBehaviorPanic
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x14113c4a0
void CombatBehaviorPanic::Enter()
{
    // Look up the attacker of the combat controller this behavior runs for.
    CombatHandlePtrProxy<Actor> attacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    // Q14: a separate holder takes over the looked-up pointer as a plain pointer. Built from attacker.spObject
    // as a whole, the frame is addressed through rsp instead of r11 and the function is 4 bytes longer; with the
    // proxy owning the reference it is 9 bytes shorter.
    BSScopedHandleRef<Actor> spattacker(attacker.spObject.m_pObject);
    // Leave the behavior when the attacker cannot play the panic animation.
    if (!CombatAnimation::Execute(attacker.GetPointer(), (CombatAnimation::ANIM)0x21, ActionInput::Data()))
        CombatBehaviorController_pCurrentThread->Ascend();
}
}   // namespace ns_CombatBehaviorPanic_Enter

// @f4 0x14113c590  game/ai/combat/CombatBehaviorFlee.cpp:585
namespace ns_CombatBehaviorPanic_Update {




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

class CombatBehaviorPanic : public CombatBehaviorAction
{
public:
    void Update();
};

// src: PC_PDB_2019 0x14113c590
void CombatBehaviorPanic::Update()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());

    if (!CombatBehaviorController_pCurrentThread->GetInitialUpdate() && !spattacker.pObject->IsMovementAnimationDriven())
        CombatBehaviorController_pCurrentThread->Ascend();
}
}   // namespace ns_CombatBehaviorPanic_Update

// @f4 0x14113c670  game/ai/combat/CombatBehaviorFlee.cpp:654
namespace ns_CombatBehaviorHide_Enter {

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess (slot 1, called when the count reaches zero)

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

// Only the members this function needs.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileArray* SourceFiles;                // +08 (a TESFileContainer)
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();
};

class Actor : public TESObjectREFR
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void DrawWeaponMagicHands(bool abDraw);  // slot 0x648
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

// Values seen in this function; the names are guesses.
enum COMBAT_STANCE : int
{
    kStanceUnknown3 = 3,  // meaning unknown
    kStanceUnknown4 = 4,  // meaning unknown
    kStanceUnknown5 = 5   // meaning unknown
};

// Only the member this function reads.
class CombatState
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
    uint32_t uiUnknown68;  // meaning unknown
    uint8_t ucUnknown6C;   // meaning unknown
    bool bUnknown6D;       // meaning unknown; picks the hide animation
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
    CombatState* pCombatState;  // +048
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    BSPointerHandle<Actor> hAttacker;  // +068
    BSPointerHandle<Actor> hTarget;    // +06C
    BSPointerHandle<Actor> hLastTarget;  // +070
    COMBAT_STANCE eCurrentStance;        // +074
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

    bool UpdateStance();
    void ForceStance(COMBAT_STANCE aeStance);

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

};

// The behavior thread that is updating on this thread (name is a guess).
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
    enum ANIM
    {
        kHideUnknown22 = 0x22,  // name is a guess
        kHideUnknown27 = 0x27   // name is a guess
    };
    static bool Execute(Actor*, ANIM, ActionInput::Data);
};



template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatBehaviorHide : public CombatBehaviorContextAction<CombatBehaviorContextFlee>
{
public:
    AITimer HideTimer;       // +00
    AITimer CheckHideTimer;  // +08

    void Enter();
};

// src: PC_PDB_2019 0x14113c670
void CombatBehaviorHide::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());

    CombatController* pCombatController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    COMBAT_STANCE eStance = pCombatController->eCurrentStance;
    if (eStance == kStanceUnknown4 || eStance == kStanceUnknown5)
    {
        pCombatController->ForceStance(eStance);
    }
    else
    {
        pCombatController->UpdateStance();
        CombatAnimation::ANIM eAnim = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->bUnknown6D
            ? CombatAnimation::kHideUnknown22 : CombatAnimation::kHideUnknown27;
        if (CombatAnimation::Execute(spattacker.pObject, eAnim, ActionInput::Data(0.0f)))
        {
            CombatBehaviorController_pCurrentThread->pController->pCombatController->ForceStance(
                pCombatController->eCurrentStance == kStanceUnknown3 ? kStanceUnknown5 : kStanceUnknown4);
        }
    }

    spattacker.pObject->DrawWeaponMagicHands(true);
}
}   // namespace ns_CombatBehaviorHide_Enter

// @f4 0x14113cc60  game/ai/combat/CombatBehaviorFlee.cpp:600
namespace ns_CombatBehaviorContextHide_Update {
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

class TESForm;

class BGSWorldLocation
{
public:
	BGSWorldLocation& operator=(const BGSWorldLocation& a)
	{
		SetPoint(kLocation, a.kLocation);
		pSpace = a.pSpace;
		return *this;
	}
	static void SetPoint(NiPoint3& d, const NiPoint3& s) { d.x = s.x; d.y = s.y; d.z = s.z; }

	NiPoint3 kLocation;
	TESForm* pSpace;
};

class TESObjectREFR : public TESForm
{
public:
	BGSWorldLocation GetWorldLocation() const;
};


enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool IsPathing() const;   // Actor::IsPathing (unbound in the map)
	bool IsFlag26() const { return (uiFlags2d0 >> 26) & 1; }

	uint8_t pad30[0x2d0 - 0x30];
	uint32_t uiFlags2d0;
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


extern float AITimer_fTimer;

class AITimeStamp
{
public:
	float GetAge() const { return AITimer_fTimer - fTime; }

	float fTime;
};

class CombatState
{
public:
	uint8_t pad00[0x27];
	bool bFlag27;
	uint8_t pad28[0x5c - 0x28];
	AITimeStamp kTimeStamp5c;

	AITimeStamp GetTimeStamp() const { return kTimeStamp5c; }
};

class CombatInventory
{
public:
	uint8_t pad00[0x1bc];
	float fActorExtents;
	uint8_t pad1c0[0x1d0 - 0x1c0];
	float fMaximumOptimalOffensiveRange;
	float fMinimumRange;
};

class CombatController
{
public:
	uint8_t pad00[0x48];
	CombatState* pState;
	CombatInventory* pInventory;
	uint8_t pad60[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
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
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern const float fCombatHideUnreachableLocationDistance_uValue_str;
extern const float fCombatHideUnreachableLocationDistancePlayer_uValue_str;
extern const float fCombatHideAttackedTimeThreshold_uValue_str;
extern const float fCombatHideUnreachableLocationTargetDistanceMult_uValue_str;
extern const NiPoint3 NiPoint3_ZERO;
extern Actor* TESObjectREFR_pPlayerRefr;

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
	static float CalculateDistanceSquared(const TESObjectREFR* apRef, const BGSWorldLocation& arLocation);
};

template <class T>
class CombatBehaviorContext
{
public:
	void Fail();
};

class CombatBehaviorContextFlee : public CombatBehaviorContext<CombatBehaviorContextFlee>
{
};

class CombatBehaviorContextHide : public CombatBehaviorContextFlee
{
public:
	void Update();

	BGSWorldLocation UnreachableTargetWorldLoc;
	float fUnreachableTargetDistance;
};

inline float AddEps(float a) { static const float fEpsilon = 0.0001f; return a + fEpsilon; }

// src: PC_PDB_2019 0x14113cc60
void CombatBehaviorContextHide::Update()
{
	CombatController* pController = CombatBehaviorController_pCurrentThread->pTree->pController;
	CombatInventory* pInventory = pController->pInventory;
	if (pInventory->fActorExtents + pInventory->fMaximumOptimalOffensiveRange > AddEps(pInventory->fMinimumRange))
	{
		ActorSmartPtr<Actor> spattacker(pController->GetAttacker());
		ActorSmartPtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pTree->pController->GetTarget());
		if (UnreachableTargetWorldLoc.pSpace)
		{
			float fDistance = CombatUtilities::CalculateDistanceSquared(sptarget.pPointer, UnreachableTargetWorldLoc);
			float fMax = (sptarget.pPointer != TESObjectREFR_pPlayerRefr && !sptarget.pPointer->IsFlag26()) ? fCombatHideUnreachableLocationDistance_uValue_str : fCombatHideUnreachableLocationDistancePlayer_uValue_str;
			CombatState* pState = CombatBehaviorController_pCurrentThread->pTree->pController->pState;
			bool bFail = true;
			if (((!pState->bFlag27 && pState->GetTimeStamp().GetAge() >= fCombatHideAttackedTimeThreshold_uValue_str) || spattacker.pPointer->IsPathing())
				&& !(fDistance > fMax * fMax))
			{
				float fScale = fCombatHideUnreachableLocationTargetDistanceMult_uValue_str;
				if (CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, sptarget.pPointer) >= fScale * fDistance)
					bFail = false;
			}
			if (bFail)
				Fail();
		}
		else if (AddEps(fUnreachableTargetDistance) >= pInventory->fMaximumOptimalOffensiveRange)
		{
			UnreachableTargetWorldLoc = sptarget.pPointer->GetWorldLocation();
		}
		else
			Fail();
	}
	else if (UnreachableTargetWorldLoc.pSpace)
	{
		UnreachableTargetWorldLoc.kLocation.x = NiPoint3_ZERO.x;
		UnreachableTargetWorldLoc.kLocation.y = NiPoint3_ZERO.y;
		UnreachableTargetWorldLoc.kLocation.z = NiPoint3_ZERO.z;
		UnreachableTargetWorldLoc.pSpace = 0;
	}
}
}   // namespace ns_CombatBehaviorContextHide_Update

// @f4 0x14113f080  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_CombatBehaviorFlee_lambda_6f261b38_operator_call {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct NiRefObject {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR_14070dfe0 {
    char pad00[0x20];
    NiRefObject handleRef;
};

template <class T>
struct NiPointer_14070dfe0 {
    T* m_pObject;

    ~NiPointer_14070dfe0() throw() {
        if (m_pObject) {
            NiRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure_14070dfe0 {
    void* pOwner;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& ahRef, TESObjectREFR_14070dfe0*& aspOut);
int CombatBehaviorFlee_lambda_074c1d2b_operator_call(void* apOwner, TESObjectREFR_14070dfe0* apRef);

int CombatBehaviorFlee_lambda_6f261b38_operator_call(Closure_14070dfe0* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR_14070dfe0* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, raw);
    NiPointer_14070dfe0<TESObjectREFR_14070dfe0> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return CombatBehaviorFlee_lambda_074c1d2b_operator_call(apThis->pOwner, spref.m_pObject);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFlee_lambda_6f261b38_operator_call

// @f4 0x14113f590  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorMemberFunc_Actor {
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
Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_Actor(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorMemberFunc_Actor(void* result, void* apName, void* arCondition, void* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_Actor(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorMemberFunc_Actor

// @f4 0x14113f640  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorContextFlee {
// CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorContextFlee: creates a node with CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextFlee, names it "ConditionalNode - <name>", hands it the context, and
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
Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextFlee(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(Node* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorContextFlee(Result* result, const char* apName, Creator* arCondition, Context* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextFlee(arCondition, 0);
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ConditionalNode_s, apName);
    node->name.BSFixedString_operator_assign_2(BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorContextFlee

// @f4 0x14113f6f0  game/ai/combat/CombatBehaviorTree.inl:71
namespace ns_CombatBehaviorTree_AddRandomSequenceNode_CombatBehaviorFunc1 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBe
// haviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@@@@@6B@
// at CombatBehaviorTreeConditionalNode_vftable_SettingT, the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_SettingT;

// A game setting (its members are not used here).

// The chance: an expression that calls a float function of a game setting, given the setting.
struct SettingFunctionChanceExpression
{
	float (*m_function)(SettingT<GameSettingCollection>*);  // 00
	SettingT<GameSettingCollection>* m_setting;             // 08
};

// The condition: a bool function of one float, called with the chance.
struct SettingFunctionRandomCondition
{
	bool (*m_function)(float);                 // 00
	SettingFunctionChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct SettingFunctionRandomConditionalNode : CombatBehaviorTreeNode
{
	SettingFunctionRandomCondition m_condition;  // 28
	bool m_flag40;                             // 40
};


struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomSequenceNode_CombatBehaviorFunc1(const char* apName, const SettingFunctionChanceExpression* arChance, TreeBuilder* apNode)
{
	SettingFunctionRandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *arChance;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	SettingFunctionRandomConditionalNode* node =
		static_cast<SettingFunctionRandomConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(SettingFunctionRandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_SettingT;
		node->m_condition = condition;
		node->m_flag40 = false;
	}
	else
	{
		node = 0;
	}

	char pname[260];
	FormatTextBuffer(pname, 260, "RandomNode - %s", apName);
	node->m_name.BSFixedString_operator_assign_2(BSFixedString(pname));
	CombatBehaviorTreeNode_AddChild(node, apNode);
	return CombatBehaviorTree_AddNode(apName, apNode);
}
}   // namespace ns_CombatBehaviorTree_AddRandomSequenceNode_CombatBehaviorFunc1

// @f4 0x14113f800  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextFlee {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextFlee;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> FleeBlackboard;


// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<FleeBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Flee...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<FleeBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    static CombatStaticBlackboardMemberArray<FleeBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(); }
};


// The context flee behaviors run in.  src: RTTI
class CombatBehaviorContextFlee : public CombatStaticBlackboard<FleeBlackboard> {
};

// Makes room for a CombatBehaviorContextFlee and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextFlee>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<FleeBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextFlee) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextFlee();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextFlee

// @f4 0x14113f960  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEnableBlackboardFlag_CombatBlackboardFlag {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: modding community (Buffout 4 PDB)

// A behavior that sets a blackboard flag while it runs.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorEnableBlackboardFlag {
public:
    CombatBehaviorEnableBlackboardFlag(CombatBlackboardFlag* flag) { CombatBehaviorEnableBlackboardFlag_ctor(flag); }

    // CombatBehaviorEnableBlackboardFlag::CombatBehaviorEnableBlackboardFlag(CombatBlackboardFlag*)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEnableBlackboardFlag* CombatBehaviorEnableBlackboardFlag_ctor(CombatBlackboardFlag* flag);

    uint8_t data[8];
};

// Makes room for a CombatBehaviorEnableBlackboardFlag on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>(CombatBlackboardFlag*& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorEnableBlackboardFlag) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorEnableBlackboardFlag(a1);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEnableBlackboardFlag_CombatBlackboardFlag

// @f4 0x14113fa20  game/ai/combat/CombatBehaviorStack.inl:99
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFaceAngle_float_bool {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1, class A2>
    ObjectPtr Allocate(A1& a1, A2& a2);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A behavior that turns to an angle.  src: RTTI (name); layout src: reasoned (0x10 bytes)
class CombatBehaviorFaceAngle {
public:
    CombatBehaviorFaceAngle(float angle, bool relative) { CombatBehaviorFaceAngle_ctor(angle, relative); }

    // CombatBehaviorFaceAngle::CombatBehaviorFaceAngle(float,bool)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorFaceAngle* CombatBehaviorFaceAngle_ctor(float angle, bool relative);

    uint8_t data[0x10];
};

// Makes room for a CombatBehaviorFaceAngle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFaceAngle, float, bool>(float& a1, bool& a2)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFaceAngle) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorFaceAngle(a1, a2);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFaceAngle_float_bool

// @f4 0x14113fd70  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMoveToReference {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// The base the behavior gets its constructor from.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorFollowPath {
public:
    CombatBehaviorFollowPath() { CombatBehaviorFollowPath_ctor_CombatBehaviorMisc(); }

    // CombatBehaviorFollowPath::CombatBehaviorFollowPath(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorFollowPath* CombatBehaviorFollowPath_ctor_CombatBehaviorMisc();

    uint8_t data[8];
};

// A behavior that moves to a reference.  src: RTTI
class CombatBehaviorMoveToReference : public CombatBehaviorFollowPath {
};

// Makes room for a CombatBehaviorMoveToReference on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMoveToReference>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorMoveToReference) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorMoveToReference();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMoveToReference

// @f4 0x141140390  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee {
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
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141140480  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlee_CombatPathingGoalPolicyStandard {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    long refCount;  // 08
};

class CombatPathingRequest : public BSPathingRequest
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pointer) : object(pointer)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    template <class Y>
    NiPointer(NiPointer<Y>&& other) : object(other.object)
    {
        other.object = 0;
    }
    ~NiPointer()
    {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }

    T* object;
};

class CombatPathingContext;

template <class T>
class BSTSmartPointer
{
public:
    T* object;
};

void CombatPathBuilderStandard_ctor(void* builder, const NiPointer<BSPathingRequest>& request,
                   const BSTSmartPointer<CombatPathingContext>& context);
extern const void* CombatPathBuilderT_vftable_CombatPathingGoalPolicyStandard[];

class CombatPathBuilder
{
public:
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* memory);

    CombatPathBuilder(const NiPointer<BSPathingRequest>& request,
                        const BSTSmartPointer<CombatPathingContext>& context)
    {
        CombatPathBuilderStandard_ctor(this, request, context);
        vtable = CombatPathBuilderT_vftable_CombatPathingGoalPolicyStandard;
    }

    const void* const* vtable;  // 000
    uint8_t data[0x1C8];        // 008
};

// Creates the standard combat path builder for a pathing request.
CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlee_CombatPathingGoalPolicyStandard(CombatPathingRequest* apRequest, const BSTSmartPointer<CombatPathingContext>& arspSolution)
{
    return new CombatPathBuilder(NiPointer<CombatPathingRequest>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlee_CombatPathingGoalPolicyStandard

// @f4 0x141140c60  game/ai/combat/CombatPathUtilities.h:56
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover {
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

struct CombatPathingGoalPolicyFindCover {
    uint64_t pSearch;
    SmartPtr2 spCoverSearch;
};
struct Req {
    SmartPtr sp;
    CombatPathingGoalPolicyFindCover goal;
    SearchStd search;
    Req(const CombatPathingGoalPolicyFindCover& g, const SearchStd& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover(void* actor, const Req& req, const DestNone& dest, Flags flags);
// src: PC_PDB_2019 0x141140c60
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover(void* apActor, const CombatPathingGoalPolicyFindCover& arGoalPolicy, Flags aParameters) {
    Req req(arGoalPolicy, SearchStd());
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover(apActor, req, DestNone(), aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover

// @f4 0x141141eb0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6f261b38 {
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

// Name is a guess: the inner lambda's closure type; CombatBehaviorFlee_lambda_074c1d2b_operator_call is its operator().
class ReferenceVisitor;
BSContainer::ForEachResult CombatBehaviorFlee_lambda_074c1d2b_operator_call(const ReferenceVisitor&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_6f261b383fd71c0bdcb72bf30231e68a>.
struct VisitReferenceHandle
{
    const ReferenceVisitor& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? CombatBehaviorFlee_lambda_074c1d2b_operator_call(visitor, ref) : BSContainer::kContinue;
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

    // src: PC_PDB_2019 0x141141eb0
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6f261b38

// @f4 0x1411448d0  game/ai/combat/CombatPathingRequest.h:66
namespace ns_CombatPathingSearchArea_ctor_CombatMathUtilities {
extern volatile long NiRefObject_ms_uiObjects;
void BSTArrayBase_ctor(void* base);

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SearchCells {
    SearchCells() : capacity(0x80000000) { BSTArrayBase_ctor(&size); }

    uint32_t capacity;
    uint32_t unk04;
    uint8_t local[0x140];
    uint32_t size;
};

void BSTArray_Add_CombatMathUtilities_GenericShape(SearchCells* cells, const SearchCells& other);

// src: RTTI (CombatObject)
class CombatObject : public NiRefObject {
public:
    CombatObject() {}
    virtual ~CombatObject();

    SearchCells cells;
};

// src: RTTI (CombatPathingSearchArea)
class CombatPathingSearchArea : public CombatObject {
public:
    CombatPathingSearchArea(const SearchCells& other);
    virtual ~CombatPathingSearchArea();
};

CombatPathingSearchArea::CombatPathingSearchArea(const SearchCells& arShape) {
    BSTArray_Add_CombatMathUtilities_GenericShape(&cells, arShape);
}
}   // namespace ns_CombatPathingSearchArea_ctor_CombatMathUtilities

// @f4 0x141147d20  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFlee {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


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

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyFlee(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFlee

// @f4 0x141147e90  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFlee {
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

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFlee(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFlee

// @f4 0x141148f00  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextFlee;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> FleeBlackboard;


// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<FleeBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Flee...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<FleeBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    static CombatStaticBlackboardMemberArray<FleeBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(); }
};


// The context flee behaviors run in.  src: RTTI
class CombatBehaviorContextFlee : public CombatStaticBlackboard<FleeBlackboard> {
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // CombatBehaviorTreeCreateContextNode<C>::EnterContext(CombatBehaviorThread*,CombatBehaviorStack::ObjectPtr)
    // src: modding community (Buffout 4 PDB)
    void CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextFlee(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>::Enter(CombatBehaviorThread* apThread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<FleeBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = apThread->stack.size + ((dataSize + sizeof(CombatBehaviorContextFlee) + 3) & ~3u);
    apThread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr pcontextPtr = { &apThread->stack, apThread->stack.size };
    apThread->stack.size = newSize;
    new (apThread->stack.buffer + pcontextPtr.offset) CombatBehaviorContextFlee();
    CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextFlee(apThread, pcontextPtr);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Enter

// @f4 0x141149140  game/ai/combat/CombatBehaviorTreeNode.inl:119
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorMoveToReference {

struct CombatBehaviorThread
{
    char* Stack_pBuffer;             // 0x00
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;           // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t uiStackPosition;         // 0x120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size) throw();
void CombatBehaviorFollowPath_Enter(void* child) throw();

class MoveToReference_CombatBehaviorMoveToReference_ctor_TESObjectREFR
{
public:
    MoveToReference_CombatBehaviorMoveToReference_ctor_TESObjectREFR(TESObjectREFR* target, float range) throw();   // CombatBehaviorMoveToReference_ctor_TESObjectREFR

    void* storage;
};

struct Node
{
    void* vtable;                       // 0x00
    char pad08[0x28 - 0x8];
    TESObjectREFR* (*getTarget)();      // 0x28
    float range;                        // 0x30
};

void CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorMoveToReference(Node* node, CombatBehaviorThread* apThread)
{
    uint32_t end = apThread->Stack_uiSize + sizeof(MoveToReference_CombatBehaviorMoveToReference_ctor_TESObjectREFR);
    CombatBehaviorStack_CheckBuffer(apThread, end);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = end;
    new (apThread->Stack_pBuffer + offset) MoveToReference_CombatBehaviorMoveToReference_ctor_TESObjectREFR(node->getTarget(), node->range);
    CombatBehaviorFollowPath_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorMoveToReference

// @f4 0x1411497e0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Exit {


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
class CombatBehaviorFlee {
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
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>::Exit(CombatBehaviorThread* apThread)
{
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorFlee::Context) + 3) & ~3u;
    CombatBehaviorFlee::Context* context = reinterpret_cast<CombatBehaviorFlee::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Exit

// @f4 0x14114c1f0  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_LoadGame {


template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};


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
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray* GetSingletonArray();
struct Obj {
    Obj* InitFields();
};
class CombatBehaviorContextFlee : public CombatBehaviorContextBase {
public:
    __forceinline CombatBehaviorContextFlee() {
        reinterpret_cast<Obj*>(this)->InitFields();
    }
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        reinterpret_cast<CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> >*>(this)->LoadGame(apBuffer);
    }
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

// src: PC_PDB_2019 0x14114c1f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(1) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextFlee();
    reinterpret_cast<CombatBehaviorContextFlee*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_LoadGame

// @f4 0x14114c810  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlee {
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
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlee(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlee

// @f4 0x14114e2d0  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFlee {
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

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x14114e2d0
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFlee

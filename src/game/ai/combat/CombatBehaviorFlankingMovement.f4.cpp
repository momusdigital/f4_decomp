// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include <xmmintrin.h>
#include <float.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"
#include "NiPointer.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonSDM.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/CombatInventory.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "BSHandleRefObject.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSPathingSolution.h"
#include "shared/CombatPathingGoalPolicyFlankDistant.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/HandleManager.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/BGSEquipIndex.h"
#include "shared/CombatState.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/RefObj.h"
#include "shared/SmartPtr.h"
#include "shared/OwnedObject.h"
#include "shared/Handler.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatPathingGoalPolicyDistract.h"
#include "shared/CombatTargetLocationSearch.h"
#include "types/TESObjectCELL.h"
#include "shared/TESObjectWEAP.h"
#include "types/ActionInput.h"
#include "types/CombatBehavior.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatPathingGoalPolicyFlank.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "shared/CombatBehaviorStack.h"
#include "types/CombatPathManager.h"
#include "types/CombatObjectBase.h"
#include "types/CombatBehaviorContextFlankingMovement.h"

// @f4 0x141117180  game/ai/combat/CombatBehaviorFlankingMovement.cpp:118
namespace ns_CombatBehaviorContextFlankingMovement_CheckShouldStalk {
// src: PC_PDB_2019 0x141117180 (function name and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter name and layout of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class CombatInventory;
class CombatTargetLocation;

// The stalk range setting (src: PC_PDB_2019, the global fCombatFlankingStalkRange in the shared map)
extern SettingT<GameSettingCollection> fCombatFlankingStalkRange;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): a private
// stand-in because the shared BSHandleRefObject header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};



// src: PDB 1.10.155 (class template, member, IsInUse and QAge)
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

// src: PDB 1.10.155 (class template, the base, the constructors)
template <class TObject, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& a) : Handle(a) {}
    BSPointerHandle(const Handle& a) : Handle(a) {}
};

// the invalid handle (src: PDB 1.10.155, BSUntypedPointerHandle<21,5>::hNull), read through its placeholder
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// src: PDB 1.10.155 (the handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object)
struct BSHandleEntry
{
    BSUntypedPointerHandle21_5 hBits;
    BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template; GetSmartPointer with its parameters)
template <class TObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<TObject>& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        const uint32_t uiBits = aHandle.iBits;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
            const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<TObject*>(rEntry.pPointer);
            if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, members, the constructor, the conversion and the dereference)
template <class TObject>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(TObject* apObject, BSPointerHandle<TObject> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    TObject* pObject;                              // 00
    BSPointerHandle<TObject> hObject;              // 08
};

// src: PDB 1.10.155 (class template, members, the constructor from the proxy, the conversion and the dereference)
template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<TObject>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
            pObject = arProxy.pObject;
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    NiPointer<TObject> spObject; // 00
    TObject* pObject;            // 08
};

// src: PDB 1.10.155 (class, the member at its offset, the size 0x1f8)
class CombatInventory
{
public:
    uint8_t unknown000[0x1b0];
    float fMaxRange; // 1b0
    uint8_t unknown1b4[0x1f8 - 0x1b4];
};

// src: PDB 1.10.155 (class, the members at their offsets, GetAttacker, GetTarget, the size 0x190)
class CombatController
{
public:
    uint8_t unknown000[0x50];
    CombatInventory* pCombatInventory; // 50
    uint8_t unknown058[0x68 - 0x58];
    BSPointerHandle<Actor> hAttacker; // 68
    BSPointerHandle<Actor> hTarget;   // 6c
    uint8_t unknown070[0x178 - 0x70];
    NiPointer<Actor> spCachedAttacker; // 178
    NiPointer<Actor> spCachedTarget;   // 180
    uint8_t unknown188[0x8];

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
};

// src: PDB 1.10.155 (class, the member at its offset, the size 0x78)
class CombatBehaviorController
{
public:
    uint8_t unknown000[0x68];
    CombatController* pCombatController; // 68
    uint8_t unknown070[0x8];
};

// src: PDB 1.10.155 (class, the member at its offset, the size 0x198)
class CombatBehaviorThread
{
public:
    uint8_t unknown000[0x158];
    CombatBehaviorController* pController; // 158
    uint8_t unknown160[0x198 - 0x160];
};

// the current combat behaviour thread (src: PDB 1.10.155, CombatBehaviorController::pCurrentThread), a
// thread-local global read through its placeholder
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (class, bases, the member at its offset, the size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xb8 - 0x30];
    TESObjectCELL* pParentCell; // b8
    OBJ_REFR data;              // c0
    uint8_t unknown0f0[0x110 - 0xf0];
};

// src: PDB 1.10.155 (class, the first base, IsPointInAimCone with its parameters, the size 0x490)
class Actor : public TESObjectREFR
{
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afFOV) const;

    uint8_t unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (class)
class CombatTargetLocation
{
};

// src: PDB 1.10.155 (class, CalculateDistanceSquared with its parameters)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

// the aim cone in degrees (src: PDB 1.10.155, the global DEG_60), read through its placeholder
extern const float DEG_60_CombatBehaviorFlankingMovement;

// src: PDB 1.10.155 (class, the member, the size 0x8)
class CombatBehaviorContextFlankingMovement
{
public:
    bool CheckShouldStalk() const;

    NiPointer<CombatTargetLocation> spTargetLocation; // 00
};

// src: PC_PDB_2019 0x141117180
bool CombatBehaviorContextFlankingMovement::CheckShouldStalk() const
{
    bool bResult = false;
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    if (spattacker.pObject->IsPointInAimCone(sptarget.pObject->data.Location, DEG_60_CombatBehaviorFlankingMovement))
    {
        float fStalkRange = fCombatFlankingStalkRange.uValue.f;
        bResult = CombatUtilities::CalculateDistanceSquared(spattacker.pObject, sptarget.pObject) <
            (fStalkRange + CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory->fMaxRange) *
            (fStalkRange + CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory->fMaxRange);
    }
    return bResult;
}
}   // namespace ns_CombatBehaviorContextFlankingMovement_CheckShouldStalk

// @f4 0x141117370  game/ai/combat/CombatBehaviorFlankingMovement.cpp:138
namespace ns_CombatBehaviorContextFlankingMovement_CheckShouldStop {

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
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool GetMoving() const;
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
	uint8_t pad00[0x50];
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



extern const float real_3f800000;

class CombatTargetLocation
{
public:
	bool CheckAngle(const NiPoint3& arTargetPos, const NiPoint3& arAttackerPos, float afAngle) const;
};

class CombatTargetMapUtilities
{
public:
	static bool ReserveCurrentLocation(Actor* apAttacker, Actor* apTarget, NiPointer<CombatTargetLocation>& arspLocation);
};

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class CombatBehaviorContextFlankingMovement
{
public:
	bool CheckShouldStop(float afDistance);

	NiPointer<CombatTargetLocation> spTargetLocation;
};

// src: PC_PDB_2019 0x141117370
bool CombatBehaviorContextFlankingMovement::CheckShouldStop(float afDistance)
{
	bool bResult = false;
	if (spTargetLocation)
	{
		ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
		ActorSmartPtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pTree->pController->GetTarget());
		if (!sptarget.pPointer->GetMoving() && !(CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, sptarget.pPointer) >= afDistance * afDistance))
		{
			if (spTargetLocation->CheckAngle(sptarget.pPointer->GetPosition(), spattacker.pPointer->GetPosition(), real_3f800000))
				bResult = true;
			else if (CombatTargetMapUtilities::ReserveCurrentLocation(spattacker.pPointer, sptarget.pPointer, spTargetLocation))
				bResult = true;
		}
	}
	return bResult;
}
}   // namespace ns_CombatBehaviorContextFlankingMovement_CheckShouldStop

// @f4 0x141117ea0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:829
namespace ns_CombatBehaviorFlank_Update {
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

class TESObjectREFR : public TESForm
{
};


enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool IsMeleeAttacking() const;
	bool IsStartingMeleeAttack() const;   // Actor::IsMidMeleeAttack (unbound in the map)
	bool IsMovementAnimationDriven() const;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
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

class CombatTargetLocation : public RefCounted
{
};


extern uint32_t CombatApproachTargetPathController_GetClassType_uiclassType;
extern uint32_t CombatApproachTargetPathController_GetClassType_local_static_guard;

class CombatPathController
{
public:
	uint8_t pad00[0x34];
	uint8_t ucFlags;
};

class CombatApproachTargetPathController : public CombatPathController
{
public:
	static uint32_t GetClassType()
	{
		if (!(CombatApproachTargetPathController_GetClassType_local_static_guard & 1))
		{
			CombatApproachTargetPathController_GetClassType_local_static_guard |= 1;
			CombatApproachTargetPathController_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatApproachTargetPathController");
		}
		return CombatApproachTargetPathController_GetClassType_uiclassType;
	}
};

class CombatPath : public RefCounted
{
public:
	enum PATH_STATE
	{
		PATH_STATE_FAILED = 6
	};

	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void Update();

	void Stop();
	CombatPathController* GetPathController(uint32_t auiType) const;
	template <class T> T* GetPathController() const { return static_cast<T*>(GetPathController(T::GetClassType())); }
	bool IsActive() const { return eState >= 1 && eState <= 4; }

	uint32_t hActor_iBits;
	PATH_STATE eState;
	uint32_t eRequestState;
};

class CombatBehaviorContextFlankingMovement
{
public:
	bool CheckShouldStop(float afDistance);

	NiPointer<CombatTargetLocation> spTargetLocation;
};


class CombatTargetLocationSearch : public RefCounted
{
public:
	uint8_t pad10[0x60 - 0x10];
	float fStopDistance;
};

class CombatDisableAimController : public RefCounted
{
};

class CombatTargetLocationSearchResult : public RefCounted
{
public:
	bool GetResult(NiPointer<CombatTargetLocation>& arspLocation);
};

template <class T>
class CombatBehaviorContextAction : public CombatBehavior
{
};

class CombatBehaviorFlank : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement>
{
public:
	void Update();
	static __forceinline void SetLocation(CombatTargetLocation* p) { CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextFlankingMovement>()->spTargetLocation = p; }
	static __forceinline bool GetShouldStop(float f) { CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread; uint32_t i = pThread->kCurrentObject.uiIndex; return pThread->kCurrentObject.pStack->GetData<CombatBehaviorContextFlankingMovement>(i)->CheckShouldStop(f); }

	NiPointer<CombatPath> spPath;
	NiPointer<CombatDisableAimController> spAimController;
	NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
	NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;
};

// src: PC_PDB_2019 0x141117ea0
void CombatBehaviorFlank::Update()
{
	spPath->Update();
	NiPointer<CombatTargetLocation> sptargetLocation;
	if ((spPath->eRequestState == 1 || spPath->eRequestState == 7)
		&& !(spPath->eState == 1 || spPath->eState == 3 || spPath->eState == 7 || spPath->eState == 9)
		&& spTargetLocationSearchResult->GetResult(sptargetLocation))
	{
		SetLocation(sptargetLocation);
	}
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	if (spPath->IsActive() && (spPath->GetPathController<CombatApproachTargetPathController>()->ucFlags & 1)
		&& GetShouldStop(spTargetLocationSearch->fStopDistance))
	{
		spPath->Stop();
	}
	else if (spPath->IsActive() && spattacker.pPointer->IsMeleeAttacking() && !spattacker.pPointer->IsStartingMeleeAttack() && spattacker.pPointer->IsMovementAnimationDriven())
	{
		spPath->Stop();
	}
	if (spPath->eState == CombatPath::PATH_STATE_FAILED)
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
	else if (!spPath->IsActive() || CheckTargetChanged())
	{
		CombatBehaviorController_pCurrentThread->Ascend();
	}
}
}   // namespace ns_CombatBehaviorFlank_Update

// @f4 0x141118870  game/ai/combat/CombatBehaviorFlankingMovement.cpp:920
namespace ns_CombatBehaviorChase_Update {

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
    operator T*() const { return m_pObject; }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatTargetLocation : public NiRefObject
{
};

class CombatTargetLocationSearchResult
{
public:
    bool GetResult(NiPointer<CombatTargetLocation>& aspLocation);
};

class TESForm;
class BGSWorldLocation
{
public:
    BGSWorldLocation(const BSPathingLocation& arLocation);

    NiPoint3 kLocation;
    TESForm* pWorldSpace;
};

class CombatPathDestination
{
public:
    char pad000[0x58];
    char kPathingLocation[0x30];   // 58

    const BSPathingLocation& GetPathingLocation() const { return *reinterpret_cast<const BSPathingLocation*>(kPathingLocation); }
};

class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

class CombatPathController
{
public:
    char pad000[0x34];
    uint8_t ucFlags;   // 34
};

extern unsigned int CombatApproachTargetPathController_GetClassType_uiclassType;
extern unsigned int CombatApproachTargetPathController_GetClassType_local_static_guard;
extern const char str_CombatApproachTargetPathController[35];

class CombatApproachTargetPathController
{
public:
    // The class type is generated once, on first use.
    static unsigned int GetObjectClassType()
    {
        if (!(CombatApproachTargetPathController_GetClassType_local_static_guard & 1))
        {
            CombatApproachTargetPathController_GetClassType_local_static_guard |= 1;
            CombatApproachTargetPathController_GetClassType_uiclassType = CombatObjectBase::GenerateClassType(str_CombatApproachTargetPathController);
        }
        return CombatApproachTargetPathController_GetClassType_uiclassType;
    }
};

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void CombatPath_v01();
    virtual void CombatPath_v02();
    virtual void CombatPath_v03();
    virtual void CombatPath_v04();
    virtual void Update();   // 28
    virtual void CombatPath_v06();
    virtual void CombatPath_v07();
    virtual void CombatPath_v08();
    virtual void CombatPath_v09();
    virtual void CombatPath_v0a();
    virtual void CombatPath_v0b();
    virtual void CombatPath_v0c();
    virtual void CombatPath_v0d();
    virtual void CombatPath_v0e();
    virtual void CombatPath_v0f();
    virtual void CombatPath_v10();
    virtual const CombatPathDestination* GetDestination() const;   // 88

    CombatPathController* GetPathController(unsigned int auiClassType) const;
    void Stop();

    bool IsPathing() const { return iPathState >= 1 && iPathState <= 4; }

    char pad008[0xc];
    int iPathState;   // 14
    int iRequestState;   // 18
};

class CombatState
{
public:
    void ModifyUnreachableTargetDistance(Actor* apActor, const BGSWorldLocation& arLocation, float afDistance, bool abFlag);
};

class CombatGroup
{
public:
    char pad000[0x48];
    CombatState* pCombatState;   // 48
};

class CombatController
{
public:
    char pad000[0x68];
    CombatGroup* pCombatGroup;   // 68
};

struct CombatBehaviorStackFrame
{
    void* pNode;
    uint32_t uiContextOffset;
};

struct CombatBehaviorStack
{
    char* pBuffer;
    uint64_t uiBufferSize;
    uint32_t uiFrameCapacity;
    uint32_t uiFrameCount;

    CombatBehaviorStackFrame* GetFrames()
    {
        return (uiFrameCapacity & 0x80000000) ? reinterpret_cast<CombatBehaviorStackFrame*>(&pFrames) : pFrames;
    }

    CombatBehaviorStackFrame* pFrames;
};

struct ObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiFrameIndex;

    __forceinline void* GetContext() const
    {
        return pStack->pBuffer + pStack->GetFrames()[uiFrameIndex].uiContextOffset;
    }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    char pad000[0x128];
    ObjectPtr kCurrentFrame;   // 128
    char pad138[0x158 - 0x138];
    CombatController* pCombatController;   // 158

    __forceinline void* GetContext()
    {
        ObjectPtr frame = kCurrentFrame;
        return frame.pStack->pBuffer + frame.pStack->GetFrames()[frame.uiFrameIndex].uiContextOffset;
    }

};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextFlankingMovement
{
public:
    bool CheckShouldStop(float afDistance);

    NiPointer<CombatTargetLocation> spTargetLocation;
};


template <class Context>
class CombatBehaviorContextAction : public CombatBehavior
{
public:
    __forceinline static Context* GetContext() { return static_cast<Context*>(CombatBehaviorController_pCurrentThread->GetContext()); }
};


struct CombatTargetLocationSearch
{
    char pad000[0x60];
    float fDistance;   // 60
    char pad064[4];
    int eState;   // 68
};

class CombatTrackTargetAimController;
class CombatBehaviorChase : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement>
{
public:
    void Update();


    CombatPath* pPath;
    CombatTargetLocationSearch* pData;
    CombatTargetLocationSearchResult* pSearchResult;
    CombatTrackTargetAimController* pUnk18;
};

// src: PC_PDB_2019
void CombatBehaviorChase::Update()
{
    pPath->Update();

    NiPointer<CombatTargetLocation> sptargetLocation;
    if (pPath->iRequestState == 1 || pPath->iRequestState == 7)
    {
        int istate = pPath->iPathState;
        if (istate != 1 && istate != 3 && istate != 7 && istate != 9 && pSearchResult->GetResult(sptargetLocation))
        {
            CombatTargetLocation* plocation = sptargetLocation;
            GetContext()->spTargetLocation = plocation;
        }
    }

    CombatPath* ppath = pPath;
    if (ppath->IsPathing() && (ppath->GetPathController(CombatApproachTargetPathController::GetObjectClassType())->ucFlags & 1))
    {
        float fdistance = pData->fDistance;
        if (GetContext()->CheckShouldStop(fdistance))
            pPath->Stop();
    }

    if (pPath->iPathState == 6)
    {
        if (pData->eState != 2)
        {
            BGSWorldLocation location(pPath->GetDestination()->GetPathingLocation());
            CombatBehaviorController_pCurrentThread->pCombatController->pCombatGroup->pCombatState->ModifyUnreachableTargetDistance(0, location, pData->fDistance, true);
        }
        CombatBehaviorThread* pthread = CombatBehaviorController_pCurrentThread;
        pthread->SetFailed(true);
        pthread->Ascend();
    }
    else if (!pPath->IsPathing() || CheckTargetChanged())
    {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorChase_Update

// @f4 0x141118dc0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:995
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorStalk_Update {
#define NIREFOBJECT_SPECIAL_MEMBERS
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer(const NiPointer &arPointer) {
    T *pObject = arPointer.m_pObject;
    m_pObject = pObject;
    if (pObject)
      pObject->IncRefCount();
  }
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
  NiPointer &operator=(const NiPointer &arPointer) {
    return *this = arPointer.m_pObject;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  unsigned int QRefCount() const { return BSHandleRefObject::GetRefCount(); }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x130 - 0x30];
  unsigned stateFlags;
  bool IsMovementAnimationDriven() const;
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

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
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
struct AITimer {
  AITimer(float start, float target) : fStartTime(start), fTargetTime(target) {}
  float Elapsed(float now) const { return now - fStartTime; }
  bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

  float fStartTime, fTargetTime;
};

template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T aFlags) : Flags(aFlags) {}
};
extern void *operator_new(size_t);
class __declspec(novtable) CombatObject : public NiRefObject {
public:
  CombatObject() {
    m_uiRefCount = 0;
    _InterlockedIncrement(reinterpret_cast<long *>(&ms_uiObjects));
  }
  static void *operator new(size_t n) throw() { return operator_new(n); }
  static void operator delete(void *);
};
class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange, fOptimalMinRange;
};
class CombatController {
public:
  char eventSource[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char controllerState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  bool CheckTargetReachable(float) const;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char threadState[0x158];
  CombatBehaviorController *pController;
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatUtilities {
public:
  static float CalculateMeleeDistanceSquared(const Actor *apAttacker,
                                             const Actor *apTarget);
};
class CombatPath;
class __declspec(novtable) CombatPathController : public CombatObject {
protected:
  CombatPathController() {}
  NiPointer<CombatPathController> spNextController;
};
class CombatApproachTargetPathController : public CombatPathController {
public:
  CombatApproachTargetPathController(ActorHandle ahTarget, float afRadius,
                                     float afFullSpeedRadius,
                                     unsigned int aeSpeed, unsigned int aFlags)
      : hTarget(ahTarget), fInnerRadius(afRadius),
        fOuterRadius(afFullSpeedRadius + afRadius), fPathingDistance(FLT_MAX),
        eSpeed(aeSpeed), UpdateTimer(-FLT_MAX, -FLT_MAX), Flags(aFlags) {}
  virtual ~CombatApproachTargetPathController();
  ActorHandle hTarget;
  float fInnerRadius, fOuterRadius, fPathingDistance;
  unsigned int eSpeed;
  AITimer UpdateTimer;
  unsigned int Flags;
};
class CombatPath : public CombatObject {
public:
  unsigned hActor, eState;
  bool IsMoving() const { return eState >= 1 && eState <= 4; }
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  struct CombatPathingRequest {
    char movementParameters[0x83];
    unsigned char flags;
  };
  enum SPEED {};
  virtual void *GetPathDestination(unsigned type);
  virtual bool GetPathDestination(class BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, class NiPoint3 &) const;
  virtual void SetSpeed(float);
  virtual void SetSpeed(SPEED);
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void *GetPathRequest(unsigned type);
  virtual CombatPathingRequest *GetRequest() const;
  void AddPathController(CombatPathController *apPathController);
};
extern CombatApproachTargetPathController *CombatPath_GetPathController_CombatApproachTargetPathController(const CombatPath *);
extern CombatBehaviorContextFlankingMovement *CombatBehaviorContextChild_GetContext_CombatBehaviorContextFlankingMovement(void *);
extern CombatPath *CombatPathUtilities_CreatePath(Actor *, Actor *, float,
                                 CombatFlagsT<__int64>);
extern void *NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *, CombatPath *);
extern SettingT<GameSettingCollection> fCombatFlankingStalkTimeMax,
    fCombatFlankingStalkRange;
class CombatBehaviorStalk : public CombatBehavior {
public:
  NiPointer<CombatPath> spPath;
  AITimer StalkTimer;
  class CombatTrackTargetAimController *spAimController;
  void Update();
};

// src: PC_PDB_2019 0x141118dc0
void CombatBehaviorStalk::Update() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  unsigned weaponState = (attacker->stateFlags >> 25) & 7;
  if (CheckTargetChanged() ||
      StalkTimer.Elapsed(AITimer_fTimer) >
          fCombatFlankingStalkTimeMax.uValue.f ||
      (StalkTimer.Expired() && (weaponState == 0 || weaponState - 4u <= 1u) &&
       !attacker->IsMovementAnimationDriven())) {
    CombatBehaviorController_pCurrentThread->Ascend();
    return;
  }
  controller = CurrentController();
  CombatInventory *inventory = controller->pCombatInventory;
  float radius = inventory->fOptimalMinRange;
  if (spPath) {
    spPath->Update();
    if (spPath->IsMoving() && (CombatPath_GetPathController_CombatApproachTargetPathController(spPath)->Flags & 1) &&
        CombatBehaviorContextChild_GetContext_CombatBehaviorContextFlankingMovement(this)->CheckShouldStop(inventory->fOptimalMinRange)) {
      spPath = 0;
    } else if (!spPath->IsMoving())
      spPath = 0;
  } else {
    ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                  ActorHandle(controller->hTarget)));
    Actor *target = sptarget.actor;
    float range = inventory->fMaxRange;
    if (CombatUtilities::CalculateMeleeDistanceSquared(attacker, target) >
            range * range &&
        controller->CheckTargetReachable(radius)) {
      NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities_CreatePath(attacker, target, radius, 4));
      spPath->AddPathController(new CombatApproachTargetPathController(
          CurrentController()->hTarget, radius,
          fCombatFlankingStalkRange.uValue.f, 5, 0));
      CombatPath::CombatPathingRequest *request = spPath->GetRequest();
      request->flags &= ~1;
      request->flags |= 2;
      spPath->Start();
    }
  }
}
}   // namespace ns_CombatBehaviorStalk_Update
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x141119290  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1155
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFlankDistant_Enter {
#define NIPOINT3COPY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};


// The member returns its location in the caller's buffer passed after this.
extern BGSWorldLocation *TESObjectREFR_GetWorldLocation(const TESObjectREFR *, BGSWorldLocation *);

extern float AITimer_fTimer;
class CombatState {
public:
  char trackingState[0x22];
  bool bTargetKnown;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  char behaviorState[0x18];
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
template <class T> class CombatFlagsT {
public:
  T flags;
};

class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual void vf9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual void GetRequest();
  virtual void GetPathingRequest();
  virtual void GetPathType();
  virtual void GetRequestType();
  virtual void Initialize(CombatFlagsT<__int64> parameters);
};
class CombatPathingSearchPolicyStandard {
public:
  void *pState, *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};
class CombatPathingRequest {
public:
  // Slot zero receives the free-storage flag after the final release.
  virtual void *ScalarDeletingDestructor(unsigned flags);
  long refs;
};
template<class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *const &value) {
    if (value && !_InterlockedDecrement(&value->refs))
      value->ScalarDeletingDestructor(1);
  }
};
template <class T, template<class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    Policy<T>::Release(ptr);
  }
};
template <class T> struct CombatPathRequest {
  BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> spRequest;
};
template <class Goal, class Search = CombatPathingSearchPolicyStandard> class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequest> {
public:
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &goal, const Search &search)
      : GoalData(goal), SearchData(search) {}
};
extern const float CombatPath_DEFAULT_RADIUS;
class CombatPathDestinationLocation {
public:
  BGSWorldLocation Destination;
  float fRadius;
  explicit CombatPathDestinationLocation(const BGSWorldLocation &l,
                                         float radius = CombatPath_DEFAULT_RADIUS)
      : Destination(l), fRadius(radius) {}
};
struct CombatPathingGoalPolicy {
  class CombatPathingSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy {
public:
  NiPoint3 StartLocation, GoalLocation;
  float fFlankDistance;
  CombatPathingGoalPolicyFlankDistant(float distance)
      : StartLocation(NiPoint3::ZERO), GoalLocation(NiPoint3::ZERO),
        fFlankDistance(distance) {}
};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant>
    FlankRequest;
extern bool CombatPathUtilities_CheckUseCoveredPath(Actor *, CombatFlagsT<__int64>);
extern bool CombatPathUtilities_CheckUseSharedPath(Actor *, CombatFlagsT<__int64>);
// The four path constructors copy the same request and destination after their different bases.
template <size_t BaseSize> struct FlankPathLayout {
  const void *vtable;
  char pathState[BaseSize - sizeof(void *)];
  FlankRequest Request;
  CombatPathDestinationLocation Destination;

  __forceinline void Init(const FlankRequest &request,
                          const CombatPathDestinationLocation &destination,
                          const void *derivedTable) {
    Request.spRequest.ptr = request.spRequest.ptr;
    CombatPathingRequest *held = request.spRequest.ptr;
    if (held)
      _InterlockedIncrement(&held->refs);
    Request.GoalData = request.GoalData;
    Request.SearchData = request.SearchData;
    Destination = destination;
    vtable = derivedTable;
  }
};

typedef FlankPathLayout<0xd0> SharedCoveredFlankPath;
typedef FlankPathLayout<0x78> CoveredFlankPath;
typedef FlankPathLayout<0x98> SharedFlankPath;
typedef FlankPathLayout<0x40> StandardFlankPath;

extern void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void *, Actor *, CombatFlagsT<__int64>);
extern const char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant[];
// The shared covered path constructor returns the object passed in the first register.
// @f4-second-body 0x141122c40
CombatPath *CombatPathT_ctor_CombatBehaviorFlankingMovement_5(void *storage, Actor *actor, const FlankRequest *request,
                          const CombatPathDestinationLocation *destination,
                          CombatFlagsT<__int64> parameters) {
  CombatSharedPathT_CombatCoveredPath_ctor_Actor(storage, actor, parameters);
  static_cast<SharedCoveredFlankPath *>(storage)->Init(*request, *destination, CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant);
  return static_cast<CombatPath *>(storage);
}

extern void CombatCoveredPath_ctor_Actor(void *, Actor *, CombatFlagsT<__int64>);
extern const char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant[];
// The covered path constructor returns the object passed in the first register.
// @f4-second-body 0x1411236b0
CombatPath *CombatPathT_ctor_CombatBehaviorFlankingMovement_17(void *storage, Actor *actor, const FlankRequest *request,
                          const CombatPathDestinationLocation *destination,
                          CombatFlagsT<__int64> parameters) {
  CombatCoveredPath_ctor_Actor(storage, actor, parameters);
  static_cast<CoveredFlankPath *>(storage)->Init(*request, *destination, CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant);
  return static_cast<CombatPath *>(storage);
}

extern void CombatSharedPathT_CombatPath_ctor_Actor(void *, Actor *, CombatFlagsT<__int64>);
extern const char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant[];
// The shared path constructor returns the object passed in the first register.
// @f4-second-body 0x141123180
CombatPath *CombatPathT_ctor_CombatBehaviorFlankingMovement_11(void *storage, Actor *actor, const FlankRequest *request,
                          const CombatPathDestinationLocation *destination,
                          CombatFlagsT<__int64> parameters) {
  CombatSharedPathT_CombatPath_ctor_Actor(storage, actor, parameters);
  static_cast<SharedFlankPath *>(storage)->Init(*request, *destination, CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant);
  return static_cast<CombatPath *>(storage);
}

extern void CombatPath_ctor(void *, Actor *, CombatFlagsT<__int64>);
extern const char CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant[];
// The standard path constructor returns the object passed in the first register.
// @f4-second-body 0x141123bd0
CombatPath *CombatPathT_ctor_CombatBehaviorFlankingMovement_23(void *storage, Actor *actor, const FlankRequest *request,
                          const CombatPathDestinationLocation *destination,
                          CombatFlagsT<__int64> parameters) {
  CombatPath_ctor(storage, actor, parameters);
  static_cast<StandardFlankPath *>(storage)->Init(*request, *destination, CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant);
  return static_cast<CombatPath *>(storage);
}

// @f4-second-body 0x14111e980
CombatPath *CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlankDistant(Actor *apActor, const FlankRequest &arRequest,
                          const CombatPathDestinationLocation &arDestination,
                          CombatFlagsT<__int64> aParameters) {
  CombatPath *path;
  if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters)) {
    if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters)) {
      void *storage = MemoryManager::Instance().Allocate(sizeof(SharedCoveredFlankPath), 0, false);
      path = storage ? CombatPathT_ctor_CombatBehaviorFlankingMovement_5(storage, apActor, &arRequest, &arDestination, aParameters) : 0;
    } else {
      void *storage = MemoryManager::Instance().Allocate(sizeof(CoveredFlankPath), 0, false);
      path = storage ? CombatPathT_ctor_CombatBehaviorFlankingMovement_17(storage, apActor, &arRequest, &arDestination, aParameters) : 0;
    }
  } else {
    if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters)) {
      void *storage = MemoryManager::Instance().Allocate(sizeof(SharedFlankPath), 0, false);
      path = storage ? CombatPathT_ctor_CombatBehaviorFlankingMovement_11(storage, apActor, &arRequest, &arDestination, aParameters) : 0;
    } else {
      void *storage = MemoryManager::Instance().Allocate(sizeof(StandardFlankPath), 0, false);
      path = storage ? CombatPathT_ctor_CombatBehaviorFlankingMovement_23(storage, apActor, &arRequest, &arDestination, aParameters) : 0;
    }
  }
  // Initialization runs unconditionally after the four construction branches.
  path->Initialize(aParameters);
  return path;
}
extern const float real_41200000;
struct BSPathingAvoidNode {
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  unsigned eType;
  BSPathingAvoidNode(const NiPoint3 &p, float radius)
      : Point1(p), fRadius(radius), fCost(real_41200000), eType(0) {}
};
extern void CombatPath_AddAvoidNode(CombatPath *, const BSPathingAvoidNode &);
extern bool Actor_IsMovementAnimationDriven(const Actor *);
extern float CombatAIFormulas_CalcFlankDistance(Actor *, Actor *);
struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};

class CombatDisableAimController : public NiRefObject {
public:
  enum PRIORITY { FlankPriority = 5 };
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void CheckExactAim();
  virtual void GetTargetLocation();
  virtual void Update();
  char command[0x24];
  unsigned Flags;
  AITimer UpdateTimer;
  bool IsClear(unsigned bit) const { return ((~(Flags >> bit)) & 1) != 0; }
  CombatDisableAimController(void *, unsigned, CommandOptions);
  // The caller checks for allocation failure before calling the constructor.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class CombatBehaviorFlankDistant {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAimController;
  void Enter();
};
// src: PC_PDB_2019 0x141119290
void CombatBehaviorFlankDistant::Enter() {
  CombatController *c = CurrentController();
  ActorRef spattacker(ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
  if (Actor_IsMovementAnimationDriven(spattacker.actor) ||
      !CurrentController()->pCombatState->bTargetKnown) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
    return;
  }
  c = CurrentController();
  ActorRef sptarget(ActorSource(c->spCachedTarget, ActorHandle(c->hTarget)));
  float distance = CombatAIFormulas_CalcFlankDistance(spattacker.actor, sptarget.actor);
  BGSWorldLocation location;
  CombatPathDestinationLocation destination(*TESObjectREFR_GetWorldLocation(sptarget.actor, &location));
  CombatFlagsT<__int64> parameters = {0x10005};
  CombatPath *path =
      CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlankDistant(spattacker.actor,
                    FlankRequest(CombatPathingGoalPolicyFlankDistant(distance),
                                 CombatPathingSearchPolicyStandard()),
                    destination, parameters);
  spPath = path;
  CombatPath_AddAvoidNode(spPath,
                BSPathingAvoidNode(sptarget.actor->data.Location, distance));
  spPath->Start();
  spAimController = new CombatDisableAimController(
      CurrentController(), CombatDisableAimController::FlankPriority,
      CommandFlag(0));
  CombatDisableAimController *aim = spAimController;
  if (AITimer_fTimer - aim->UpdateTimer.fStartTime >=
          aim->UpdateTimer.fTargetTime &&
      aim->IsClear(1))
    aim->Update();
}
}   // namespace ns_CombatBehaviorFlankDistant_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141119800  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1413
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorDistract_Enter {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  // Q14: Request copies retain the incoming pointer before committing the reference.
  void Attach(T *p) {
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  NiPointer(T *p) : ptr(p) { Attach(p); }
  NiPointer(const NiPointer &o) : ptr(o.ptr) { Attach(ptr); }
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
  ~NiPointer() { Release(ptr); }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char trackingState[0x22];
  bool bTargetKnown;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  class CombatInventory *pCombatInventory;
  void *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};

class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T f) : flags(f) {}
};

template <class T> inline void *AllocateObject() {
  return MemoryManager::Instance().Allocate(sizeof(T), 0, false);
}

class CombatTargetLocationSearch : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
};
class CombatFlankingSearchData : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  NiPoint3 StartLocation, GoalLocation, StartDirection, ChosenLocation;
  float fStartAngle, fGoalAngle, fCurrentAngle, fStartDistance, fFlankDistance, fRange;
  unsigned uiDirection;
  CombatFlankingSearchData(float afFlankDistance, float afRange);
};

class BSPathingAvoidNode {
public:
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  unsigned eType;
};
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  void AddAvoidNode(const BSPathingAvoidNode &);
};

class BSNavmeshInfo;
struct BSFastNavmeshTriHandle {
  BSNavmeshInfo *pNavmeshInfo;
  unsigned short iTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &o)
      : pNavmeshInfo(o.pNavmeshInfo), iTriangle(o.iTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicy {
public:
  CombatNavmeshSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
  BSFastNavmeshTriLocation Goal;
};

class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicyLocation {
public:
  NiPointer<CombatFlankingSearchData> spSearchData;
  CombatPathingGoalPolicyDistract(CombatFlankingSearchData *data) : spSearchData(data) {}
};
struct CombatPathingSearchPolicyStandard {
  CombatNavmeshSearch *pSearch;
  class CombatPathingRequest *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pSearch(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};

extern const char BSTScatterTableKernel_deadbeef_BSTTuple_uchar[];
struct NodeTable;
struct CopyKV;
extern void BSTScatterTableBase_ctor_BSTTuple_uchar(NodeTable *, unsigned);
extern void BSTScatterTableBase_dtor_BSTTuple_uchar(NodeTable *);
extern void BSTScatterTableBase_ForEachImpl_uchar_bool(const NodeTable *, const CopyKV &);
struct NodeTable {
  unsigned hashPolicy, capacity, freeCount, freeOffset;
  const void *sentinel;
  void *storagePolicy;
  void *entries;
  NodeTable() : capacity(0), freeCount(0), freeOffset(0), sentinel(BSTScatterTableKernel_deadbeef_BSTTuple_uchar), entries(0) {}
  NodeTable(unsigned size) { BSTScatterTableBase_ctor_BSTTuple_uchar(this, size); }
  ~NodeTable() { BSTScatterTableBase_dtor_BSTTuple_uchar(this); }
};
struct NodeMap;
struct CopyKV {
  NodeMap *destination;
  CopyKV(NodeMap *map) : destination(map) {}
};
struct NodeMap {
  void *keyPolicy;
  NodeTable table;
  NodeMap() {}
  NodeMap(const NodeMap &other) : table(0) { BSTScatterTableBase_ForEachImpl_uchar_bool(&other.table, CopyKV(this)); }
};
template <class T> class SearchReference {
public:
  T *ptr;
  SearchReference(T *p = 0) : ptr(p) {
    if (p)
      p->IncRefCount();
  }
  ~SearchReference() {
    if (ptr && !_InterlockedDecrement(reinterpret_cast<long *>(&ptr->m_uiRefCount)))
      ptr->DeleteThis();
  }
};
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
  NiPointer<CombatFlankingSearchData> spSearchData;
  NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
  CombatPathingSearchPolicyFlank(const CombatPathingSearchPolicyStandard &p,
                                 CombatFlankingSearchData *data, const struct NodeMap &nodes)
      : CombatPathingSearchPolicyStandard(p), spSearchData(data), NodeMap(nodes) {}
  struct NodeMap NodeMap;
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
  CombatPathingSearchPolicyDistract(const CombatPathingSearchPolicyStandard &p,
                                    CombatFlankingSearchData *data, const struct NodeMap &nodes)
      : CombatPathingSearchPolicyFlank(p, data, nodes) {}
};
// The local policy rereads each owner on final release. Request copies release a saved pointer.
struct DistractSearch : CombatPathingSearchPolicyStandard {
  SearchReference<CombatFlankingSearchData> spSearchData;
  SearchReference<CombatTargetLocationSearch> spTargetLocationSearch;
  struct NodeMap NodeMap;
  DistractSearch(CombatFlankingSearchData *data) : spSearchData(data) {}
};
class CombatPathingRequest {
public:
  // Slot zero receives the free-storage flag after the final release.
  virtual void *ScalarDeletingDestructor(unsigned flags);
  long refs;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *value) {
    if (value && !_InterlockedDecrement(&value->refs))
      value->ScalarDeletingDestructor(1);
  }
};
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() { Policy<T>::Release(ptr); }
};
template <class T> struct CombatPathRequest {
  BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> spRequest;
};
template <class Goal, class Search>
class CombatPathRequestGeneric : CombatPathRequest<CombatPathingRequest> {
public:
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &goal, const DistractSearch &search,
                           CombatFlankingSearchData *data)
      : GoalData(goal), SearchData(search, data, search.NodeMap) {}
};
class CombatPathDestinationActor {
public:
  void *pRef;
  char data[0x30];
  float fHeight;
  CombatPathDestinationActor(Actor *, float);
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>
    DistractRequest;
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyDistract(Actor *, const DistractRequest &,
                                 const CombatPathDestinationActor &, CombatFlagsT<__int64>);
class CombatPathUtilities {
public:
  static BSPathingAvoidNode CreateActorAvoidNode(const Actor &, float);
};
class CombatAIFormulas {
public:
  static float CalcDistractDistance(Actor *, Actor *);
};
class CombatAimController : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void CheckExactAim();
  virtual void GetTargetLocation();
  virtual void Update();

  enum PRIORITY { kDistract = 2 };
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget;
  PRIORITY ePriority, eCurrentPriority;
  unsigned uiOwnerID;
  CombatFlagsT<int> Flags;
  AITimer UpdateTimer;
  bool IsClear(unsigned bit) const { return ((~(static_cast<unsigned>(Flags.flags) >> bit)) & 1) != 0; }
};
class CombatDisableAimController : public CombatAimController {
public:
  CombatDisableAimController(CombatController *, PRIORITY, CombatFlagsT<int>);
  // Allocation failure skips construction.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern float AITimer_fTimer;
extern const float CombatPath_DEFAULT_RADIUS, real_ff7fffff, fCombatFlankingDistractUpdateTime_uValue_str;
class CombatBehaviorDistract {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAimController;
  NiPointer<CombatFlankingSearchData> spSearchData;
  AITimer UpdateTimer;
  void Enter();
};

// src: PC_PDB_2019 0x141119800
void CombatBehaviorDistract::Enter() {
  CombatController *c = CurrentController();
  if (c->pCombatState->bTargetKnown) {
    ActorRef spattacker(ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
    c = CurrentController();
    ActorRef sptarget(ActorSource(c->spCachedTarget, ActorHandle(c->hTarget)));
    float distance = CombatAIFormulas::CalcDistractDistance(spattacker.actor, sptarget.actor);
    spSearchData =
        new (AllocateObject<CombatFlankingSearchData>()) CombatFlankingSearchData(distance, 0.0f);
    CombatPathDestinationActor destination(sptarget.actor, CombatPath_DEFAULT_RADIUS);
    CombatPathingGoalPolicyDistract goalPolicy(spSearchData.ptr);
    // Both policies start with the same search data and an empty target search.
    CombatFlankingSearchData *data = spSearchData.ptr;
    DistractSearch searchPolicy(data);
    CombatFlagsT<__int64> parameters(0xd0005);
    CombatPath *path = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyDistract(
        spattacker.actor, DistractRequest(goalPolicy, searchPolicy, data), destination, parameters);
    spPath = path;
    CombatPath *currentPath = spPath.ptr;
    currentPath->AddAvoidNode(
        CombatPathUtilities::CreateActorAvoidNode(*sptarget.actor, real_ff7fffff));
    spPath.ptr->Start();
    spAimController =
        new CombatDisableAimController(CurrentController(), CombatAimController::kDistract, 0);
    CombatDisableAimController *aim = spAimController.ptr;
    if (AITimer_fTimer - aim->UpdateTimer.fStartTime >= aim->UpdateTimer.fTargetTime &&
        aim->IsClear(1))
      aim->Update();
    const float interval = fCombatFlankingDistractUpdateTime_uValue_str;
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = interval;
  } else {
    CombatBehaviorController_pCurrentThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorDistract_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")

// @f4 0x14111e2d0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyDistract {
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
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyDistract(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyDistract

// @f4 0x14111e3d0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlank {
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
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlank(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlank

// @f4 0x14111e4d0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlankDistant {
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
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlankDistant(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlankDistant

// @f4 0x14111ec70  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyDistract {
struct Flags {
    int64_t val;
};



struct CombatFlankingSearchData {
    virtual void V0();
    virtual void ReleaseThis();
    long m_uiRefCount;
};

struct SmartPtr2 {
    CombatFlankingSearchData* ptr;
    SmartPtr2(const SmartPtr2& o) : ptr(o.ptr) {
        CombatFlankingSearchData* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->m_uiRefCount);
        }
        ptr = p;
    }
    ~SmartPtr2() {
        CombatFlankingSearchData* p = ptr;
        if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct RawSmartPtr2 {
    CombatFlankingSearchData* ptr;
    RawSmartPtr2() {}
    ~RawSmartPtr2() {
        CombatFlankingSearchData* p = ptr;
        if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct SearchStdFlags {
    bool b0, b1, b2, b3, b4;
    SearchStdFlags() : b0(false), b1(false), b2(true), b3(false), b4(false) {}
};

struct SearchStd {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags flags;
    SearchStd() : u00(0), u08(0), flags() {}
    SearchStd(const SearchStd& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone {
};

struct Scatter;
extern "C" void BSTScatterTableBase_dtor_BSTTuple_uchar(Scatter* self);
struct Scatter {
    uint64_t d[5];
    Scatter() {}
    ~Scatter() { BSTScatterTableBase_dtor_BSTTuple_uchar(this); }
};
struct CombatPathingSearchPolicyDistract;
extern "C" void CombatPathingSearchPolicyFlank_ctor(CombatPathingSearchPolicyDistract* dst, const CombatPathingSearchPolicyDistract& src);
struct CombatPathingSearchPolicyDistract {
    uint64_t u00, u08, u10;
    RawSmartPtr2 spSearchData;
    RawSmartPtr2 spTargetLocationSearch;
    uint64_t u28;
    Scatter tbl;
    CombatPathingSearchPolicyDistract(const CombatPathingSearchPolicyDistract& o) { CombatPathingSearchPolicyFlank_ctor(this, o); }
};
struct GoalBase {
    uint64_t u00, u08;
    uint16_t u10;
    GoalBase(const GoalBase& o) : u00(o.u00), u08(o.u08), u10(o.u10) {}
};
struct CombatPathingGoalPolicyDistract : GoalBase {
    float f18, f1c, f20;
    SmartPtr2 sp28;
    CombatPathingGoalPolicyDistract(const CombatPathingGoalPolicyDistract& o) : GoalBase(o), f18(o.f18), f1c(o.f1c), f20(o.f20), sp28(o.sp28) {}
};
struct Req {
    SmartPtr sp;
    CombatPathingGoalPolicyDistract goal;
    CombatPathingSearchPolicyDistract search;
    Req(const CombatPathingGoalPolicyDistract& g, const CombatPathingSearchPolicyDistract& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyDistract(void* actor, const Req& req, const void* dest, Flags flags);
// src: PC_PDB_2019 0x14111ec70
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyDistract(void* apActor, const CombatPathingGoalPolicyDistract& arGoalPolicy, const CombatPathingSearchPolicyDistract& arSearchPolicy, const void* arDestination, Flags aParameters) {
    Req req(arGoalPolicy, arSearchPolicy);
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyDistract(apActor, req, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyDistract

// @f4 0x14111ed90  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlank {
struct Flags {
    int64_t val;
};



struct NiRefObject {
    virtual void V0();
    virtual void ReleaseThis();
    long m_uiRefCount;
};

struct SmartPtr2 {
    NiRefObject* ptr;
    SmartPtr2(const SmartPtr2& o) : ptr(o.ptr) {
        NiRefObject* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->m_uiRefCount);
        }
        ptr = p;
    }
    ~SmartPtr2() {
        NiRefObject* p = ptr;
        if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct RawSmartPtr2 {
    NiRefObject* ptr;
    RawSmartPtr2() {}
    ~RawSmartPtr2() {
        NiRefObject* p = ptr;
        if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0) {
            p->ReleaseThis();
        }
    }
};

struct SearchStdFlags {
    bool b0, b1, b2, b3, b4;
    SearchStdFlags() : b0(false), b1(false), b2(true), b3(false), b4(false) {}
};

struct SearchStd {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags flags;
    SearchStd() : u00(0), u08(0), flags() {}
    SearchStd(const SearchStd& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone {
};

struct Scatter;
extern "C" void BSTScatterTableBase_dtor_BSTTuple_uchar(Scatter* self);
struct Scatter {
    uint64_t d[5];
    Scatter() {}
    ~Scatter() { BSTScatterTableBase_dtor_BSTTuple_uchar(this); }
};
struct CombatPathingSearchPolicyFlank;
extern "C" void CombatPathingSearchPolicyFlank_ctor(CombatPathingSearchPolicyFlank* dst, const CombatPathingSearchPolicyFlank& src);
struct CombatPathingSearchPolicyFlank {
    uint64_t u00, u08, u10;
    RawSmartPtr2 spSearchData;
    RawSmartPtr2 spTargetLocationSearch;
    uint64_t u28;
    Scatter tbl;
    CombatPathingSearchPolicyFlank(const CombatPathingSearchPolicyFlank& o) { CombatPathingSearchPolicyFlank_ctor(this, o); }
};
struct GoalBase {
    uint64_t u00, u08;
    uint16_t u10;
    GoalBase(const GoalBase& o) : u00(o.u00), u08(o.u08), u10(o.u10) {}
};
struct CombatPathingGoalPolicyFlank : GoalBase {
    float f18, f1c, f20;
    SmartPtr2 sp28;
    SmartPtr2 sp30;
    CombatPathingGoalPolicyFlank(const CombatPathingGoalPolicyFlank& o) : GoalBase(o), f18(o.f18), f1c(o.f1c), f20(o.f20), sp28(o.sp28), sp30(o.sp30) {}
};
struct Req {
    SmartPtr sp;
    CombatPathingGoalPolicyFlank goal;
    CombatPathingSearchPolicyFlank search;
    Req(const CombatPathingGoalPolicyFlank& g, const CombatPathingSearchPolicyFlank& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlank(void* actor, const Req& req, const void* dest, Flags flags);
// src: PC_PDB_2019 0x14111ed90
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlank(void* apActor, const CombatPathingGoalPolicyFlank& arGoalPolicy, const CombatPathingSearchPolicyFlank& arSearchPolicy, const void* arDestination, Flags aParameters) {
    Req req(arGoalPolicy, arSearchPolicy);
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlank(apActor, req, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlank

// @f4 0x14112b180  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyDistract {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class CombatPathingRequest {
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
    SharedRef(CombatPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    CombatPathingRequest* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request {
    uint32_t unk00;                 // 0x00  reference count
};

Request* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(Request* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef()
    {
        Request* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request* request;
};

// The object whose first field the request is made for.
struct Source {
    CombatPathingRequest* target;       // 0x00
};

struct Queue;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyDistract(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyDistract

// @f4 0x14112b2f0  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFlank {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class CombatPathingRequest {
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
    SharedRef(CombatPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    CombatPathingRequest* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request {
    uint32_t unk00;                 // 0x00  reference count
};

Request* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(Request* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef()
    {
        Request* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request* request;
};

// The object whose first field the request is made for.
struct Source {
    CombatPathingRequest* target;       // 0x00
};

struct Queue;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyFlank(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFlank

// @f4 0x14112b460  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFlankDistant {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct BSPathingRequest {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct RefPtr {
    BSPathingRequest* ptr;
    RefPtr(BSPathingRequest* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~RefPtr() {
        BSPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode(BSPathingRequest** self, void* apPath) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *self, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, *self, &node) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFlankDistant

// @f4 0x14112b5d0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyDistract {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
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

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyDistract();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyDistract(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyDistract()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyDistract

// @f4 0x14112b6d0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFlank {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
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

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlank();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFlank(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlank()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFlank

// @f4 0x14112b7d0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFlankDistant {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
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

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlankDistant();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFlankDistant(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlankDistant()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFlankDistant

// @f4 0x14112e2e0  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextFlankingMovement {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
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
// src: RTTI (class key)
class CombatBehaviorContextFlankingMovement;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextFlankingMovement...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement(); }
};


// The context CombatBehaviorContextFlankingMovement behaviors run in.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatTargetLocation;
class CombatBehaviorContextFlankingMovement : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextFlankingMovement() : object(0) {}

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    CombatTargetLocation* object;  // src: reasoned (cleared by the constructor)
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->CombatBehaviorThread_Descend_uint(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextFlankingMovement) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextFlankingMovement();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextFlankingMovement

// @f4 0x141132760  game/ai/combat/CombatTunnelPath.inl:34
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatPathingSearchPolicyTunnel_GetNodeConnections_CombatPathingSearchPolicyDistract {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern SettingT<GameSettingCollection> fCombatPathingTunnelHavokSearchDistance;
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

template<class T, template<class> class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

template<class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->data)[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return this->data[aIndex]; }

    template<class A1, class A2>
    uint32_t Add(A1 aFirst, A2 aSecond);
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSNavmeshTriangle {
    bool IsTunnel() const { return ((uiFlags >> 6) & 1) != 0; }

    uint16_t usVertices[3];
    uint16_t usTriangles[3];
    float fHeight;
    uint32_t uiFlags;
    uint8_t ucFlags14;
    uint8_t ucExtra15;
    uint16_t usExtra16;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh) : pNavmesh(apNavmesh) {}
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(BSNavmesh* apNavmesh) : BSFastNavmeshTriHandle(apNavmesh) {}
    NiPoint3 Location;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() {
        pNavmesh = 0;
        usTriangle = 0xFFFF;
        uiEdge = 0xFFFF;
    }

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        uiEdge = arOther.uiEdge;
    }

    uint32_t uiEdge;
};

class CombatNavmeshSearchNode {
public:
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, uint16_t ausTriangle, const NiPoint3& arLocation) {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        fCost = 0.0f;
        usData24 = 0;
        ucData26 = 0;
        ucFlags = 0;
    }

    CombatNavmeshSearchNode SetFlags(uint8_t aucFlags) {
        ucFlags = aucFlags;
        return *this;
    }

    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& arOther) {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        Location = arOther.Location;
        fCost = arOther.fCost;
        usData24 = arOther.usData24;
        ucData26 = arOther.ucData26;
        ucFlags = arOther.ucFlags;
    }

    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
    float fCost;
    uint16_t usData24;
    uint8_t ucData26;
    uint8_t ucFlags;
};

template<class TNode, class TEdge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    uint64_t iKey;
    AStarNode<TNode, TEdge>* pParentAStarNode;
    AStarNode<TNode, TEdge>** ppPrevNode;
    AStarNode<TNode, TEdge>* pNextNode;
};



template<class T, class Alloc, uint32_t PageSize>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[PageSize];
        Page* pNext;
    };

    struct PosBox {
        T* p;
    };

    struct Iterator {
        PosBox pos;
        Page* pPage;

        Iterator(const Iterator& arOther) : pos(arOther.pos), pPage(arOther.pPage) {}
        Iterator() : pPage(0) { pos.p = 0; }
        Iterator(T* apCurrent, Page* apPage) : pPage(apPage) { pos.p = apCurrent; }

        T& operator*() const { return *pos.p; }
        bool operator!=(const Iterator& arOther) const { return pos.p != arOther.pos.p; }
        Iterator& operator++() {
            ++pos.p;
            if (pos.p >= pPage->items + PageSize) {
                pPage = pPage->pNext;
                if (pPage) {
                    pos.p = pPage->items;
                }
            }
            return *this;
        }
    };

    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , pCurrentPage(0)
        , pCurrentPageEnd(0)
        , pEnd(0)
        , pBegin(0)
        , uiSize(0) {}

    ~BSTObjectArena();

    Iterator begin() const {
        return (pBegin == pEnd) ? end() : Iterator(pHead ? pBegin : 0, pHead);
    }

    Iterator end() const {
        T* pCur = pEnd;
        if (pCurrentPage && pCur >= pCurrentPage->items + PageSize) {
            if (pCurrentPage->pNext) {
                pCur = pCurrentPage->pNext->items;
            }
        }
        return Iterator(pCur, 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurrentPage;
    T* pCurrentPageEnd;
    T* pEnd;
    T* pBegin;
    uint32_t uiSize;
};

class Pathing;

template<>
struct BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing> > >
    : public BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing> >
    , public BSTSingletonSDMOpStaticBuffer<Pathing> {
private:
    static Pathing*& QInstancePtr() {
        static Pathing* pinstanceS;
        return pinstanceS;
    }

public:
    static Pathing* QInstance() { return QInstancePtr(); }
};

class Pathing {
public:
    virtual void VFunc00() = 0;
    virtual void GetPotentialNavMeshInfoForLocation() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void GetAllLoadedNavmeshes(
        BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>& arNavmeshes) = 0;

    static Pathing* QInstance() {
        return BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing> > >::QInstance();
    }
};

struct CombatSphereQuery {
    CombatSphereQuery(float afX, float afY, float afZ, float afRadius)
        : usUnk00(0)
        , ucUnk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType)
        , ucUnk03(0)
        , fRadius(afRadius) {
        Center.x = afX;
        Center.y = afY;
        Center.z = afZ;
    }

    uint16_t usUnk00;
    uint8_t ucUnk02;
    uint8_t ucUnk03;
    NiPoint3 Center;
    float fRadius;
};

struct CheckLocationFunctor {
    CheckLocationFunctor(const CombatSphereQuery& arSphere) : pSphere(&arSphere) {}
    const CombatSphereQuery* pSphere;
};

int BSTArray_ForEach_lambda_65d78d84(void* apShapes, const CheckLocationFunctor& arFunctor);

class CombatPathingSearchArea {
public:
    __forceinline bool CheckSphere(const CombatSphereQuery& arSphere) const {
        return BSTArray_ForEach_lambda_65d78d84(const_cast<uint8_t*>(&ucShapes), CheckLocationFunctor(arSphere)) == 1;
    }

    __forceinline bool CheckLocation(float afX, float afY, float afZ, float afRadius) const {
        return CheckSphere(CombatSphereQuery(afX, afY, afZ, afRadius));
    }

    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint64_t unk00;
    uint64_t unk08;
    uint8_t ucShapes;
};

class CombatPathingRequest {
public:
    bool TestSearchFlag(uint32_t auiBit) const { return ((uiSearchFlags >> auiBit) & 1) != 0; }
    bool IsTunnelRestricted() const { return TestSearchFlag(4); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell_pPtr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSPathingLocation StartLocation;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint16_t SearchParameters_uiRetryCount;
    uint16_t uiSearchFlags;
    uint32_t unkBC;
    float fActorRadius;
    uint32_t ActorAttributes_fHeight;
    uint64_t unkC8;
    uint64_t ActorAttributes_spLockData_pPtr;
    struct ActorAttributes {
        uint32_t unk00;
        uint8_t ucTraversalFlags;
        uint8_t unk05;
        uint16_t unk06;
    } Attributes;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t spDefaultParameters_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    CombatPathingSearchArea* pSearchArea;
};

class CombatNavmeshSearch {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t NodeHeap_Arena_pHead;
    uint64_t NodeHeap_Arena_ppTail;
    uint64_t NodeHeap_Arena_pCurr;
    uint64_t NodeHeap_Arena_pAvail;
    uint64_t NodeHeap_Arena_pCurrAddPos;
    uint64_t NodeHeap_Arena_pCurrHeadPos;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t AStarNodeMap_pRoot;
    uint64_t AStarNodeMap_pAvailNodes;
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
    uint64_t pBestNodeSoFar;
    uint64_t pLastSearchedNode;
    uint64_t pStartAStarNode;
    uint64_t SearchTimer_iStartTime;
    uint64_t SearchTimer_iTargetTime;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pBuilder;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyDistract {
public:
    bool IsPreferredLocation(const NiPoint3& arLocation) const {
        CombatPathingRequest* pReq = pSearch->pRequest;
        CombatPathingSearchArea* pArea = pReq->pSearchArea;
        return pArea && pArea->CheckPreferredLocation(arLocation, pReq->fActorRadius);
    }

    bool GetNodeConnections(
        const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
        BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    CombatNavmeshSearch* pSearch;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t spSearchData_m_pObject;
    uint64_t spTargetLocationSearch_m_pObject;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t NodeMap_pTerminator;
    uint64_t unk48;
    uint64_t NodeMap_pTable;
};

template<class TBase>
class CombatPathingSearchPolicyTunnel : public TBase {
public:
    bool GetNodeConnections(
        const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
        BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    static bool CheckTraversal(const CombatPathingRequest& arRequest, uint8_t aucFlags) {
        const bool bGround = (aucFlags & 1) != 0;
        const bool bWater = ((aucFlags >> 2) & 1) != 0;
        const uint8_t ucReq = arRequest.Attributes.ucTraversalFlags;
        const bool bCanFly = ((ucReq >> 3) & 1) != 0;
        const bool bCanWalk = !((ucReq >> 4) & 1);
        const bool bCanSwim = ((ucReq >> 1) & 1) != 0;
        if ((aucFlags & 0x10) != 0 && !bCanFly) {
            return false;
        }
        if (bGround && !bCanWalk) {
            return false;
        }
        if (bWater && !bCanSwim && !bCanFly) {
            return false;
        }
        return true;
    }

    float fTunnelCost;
    bool bTunneled;
};

// src: PC_PDB_2019 0x141132760
template<>
bool CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>::GetNodeConnections(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
    BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray)
{
    if (!bTunneled && fTunnelCost < FLT_MAX && apNode->NodeData.pNavmesh->Triangles[apNode->NodeData.usTriangle].IsTunnel()) {
        CombatPathingRequest* pRequest = pSearch->pRequest;
        if (!pRequest->IsTunnelRestricted() || !((pRequest->StartLocation.uiFlags & 2u) > 0u)) {
            BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> navmeshArray;
            Pathing::QInstance()->GetAllLoadedNavmeshes(navmeshArray);

            typedef BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator NavmeshIter;
            for (NavmeshIter it = navmeshArray.begin(), end = navmeshArray.end(); it != end; ++it) {
                struct IdxBox {
                    uint16_t v;
                } idx;
                for (idx.v = 0; idx.v < (*it)->Triangles.size; ++idx.v) {
                    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& sp = *it;
                    const BSNavmeshTriangle& rTriangle = sp->Triangles[idx.v];
                    BSNavmesh* pNavmesh = sp;
                    if (!rTriangle.IsTunnel()) {
                        continue;
                    }
                    if (pNavmesh == apNode->NodeData.pNavmesh && idx.v == apNode->NodeData.usTriangle) {
                        continue;
                    }

                    if (!CheckTraversal(*pRequest, rTriangle.ucFlags14)) {
                        continue;
                    }

                    const NiPoint3* pVertices = &pNavmesh->Vertices[0];
                    const BSNavmeshTriangle& rCenterTriangle = pNavmesh->Triangles[idx.v];
                    BSFastNavmeshTriLocation triangleLocation(pNavmesh);
                    const NiPoint3& kV0 = pVertices[(&rCenterTriangle.usVertices[0])[0]];
                    (&triangleLocation.usTriangle)[0] = idx.v;

                    NiPoint3 kCenter = kV0;
                    kCenter += pVertices[rCenterTriangle.usVertices[1]];
                    kCenter += pVertices[rCenterTriangle.usVertices[2]];
                    kCenter *= 0.333333f;
                    triangleLocation.Location = kCenter;

                    if (pRequest->IsTunnelRestricted()) {
                        float dx = kCenter.x - pRequest->StartLocation.Location.x;
                        float dy = kCenter.y - pRequest->StartLocation.Location.y;
                        float dz = kCenter.z - pRequest->StartLocation.Location.z;
                        float fDistSq = dy * dy + dx * dx + dz * dz;
                        if (fDistSq >= fCombatPathingTunnelHavokSearchDistance.Float() * fCombatPathingTunnelHavokSearchDistance.Float()) {
                            continue;
                        }
                    }

                    if (pRequest->pSearchArea && !pRequest->pSearchArea->CheckLocation(kCenter.x, kCenter.y, kCenter.z, pRequest->fActorRadius)) {
                        continue;
                    }

                    arConnectionArray.Add(
                        CombatNavmeshSearchNode(pNavmesh, idx.v, kCenter).SetFlags(IsPreferredLocation(triangleLocation.Location) ? 4 : 0),
                        BSFastNavmeshEdgeHandle());
                }
            }
        }
        bTunneled = true;
    }

    return CombatPathingSearchPolicyDistract::GetNodeConnections(apNode, arConnectionArray);
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_GetNodeConnections_CombatPathingSearchPolicyDistract
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141132c40  game/ai/combat/CombatTunnelPath.inl:34
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatPathingSearchPolicyTunnel_GetNodeConnections_CombatPathingSearchPolicyFlank {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141132c40 (function name, parameters, locals navmeshArray and triangleLocation)
// The layouts of the search request, navmesh and search node below are private stand-ins: unknown members are named
// by their offsets.

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    template <class T1, class T2>
    unsigned int Add(T1 aArg1, T2 aArg2);

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const;

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];      // 00
    unsigned short Triangles[3];     // 06
    unsigned int fHeight;          // 0c
    bool IsFound() const { return ((uiFlags >> 6) & 1) != 0; }
    bool IsWater() const { return (ucTraversalFlags & 1) != 0; }
    bool IsDoor() const { return ((ucTraversalFlags >> 2) & 1) != 0; }
    bool IsPreferred() const { return (ucTraversalFlags & 0x10) != 0; }

    unsigned int uiFlags;            // 10
    unsigned char ucTraversalFlags;  // 14
    unsigned char unknown15;
    unsigned short unknown16;
};

class BSNavmesh
{
public:
    unsigned __int64 unknown00;
    unsigned __int64 unknown08;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;            // 10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;  // 28
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};



template <class T, class TAllocator, unsigned int PageCapacity>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[PageCapacity * sizeof(T)];
        Page* pNext;
    };

    struct Iterator
    {
        struct PosBox { T* p; };
        Iterator(const Iterator& other) : pCurrPos(other.pCurrPos), pCurrPage(other.pCurrPage) {}
        Iterator(T* apPos, Page* apPage) : pCurrPage(apPage) { pCurrPos.p = apPos; }

        bool operator!=(const Iterator& arOther) const { return pCurrPos.p != arOther.pCurrPos.p; }

        Iterator& operator++()
        {
            ++pCurrPos.p;
            if (pCurrPos.p >= reinterpret_cast<T*>(pCurrPage->cBuffer + sizeof(pCurrPage->cBuffer)))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos.p = reinterpret_cast<T*>(pCurrPage);
            }
            return *this;
        }

        T& operator*() { return *pCurrPos.p; }

        PosBox pCurrPos;
        Page* pCurrPage;
    };

    static const char* PageEnd(const Page* apPage) { return apPage->cBuffer + sizeof(apPage->cBuffer); }

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos
            ? Iterator(end().pCurrPos.p, 0)
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= const_cast<char*>(PageEnd(pCurr)))
        {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = reinterpret_cast<char*>(pNext);
        }
        return Iterator(reinterpret_cast<T*>(pPos), pCurr);
    }

    Page* pHead;         // 08
    Page** ppTail;       // 10
    Page* pCurr;         // 18
    Page* pAvail;        // 20
    char* pCurrAddPos;   // 28
    char* pCurrHeadPos;  // 30
    unsigned int Size;   // 38
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

class Pathing
{
public:
    virtual void unknown00();
    virtual void GetPotentialNavMeshInfoForLocation();
    virtual void unknown02();
    virtual void unknown03();
    virtual void unknown04();
    virtual void GetLoadedNavmeshes(NavmeshArena& arNavmeshArray);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern float real_7f7fffff;
extern float fCombatPathingTunnelHavokSearchDistance_uValue_str;
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

namespace CombatMathUtilities
{
struct GenericShape;
}

struct LocationQuery
{
    unsigned short usUnknown00;   // 00
    unsigned char ucShapeType;    // 02
    unsigned char ucUnknown03;    // 03
    NiPoint3 Location;            // 04
    float fRadius;                // 10
};

class lambda_65d78d845d16d96f17746701a962be3a
{
public:
    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& arShape) const;

    const LocationQuery& rQuery;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiAllocSize;
    unsigned int uiUsingInternalBuffer;
    void* pBuffer;
    unsigned char InternalBufferExtension[N];
};

BSContainer::ForEachResult BSTArray_ForEach_lambda_65d78d84(
    const BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >* apShapes,
    lambda_65d78d845d16d96f17746701a962be3a* apFunctor);

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    bool CheckLocation(const NiPoint3& arLocation, float afRadius) const
    {
        LocationQuery query;
        query.usUnknown00 = 0;
        query.ucShapeType = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
        query.ucUnknown03 = 0;
        query.Location = arLocation;
        query.fRadius = afRadius;
        lambda_65d78d845d16d96f17746701a962be3a functor = { query };
        return BSTArray_ForEach_lambda_65d78d84(&ShapesA, &functor) == BSContainer::Continue;
    }

    unsigned __int64 unknown00;
    unsigned __int64 unknown08;
    BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > ShapesA;   // 10
};

class CombatPathingRequest
{
public:
    bool QUseRadius() const { return ((usFlagsBA >> 4) & 1) != 0; }
    // Q14: the unsigned greater-than form gives the original's ja branch
    bool QExcludeTunnels() const { return (ucFlags82 & 2) > 0; }

    unsigned char unknown00[0x58];
    NiPoint3 Location;                    // 58
    unsigned char unknown64[0x1e];
    unsigned char ucFlags82;              // 82
    unsigned char unknown83[0x37];
    // Q14: a 16-bit flags field gives the original's byte load, shift and bit test (a byte field folds into one test)
    unsigned short usFlagsBA;             // ba
    unsigned char unknownbc[4];
    float fRadius;                        // c0
    unsigned char unknownc4[0x18];
    unsigned char ucTraversalFlags;       // dc
    unsigned char unknowndd[0x7b];
    CombatPathingSearchArea* pSearchArea; // 158
};

class CombatNavmeshSearch
{
public:
    unsigned char unknown00[0x170];
    CombatPathingRequest* spRequest;       // 170
};

struct NavmeshTriangleLocation
{
    BSNavmesh* pNavmesh;          // 00
    unsigned short usTriangle;    // 08
    unsigned short unknown0a;
    unsigned int unknown0c;
    NiPoint3 Location;            // 10
};

class CombatNavmeshSearchNode
{
public:
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arLocation)
    {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        fCost = 0.0f;
        usUnknown24 = 0;
        ucUnknown26 = 0;
        ucFlags = 0;
    }
    CombatNavmeshSearchNode SetFlags(unsigned char aucFlags) { ucFlags = aucFlags; return *this; }
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& arOther)
    {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        Location = arOther.Location;
        fCost = arOther.fCost;
        usUnknown24 = arOther.usUnknown24;
        ucUnknown26 = arOther.ucUnknown26;
        ucFlags = arOther.ucFlags;
    }

    BSNavmesh* pNavmesh;          // 00
    unsigned short usTriangle;    // 08
    unsigned short unknown0a;
    unsigned int unknown0c;
    NiPoint3 Location;            // 10
    unsigned int unknown1c;
    float fCost;                  // 20
    unsigned short usUnknown24;   // 24
    unsigned char ucUnknown26;    // 26
    unsigned char ucFlags;        // 27
};

struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeHandle() : pNavmesh(0), usTriangle(0xffff), uiEdge(0xffff) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther)
        : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle), uiEdge(arOther.uiEdge) {}

    BSNavmesh* pNavmesh;          // 00
    unsigned short usTriangle;    // 08
    unsigned short unknown0a;
    unsigned int unknown0c;
    unsigned int uiEdge;          // 10
};

template <class TNode, class TEdge>
class AStarNode
{
public:
    float fCost;          // 00
    float fHeuristic;     // 04
    TNode NodeData;       // 08
    TEdge ParentLink;     // 30
};

class CombatPathingSearchPolicyFlank
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
        BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    CombatPathingRequest* GetRequest() const { return pSearch->spRequest; }

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingRequest* pRequest = GetRequest();
        CombatPathingSearchArea* pSearchArea = pRequest->pSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, pRequest->fRadius);
    }

    CombatNavmeshSearch* pSearch;   // 00
    unsigned __int64 unknown08;
    unsigned __int64 unknown10;
    unsigned __int64 spSearchData_m_pObject;
    unsigned __int64 spTargetLocationSearch_m_pObject;
    unsigned __int64 unknown28;
    unsigned __int64 unknown30;
    unsigned __int64 unknown38;
    unsigned __int64 NodeMap_pTerminator;
    unsigned __int64 unknown48;
    unsigned __int64 NodeMap_pTable;
};

template <class TPolicy>
class CombatPathingSearchPolicyTunnel : public TPolicy
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
        BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    float fTunnelCost;   // 58
    bool bTunneled;      // 5c
};

struct IdxBox { unsigned short v; };
static bool CheckTraversal(const CombatPathingRequest& arRequest, unsigned char aucFlags)
{
    unsigned char ucTraversal = arRequest.ucTraversalFlags;
    bool bCanUsePreferred = ((ucTraversal >> 3) & 1) != 0;
    bool bAllowWater = ((ucTraversal >> 4) & 1) == 0;
    bool bCanUseDoors = ((ucTraversal >> 1) & 1) != 0;
    bool bWater = (aucFlags & 1) != 0;
    bool bDoor = ((aucFlags >> 2) & 1) != 0;
    if ((aucFlags & 0x10) != 0 && !bCanUsePreferred)
        return false;
    if (bWater && !bAllowWater)
        return false;
    if (bDoor && !bCanUseDoors && !bCanUsePreferred)
        return false;
    return true;
}

// src: PC_PDB_2019 0x141132c40
template <>
bool CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>::GetNodeConnections(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
    BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray)
{
    if (!bTunneled && fTunnelCost < real_7f7fffff)
    {
        BSNavmesh* pNodeNavmesh = apNode->NodeData.pNavmesh;
        if (pNodeNavmesh->Triangles[apNode->NodeData.usTriangle].IsFound())
        {
            CombatPathingRequest* pRequest = GetRequest();
            if (!(pRequest->QUseRadius() && pRequest->QExcludeTunnels()))
            {
                NavmeshArena navmeshArray;
                BSTSingletonSDMBase_pinstanceS_Pathing->GetLoadedNavmeshes(navmeshArray);
                for (NavmeshArena::Iterator it = navmeshArray.begin(), itEnd = navmeshArray.end(); it != itEnd; ++it)
                {
                    IdxBox idx;
                    for (idx.v = 0; idx.v < (*it)->Triangles.size; ++idx.v)
                    {
                        BSTSmartPointer<BSNavmesh>& sp = *it;
                        BSNavmeshTriangle& rTriangle = sp->Triangles[idx.v];
                        BSNavmesh* pNavmesh = sp;
                        if (!rTriangle.IsFound())
                            continue;
                        if (pNavmesh == apNode->NodeData.pNavmesh && idx.v == apNode->NodeData.usTriangle)
                            continue;

                        if (!CheckTraversal(*pRequest, rTriangle.ucTraversalFlags))
                            continue;

                        const BSNavmeshTriangle& rCenterTriangle = pNavmesh->Triangles[idx.v];
                        const NiPoint3* pVertices = static_cast<const NiPoint3*>(pNavmesh->Vertices.data);
                        NavmeshTriangleLocation triangleLocation;
                        triangleLocation.pNavmesh = pNavmesh;
                        const NiPoint3& kV0 = pVertices[rCenterTriangle.Vertices[0]];
                        triangleLocation.usTriangle = idx.v;
                        NiPoint3 kCenter = kV0;
                        kCenter += pVertices[rCenterTriangle.Vertices[1]];
                        kCenter += pVertices[rCenterTriangle.Vertices[2]];
                        kCenter *= 0.333333f;
                        triangleLocation.Location = kCenter;

                        if (pRequest->QUseRadius())
                        {
                            NiPoint3 kDelta = kCenter - pRequest->Location;
                            if (kDelta * kDelta >= fCombatPathingTunnelHavokSearchDistance_uValue_str * fCombatPathingTunnelHavokSearchDistance_uValue_str)
                                continue;
                        }

                        if (pRequest->pSearchArea && !pRequest->pSearchArea->CheckLocation(kCenter, pRequest->fRadius))
                            continue;

                        arConnectionArray.Add(
                            CombatNavmeshSearchNode(pNavmesh, idx.v, kCenter).SetFlags(IsPreferredLocation(triangleLocation.Location) ? 4 : 0),
                            BSFastNavmeshEdgeHandle());
                    }
                }
            }
            bTunneled = true;
        }
    }
    return CombatPathingSearchPolicyFlank::GetNodeConnections(apNode, arConnectionArray);
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_GetNodeConnections_CombatPathingSearchPolicyFlank
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1411349d0  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextFlankingMovement {



template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};


class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public NiRefObject {};
class CombatSharedObject : public NiRefObject {};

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
class CombatBehaviorContextFlankingMovement : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement, CombatBehaviorContextBase> > {
public:
    CombatSmartPtr<CombatObject> spObj;
    __forceinline CombatBehaviorContextFlankingMovement() : spObj() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        spObj.Set(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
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

// src: PC_PDB_2019 0x1411349d0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(5) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextFlankingMovement();
    reinterpret_cast<CombatBehaviorContextFlankingMovement*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextFlankingMovement

// @f4 0x141134d60  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyDistract {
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
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyDistract(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyDistract

// @f4 0x141134e00  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlank {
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
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlank(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlank

// @f4 0x141134ea0  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlankDistant {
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
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlankDistant(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFlankDistant

// @f4 0x141135080  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract {
class CombatPathManager;
class MemoryManager;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern void BSPathingSolution_dtor(void *self);


class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingRequest> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

template <> class BSTSmartPointer<BSPathingSolution> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
      BSPathingSolution_dtor(p);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void DoReadPathingRequest();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer);
  virtual ~PathingStreamLoadGame();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath);
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest);
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;

extern CombatObject *CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer *apLoadGameBuffer);

class CombatCoveredPath : public CombatPath {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void v4();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void v8();
  virtual void v9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void v13();
  virtual void v14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual void GetRequest();
  virtual BSPathingRequest *GetPathingRequest();
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char pad[0x78 - 0x10];
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char sharedData[0xb8 - 0x78];
  int eInternalState;
  char sharedTail[0xd0 - 0xbc];
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x40];
};

template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char requestData[0x30];
};
template <class G, class S> class CombatPathingRequestGeneric;

class CombatPathingGoalPolicyDistract {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) { spTarget = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer); }
  NiPointer<CombatObject> spTarget;
};
class CombatPathingSearchPolicyFlank {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x58 - 0x38];
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
  char data2[0x90 - 0x58];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    GoalPolicy.LoadGame(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  G GoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135080
template <>
void CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatSharedPathT<CombatCoveredPath>::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eInternalState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    BSPathingStreamRead &rStream = stream;
    rStream.ReadPathingSolution(sppath);
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, GetPathingRequest(), sppath);
  } else if (eInternalState == 7) {
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x141135570  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);


class CombatObject : public NiRefObject {};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    volatile long uiRefCount;
};

extern void BSPathingSolution_dtor(void* self);
class BSPathingSolution {
public:
    volatile long uiRefCount;
};


class BSTSmartPointerRequest {
public:
    BSPathingRequest* m_pObject;
    BSTSmartPointerRequest(BSPathingRequest* p) : m_pObject(p) { if (p) _InterlockedIncrement(&p->uiRefCount); }
    ~BSTSmartPointerRequest() {
        BSPathingRequest* p = m_pObject;
        if (p) { unsigned n = _InterlockedDecrement(&p->uiRefCount); if (n == 0) delete p; }
    }
};

class BSTSmartPointerSolution {
public:
    BSPathingSolution* m_pObject;
    BSTSmartPointerSolution() : m_pObject(0) {}
    ~BSTSmartPointerSolution() {
        BSPathingSolution* p = m_pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void DoReadPathingRequest();
    virtual void ReadSolution(BSTSmartPointerSolution* aspSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apBuffer);
    virtual ~PathingStreamLoadGame();
    BGSLoadGameBuffer* pBuffer;
    void* pad10;
};

class CombatPath;
extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern bool CombatPathManager_SetPath(CombatPathManager* self, const CombatPath* apPath, const BSTSmartPointerRequest& arspRequest, const BSTSmartPointerSolution& arspPath);
extern bool CombatPathManager_QueueRequest(CombatPathManager* self, const CombatPath* apPath, const BSTSmartPointerRequest& arspRequest);
extern void CombatSharedPathT_CombatPath_LoadGame(void* self, BGSLoadGameBuffer* apLoadGameBuffer);
extern void CombatPathRequest_LoadGame_CombatPathingGoalPolicyDistract(void* self, BGSLoadGameBuffer* apLoadGameBuffer);
extern CombatObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer* apLoadGameBuffer);
extern void CombatPathingSearchPolicyFlank_LoadGame(void* self, BGSLoadGameBuffer* apLoadGameBuffer);
extern void CombatPathDestinationActor_LoadGame(void* self, BGSLoadGameBuffer* apLoadGameBuffer);

struct RequestGeneric {
    char pad[0x30];
    NiPointer<CombatObject> spTarget; // +0x30
    char SearchPolicy[0x90 - 0x38];  // +0x38
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
        CombatPathRequest_LoadGame_CombatPathingGoalPolicyDistract(this, apLoadGameBuffer);
        spTarget = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
        CombatPathingSearchPolicyFlank_LoadGame(SearchPolicy, apLoadGameBuffer);
    }
};
class CombatPathT {
public:
    virtual ~CombatPathT();
    virtual void DeleteThis(); virtual void GetObjectType(); virtual void SaveGame(); virtual void v20(); virtual void Update();
    virtual void Queue(); virtual void Start(); virtual void v40(); virtual void v48(); virtual void GetPathDistance();
    virtual void CheckFinalPathSegment(); virtual void CalculatePathLocation(); virtual void v68(); virtual void v70(); virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest(); virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad08[0x80 - 0x08];
    int eState;                 // +0x80
    char pad84[0x98 - 0x84];
    char Destination[0xd8 - 0x98];   // +0x98
    RequestGeneric Request;      // +0xd8
};

// src: PC_PDB_2019 0x141135570
void CombatPathT::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatSharedPathT_CombatPath_LoadGame(this, apLoadGameBuffer);
    Request.LoadGame(apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(Destination, apLoadGameBuffer);
    if (eState == 8) {
        PathingStreamLoadGame stream(apLoadGameBuffer);
        BSTSmartPointerSolution sppath;
        static_cast<BSPathingStreamRead&>(stream).ReadSolution(&sppath);
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, (const CombatPath*)this, BSTSmartPointerRequest(GetPathingRequest()), sppath);
    } else if (eState == 7) {
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, (const CombatPath*)this, BSTSmartPointerRequest(GetPathingRequest()));
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x141135a60  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

class CombatObject : public NiRefObject {};


class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *self) throw();
class BSPathingSolution {
public:
  long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0) {
      BSPathingSolution_dtor(this);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
  }
};

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p)
      p->DecRef();
  }
};

template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void DoReadPathingRequest();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPath;
class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath) throw();
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest) throw();
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;

class CombatObjectSaveLoadManager;
template <class T, class M, class S, class L> class CombatObjectT {
public:
  static T *Load(L *apLoadGameBuffer) throw();
};

class CombatPath : public CombatObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void Slot8();
  virtual void Slot9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void Slot13();
  virtual void Slot14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual void GetRequest();
  virtual BSPathingRequest *GetPathingRequest() const;
  char cPathData[0x40 - 0x10];
  int eState;
  char cStateData[0x78 - 0x44];
};
class CombatCoveredPath : public CombatPath {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char cLayout1[0x40];
};

class CombatPathingSearchPolicyDistract {
public:
  // CombatPathingSearchPolicyDistract::LoadGame (folded with CombatPathingSearchPolicyFlank::LoadGame in the game)
  void CombatPathingSearchPolicyFlank_LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char cLayout2[0x18];
};

template <class G, class S> class CombatPathingRequestGeneric;
template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) throw();
  char cLayout3[0x30];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    spGoalPolicy =
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    SearchPolicy.CombatPathingSearchPolicyFlank_LoadGame(apLoadGameBuffer);
  }
  NiPointer<CombatObject> spGoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135a60
template <>
void CombatPathT<CombatCoveredPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatCoveredPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    static_cast<BSPathingStreamRead &>(stream).ReadPathingSolution(sppath);
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, GetPathingRequest(), sppath);
  } else if (eState == 7) {
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x141135f40  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract {
class CombatPathManager;
class CombatPath;
class MemoryManager;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern void BSPathingSolution_dtor(void *self);


class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

template <> class BSTSmartPointer<BSPathingRequest> {
public:
  BSPathingRequest *pObject;
  BSTSmartPointer(BSPathingRequest *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

template <> class BSTSmartPointer<BSPathingSolution> {
public:
  BSPathingSolution *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    BSPathingSolution *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
      BSPathingSolution_dtor(p);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void DoReadPathingRequest();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer);
  virtual ~PathingStreamLoadGame();
  BGSLoadGameBuffer *pBuffer;
};

class CombatPathManager {
public:
  bool SetPath(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest,
               const BSTSmartPointer<BSPathingSolution> &arspPath);
  bool QueueRequest(const CombatPath *apPath, const BSTSmartPointer<BSPathingRequest> &arspRequest);
};
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;

extern CombatObject *CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer *apLoadGameBuffer);

class CombatPath : public CombatObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void v4();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void v8();
  virtual void v9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void v13();
  virtual void v14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual void GetRequest();
  virtual BSPathingRequest *GetPathingRequest();
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  unsigned int uiPathFlags;
  int eInternalState;
  char pathData[0x40 - 0x18];
};

class CombatPathDestinationActor {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x40];
};

template <class T> class CombatPathRequest {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char requestData[0x30];
};
template <class G, class S> class CombatPathingRequestGeneric;

class CombatPathingGoalPolicyDistract {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) { spTarget = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer); }
  NiPointer<CombatObject> spTarget;
};
class CombatPathingSearchPolicyFlank {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char data[0x58 - 0x38];
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
  char data2[0x90 - 0x58];
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<G, S> > {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestGeneric<G, S> >::LoadGame(apLoadGameBuffer);
    GoalPolicy.LoadGame(apLoadGameBuffer);
    SearchPolicy.LoadGame(apLoadGameBuffer);
  }
  G GoalPolicy;
  S SearchPolicy;
};

template <class P, class R, class D> class CombatPathT : public P, public D, public R {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135f40
template <>
void CombatPathT<CombatPath,
                 CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>,
                 CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatPath::LoadGame(apLoadGameBuffer);
  CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(
      apLoadGameBuffer);
  CombatPathDestinationActor::LoadGame(apLoadGameBuffer);
  if (eInternalState == 8) {
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<BSPathingSolution> sppath;
    BSPathingStreamRead &rStream = stream;
    rStream.ReadPathingSolution(sppath);
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, GetPathingRequest(), sppath);
  } else if (eInternalState == 7) {
    BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, GetPathingRequest());
  }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x141137340  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlank {
// src: PDB 1.10.155

class BGSSaveGameBuffer;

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
extern "C" void CombatPathingGoalPolicyFindTargetLocation_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buf, void* ptr);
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

class CombatFlankingSearchData;
class CombatPathingGoalPolicyFlank {
public:
    uint8_t base[0x30];
    CombatFlankingSearchData* obj;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindTargetLocation_SaveGame(base, buf);
        CombatObjectT_Save_CombatObject(buf, obj);
    }
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t base[0x18];
    CombatFlankingSearchData* obj1;
    CombatTargetLocationSearch* obj2;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
        CombatObjectT_Save_CombatObject(buf, obj2);
        CombatObjectT_Save_CombatObject(buf, obj1);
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
void CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::LocalSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    {
        SaveWrapper w(apSaveGameBuffer);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(apSaveGameBuffer);
    searchPolicy.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlank

// @f4 0x141137400  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlankDistant {
// src: PDB 1.10.155


struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
    __forceinline void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }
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
extern "C" void CombatPathingGoalPolicyFlankDistant_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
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


template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    uint8_t goalPolicy[0x28];
    uint8_t searchPolicy[0x18];

    void SaveGame(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    {
        SaveWrapper w(apSaveGameBuffer);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    CombatPathingGoalPolicyFlankDistant_SaveGame(goalPolicy, apSaveGameBuffer);
    CombatPathingSearchPolicyStandard_SaveGame(searchPolicy, apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFlankDistant

// @f4 0x141139b80  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyDistract {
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

class CombatPathingGoalPolicyDistract;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141139b80
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyDistract

// @f4 0x141139c60  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFlank {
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

class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141139c60
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFlank

// @f4 0x141139d40  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFlankDistant {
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

class CombatPathingGoalPolicyFlankDistant;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141139d40
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFlankDistant

// Functions of game/ai/combat/CombatBehaviorCloseMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <float.h>
#include <new>
#include "shared/BSPrecisionTimer.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorFunc.h"
#include "shared/CombatBehaviorIdle.h"
#include "shared/CombatPathingGoalPolicyStandard.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSHandleRefObject.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "shared/CombatState.h"
#include "Actor.h"
#include "shared/CombatPathBuilder.h"
#include "shared/AStarNode.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/AStarSearchBase.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatBehavior.h"
#include "types/TESObjectCELL.h"
#include "types/CombatBehaviorContextCloseMovement.h"
#include "types/CombatBehaviorMovementIdle.h"
#include "types/CombatBehaviorFallback.h"
#include "types/CombatBehaviorFallbackToRanged.h"
#include "types/CombatBehaviorRepeat.h"
#include "types/ConditionalChildSelector.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "shared/CombatBehaviorStack.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/CombatBehaviorBackoff.h"
#include "types/CombatBehaviorCircleDistant.h"
#include "types/CombatBehaviorSurround.h"
#include "shared/OwnedObject.h"
#include "types/BSPathingSolution.h"

// @f4 0x1410f76e0  game/ai/combat/CombatBehaviorCloseMovement.cpp:150
namespace ns_CombatBehaviorContextCloseMovement_CheckOutOfPosition {


// Only the first two bases are declared: they put the reference count at its real offset.
class Actor : public TESForm, public BSHandleRefObject
{
public:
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
    NiPoint3 kAngle;       // +C0 (guess)
    float fUnknownCC;      // meaning unknown
    NiPoint3 kLocation;    // +D0 (guess)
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

class CombatState
{
public:
    virtual ~CombatState();

    bool GetTargetLastKnownLocation(NiPoint3& arLocation) const;  // parameter name is a guess

    uint64_t uiUnknown08;  // meaning unknown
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
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker);
    }

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    CombatState* pState;   // +48 (guess)
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    BSPointerHandle<Actor> hAttacker;  // +68 (guess)
    unsigned int uiUnknown6C;          // meaning unknown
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
    Actor* pCachedAttacker;            // +178 (guess)
};

class CombatBehaviorController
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
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    CombatController* pCombatController;  // +68 (guess)
};

// The combat behavior tree data of the running thread (name is a guess).
class CombatBehaviorThread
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
    CombatBehaviorController* pController;  // +158 (guess)
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the thread's current behavior tree data

class CombatTargetLocation
{
public:
    bool CheckAngle(const NiPoint3& arTargetLocation, const NiPoint3& arLocation, float afAngle) const;  // parameter names are guesses
};

class CombatTrackTargetAimController;


// Out-of-position angle (value of the constant; name is a guess).
extern const float fCombatTargetLocationRepositionAngleMult_uValue_str;

class CombatBehaviorContextCloseMovement : public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    bool CheckOutOfPosition() const;

    NiPointer<CombatTrackTargetAimController> spAimController;  // +00
    NiPointer<CombatTargetLocation> spTargetLocation;            // +08
};

// src: PC_PDB_2019 0x1410f76e0
bool CombatBehaviorContextCloseMovement::CheckOutOfPosition() const
{
    bool bOutOfPosition = true;
    if (spTargetLocation)
    {
        NiPoint3 lastKnownLocation;
        const CombatState* pState = CombatBehaviorController_pCurrentThread->pController->pCombatController->pState;
        if (pState->GetTargetLastKnownLocation(lastKnownLocation))
        {
            CombatHandlePtr<Actor> spattacker = CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker();
            if (spTargetLocation->CheckAngle(lastKnownLocation, spattacker.pPointer->kLocation, fCombatTargetLocationRepositionAngleMult_uValue_str))
                bOutOfPosition = false;
        }
    }
    return bOutOfPosition;
}
}   // namespace ns_CombatBehaviorContextCloseMovement_CheckOutOfPosition

// @f4 0x1410f7830  game/ai/combat/CombatBehaviorCloseMovement.cpp:166
namespace ns_CombatBehaviorContextCloseMovement_CheckShouldStop {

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
	// Inline in the engine header; the game keeps one out-of-line copy of it (0x140023870).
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

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
		: pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

	T* pObject;                 // 00
	BSPointerHandle<T> hObject; // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hObject)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
			pObject = spObject;
		}
		else
			pObject = arProxy.pObject;
	}

	NiPointer<T> spObject;      // 00
	T* pObject;                 // 08
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;   // 68
	BSPointerHandle<Actor> hTarget;     // 6C
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;             // 178
	Actor* pCachedTarget;               // 180

	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget);
	}
};

class CombatBehaviorController
{
public:
	uint8_t pad00[0x68];
	CombatController* pCombatController;  // 68
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatTargetLocation : public NiRefObject
{
public:
	bool CheckAngle(const NiPoint3& arTarget, const NiPoint3& arAttacker, float afTolerance) const;
};

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

class CombatTargetMapUtilities
{
public:
	static bool ReserveCurrentLocation(Actor* apAttacker, Actor* apTarget, NiPointer<CombatTargetLocation>& arspLocation);
};

extern const float fCombatTargetLocationRepositionAngleMult_uValue_str;

class CombatTrackTargetAimController;
class CombatBehaviorContextCloseMovement
{
public:
	bool CheckShouldStop(float afDistance);

	CombatTrackTargetAimController* pUnknown00;
	NiPointer<CombatTargetLocation> spTargetLocation;  // 08
};

// src: PC_PDB_2019 0x1410f7830
bool CombatBehaviorContextCloseMovement::CheckShouldStop(float afDistance)
{
	bool bStop = false;
	if (spTargetLocation)
	{
		CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
		CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
		if (!sptarget.pObject->GetMoving()
			&& !(CombatUtilities::CalculateDistanceSquared(spattacker.pObject, sptarget.pObject) >= afDistance * afDistance))
		{
			if (spTargetLocation->CheckAngle(sptarget.pObject->data.location, spattacker.pObject->data.location, fCombatTargetLocationRepositionAngleMult_uValue_str))
				bStop = true;
			else if (CombatTargetMapUtilities::ReserveCurrentLocation(spattacker.pObject, sptarget.pObject, spTargetLocation))
				bStop = true;
		}
	}
	return bStop;
}
}   // namespace ns_CombatBehaviorContextCloseMovement_CheckShouldStop

// @f4 0x1410f8580  game/ai/combat/CombatBehaviorCloseMovement.cpp:327
namespace ns_CombatBehaviorReposition_Enter {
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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (!count)
            DeleteSelf();
        return count;
    }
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
class Actor : public TESObjectREFR {};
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

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned auiIndex) const { return static_cast<const T*>(this->GetBuffer())[auiIndex]; }
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const
    {
        return (uiCapacity & 0x80000000) ? (void*)kData.cLocalBuffer : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // inline element storage used when the capacity flag is set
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
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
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
        unsigned int uiStackPosition;   // name inferred

        template <class T>
        T* Get() const;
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

    void Ascend();

    template <class T>
    T* GetCurrentContext() const
    {
        return ContextPtr.Get<T>();
    }
};

template <class T>
T* CombatBehaviorThread::ObjectPtr::Get() const
{
    return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackPosition].second);
}

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatTargetLocation : public NiRefObject {};
class CombatBehaviorContextCloseMovement
{
public:
    NiPointer<class CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
};

class CombatTargetMapUtilities
{
public:
    static bool ReserveCurrentLocation(Actor*, Actor*, NiPointer<CombatTargetLocation>&);
};

class CombatBehaviorAdvance
{
public:
    void Enter();
};

class CombatBehaviorReposition : public CombatBehaviorAdvance
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x1410f8580
void CombatBehaviorReposition::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    NiPointer<CombatTargetLocation> sptargetLocation;
    if (CombatTargetMapUtilities::ReserveCurrentLocation(spattacker.pPointer, sptarget.pPointer, sptargetLocation))
    {
        CombatBehaviorController_pCurrentThread->GetCurrentContext<CombatBehaviorContextCloseMovement>()->spTargetLocation = static_cast<CombatTargetLocation*>(sptargetLocation);
        CombatBehaviorController_pCurrentThread->Ascend();
    }
    else
    {
        CombatBehaviorAdvance::Enter();
    }
}
}   // namespace ns_CombatBehaviorReposition_Enter

// @f4 0x1410f8750  game/ai/combat/CombatBehaviorCloseMovement.cpp:346
namespace ns_CombatBehaviorSurround_Enter {
class Actor;
class CombatController;
class CombatPath;
class CombatNavmeshSearch;
class TESForm;

// src: PDB 1.10.155
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : HandleBits(other.HandleBits) {}
    bool IsNull() const { return HandleBits.iBits == 0; }
    Handle HandleBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern long NiRefObject_ms_uiObjects;
extern const float real_3f000000;
extern SettingT<GameSettingCollection> fCombatSurroundDistanceMin;
extern SettingT<GameSettingCollection> fCombatSurroundDistanceMax;

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        const unsigned int count = _InterlockedDecrement(
            reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff))
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& pointer) : m_pObject(pointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    NiPointer& operator=(T* object)
    {
        T* oldObject = m_pObject;
        if (oldObject != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    T* m_pObject;
};


class TESObjectREFR {
public:
    BGSWorldLocation GetWorldLocation() const;

    unsigned char reservedBeforeHandle[0x20];
    BSHandleRefObject HandleReference;
    unsigned char reservedBeforeLocation[0xa0];
    NiPoint3 Location;
};

class Actor : public TESObjectREFR {
public:
    void IncRefCount() { HandleReference.IncRefCount(); }
    void DecRefCount() { HandleReference.DecRefCount(); }
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const ActorHandle& handle, NiPointer<T>& result);
};

template <class T> class CombatHandlePtr {
public:
    struct Lookup {
        Lookup(T* cached, const ActorHandle& source) : object(cached), handle(source) {}
        T* object;
        ActorHandle handle;
    };

    CombatHandlePtr() {}

    CombatHandlePtr(Lookup lookup)
    {
        pObject = Resolve(lookup);
    }

    T* Resolve(const Lookup& lookup)
    {
        if (lookup.handle.IsNull())
            return lookup.object;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(lookup.handle, spObject);
        return spObject.m_pObject;
    }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatInventory {
public:
    unsigned char reservedBeforeOptimalRange[0x1b4];
    float fOptimalMinRange;
};

class CombatController {
public:
    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtr<Actor> GetAttacker() const
    {
        ActorHandle handle = hAttacker;
        Actor* cached = spCachedAttacker.m_pObject;
        return CombatHandlePtr<Actor>(CombatHandlePtr<Actor>::Lookup(cached, cached ? BSUntypedPointerHandle_21_5_hNull : handle));
    }

    CombatHandlePtr<Actor>::Lookup GetTargetLookup() const
    {
        ActorHandle handle = hTarget;
        Actor* cached = spCachedTarget.m_pObject;
        return CombatHandlePtr<Actor>::Lookup(cached, cached ? BSUntypedPointerHandle_21_5_hNull : handle);
    }

    unsigned char reservedBeforeInventory[0x50];
    CombatInventory* pCombatInventory;
    unsigned char reservedBeforeHandles[0x10];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char reservedBeforeCachedActors[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

bool CombatController_CheckMovement_BGSWorldLocation(const CombatController* controller, const BGSWorldLocation& location, float distance);

class CombatBehaviorController {
public:
    unsigned char reservedBeforeCombatController[0x68];
    CombatController* pCombatController;
};

class CombatBehaviorThread {
public:
    void SetFailed(bool failed);
    void Ascend();
    unsigned char reservedBeforeController[0x158];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatRange {
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
    float fMinRange;
    float fMaxRange;
};

class CombatAIFormulas {
public:
    static void CalcAdvanceRanges(Actor* attacker, Actor* target, CombatRange& ranges);
};

class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* attacker, const TESObjectREFR* target);
};

struct BSPathingLocation {
    unsigned char reservedBeforeClientData[0x23];
    unsigned char uiClientData;
};

struct BSPathingGoal {
    unsigned char reservedBeforeLocation[0x10];
    BSPathingLocation Location;
    unsigned char reservedAfterLocation[0x14];
};

struct BSPathingSearchParameters {
    enum FLAGS { ALLOW_INCOMPLETE_PATH = 1 };
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

class CombatPathingRequest {
public:
    unsigned char reservedBeforeGoal[0x50];
    BSPathingGoal Goal;
    unsigned char Restrictions[0x18];
    BSPathingSearchParameters SearchParameters;
};

class CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicy() : pSearch(nullptr) {}
    CombatNavmeshSearch* pSearch;
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyRetreat(const TESObjectREFR& target, float distance)
        : Location(target.Location), fMinDistance(distance) {}

    NiPoint3 Location;
    float fMinDistance;
};

class CombatPathController;
class __declspec(novtable) CombatObject : public NiRefObject {
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    CombatObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer*);
    virtual void LoadGame(BGSLoadGameBuffer*);
};

class CombatPath : public CombatObject {
public:
    enum SPEED { SPEED_RUN = 5, SPEED_SPRINT = 7 };

    void AddPathController(CombatPathController* controller);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* GetPathDestination(unsigned int);
    virtual bool GetPathDestination(BSPathingLocation*);
    virtual bool GetPathDistance(float*);
    virtual bool CheckFinalPathSegment();
    virtual bool CalculatePathLocation(float, NiPoint3*);
    virtual void SetSpeed(float);
    virtual void SetSpeed(SPEED);
    virtual void SetAccelerationDecelerationMult(float);
    virtual void* GetPathRequest(unsigned int);
    virtual CombatPathingRequest* GetRequest();
};

template <class T> class CombatFlagsT {
public:
    CombatFlagsT(T flags) : Flags(flags) {}
    T Flags;
};

class CombatPathUtilities {
public:
    static CombatPath* CreatePath(Actor* attacker, Actor* target, float distance,
                                  CombatFlagsT<__int64> flags);
    template <class Goal>
    static CombatPath* CreateGenericPath(Actor* actor, const Goal& policy,
                                         CombatFlagsT<__int64> flags);
};


class __declspec(novtable) CombatPathController : public CombatObject {
public:
    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*);
    virtual void Finish(CombatPath*);
    virtual void Fail(CombatPath*);
    virtual void Shutdown(CombatPath*);

    NiPointer<CombatPathController> spNextController;
};

class CombatApproachTargetPathController : public CombatPathController {
public:
    __forceinline CombatApproachTargetPathController(ActorHandle target, float innerRadius, float outerRadius, float offset)
        : hTarget(target)
    {
        fPathingDistance = FLT_MAX;
        eSpeed = CombatPath::SPEED_SPRINT;
        fInnerRadius = innerRadius + offset;
        fOuterRadius = outerRadius + offset;
        UpdateTimer.fStartTime = -FLT_MAX;
        UpdateTimer.fTargetTime = -FLT_MAX;
        Flags = 0;
    }

    virtual ~CombatApproachTargetPathController();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer*);
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*);
    virtual void Finish(CombatPath*);
    virtual void Fail(CombatPath*);
    virtual void Shutdown(CombatPath*);

    ActorHandle hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    CombatPath::SPEED eSpeed;
    AITimer UpdateTimer;
    unsigned int Flags;
};

class CombatBehaviorSurround {
public:
    void Enter();
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1410f8750
void CombatBehaviorSurround::Enter()
{
    CombatHandlePtr<Actor> spattacker = CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker();
    Actor* attacker = spattacker.pObject;
    CombatBehaviorThread* __restrict pTgtThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController* __restrict pTgtBeh = pTgtThread->pController;
    CombatController* __restrict pTgtCC = pTgtBeh->pCombatController;
    CombatHandlePtr<Actor>::Lookup targetLookup = pTgtCC->GetTargetLookup();
    CombatHandlePtr<Actor> sptarget;
    Actor* target = sptarget.Resolve(targetLookup);
    CombatBehaviorController* behavior = CombatBehaviorController_pCurrentThread->pController;
    sptarget.pObject = target;
    CombatController* controller = behavior->pCombatController;

    CombatRange advanceRanges;
    CombatAIFormulas::CalcAdvanceRanges(attacker, target, advanceRanges);
    const float optimalMinRange = controller->pCombatInventory->fOptimalMinRange;
    const float minDistance = advanceRanges.fMinRange + optimalMinRange + fCombatSurroundDistanceMin.uValue.f;
    const float maxDistance = advanceRanges.fMinRange + optimalMinRange + fCombatSurroundDistanceMax.uValue.f;
    const float desiredDistance = (maxDistance + minDistance) * real_3f000000;

    if (!CombatController_CheckMovement_BGSWorldLocation(controller, target->GetWorldLocation(), desiredDistance))
        goto checkPath;

    {
        const float distanceSquared = CombatUtilities::CalculateDistanceSquared(attacker, target);
        if (distanceSquared > maxDistance * maxDistance) {
            spPath = CombatPathUtilities::CreatePath(attacker, target, desiredDistance, CombatPath::SPEED_RUN);
            CombatPathingRequest* request = spPath->GetRequest();
            request->Goal.Location.uiClientData &= ~1;
            request->Goal.Location.uiClientData |= 2;
            spPath->GetRequest()->SearchParameters.uiFlags |= BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH;
            spPath->AddPathController(new CombatApproachTargetPathController(
                CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTargetHandle(),
                advanceRanges.fMinRange, advanceRanges.fMaxRange, optimalMinRange));
            spPath->Start();
        } else if (!(distanceSquared >= minDistance * minDistance)) {
            CombatPathingGoalPolicyRetreat retreatPolicy(*target, desiredDistance);
            spPath = CombatPathUtilities::CreateGenericPath(attacker, retreatPolicy, CombatPath::SPEED_RUN);
            spPath->GetRequest()->SearchParameters.uiFlags |= BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH;
            spPath->AddPathController(new CombatApproachTargetPathController(
                CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTargetHandle(),
                advanceRanges.fMinRange, advanceRanges.fMaxRange, optimalMinRange));
            spPath->Start();
        }
    }

checkPath:
    if (!spPath.m_pObject) {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorSurround_Enter

// @f4 0x1410f90f0  game/ai/combat/CombatBehaviorCloseMovement.cpp:473
namespace ns_CombatBehaviorFallback_Update {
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

template <class T>
class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      m_pObject = apObject;
      if (m_pObject)
        m_pObject->IncRefCount();
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};


template <class H>
class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023870
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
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

class TESForm {
public:
  virtual ~TESForm();
  char formState[0x18];
};
__declspec(align(16)) class NiPoint3A : public NiPoint3 {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  char refState[0xc0 - 0x30];

public:
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *p, const ActorHandle &h) : direct(p), handle(p ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &src) {
    if (src.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(src.handle, held);
      actor = held;
    } else
      actor = src.direct;
  }
  operator Actor *() const { return actor; }
  Actor *operator->() const { return actor; }
};

class CombatController {
  char eventState[0x48];

public:
  CombatState *pCombatState;

private:
public:
  struct CombatInventory {
    char items[0x1b0];
    float fMaxRange;
  } *pCombatInventory;

private:
  char controllerState[0x10];

public:
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
  ActorHandle GetAttackerHandle() const { return hAttacker; }
  ActorHandle GetTargetHandle() const { return hTarget; }
};
class CombatBehaviorController {
  char state[0x68];

public:
  CombatController *pCombatController;
};
class CombatBehaviorThread {
  char executionState[0x158];

public:
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer, fCombatFallbackDistanceMax_uValue_str, fCombatAnticipateTime_uValue_str, fCombatFallbackMaxAngle_uValue_str,
    DEG_1_CombatBehaviorCloseMovement, fCombatFallbackWaitTimeMin_uValue_str;
struct AITimer {
  float fStartTime, fTargetTime;
  bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
  void Start(float seconds) {
    fStartTime = AITimer_fTimer;
    fTargetTime = seconds;
  }
};
class BSPathingLocation {
public:
  BSPathingLocation();
  ~BSPathingLocation();
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual ~CombatPath();
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void Slot8();
  virtual bool GetDestination(BSPathingLocation &);
  unsigned hActor, eState;
};
class CombatBehavior {
protected:
  bool CheckTargetChanged();
};
class CombatBehaviorFallback : public CombatBehavior {
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer, WaitTimer;

public:
  void Update();
};
class CombatAIFormulas {
public:
  static float CalcFallbackWaitTime(Actor *apActor);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
  static float CalculateAnticipatedDistanceSquared(TESObjectREFR *apRef1, TESObjectREFR *apRef2, float afTime);
  static bool IsActorMovingToward(Actor *apActor, Actor *apTarget);
  static bool CheckMovementAngle(const NiPoint3 &arLocation, const NiPoint3 &arDestination, const NiPoint3 &arReferenceLocation, float afMaxAngle);
};
static inline CombatController *Controller() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
// src: PC_PDB_2019 0x1410f90f0
void CombatBehaviorFallback::Update() {
  if (spPath) {
    spPath->Update();
    if (spPath->eState == 6) {
      CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
      thread->SetFailed(true);
      thread->Ascend();
      return;
    }
    if (CheckTargetChanged()) {
      CombatBehaviorController_pCurrentThread->Ascend();
      return;
    }
    if (spPath->eState - 1 > 3) {
      spPath = 0;
      CombatController *controller = Controller();
      ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->GetAttackerHandle()));
      WaitTimer.Start(CombatAIFormulas::CalcFallbackWaitTime(spattacker));
      return;
    }
    if (CheckPathTimer.Expired()) {
      BSPathingLocation destination;
      if (spPath->GetDestination(destination)) {
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->GetAttackerHandle()));
        controller = Controller();
        ActorRef sptarget(ActorSource(controller->spCachedTarget, controller->GetTargetHandle()));
        float distance = CombatUtilities::CalculateDistanceSquared(spattacker, destination.Location);
        float radius = spattacker->GetRadius() * 1.5f;
        if (distance > radius * radius) {
          float range = fCombatFallbackDistanceMax_uValue_str + Controller()->pCombatInventory->fMaxRange;
          if (CombatUtilities::CalculateAnticipatedDistanceSquared(spattacker, sptarget, fCombatAnticipateTime_uValue_str) > range * range ||
              CombatUtilities::IsActorMovingToward(spattacker, sptarget) ||
              !CombatUtilities::CheckMovementAngle(spattacker->data.Location, destination.Location, sptarget->data.Location, DEG_1_CombatBehaviorCloseMovement * fCombatFallbackMaxAngle_uValue_str)) {
            spPath = 0;
            WaitTimer.Start(fCombatFallbackWaitTimeMin_uValue_str);
          }
        }
      }
      CheckPathTimer.Start(0.1f);
    }
  } else if (WaitTimer.Expired()) {
    CombatBehaviorController_pCurrentThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorFallback_Update

// @f4 0x1410f9900  game/ai/combat/CombatBehaviorCloseMovement.cpp:603
namespace ns_CombatBehaviorFallbackToRanged_Update {

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      m_pObject = apObject;
      if (m_pObject)
        m_pObject->IncRefCount();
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
  unsigned int iBits;
};


template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

__declspec(align(16)) class NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  char refState[0xc0 - 0x30];

public:
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *p, const ActorHandle &h)
      : direct(p), handle(p ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &src) {
    if (src.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          src.handle, held);
      actor = held;
    } else
      actor = src.direct;
  }
  operator Actor *() const { return actor; }
  Actor *operator->() const { return actor; }
};

class CombatController {
  char controllerState[0x68];

public:
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
  ActorHandle GetAttackerHandle() const { return hAttacker; }
  ActorHandle GetTargetHandle() const { return hTarget; }
};
class CombatBehaviorController {
  char state[0x68];

public:
  CombatController *pCombatController;
};
class CombatBehaviorThread {
  char executionState[0x158];

public:
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern const float real_3fc00000;
extern float AITimer_fTimer, DEG_1_CombatBehaviorCloseMovement;
extern SettingT<GameSettingCollection> fCombatFallbackMaxAngle;
struct AITimer {
  float fStartTime, fTargetTime;
  bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
  void Start(float seconds) {
    fStartTime = AITimer_fTimer;
    fTargetTime = seconds;
  }
};
class BSPathingLocation {
public:
  BSPathingLocation();
  ~BSPathingLocation();
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual ~CombatPath();
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update();
  virtual void End();
  virtual void StartPath();
  virtual void Pause();
  virtual bool GetDestination(BSPathingLocation &);
  enum State { kFirstActive = 1, kLastActive = 4, kFailed = 6 };
  unsigned hActor;
  State eState;
  bool Failed() const { return eState == kFailed; }
  bool Active() const {
    return eState >= kFirstActive && eState <= kLastActive;
  }
};
class CombatBehavior {
protected:
  bool CheckTargetChanged();
};
class CombatBehaviorAction : public CombatBehavior {};
class CombatBehaviorFallbackToRanged : public CombatBehaviorAction {
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;

public:
  void Update();
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef,
                                        const NiPoint3 &arLocation);
  static bool IsActorMovingToward(Actor *apActor, Actor *apTarget);
  static bool CheckMovementAngle(const NiPoint3 &arLocation,
                                 const NiPoint3 &arDestination,
                                 const NiPoint3 &arReferenceLocation,
                                 float afMaxAngle);
};
static inline CombatController *Controller() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
// src: PC_PDB_2019 0x1410f9900
void CombatBehaviorFallbackToRanged::Update() {
  spPath->Update();
  if (spPath->Failed()) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  } else if (spPath->Active() && !CheckTargetChanged()) {
    if (CheckPathTimer.Expired()) {
      BSPathingLocation destination;
      if (spPath->GetDestination(destination)) {
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                        controller->GetAttackerHandle()));
        float distance = CombatUtilities::CalculateDistanceSquared(
            spattacker, destination.Location);
        float radius = spattacker->GetRadius() * real_3fc00000;
        if (distance > radius * radius) {
          controller = Controller();
          ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                        controller->GetTargetHandle()));
          if (CombatUtilities::IsActorMovingToward(spattacker, sptarget) ||
              !CombatUtilities::CheckMovementAngle(
                  spattacker->data.Location, destination.Location,
                  sptarget->data.Location,
                  DEG_1_CombatBehaviorCloseMovement * fCombatFallbackMaxAngle.uValue.f)) {
            CombatBehaviorController_pCurrentThread->Ascend();
          }
        }
      }
      CheckPathTimer.Start(0.1f);
    }
  } else {
    CombatBehaviorController_pCurrentThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorFallbackToRanged_Update

// @f4 0x1410fa340  game/ai/combat/CombatBehaviorCloseMovement.cpp:734
namespace ns_CombatBehaviorCircle_Update {
class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
  char referenceState[160];
  NiPoint3 location;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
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
  BSPointerHandle() { value = 0; }
  explicit BSPointerHandle(unsigned v) { value = v; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(entry.object);
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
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

class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
class CombatGroup;
class CombatArea;
struct CombatInventory {
  char equipment[0x1b0];
  float fRange, fMinRange;
};
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pInventory;
  char movementData[0x10];
  ActorHandle hAttacker, hTarget;
  char areaData[0x88];
  CombatArea *spCombatArea;
  char actorData[0x78];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &src) throw() {
    if (src.handle.value) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.ptr;
    } else
      actor = src.direct;
  }
};
class CombatObject {
public:
  virtual ~CombatObject();
  virtual void DeleteThis() throw();
  long refs;
};
template <class T> struct CombatPointer {
  T *ptr;
};
class BSPathingLocation {
public:
  NiPoint3 Point;
  BSNavmeshInfo* pNavMesh;
  void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short triangle;
  unsigned char type, flags;
  BSPathingLocation() throw();
  ~BSPathingLocation() throw();
  bool ResolveNavMeshInfo();
};
class CombatPath : public CombatObject {
public:
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update() throw();
  virtual void End();
  virtual void StartPath();
  virtual void Pause();
  virtual bool GetDestination(BSPathingLocation &) const throw();
  unsigned hActor, eState, eLastState, eSpeed;
  AITimer RetryTimer, WaitTimer;
  bool Active() const { return eState >= 1 && eState <= 4; }
  bool Failed() const { return eState == 6; }
  void Stop() throw();
};

struct CombatBehavior {
protected:
  bool CheckTargetChanged() throw();
};
class CombatBehaviorCircle : public CombatBehavior {
public:
  CombatPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Update();
};
extern float CombatUtilities_CalculateAnticipatedDistance(TESObjectREFR *, TESObjectREFR *, float) throw();
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(const TESObjectREFR *, const NiPoint3 &) throw();
extern float fCombatAnticipateTime_uValue_str, fCombatCircleDistanceMax_uValue_str, fCombatCircleMinDistanceMult_uValue_str;
// src: PC_PDB_2019 0x1410fa340
void CombatBehaviorCircle::Update() {
  spPath.ptr->Update();
  if (spPath.ptr->Failed()) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  } else if (!spPath.ptr->Active() || CheckTargetChanged()) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else if (AITimer_fTimer - CheckPathTimer.fStartTime >=
             CheckPathTimer.fTargetTime) {
    CombatController *c = CurrentController();
    ActorRef spattacker(ActorSource(c->spCachedAttacker, c->hAttacker));
    c = CurrentController();
    ActorRef sptarget(ActorSource(c->spCachedTarget, c->hTarget));
    float distance =
        CombatUtilities_CalculateAnticipatedDistance(spattacker.actor, sptarget.actor, fCombatAnticipateTime_uValue_str);
    CombatInventory *inventory = CurrentController()->pInventory;
    float minRange = inventory->fMinRange;
    if (distance > fCombatCircleDistanceMax_uValue_str + inventory->fRange) {
      spPath.ptr->Stop();
      CombatBehaviorController_pCurrentThread->Ascend();
    } else {
      BSPathingLocation destination;
      if (spPath.ptr->GetDestination(destination)) {
        float radius = fCombatCircleMinDistanceMult_uValue_str * minRange;
        if (!(CombatUtilities_CalculateDistanceSquared_NiPoint3(sptarget.actor, destination.Point) >=
              radius * radius)) {
          spPath.ptr->Stop();
          CombatBehaviorController_pCurrentThread->Ascend();
        }
      }
    }
    CheckPathTimer.fStartTime = AITimer_fTimer;
    CheckPathTimer.fTargetTime = 0.1f;
  }
}
}   // namespace ns_CombatBehaviorCircle_Update

// @f4 0x1410faaf0  game/ai/combat/CombatBehaviorCloseMovement.cpp:855
namespace ns_CombatBehaviorBackoff_Update {
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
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
        _InterlockedIncrement(reinterpret_cast<long*>(&value->m_uiRefCount));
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
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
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
  ActorSource(Actor *ptr, ActorHandle h)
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
class CombatController {
public:
    char controllerState[0x68];
    ActorHandle hAttacker, hTarget;
    char updateState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
class CombatPath : public NiRefObject {
public:
    virtual void Save();
    virtual void Load();
    virtual void PostLoad();
    virtual void Update();
    void Stop();
    ActorHandle hActor;
    unsigned eState;
    bool IsFailed() const { return eState == 6; }
    bool IsActive() const { return eState >= 1 && eState <= 4; }
};
class CombatBehaviorAction : public CombatBehavior {};
class CombatBehaviorBackoff : public CombatBehaviorAction {
public:
    NiPointer<CombatPath> spPath;
    AITimer CheckPathTimer;
    void Update();
};
extern float AITimer_fTimer;
class CombatUtilities {
public:
    static bool IsActorMovingToward(Actor* apActor, Actor* apTarget);
};
// src: PC_PDB_2019 0x1410faaf0
void CombatBehaviorBackoff::Update() {
    spPath.ptr->Update();
    if (spPath.ptr->IsFailed()) {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
        return;
    }
    if (!spPath.ptr->IsActive() || CheckTargetChanged()) {
        CombatBehaviorController_pCurrentThread->Ascend();
        return;
    }
    if (AITimer_fTimer - CheckPathTimer.fStartTime >= CheckPathTimer.fTargetTime) {
        CombatController* controller = CurrentController();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        controller = CurrentController();
        ActorRef sptarget(ActorSource(controller->spCachedTarget, controller->hTarget));
        if (CombatUtilities::IsActorMovingToward(spattacker.actor, sptarget.actor)) {
            spPath.ptr->Stop();
            CombatBehaviorController_pCurrentThread->Ascend();
        }
        CheckPathTimer.fStartTime = AITimer_fTimer;
        CheckPathTimer.fTargetTime = 0.1f;
    }
}
}   // namespace ns_CombatBehaviorBackoff_Update

// @f4 0x1410fae00  game/ai/combat/CombatBehaviorCloseMovement.cpp:911
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorCircleDistant_Enter {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESWorldSpace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char rotation[0x10];
  NiPoint3 Location;
};
class Actor : public TESObjectREFR {};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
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
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *p, const ActorHandle &h) : direct(p), handle(p ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
      actor = held.pObject;
    } else {
      actor = source.direct;
    }
  }
};
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T value) : flags(value) {}
};
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker;
  Actor *spCachedTarget;
  ActorHandle GetAttackerHandle() const { return hAttacker; }
  ActorHandle GetTargetHandle() const { return hTarget; }
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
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
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
class CombatPath : public NiRefObject {
public:
  virtual void SaveGame(class BGSSaveGameBuffer *);
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Queue();
  virtual void Start();
  void DecRef() { NiRefObject::DecRefCount(); }
};
class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
};
class CombatBehaviorCircleDistant {
public:
  NiPointer<CombatPath> spPath;
  void Enter();
};
extern bool Actor_IsMovementAnimationDriven(const Actor *);
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
extern float BSRandom_Float0To1();
extern float CombatAIFormulas_CalcCircleAngle(Actor *, Actor *);
extern void BSUtilities_RotateVector_2(const NiPoint3 &, float, NiPoint3 &, unsigned);
extern float Actor_GetRadius(const Actor *);
extern float CombatPath_CalculateSpeed_DIRECTION(Actor *, int, int);
extern float DEG_60_CombatBehaviorCloseMovement, DEG_1_CombatBehaviorCloseMovement, fCombatCircleMinMovementDistance_uValue_str;
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x1410fae00
void CombatBehaviorCircleDistant::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->GetAttackerHandle()));
  controller = CurrentController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget, controller->GetTargetHandle()));
  Actor *attacker = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &targetLocation = target->Location;
  if (!Actor_IsMovementAnimationDriven(attacker) && Actor_IsPointInAimCone(attacker, targetLocation, DEG_60_CombatBehaviorCloseMovement)) {
    const NiPoint3 attackerPosition(attacker->Location.x, attacker->Location.y, attacker->Location.z);
    NiPoint3 vec = attackerPosition - targetLocation;
    NiPoint3 newLocation(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
    bool left = !(BSRandom_Float0To1() > 0.5f);
    float angle = CombatAIFormulas_CalcCircleAngle(attacker, target) * DEG_1_CombatBehaviorCloseMovement;
    for (unsigned attempt = 0; attempt < 2; left = !left, ++attempt) {
      BSUtilities_RotateVector_2(vec, left ? -angle : angle, newLocation, 2);
      newLocation += targetLocation;
      float minimum = fCombatCircleMinMovementDistance_uValue_str;
      float radius = Actor_GetRadius(attacker);
      if (!(radius > minimum))
        radius = minimum;
      controller = CurrentController();
      float speed = CombatPath_CalculateSpeed_DIRECTION(attacker, 2, left ? 2 : 3);
      if (controller->CheckStraightPath(newLocation, speed, radius, 1)) {
        spPath = CombatPathUtilities::CreateStraightPath(attacker, newLocation, -1.0f, 2);
        spPath.pObject->Start();
        break;
      }
    }
  }
  if (!spPath.pObject) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorCircleDistant_Enter
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410fb490  game/ai/combat/CombatBehaviorCloseMovement.cpp:57
namespace ns_CombatBehaviorTreeCloseMovement_Initialize {
// CombatBehaviorTreeCloseMovement, virtual function slot 0: builds the close-range movement behavior tree.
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



bool RandomBoolChance(float chance);
float CombatAIFormulas_CalcBackoffChance();
float CombatAIFormulas_CalcCircleChance(Actor* actor);
float CombatAIFormulas_CalcFallbackChance(Actor* actor);
float CombatAIFormulas_CalcCircleDistantChance(Actor* actor);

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

class CombatBehaviorCircle;
class CombatBehaviorReposition;
class CombatBehaviorAdvance;
class NextChildSelector;
class RandomChanceChildSelector;
template <class S> class CombatBehaviorFallbackSelector;
template <class S> class CombatBehaviorChildSelector;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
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

template <class T, class E>
inline TreeBuilder CreateRandom(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "RandomNode - %s", name);
    node->name.BSFixedString_operator_assign_2(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const> > ContextTest;
typedef CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> AttackerFloatFunc;
typedef CombatBehaviorExpression<AttackerFloatFunc> AttackerFloat;
typedef CombatBehaviorExpression<CombatBehaviorFunc<float (*)()> > PlainFloat;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), PlainFloat> > PlainChance;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), AttackerFloat> > AttackerChance;
typedef CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const> ContextFunc;

inline AttackerFloat AttackerValue(float (*func)(Actor*)) {
    return AttackerFloatFunc(func);
}

inline PlainFloat PlainValue(float (*func)()) {
    return CombatBehaviorFunc<float (*)()>(func);
}

template <class A>
inline CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), A> > ChanceTest(bool (*func)(float), const A& arg) {
    return CombatBehaviorFunc1<bool (*)(float), A>(func, arg);
}

void CombatBehaviorTreeCloseMovement_Initialize(CombatBehaviorTree* tree) {
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Close Movement Context", CreateContext<CombatBehaviorContextCloseMovement>()).CombatBehaviorTree_TreeBuilder_operator_index(
            TreeBuilder("Movement Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
                TreeBuilder("Movement Selector", CreateObject<CombatBehaviorChildSelector<ConditionalChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                    CreateValueNode<CombatBehaviorFallbackSelector<NextChildSelector>, unsigned int, ContextTest>("Out of Range Movement Selector", ContextFunc(&CombatBehaviorContextCloseMovement::CheckOutOfRange), CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                        CreateConditional<CombatBehaviorFallbackToRanged, ContextTest>("Fallback To Ranged", ContextFunc(&CombatBehaviorContextCloseMovement::CheckShouldFallbackToRanged), true, CreateObject<CombatBehaviorFallbackToRanged>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                            TreeBuilder("Advance", CreateObject<CombatBehaviorAdvance>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                            TreeBuilder("Surround", CreateObject<CombatBehaviorSurround>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                            CreateRandom<CombatBehaviorCircleDistant, AttackerChance>("Circle Distant", ChanceTest(RandomBoolChance, AttackerValue(CombatAIFormulas_CalcCircleDistantChance)), true, CreateObject<CombatBehaviorCircleDistant>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                            TreeBuilder("Close Movement Idle", CreateHeld1<CombatBehaviorMovementIdle, float>(0.25f))))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateValueNode<CombatBehaviorFallbackSelector<NextChildSelector>, unsigned int, ContextTest>("Out of Position Movement Selector", ContextFunc(&CombatBehaviorContextCloseMovement::CheckOutOfPosition), CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Reposition", CreateObject<CombatBehaviorReposition>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Surround", CreateObject<CombatBehaviorSurround>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Close Movement Idle", CreateHeld1<CombatBehaviorMovementIdle, float>(0.25f)))))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateValueNode<CombatBehaviorFallbackSelector<NextChildSelector>, unsigned int, int>("In Range Movement Selector", 1, CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Fallback/Circle Selector", CreateObject<CombatBehaviorChildSelector<RandomChanceChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                                CreateValueNode<CombatBehaviorFallback, float, AttackerFloat>("Fallback", AttackerValue(CombatAIFormulas_CalcFallbackChance), CreateObject<CombatBehaviorFallback>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                    CreateValueNode<CombatBehaviorCircle, float, AttackerFloat>("Circle", AttackerValue(CombatAIFormulas_CalcCircleChance), CreateObject<CombatBehaviorCircle>())))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateRandom<CombatBehaviorBackoff, PlainChance>("Backoff", ChanceTest(RandomBoolChance, PlainValue(CombatAIFormulas_CalcBackoffChance)), true, CreateObject<CombatBehaviorBackoff>()))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Close Movement Idle", CreateHeld1<CombatBehaviorMovementIdle, float>(0.25f))))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeCloseMovement_Initialize

// @f4 0x1410fcf80  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementIdle {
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
    void CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};


// Makes room for a CombatBehaviorMovementIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMovementIdle>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorMovementIdle) + 3) & ~3u);
    CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorMovementIdle();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementIdle

// @f4 0x1410fcfe0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementIdle_float {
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
    void CheckBuffer(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A behavior that waits while it keeps moving.  src: RTTI
class CombatBehaviorMovementIdle : public CombatBehaviorIdle {
public:
    CombatBehaviorMovementIdle(float duration = 0.25f) : CombatBehaviorIdle(duration) {}
};

// Makes room for a CombatBehaviorMovementIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMovementIdle, float>(float& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorMovementIdle) + 3) & ~3u);
    CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorMovementIdle(a1);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementIdle_float

// @f4 0x1410fd480  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat {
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
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x1410fd570  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorCloseMovement {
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
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorCloseMovement(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorCloseMovement

// @f4 0x1410feaa0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard {
class CombatNavmeshSearch;
class CombatPathingRequest {
public:
 bool QuerySearchFlag(CombatNavmeshSearch* search) const {
  typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
  return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
 }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; };
class NiPoint3 { public: float x,y,z; NiPoint3(const NiPoint3& p):x(p.x),y(p.y),z(p.z) {} };
extern NiPoint3 NiPoint3_ZERO;
template<class T,class Alloc,unsigned int N> class BSTObjectArena : public Alloc {
public: struct Page; Page* pHead; Page** ppTail; Page* pCurr; Page* pAvail; char* pCurrAddPos;char* pCurrHeadPos;unsigned int Size;
};
template<class T,class E,unsigned int N> class AStarNodeHeap { public: BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena; };
class SearchTreePolicy : public BSTObjectArenaHeapAlloc { public: struct Node;unsigned int uiActiveEntry,uiAllocatedSize;Node* pRoot;Node* pAvailNodes; };
struct SearchTreeTraits {};
class SearchTree : public SearchTreeTraits,public SearchTreePolicy {};
template<class T,class E> class AStarQueue { public: float fMaxFitness; AStarNode<T,E>* Buckets[20]; };
class SearchSmallArray { public: unsigned int uiCapacity; union { void* heap; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* entries[3]; } storage; unsigned int size; };
template<class T,class E,int N> class AStarSearch : public AStarSearchBase {
public:
 virtual ~AStarSearch();
 AStarNodeHeap<T,E,512> NodeHeap;
 SearchTree AStarNodeMap;
 AStarQueue<T,E> SearchQueue;
 AStarNode<T,E>* pBestNodeSoFar;AStarNode<T,E>* pLastSearchedNode;AStarNode<T,E>* pStartAStarNode;
 BSPrecisionTimer SearchTimer;
 SearchSmallArray ConnectedNodes;
 bool bIsRunningInTasklet;
};
template<class T> class SearchArray { public: BSTArrayHeapAllocator allocator;BSTArrayBase base; };
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
 enum STATE { STATE_DEFAULT=0 };
 CombatPathBuilder* pBuilder;
 BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
 SearchArray<CombatNavmeshSearchNode> NodeArray;
 SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
 SearchArray<CombatNavmeshSearchNode> WaypointArray;
 const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
 STATE eState;
 CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public: NiPoint3 Location;float fMinDistance;CombatPathingGoalPolicyRetreat():Location(NiPoint3_ZERO),fMinDistance(0) {}
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
 CombatPathingRequest* pRequest;
 bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
 CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
 void Setup(CombatNavmeshSearch*);
};
template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
 CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
 virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");
// src: PC_PDB_2019 0x1410feaa0
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
 if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
 CombatPathingGoalPolicyRetreat::Setup(this);
 CombatPathingSearchPolicyStandard::Setup(this);
}

}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard

// @f4 0x141101050  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyRetreat {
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

// Owning reference to a Shared_141101050.
struct SharedRef_141101050 {
    SharedRef_141101050(BSPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef_141101050()
    {
        if (object)
            object->DecRef();
    }

    BSPathingRequest* object;
};


BSPathingSolution* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(BSPathingSolution* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_141101050 {
    RequestRef_141101050(BSPathingSolution* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->uiRefCount));
    }
    ~RequestRef_141101050()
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
struct Source_141101050 {
    BSPathingRequest* target;       // 0x00
};

struct Queue_141101050;
struct Handler_141101050;

extern Queue_141101050* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler_141101050* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue_141101050* queue, const SharedRef_141101050& target, const RequestRef_141101050& request);
bool CombatPathManager_SetPath(Handler_141101050* handler, void* argument, const SharedRef_141101050& target,
                   const RequestRef_141101050& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyRetreat(Source_141101050* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef_141101050 request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyRetreat

// @f4 0x141101dc0  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextCloseMovement {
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
class CombatBehaviorContextCloseMovement;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextCloseMovement...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement(); }
};


// The context CombatBehaviorContextCloseMovement behaviors run in.  src: RTTI (name); layout src: reasoned (16 bytes)
class CombatTrackTargetAimController;
class CombatTargetLocation;
class CombatBehaviorContextCloseMovement : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextCloseMovement() : first(0), second(0) {}

    // CombatBehaviorContextCloseMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextCloseMovement_Enter();
    void Enter() { CombatBehaviorContextCloseMovement_Enter(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    CombatTrackTargetAimController* first;  // src: reasoned (cleared by the constructor)
    CombatTargetLocation* second;  // src: reasoned (cleared by the constructor)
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextCloseMovement) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextCloseMovement();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextCloseMovement

// @f4 0x1411040b0  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextCloseMovement {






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

class CombatBehaviorContextCloseMovement : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase> > {
public:
    uint64_t u00;
    uint64_t u08;
    __forceinline CombatBehaviorContextCloseMovement() : u00(0), u08(0) {}
    void LoadGame(BGSLoadFormBuffer* apBuffer);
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

// src: PC_PDB_2019 0x1411040b0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    uint32_t uiBBSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase> > >::QInstance().uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0xd) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextCloseMovement();
    reinterpret_cast<CombatBehaviorContextCloseMovement*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apLoadGameBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextCloseMovement

// @f4 0x141104330  game/ai/combat/CombatPath.inl:185
struct RefCounted;

struct RefCountedVtable
{
    void* (*destroy)(RefCounted* object, uint32_t flags);
};

struct RefCounted
{
    const RefCountedVtable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
};

struct RefPtr
{
    RefCounted* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        RefCounted* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(RefCounted* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->refCount)) == 0) {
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
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyRetreat(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}

// @f4 0x141105aa0  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyRetreat {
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

// src: PC_PDB_2019 0x141105aa0
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyRetreat

#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include "NiPointer.h"
#include "shared/BGSSaveGameBuffer.h"

// The engine's global allocation and deallocation, written inline over the memory manager.
// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
// src: PC_PDB_2019 0x140003110
inline void operator delete(void* pointer) { MemoryManager::Instance().Deallocate(pointer, false); }

class HandleManager;
class BSPathingAvoidNode;
class CombatPath;
class CombatTargetLocationSearch;
class CombatFlankingSearchData;
class BGSLoadGameBuffer;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle;
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // BSUntypedPointerHandle<21, 5>::hNull
extern float AITimer_fTimer;
extern float fCombatFlankingDisableAttackTime_uValue_str;
extern float fCombatFlankingStalkRange_uValue_str;
extern float real_ff7fffff;
extern uint8_t BSTScatterTableKernel_deadbeef_BSTTuple_uchar[];

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t unknown008[0x18];
};

class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << IndexBits) - 1,
		AGE_MASK = ((1 << AgeBits) - 1) << IndexBits,
		IN_USE_BIT = 1 << (IndexBits + AgeBits)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	unsigned int QAge() const { return iBits & AGE_MASK; }

	unsigned int iBits;
};

struct BSHandleEntry
{
	BSUntypedPointerHandle<21, 5> hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class PointerType, class HandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& arHandle) : hUntyped(arHandle.hUntyped) {}
	BSPointerHandle(const HandleType& ahHandle) : hUntyped(ahHandle) {}
	operator bool() const { return hUntyped.iBits != 0; }

	HandleType hUntyped;
};

template <class HandleType, class ManagerType>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<HandleType>& arHandle, NiPointer<HandleType>& arSmartPointerOut)
	{
		const unsigned int uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const unsigned int uiIndex = uiBits & BSUntypedPointerHandle<21, 5>::INDEX_MASK;
			const unsigned int uiAge = uiBits & BSUntypedPointerHandle<21, 5>::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<HandleType*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || ((static_cast<HandleType*>(arSmartPointerOut))->m_uiRefCount >> 11) != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached pointer, or (when there is none) the handle to resolve.
template <class ActorType>
struct CombatHandlePtrProxy
{
	CombatHandlePtrProxy(ActorType* apPointer, const BSUntypedPointerHandle<21, 5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}

	ActorType* pPointer;
	BSPointerHandle<ActorType> hHandle;
};

template <class ActorType>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<ActorType>& arProxy)
	{
		if (arProxy.hHandle)
		{
			BSPointerHandleManagerInterface<ActorType, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = arProxy.pPointer;
	}

	NiPointer<ActorType> spPointer;
	ActorType* pPointer;
};

class CombatState
{
public:
	uint8_t pSearch[0x22];
	bool bTargetKnown;
};

class CombatInventory
{
public:
	uint8_t pSearch[0x1b4];
	float fOptimalMinRange;
};

class CombatController
{
public:
	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return CombatHandlePtrProxy<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return CombatHandlePtrProxy<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}

	uint8_t pSearch[0x48];
	CombatState* pCombatState;
	CombatInventory* pCombatInventory;
	uint8_t unknown058[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t unknown070[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;
};

class CombatBehaviorController
{
public:
	uint8_t pSearch[0x68];
	CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pSearch[0x158];
	CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatAIFormulas
{
public:
	static float CalcFlankDistance(Actor* apAttacker, Actor* apTarget);
};

template <class FlagInteger>
class CombatFlagsT
{
public:
	CombatFlagsT() : flags(0) {}
	CombatFlagsT(FlagInteger aFlags) : flags(aFlags) {}

	FlagInteger flags;
};

class CombatTargetLocationSearch : public NiRefObject
{
public:
	CombatTargetLocationSearch(Actor* apAttacker, Actor* apTarget, float afDistance);
	virtual void DeleteThis();   // Q14: redeclared public so that the reference-count policy below can call it; a reconstruction, the access path of the original is not known

	uint8_t unknown010[0x78 - 0x10];
};

class CombatTargetLocationSearchResult : public NiRefObject
{
public:
	CombatTargetLocationSearchResult(CombatTargetLocationSearch* apSearch);

	uint8_t unknown010[0x20 - 0x10];
};

class CombatFlankingSearchData : public NiRefObject
{
public:
	CombatFlankingSearchData(float afFlankDistance, float afDistance);
	virtual void DeleteThis();   // Q14: redeclared public so that the reference-count policy below can call it; a reconstruction, the access path of the original is not known

	float unknown010[0x60 / 4 - 4];
};

class CombatPathDestinationActor
{
public:
	CombatPathDestinationActor(Actor* apActor, float afHeight);

	uint8_t pSearch[0x38];
	float fHeight;
	uint32_t unknown03c;
};

class CombatPathController : public NiRefObject
{
public:
	virtual ~CombatPathController();                                        // slot 0
	virtual unsigned int GetObjectType() const = 0;                         // slot 2
	virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;               // slot 3
	virtual void LoadGame(BGSLoadGameBuffer* apBuffer);                     // slot 4
	virtual void Init(CombatPath* apPath);                                  // slot 5
	virtual void Start(CombatPath* apPath);                                 // slot 6
	virtual void Update(CombatPath* apPath) = 0;                            // slot 7
	virtual void Finish(CombatPath* apPath);                                // slot 8
	virtual void Fail(CombatPath* apPath);                                  // slot 9
	virtual void Shutdown(CombatPath* apPath);                              // slot 10

	NiPointer<CombatPathController> spNextController;
};

class CombatRange
{
public:
	CombatRange(float afMin, float afMax) : fMin(afMin), fMax(afMax) {}

	float fMin;
	float fMax;
};

class CombatApproachTargetPathController : public CombatPathController
{
public:
	CombatApproachTargetPathController(BSPointerHandle<Actor> ahTarget, float afDistance, float afTolerance)
		: hTarget(ahTarget), fInnerRadius(afDistance), fOuterRadius(afDistance + afTolerance), fPathingDistance(FLT_MAX), eSpeed(5), UpdateTimer_fStartTime(-FLT_MAX), UpdateTimer_fTargetTime(-FLT_MAX), Flags_Flags(0)
	{
	}

	unsigned int GetObjectType() const;
	void Update(CombatPath* apPath);

	BSPointerHandle<Actor> hTarget;
	float fInnerRadius;
	float fOuterRadius;
	float fPathingDistance;
	int eSpeed;
	float UpdateTimer_fStartTime;
	float UpdateTimer_fTargetTime;
	uint32_t Flags_Flags;
};

class CombatPath : public NiRefObject
{
public:
	virtual ~CombatPath();                                                  // slot 0
	virtual unsigned int GetObjectType() const = 0;                         // slot 2
	virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;               // slot 3
	virtual void LoadGame(BGSLoadGameBuffer* apBuffer);                     // slot 4
	virtual void Update();                                                  // slot 5
	virtual void Queue();                                                   // slot 6
	virtual void Start();                                                   // slot 7

	void AddPathController(CombatPathController* apController);
	void AddAvoidNode(const BSPathingAvoidNode& arNode);
};

class BSPathingAvoidNode
{
public:
	NiPoint3 Point1;
	NiPoint3 Point2;
	float fRadius;
	float fCost;
	unsigned int eType;
};

class CombatPathingRequest
{
public:
	virtual ~CombatPathingRequest();

	long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
	static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
	static void Release(T*& arpPtr)
	{
		if (_InterlockedDecrement(&arpPtr->uiRefCount) == 0)
			delete arpPtr;
	}
};

template <class T>
struct BSTSmartPointerGamebryoRefCount
{
	static void Acquire(T* apPtr) { apPtr->IncRefCount(); }
	static void Release(T*& arpPtr)
	{
		if (_InterlockedDecrement(reinterpret_cast<long*>(&arpPtr->m_uiRefCount)) == 0)
			arpPtr->DeleteThis();
	}
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pObject(0) {}
	BSTSmartPointer(T* apObject) : pObject(apObject)
	{
		if (pObject)
			RefManager<T>::Acquire(pObject);
	}
	~BSTSmartPointer()
	{
		if (pObject)
			RefManager<T>::Release(pObject);
	}

	T* pObject;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

template <class Request>
class CombatPathRequest
{
public:
	BSTSmartPointer<CombatPathingRequest> spRequest;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<GoalPolicy, SearchPolicy> >
{
public:
	CombatPathRequestGeneric(const GoalPolicy& arGoalPolicy, const SearchPolicy& arSearchPolicy)
		: GoalData(arGoalPolicy), SearchData(arSearchPolicy)
	{
	}

	GoalPolicy GoalData;
	SearchPolicy SearchData;
};

class CombatPathUtilities
{
public:
	// @f4-second-body 0x14111ed90
	template <class GoalPolicy, class SearchPolicy, class Destination>
	static CombatPath* CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, const SearchPolicy& arSearchPolicy, const Destination& arDestination, CombatFlagsT<__int64> aFlags)
	{
		return CreateCombatPath(apActor, CombatPathRequestGeneric<GoalPolicy, SearchPolicy>(arGoalPolicy, arSearchPolicy), arDestination, aFlags);
	}

protected:
	template <class Request, class Destination>
	static CombatPath* CreateCombatPath(Actor* apActor, const Request& arRequest, const Destination& arDestination, CombatFlagsT<__int64> aFlags);

public:

	static BSPathingAvoidNode CreateActorAvoidNode(const Actor& arActor, float afRadius);
};

class CombatAimController : public NiRefObject
{
public:
	enum PRIORITY
	{
	};

	virtual ~CombatAimController();                                         // slot 0
	virtual void unknownVirtual010();                                              // slot 2
	virtual void unknownVirtual018();                                              // slot 3
	virtual void unknownVirtual020();                                              // slot 4
	virtual void unknownVirtual028();                                              // slot 5
	virtual void unknownVirtual030();                                              // slot 6
	virtual void unknownVirtual038();                                              // slot 7
	virtual void unknownVirtual040();                                              // slot 8
	virtual void unknownVirtual048();                                              // slot 9
	virtual void unknownVirtual050();                                              // slot 10
	virtual void unknownVirtual058();                                              // slot 11
	virtual void unknownVirtual060();                                              // slot 12
	virtual void Update();                                                  // slot 13

	void SetUpdateTimer(float afTime, float afInterval)
	{
		UpdateTimer_fStartTime = afTime;
		UpdateTimer_fTargetTime = afInterval;
	}

	void CheckUpdate()
	{
		if (AITimer_fTimer - UpdateTimer_fStartTime >= UpdateTimer_fTargetTime && QUpdateAllowed())
			Update();
	}

	bool QFlag(int aiFlag) const { return ((Flags_Flags >> aiFlag) & 1) != 0; }
	bool QUpdateAllowed() const { return !QFlag(1); }

	uint8_t unknown010[0x34 - 0x10];
	uint32_t Flags_Flags;
	float UpdateTimer_fStartTime;
	float UpdateTimer_fTargetTime;
};

class CombatDisableAimController : public CombatAimController
{
public:
	CombatDisableAimController(CombatController* apController, PRIORITY aePriority, CombatFlagsT<int> aFlags);
};

template <class TupleFirst, class TupleSecond>
struct BSTTuple
{
	TupleFirst first;
	TupleSecond second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class HashKey>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class EntryKey, class EntryValue, class EntryStorage>
struct BSTScatterTableEntry
{
};

template <class AllocatorEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TraitsKey, class TraitsValue, class TraitsStorage, class TraitsHashPolicy, class TraitsAllocator, int TableSizeValue>
struct BSTScatterTableTraits
{
};

template <class MapKey, class MapValue, class MapTable>
class BSTHashMap;

template <class ScatterTraits>
class BSTScatterTableBase
{
public:
	BSTScatterTableBase()
		: unknown004(0), unknown008(0), unknown00c(0), unknown010(BSTScatterTableKernel_deadbeef_BSTTuple_uchar), fOuterRadius(0)
	{
	}

protected:
	~BSTScatterTableBase();

	template <class MapKey, class MapValue, class MapTable>
	friend class BSTHashMap;

public:
	uint32_t pSearch;
	uint32_t unknown004;
	uint32_t unknown008;
	uint32_t unknown00c;
	uint8_t* unknown010;
	uint64_t unknown018;
	uint64_t fOuterRadius;
};

template <class MapKey, class MapValue, class MapTable>
class BSTHashMap
{
public:
	uint64_t pSearch;
	BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableDefaultKVStorage> >, 8> > ScatterTable;
};

struct BSFastNavmeshTriLocation
{
	uint64_t pNavMesh;
	uint16_t usTriangle;
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
	CombatPathingGoalPolicyFindTargetLocation(CombatTargetLocationSearch* apSearch)
		: pSearch(0), spTargetLocationSearch(apSearch)
	{
	}

	uint64_t pSearch;
	BSFastNavmeshTriLocation unknown008;
	NiPoint3 TargetLocation;
	NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
	CombatPathingGoalPolicyFlank(CombatFlankingSearchData* apSearchData, CombatTargetLocationSearch* apSearch)
		: CombatPathingGoalPolicyFindTargetLocation(apSearch), spSearchData(apSearchData)
	{
	}

	NiPointer<CombatFlankingSearchData> spSearchData;
};

class CombatNavmeshSearch;

class CombatPathingSearchPolicy
{
public:
	CombatPathingSearchPolicy() : pSearch(0) {}

	CombatNavmeshSearch* pSearch;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
	CombatPathingSearchPolicyStandard()
		: pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false)
	{
	}

	CombatPathingRequest* pRequest;
	bool bBackwardSearch;
	bool bLargeActor;
	bool bCanWalk;
	bool bCanSwim;
	bool bCanFloat;
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard
{
public:
	CombatPathingSearchPolicyFlank(CombatFlankingSearchData* apSearchData, CombatTargetLocationSearch* apSearch)
		: spSearchData(apSearchData), spTargetLocationSearch(apSearch)
	{
	}

	CombatPathingSearchPolicyFlank(const CombatPathingSearchPolicyFlank& arOther);

	BSTSmartPointer<CombatFlankingSearchData, BSTSmartPointerGamebryoRefCount> spSearchData;
	BSTSmartPointer<CombatTargetLocationSearch, BSTSmartPointerGamebryoRefCount> spTargetLocationSearch;
	BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>, BSTScatterTableDefaultKVStorage> >, 8> > NodeMap;
};

class CombatBehaviorContextFlankingMovement
{
};

template <class ContextType>
class CombatBehaviorContextAction
{
};

class CombatBehaviorFlank : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement>
{
public:
	void Enter();

	NiPointer<CombatPath> spPath;
	NiPointer<CombatDisableAimController> spAimController;
	NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
	NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;
};

// src: PC_PDB_2019 0x141117850
void CombatBehaviorFlank::Enter()
{
	if (CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->bTargetKnown)
	{
		CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
		CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
		float fDistance = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory->fOptimalMinRange;   // read back after calls; with this local 1585 bytes, without it 1649 bytes on the final text
		float fFlankDistance = CombatAIFormulas::CalcFlankDistance(spattacker.pPointer, sptarget.pPointer) + fDistance;
		spTargetLocationSearch = new CombatTargetLocationSearch(spattacker.pPointer, sptarget.pPointer, fDistance);
		spTargetLocationSearchResult = new CombatTargetLocationSearchResult(spTargetLocationSearch);
		NiPointer<CombatFlankingSearchData> spSearchData = new CombatFlankingSearchData(fFlankDistance, fDistance);
		CombatPathDestinationActor destination(sptarget.pPointer, fDistance);
		CombatPathingGoalPolicyFlank goalPolicy(spSearchData, spTargetLocationSearch);
		CombatPathingSearchPolicyFlank searchPolicy(spSearchData, spTargetLocationSearch);
		spPath = CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank, CombatPathDestinationActor>(spattacker.pPointer, goalPolicy, searchPolicy, destination, 0xd0004);
		spPath->AddPathController(new CombatApproachTargetPathController(CombatBehaviorController_pCurrentThread->pController->pCombatController->hTarget, fDistance, fCombatFlankingStalkRange_uValue_str));
		spPath->AddAvoidNode(CombatPathUtilities::CreateActorAvoidNode(*sptarget.pPointer, real_ff7fffff));
		spPath->Start();
		spAimController = new CombatDisableAimController(CombatBehaviorController_pCurrentThread->pController->pCombatController, static_cast<CombatAimController::PRIORITY>(5), 0xc0000000);
		spAimController->SetUpdateTimer(AITimer_fTimer, fCombatFlankingDisableAttackTime_uValue_str);
		spAimController->CheckUpdate();
	}
	else
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}

#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include <intrin.h>
#include "shared/TESObjectWEAP.h"
#include "shared/HandleManager.h"
#include "shared/CombatBehaviorStackFrame.h"

class CombatController;
class CombatCoverLocation;
class CombatAimController;
class CombatPath;

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle
extern float AITimer_fTimer;
extern float fCombatCoverWaitLookOffsetDistance_uValue_str;
extern const float CombatPath_DEFAULT_RADIUS;
extern const float real_ff7fffff;
extern float fCombatCoverWaitReloadTimeThreshold_uValue_str;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& aHandle, NiPointer<T>& aSmartPointerOut);
};

template <class T>
class CombatHandlePtrProxy
{
public:
	T* pPointer;
	BSPointerHandle<T, BSUntypedPointerHandle<21,5> > hHandle;
	CombatHandlePtrProxy(T* apPointer, const BSUntypedPointerHandle<21, 5>& ahHandle) : pPointer(apPointer) { hHandle.iBits = ahHandle.iBits; }
};

template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& aProxy)
	{
		if (aProxy.hHandle.iBits)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aProxy.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = aProxy.pPointer;
	}
	operator T*() const { return pPointer; }
	T* operator->() const { return pPointer; }

	NiPointer<T> spPointer;
	T* pPointer;
};

class CombatController
{
public:
	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > h(GetAttackerHandle());
		Actor* pCachedAttacker = GetCachedAttacker();
		return CombatHandlePtrProxy<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : static_cast<const BSUntypedPointerHandle<21, 5>&>(h));
	}

	// Q4: hAttacker at 0x68, spCachedAttacker at 0x178
	const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& GetAttackerHandle() const { return *reinterpret_cast<const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >*>(this + 0x68); }
	Actor* GetCachedAttacker() const { return *reinterpret_cast<Actor* const*>(reinterpret_cast<const char*>(this) + 0x178); }
};


struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unknown008;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unknown014;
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

struct CombatBehaviorTree
{
	// Q4: pController at 0x68
	CombatController* GetController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const char*>(this) + 0x68); }
};

class CombatBehaviorThread
{
public:
	void Ascend();
	// Q4: ContextPtr at 0x128, pTree at 0x158
	CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return *reinterpret_cast<const CombatBehaviorStack::ObjectPtr*>(reinterpret_cast<const char*>(this) + 0x128); }
	CombatBehaviorTree* GetTree() const { return *reinterpret_cast<CombatBehaviorTree* const*>(reinterpret_cast<const char*>(this) + 0x158); }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatCoverLocation
{
public:
	bool QHasAttackLocation() const;   // CombatCoverLocation::QHasAttackLocation
	// Q4: the facing direction at 0x40, the cover point at 0x80, the attack point at 0x8c, the flags at 0xac
	bool QFlag(uint32_t n) const { return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0xac) >> n) & 1; }
	const NiPoint3& GetDirection() const { return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 0x40); }
	const NiPoint3& GetLocation() const { return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 0x80); }
	const NiPoint3& GetAttackLocation() const { return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 0x8c); }
};

class CombatBehaviorContextCover
{
public:
	void StopAttackFromCover();
	float CalcCoverWaitTime() const;

	CombatCoverLocation* pCoverLocation;
	uint64_t spSuppressiveFireBehavior_m_pObject;
	AITimer UpdateTimer;
};

class CombatAimController : public NiRefObject
{
public:
	enum PRIORITY
	{
	};

	CombatAimController(CombatController* pCombatController, PRIORITY ePriority);
	void SetAim(const NiPoint3& aAimLocation);

	// the rest of the 0x40-byte object (its fields are not used here)
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
};

// The game calls its kept copy of this assignment.
template<> NiPointer<CombatAimController>& NiPointer<CombatAimController>::operator=(CombatAimController* apObject);

class CombatPath : public NiRefObject
{
public:
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void Update();
	virtual void Queue();
	virtual void Start();
};

NiPointer<CombatPath>& NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath>& arPointer, CombatPath* apObject);   // NiPointer<CombatPath>::operator= (shared copy)

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT(T aFlags) { m_flags[0] = aFlags; }

	T m_flags[1];   // one flag word
};

class CombatPathUtilities
{
public:
	static CombatPath* CreatePath(Actor* pActor, const NiPoint3& aLocation, float fRadius, CombatFlagsT<__int64> aFlags);
};

class CombatAIFormulas
{
public:
	static float CalcTimeUntilReload(Actor* pActor);
};

struct ActionInput
{
	struct Data
	{
		Data() { fData = 0.0f; }
		float fData;
	};
};

class CombatAnimation
{
public:
	enum ANIM
	{
	};

	static bool Execute(Actor* pActor, ANIM eAnim, ActionInput::Data aData);
};

struct EquippedWeaponLambda
{
	CombatHandlePtr<Actor>* spattacker;
	int operator()(TESObjectWEAP* pWeapon) const;
};

static_assert(sizeof(TESObjectREFR) == 0x110, "refr");

// IMovementState's shared declaration leaves the looking-height slot unresolved.
struct MovementStateVTable
{
    void (*unresolved[16])();
    float (*DoGetLookingHeight)(const ActorState*);
};

struct ActorMovementView : TESObjectREFR, MagicTarget
{
    const MovementStateVTable* movementTable;
};

// AIProcess lacks the equipped weapon traversal in its shared declaration.
extern "C" int AIProcess_ForEachEquippedWeapon_lambda_64589acd_(const AIProcess*, const EquippedWeaponLambda&);

// src: PC_PDB_2019 0x1411c19a0
class CombatBehaviorWaitBehindCover
{
public:
	void Enter();

	uint64_t unk00;   // the CombatBehaviorContextAction<CombatBehaviorContextCover> base
	NiPointer<CombatAimController> spAimController;
	NiPointer<CombatPath> spPath;
	AITimer WaitTimer;
};

void CombatBehaviorWaitBehindCover::Enter()
{
	CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->GetTree()->GetController()->GetAttacker());
	CombatBehaviorContextCover* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextCover>();   // Q14: the current cover context
	if (pContext->pCoverLocation->QFlag(10) || !(AITimer_fTimer - pContext->UpdateTimer.fStartTime > 0.0f))
	{
		if (spattacker->nGunState != 4)
			CombatBehaviorController_pCurrentThread->Ascend();
	}
	else
	{
		// L0898: bind the controller slot at branch entry.
		NiPointer<CombatAimController>& aimController = spAimController;
		EquippedWeaponLambda aLambda;
		// L0403: initialize the capture through a separate pointer before reading the process.
		EquippedWeaponLambda* capture = &aLambda;
		NiPoint3 aimLocation;
		pContext->StopAttackFromCover();
		// Q14: Keep the attacker alive and read its stance before checking the attack location.
		Actor* pAttacker = spattacker;
		// Q14: keep the movement receiver separate from the actor used for the table lookup.
		Actor* __restrict movementActor = pAttacker;
		if (pAttacker->nStance < 2 || pAttacker->nStance > 5)
		{
			CombatCoverLocation* pCoverLocation = pContext->pCoverLocation;
			if (pCoverLocation->QHasAttackLocation())
			{
				aimLocation = pCoverLocation->GetAttackLocation();
				aimLocation.z += reinterpret_cast<const ActorMovementView*>(pAttacker)->movementTable->DoGetLookingHeight(
					&(*movementActor));
				aimLocation -= pContext->pCoverLocation->GetDirection() * fCombatCoverWaitLookOffsetDistance_uValue_str;
				aimController = new CombatAimController(CombatBehaviorController_pCurrentThread->GetTree()->GetController(), (CombatAimController::PRIORITY)3);
				aimController->SetAim(aimLocation);
				NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(spPath, CombatPathUtilities::CreatePath(spattacker, pContext->pCoverLocation->GetLocation(), CombatPath_DEFAULT_RADIUS, CombatFlagsT<__int64>(2)));
				spPath->Start();
				// Refresh the cached actor only on the path that started movement.
				pAttacker = spattacker;
			}
		}
		if (WaitTimer.fTargetTime <= real_ff7fffff)
		{
			float fWaitTime = pContext->CalcCoverWaitTime();
			WaitTimer.fStartTime = AITimer_fTimer;
			WaitTimer.fTargetTime = fWaitTime;
			pAttacker = spattacker;
		}
		if (pAttacker->nGunState != 4)
		{
			capture->spattacker = &spattacker;
			if (AIProcess_ForEachEquippedWeapon_lambda_64589acd_(pAttacker->pCurrentProcess, aLambda) == 0)
			{
				if (!(CombatAIFormulas::CalcTimeUntilReload(spattacker) >= fCombatCoverWaitReloadTimeThreshold_uValue_str))
					CombatAnimation::Execute(spattacker, (CombatAnimation::ANIM)26, ActionInput::Data());
			}
		}
	}
}

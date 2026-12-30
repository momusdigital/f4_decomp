// Functions of game/ai/combat/CombatBehaviorMisc in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include "AITimeStamp.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatInventory.h"
#include "shared/CombatPathingGoalPolicyStandard.h"
#include "shared/RefObj.h"
#include "shared/OwnedObject.h"
#include "shared/Handler.h"
#include "shared/OpGreaterThan.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/BSPathingSolution.h"
#include "shared/CombatPathingGoalPolicyFindValidLocation.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "shared/CombatBehaviorAction.h"
#include "ActorState.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "shared/CombatState.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorMagicCaster.h"
#include "types/ActionInput.h"
#include "types/CombatPathingGoalPolicyReturnToCombatArea.h"

// @f4 0x14116d0c0  game/ai/combat/CombatBehaviorMisc.cpp:126
namespace ns_CombatBehaviorFaceAngle_ctor {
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
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void vf05();
	virtual void vf06();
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
	virtual void vf32();
	virtual void vf33();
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
	virtual void vf4c();
	virtual void vf4d();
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
	virtual void vf70();
	virtual void vf71();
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
	virtual void vf8b();
	virtual void vf8c();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void vfa1();
	virtual void vfa2();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void vfb3();
	virtual void vfb4();
	virtual void vfb5();
	virtual void vfb6();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual void IsDead();
	virtual void ProcessInWater();
	virtual void ApplyCurrent();
	virtual void GetDecalGroup();
	virtual void InitDefaultWornImpl();
	virtual void HasKeywordHelper();
	virtual void PlayPickUpSound();
	virtual float GetHeading();   // slot 199 (+0x638)
	uint8_t pad08[0x18];
};

class Actor : public TESForm, public BSHandleRefObject
{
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
	CombatController* GetCombatController() const { return pTree->pController; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class ActionInput
{
public:
	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) { kEquipIndex = akEquipIndex; }
	};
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

class CombatAimController
{
public:
	enum PRIORITY { PRIORITY_2 = 2 };
	void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
	void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
	CombatAimController(CombatController* apController, PRIORITY aePriority);
	virtual ~CombatAimController();
	virtual void DeleteThis();
	void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
	void DecRef() { if (!_InterlockedDecrement((long*)&uiRefCount)) DeleteThis(); }
	uint32_t uiRefCount;
	uint8_t pad0c[0x40 - 0xc];
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer& operator=(T* apPtr)
	{
		T* pOld = pPtr;
		if (pOld != apPtr)
		{
			if (apPtr)
				apPtr->IncRef();
			pPtr = apPtr;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}
	T* pPtr;
};

class CombatBehaviorFaceAngle
{
public:
	CombatBehaviorFaceAngle(float afAngle, bool abRelative);

	BSTSmartPointer<CombatAimController> spAimController;
	float fAngle;
};

// src: PC_PDB_2019 0x14116d0c0
CombatBehaviorFaceAngle::CombatBehaviorFaceAngle(float afAngle, bool abRelative)
{
	spAimController = new CombatAimController(CombatBehaviorController_pCurrentThread->GetCombatController(), CombatAimController::PRIORITY_2);
	fAngle = afAngle;
	if (abRelative)
	{
		ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
		fAngle += spattacker.pPointer->GetHeading();
	}
}
}   // namespace ns_CombatBehaviorFaceAngle_ctor

// @f4 0x14116d800  game/ai/combat/CombatBehaviorMisc.cpp:297
namespace ns_CombatBehaviorCheckUnreachableTarget_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; CombatPtr_ctor_CombatBehaviorThread builds it.
struct OffsetHandle
{
	OffsetHandle* CombatPtr_ctor_CombatBehaviorThread(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* CombatEventSource_Unregister(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatAreaChangedEvent_uiEventID;
extern int CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

// The scatter table's destructor, called by address.
void BSTScatterTableBase_dtor_Actor_AITimeStamp(void* a_table);


struct UnreachableTargetAddedSink
{
	~UnreachableTargetAddedSink();
};

struct AreaChangedSink
{
	~AreaChangedSink();
};

struct UnreachableTargetMap
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
	void* m_unk28;  // 28

	~UnreachableTargetMap() { BSTScatterTableBase_dtor_Actor_AITimeStamp(&m_unk08); }
};

struct CombatBehaviorCheckUnreachableTarget : CombatBehaviorAction, UnreachableTargetAddedSink, AreaChangedSink
{
	UnreachableTargetMap   m_map;      // 08
	NiPointer<NiRefObject> m_path;     // 38
	void*                  m_timer;    // 40
	int                    m_target;   // 48

	~CombatBehaviorCheckUnreachableTarget();
};

CombatBehaviorCheckUnreachableTarget::~CombatBehaviorCheckUnreachableTarget()
{
	m_path.Release();
}

AreaChangedSink::~AreaChangedSink()
{
	ThreadHeap* heap = CombatBehaviorController_pCurrentThread;
	CombatBehaviorCheckUnreachableTarget* owner = static_cast<CombatBehaviorCheckUnreachableTarget*>(this);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	queue->CombatEventSource_Unregister(CombatEventT_CombatAreaChangedEvent_uiEventID, *handle.CombatPtr_ctor_CombatBehaviorThread(heap, owner));
}

UnreachableTargetAddedSink::~UnreachableTargetAddedSink()
{
	ThreadHeap* heap = CombatBehaviorController_pCurrentThread;
	CombatBehaviorCheckUnreachableTarget* owner = static_cast<CombatBehaviorCheckUnreachableTarget*>(this);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	queue->CombatEventSource_Unregister(CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID, *handle.CombatPtr_ctor_CombatBehaviorThread(heap, owner));
}
}   // namespace ns_CombatBehaviorCheckUnreachableTarget_dtor

// @f4 0x14116e420  game/ai/combat/CombatBehaviorMisc.cpp:432
namespace ns_CombatBehaviorCheckUnreachableTarget_SaveGame {
class CombatObjectSaveLoadManager;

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
    Handle m_handle;
};


// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);    // src: PC_PDB_2019 0x140023740
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    void SaveVariableSizedValue(unsigned int auiValue);             // src: PC_PDB_2019 0x140d09c70
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);  // src: PC_PDB_2019 0x140d09aa0
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: its BGSSaveGameBuffer base is at 0; its own members are not needed here)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apBuffer) const;   // src: PC_PDB_2019 0x140e8f060

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
};

// src: PC_PDB_2019 (CombatPath, a CombatObject)
class CombatPath : public CombatObject
{
};

// src: PC_PDB_2019 (CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static void Save(SaveBuffer* apBuffer, T* apObject);    // src: PC_PDB_2019 0x14108bbf0
};

// src: PC_PDB_2019 (a lambda of Game/AI/Combat/CombatBehaviorMisc.cpp handed to ForEachImpl)
// src: reasoned name (the closure type; it holds the save buffer it captured by reference)
struct UnreachableTargetSaveLambda
{
    BGSSaveFormBuffer*& rpBuffer;
};

// src: PC_PDB_2019 (BSTScatterTableBase<...BSPointerHandle<Actor>,AITimeStamp...>, at 08 in the hash map)
// src: modding-community layout (the BSTScatterTable members)
class UnreachableTargetTable
{
public:
    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    void* pEntries;             // 20
};

// src: PC_PDB_2019 0x141171fb0 (BSTScatterTableBase<...>::ForEachImpl<lambda>, calls the functor for every entry)
void BSTScatterTableBase_ForEachImpl_AITimeStamp(const UnreachableTargetTable* apTable, UnreachableTargetSaveLambda& arFunctor);

// src: PC_PDB_2019 (BSTHashMap<BSPointerHandle<Actor>,AITimeStamp,BSTDefaultScatterTable>; 0x30 bytes)
// src: modding-community layout (eight bytes ahead of the scatter table)
class UnreachableTargetHashMap
{
public:
    void* pHashPolicyPad;           // 00
    UnreachableTargetTable Table;   // 08
};

// src: PC_PDB_2019 (CombatBehaviorAction, the base at 0; it carries the virtual table)
class CombatBehaviorAction
{
public:
    virtual ~CombatBehaviorAction();
};

// src: PC_PDB_2019 (CombatBehaviorCheckUnreachableTarget; 0x50 bytes; its event sink bases are empty)
class CombatBehaviorCheckUnreachableTarget : public CombatBehaviorAction
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    UnreachableTargetHashMap UnreachableTargetMap;  // 08
    NiPointer<CombatPath> spPath;                   // 38
    AITimer WaitTimer;                              // 40
    BSPointerHandle<Actor> hCurrentTarget;          // 48
};

// src: PC_PDB_2019 0x14116e420
void CombatBehaviorCheckUnreachableTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    // Save the number of unreachable targets, then each target with its time stamp.
    // Q14: the table is reached through a local pointer for both the count and the walk; written as
    // UnreachableTargetMap.Table in both places, this lands in another saved register and the table address is
    // set up before the functor address.
    const UnreachableTargetTable* pTable = &UnreachableTargetMap.Table;
    apSaveGameBuffer->SaveVariableSizedValue(pTable->uiCapacity - pTable->uiFree);
    UnreachableTargetSaveLambda save = {apSaveGameBuffer};
    BSTScatterTableBase_ForEachImpl_AITimeStamp(pTable, save);

    // Save the wait timer and the combat path.
    WaitTimer.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(
        apSaveGameBuffer, spPath);

    // Save the current target as the form ID of the actor its handle refers to.
    // Q14: the handle is copied first and the buffer pointer is kept in a local before the lookup; using the buffer
    // parameter at the call reloads it after the lookup, and copying the buffer before the handle takes a third
    // saved register.
    BSPointerHandle<Actor> hTarget = hCurrentTarget;
    NiPointer<Actor> spLookup;
    BGSSaveFormBuffer* pBuffer = apSaveGameBuffer;
    // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder handed straight
    // to the lookup is read back from the stack before the release.
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, spLookup);
    BSScopedHandleRef<Actor> spref(spLookup);
    pBuffer->SaveFormID(spref, 0);
}
}   // namespace ns_CombatBehaviorCheckUnreachableTarget_SaveGame

// @f4 0x14116eb40  game/ai/combat/CombatBehaviorMisc.cpp:664
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorReturnToCombatArea_Enter {
#define NIPOINT3COPY_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x14116eb40
// CombatBehaviorReturnToCombatArea::Enter (Game/AI/Combat/CombatBehaviorMisc.cpp)

class HandleManager;
class TESWorldSpace;
class BSNavmesh;

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle21_5> ActorHandle;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern const BSUntypedPointerHandle21_5 BSUntypedPointerHandle_21_5_hNull;   // BSUntypedPointerHandle<21,5>::hNull

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle21_5>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & ((1u << 21) - 1);
			const uint32_t uiAge = uiBits & (((1u << 5) - 1) << 21);
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if ((rEntry.hBits.iBits & (1u << 26)) == 0
				|| (rEntry.hBits.iBits & (((1u << 5) - 1) << 21)) != uiAge
				|| (arSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
			{
				arSmartPointerOut = 0;
			}
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T, BSUntypedPointerHandle21_5> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle21_5& ahHandle) : pPointer(apPointer)
	{
		hHandle.iBits = ahHandle.iBits;
	}
};

template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle.iBits != 0)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
		{
			pPointer = ar.pPointer;
		}
	}
	operator T*() const { return pPointer; }
};

class BGSWorldLocation
{
public:
	NiPoint3 Point;
	TESWorldSpace* pSpace;
};

class CombatObject : public NiRefObject
{
public:
	unsigned int DecRef() { return _InterlockedDecrement((long*)&m_uiRefCount); }
	void CallDeleteThis() { DeleteThis(); }
	virtual int GetObjectType() const;
	virtual void SaveGame(void*) const;
	virtual void LoadGame(void*);
	virtual void Update();
	virtual void Queue();
};

class CombatArea : public CombatObject
{
public:
	virtual void Unk38();
	virtual void CheckStraightLine();
	virtual BGSWorldLocation GetWorldLocation() const;   // slot 9
};

extern float AITimer_fTimer;   // the AI timer clock
extern float fCombatReturnToCombatAreaRetryTime_uValue_str;   // path retry interval
extern float CombatPath_DEFAULT_RADIUS;   // default goal radius

inline void StartAITimer(AITimer& arTimer, float afDuration)
{
	arTimer.fStartTime = AITimer_fTimer;
	arTimer.fTargetTime = afDuration;
}

class CombatPath : public CombatObject
{
public:
	virtual void Start();   // slot 7

	AITimer& QRetryTimer() { return RetryTimer; }

	uint64_t unk10;
	uint64_t unk18;
	AITimer RetryTimer;     // 0x20
};

class CombatController
{
public:
	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
	uint64_t unk40, unk48, unk50, unk58, unk60;
	ActorHandle hAttacker;            // 0x68
	uint32_t hTarget_iBits;
	uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8;
	uint64_t unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0;
	NiPointer<CombatArea> spCombatArea; // 0xf8
	uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
	uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
	Actor* pCachedAttacker;           // 0x178

	const ActorHandle& QAttackerHandle() const { return hAttacker; }
	const NiPointer<CombatArea>& QCombatArea() const { return spCombatArea; }
	Actor* QCachedAttacker() const { return pCachedAttacker; }

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		ActorHandle h(QAttackerHandle());
		Actor* pAttacker = QCachedAttacker();
		return ActorPtrOrHandle<Actor>(pAttacker, pAttacker ? BSUntypedPointerHandle_21_5_hNull : h);
	}
};

struct CombatBehaviorController
{
	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
	uint64_t unk40, unk48, unk50, unk58, unk60;
	CombatController* pCombatController;   // 0x68

	CombatController* QCombatController() const { return pCombatController; }
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	CombatBehaviorController* QController() const { return pController; }

	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
	uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
	uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
	uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
	uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
	uint64_t unk140, unk148, unk150;
	CombatBehaviorController* pController;   // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation
{
public:
	~BSPathingLocation();
	bool ResolveNavMeshInfo();
	NiPoint3 Location;                // 00
	const BSNavmeshInfo* pNavMesh;             // 10 BSNavmeshInfo
	const void* pNavMeshes;           // 18
	BSPathingCell* pCell;                      // 20 BSTSmartPointer<BSPathingCell>
	uint16_t usTriangle;              // 28
	uint8_t uiFlags;                  // 2a
	uint8_t uiClientData;             // 2b
};

class Pathing
{
public:
	BSPathingLocation MakePathingLocation(const Actor* apActor);
	BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
	bool CheckLocationsConnected(BSPathingLocation& arStart, BSPathingLocation& arEnd) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

template <class T>
struct FlagHolder
{
	FlagHolder& operator=(T a) { Value = a; return *this; }
	T Value;
};

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT(T aFlags) { Flags = aFlags; }
	FlagHolder<T> Flags;
};

struct BSFastNavmeshTriHandle
{
	BSFastNavmeshTriHandle() {}
	BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& a) : pNavmesh(a.pNavmesh), usTriangle(a.usTriangle) {}
	BSNavmesh* pNavmesh;
	uint16_t usTriangle;
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
	BSFastNavmeshTriLocation() {}
	NiPoint3 Location;
};

class CombatPathingRequest;

class CombatPathingGoalPolicy
{
public:
	CombatPathingGoalPolicy() {}
	CombatPathingGoalPolicy(const CombatPathingGoalPolicy&) : pRequest(0) {}
	CombatPathingRequest* pRequest;
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy
{
public:
	BSFastNavmeshTriLocation kGoal;
};

template <class T>
struct AreaPtrPolicy
{
	static T* Acquire(T* apPtr) { if (apPtr) apPtr->IncRefCount(); return apPtr; }
	static void Release(T*& apPtr) { if (apPtr && apPtr->DecRef() == 0) apPtr->CallDeleteThis(); }
};

template <class T>
class AreaPtr
{
public:
	AreaPtr(T* apPtr = 0) : pPtr(apPtr) { if (apPtr) apPtr->IncRefCount(); }
	AreaPtr(const AreaPtr& ar) { pPtr = AreaPtrPolicy<T>::Acquire(ar.pPtr); }
	~AreaPtr() { AreaPtrPolicy<T>::Release(pPtr); }
	T* pPtr;
};

class CombatPathingGoalPolicyReturnToCombatArea : public CombatPathingGoalPolicyLocation
{
public:
	CombatPathingGoalPolicyReturnToCombatArea(CombatArea* apCombatArea) : spCombatArea(apCombatArea) {}
	CombatPathingGoalPolicyReturnToCombatArea(const CombatPathingGoalPolicyReturnToCombatArea& a)
		: CombatPathingGoalPolicyLocation(a), spCombatArea(a.spCombatArea)
	{
		GoalLocation.x = a.GoalLocation.x;
		GoalLocation.y = a.GoalLocation.y;
		GoalLocation.z = a.GoalLocation.z;
	}
	AreaPtr<CombatArea> spCombatArea;
	NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicy
{
public:
	CombatPathingSearchPolicy() : pRequest(0) {}
	CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
	CombatPathingSearchPolicyStandard() : pRequest(0)
	{
		bBackwardSearch = false;
		bLargeActor = false;
		bCanWalk = true;
		bCanSwim = false;
		bCanFloat = false;
	}
	CombatPathingRequest* pRequest;
	bool bBackwardSearch;
	bool bLargeActor;
	bool bCanWalk;
	bool bCanSwim;
	bool bCanFloat;
};

class CombatPathingRequest
{
public:
	virtual void DeleteThis(unsigned int auiFlags);
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }
	uint32_t uiRefCount;
};

template <>
struct BSTSmartPointerIntrusiveRefCount<CombatPathingRequest>
{
	static void Release(CombatPathingRequest*& apPtr)
	{
		if (apPtr && apPtr->DecRef() == 0)
			apPtr->DeleteThis(1);
	}
};

template <>
class BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount<CombatPathingRequest>::Release(pPtr); }
	CombatPathingRequest* pPtr;
};

class CombatPathRequest
{
public:
	void CreateRequest(Actor* apActor) const;
	BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest, public G, public S
{
public:
	CombatPathRequestGeneric(const G& arGoal, const S& arSearch) : G(arGoal), S(arSearch) {}
};

class CombatPathDestinationLocation
{
public:
	CombatPathDestinationLocation(const BGSWorldLocation& arLocation, float afRadius) : fRadius(afRadius)
	{
		Destination = arLocation;
	}
	BGSWorldLocation Destination;
	float fRadius;
};

class CombatPathUtilities
{
public:
	template <class R, class D>
	static CombatPath* CreatePath(Actor* apActor, R aRequest, const D& arDestination, CombatFlagsT<__int64> aFlags)
	{
		return CreateCombatPath<R, D>(apActor, aRequest, arDestination, aFlags);
	}
	static CombatPath* CreatePath(Actor* apActor, const BGSWorldLocation& arLocation, float afDistance, CombatFlagsT<__int64> aFlags);
protected:
	// @f4-second-body 0x1411713b0
	// Template instantiated in CombatBehaviorMisc.obj; visible in this translation unit so the compiler
	// knows arDestination does not escape while arRequest is passed to request creation.
	template <class R, class D>
	static CombatPath* CreateCombatPath(Actor* apActor, const R& arRequest, const D& arDestination, CombatFlagsT<__int64> aFlags)
	{
		arRequest.CreateRequest(apActor);
		BGSWorldLocation loc = arDestination.Destination;
		CombatPath* pPath = CreatePath(apActor, loc, arDestination.fRadius, aFlags);
		for (int i = 0; i < 4; ++i)
		{
			if (pPath)
			{
				pPath->Update();
				pPath->Queue();
				if (arRequest.spRequest.pPtr)
					pPath->Start();
				if (arDestination.fRadius > 0.0f)
					pPath->Update();
				if (aFlags.Flags.Value & (1LL << i))
					pPath->Queue();
				pPath->Start();
			}
		}
		return pPath;
	}
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> ReturnToCombatAreaRequest;

bool TESObjectREFR_IsCellAttached(TESObjectREFR* apRef);   // TESObjectREFR::IsCellAttached

class CombatBehaviorReturnToCombatArea
{
public:
	void Enter();

	NiPointer<CombatPath> spPath;
	NiPointer<CombatArea> spCombatArea;
};

static_assert(sizeof(CombatBehaviorReturnToCombatArea) == 16, "behavior size");
static_assert(offsetof(CombatBehaviorReturnToCombatArea, spCombatArea) == 8, "area");
static_assert(sizeof(BSHandleEntry) == 16, "entry stride");
static_assert(offsetof(CombatPath, RetryTimer) == 0x20, "retry timer offset");
static_assert(offsetof(CombatController, hAttacker) == 0x68, "attacker handle offset");
static_assert(offsetof(CombatController, spCombatArea) == 0xf8, "combat area offset");
static_assert(offsetof(CombatController, pCachedAttacker) == 0x178, "cached attacker offset");
static_assert(offsetof(CombatBehaviorController, pCombatController) == 0x68, "combat controller offset");
static_assert(offsetof(CombatBehaviorThread, pController) == 0x158, "controller offset");

// src: PC_PDB_2019 0x14116eb40
void CombatBehaviorReturnToCombatArea::Enter()
{
	spCombatArea = CombatBehaviorController_pCurrentThread->QController()->QCombatController()->QCombatArea();
	if (spCombatArea)
	{
		ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->QController()->QCombatController()->GetAttacker());
		BSPathingLocation attackerPathingLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(spattacker.pPointer);
		Pathing* pPathing = BSTSingletonSDMBase_pinstanceS_Pathing;
		BSPathingLocation combatAreaPathingLocation = pPathing->MakePathingLocation(spCombatArea->GetWorldLocation());
		spPath = (TESObjectREFR_IsCellAttached(spattacker.pPointer)
				&& (!attackerPathingLocation.ResolveNavMeshInfo() || !combatAreaPathingLocation.ResolveNavMeshInfo()
					|| BSTSingletonSDMBase_pinstanceS_Pathing->CheckLocationsConnected(attackerPathingLocation, combatAreaPathingLocation)))
			? CombatPathUtilities::CreatePath(spattacker.pPointer,
				ReturnToCombatAreaRequest(CombatPathingGoalPolicyReturnToCombatArea(spCombatArea), CombatPathingSearchPolicyStandard()),
				CombatPathDestinationLocation(spCombatArea->GetWorldLocation(), CombatPath_DEFAULT_RADIUS), CombatFlagsT<__int64>(5))
			: CombatPathUtilities::CreatePath(spattacker.pPointer, spCombatArea->GetWorldLocation(), CombatPath_DEFAULT_RADIUS, CombatFlagsT<__int64>(5));
		StartAITimer(spPath->QRetryTimer(), fCombatReturnToCombatAreaRetryTime_uValue_str);
		spPath->Start();
	}
	if (!spPath)
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace ns_CombatBehaviorReturnToCombatArea_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14116f0f0  game/ai/combat/CombatBehaviorMisc.cpp:828
namespace ns_CombatBehaviorFindValidLocation_Enter {
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  bool FightsInWater() const throw();
  unsigned char GetTraversalFlags() const throw();
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  T *operator->() const throw() { return m_pObject; }
  T *m_pObject;
};

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
  Actor *operator->() const { return actor; }
};

class CombatController {
public:
  char state[0x68];
  ActorHandle hAttacker;
  char updateState[0x178 - 0x6c];
  Actor *spCachedAttacker;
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
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class NiPoint3 {
public:
  NiPoint3(const NiPoint3 &aRhs) : x(aRhs.x), y(aRhs.y), z(aRhs.z) {}
  float x, y, z;
};
extern const NiPoint3 NiPoint3_ZERO;

template <class T> class CombatFlagsT {
public:
  CombatFlagsT(T aFlags) : Flags(aFlags) {}
  T Flags;
};

struct CombatPathParameters {
  char state[0xdc];
  unsigned char ucFlags;
};
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start() throw();
  virtual void vf7();
  virtual void vf8();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void vf12();
  virtual void vf13();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual CombatPathParameters *GetParameters() throw();
};

class CombatPathingRequest {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  long refs;
};
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  static void Release(T *const &value) {
    unsigned int uiCount = _InterlockedDecrement(&value->refs);
    if (!uiCount)
      value->DeleteThis(1);
  }
  ~BSTSmartPointer() {
    if (ptr)
      Release(ptr);
  }
  T *ptr;
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicyFindValidLocation {
public:
  CombatPathingGoalPolicyFindValidLocation(unsigned char aucTraversalFlags)
      : pSearch(0), Location(NiPoint3_ZERO), ucTraversalFlags(aucTraversalFlags) {}
  CombatNavmeshSearch* pSearch;
  NiPoint3 Location;
  unsigned char ucTraversalFlags;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatPathingSearchPolicyStandard()
      : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
  CombatNavmeshSearch* pState;
  CombatPathingRequest* pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};
template <class Goal, class Search> class CombatPathRequestGeneric {
public:
  template <class Arg>
  CombatPathRequestGeneric(Arg aArg, const Search &aSearch) : GoalData(aArg), SearchData(aSearch) {}
  BSTSmartPointer<CombatPathingRequest> spRequest;
  Goal GoalData;
  Search SearchData;
};
class CombatPathDestinationNone {};

class CombatPathUtilities {
  friend class CombatBehaviorFindValidLocation;

protected:
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
};

class CombatBehaviorFindValidLocation : public CombatBehaviorAction {
public:
  NiPointer<CombatPath> spPath;
  void Enter();
};

// src: PC_PDB_2019 0x14116f0f0
void CombatBehaviorFindValidLocation::Enter() {
  CombatController *pController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  Actor *pAttacker = spattacker.actor;
  unsigned char ucMask = ~(pAttacker->FightsInWater() ? 0 : 2);
  unsigned char ucTraversalFlags = pAttacker->GetTraversalFlags() & ucMask;
  typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard> Request;
  CombatPathDestinationNone destination;
  CombatPath *pPath = CombatPathUtilities::CreateCombatPath(pAttacker, Request(ucTraversalFlags, CombatPathingSearchPolicyStandard()),
                                                            destination, CombatFlagsT<__int64>(0x405));
  spPath = pPath;
  spPath->GetParameters()->ucFlags |= 2;
  spPath->GetParameters()->ucFlags &= ~0x10;
  spPath->Start();
}
}   // namespace ns_CombatBehaviorFindValidLocation_Enter

// @f4 0x14116f3b0  game/ai/combat/CombatBehaviorMisc.cpp:878
namespace ns_CombatBehaviorFindValidLocationLargeActor_Enter {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    long uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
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

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;  // the all-zero point

class Actor;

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
                || (static_cast<unsigned int>(arspObject->uiRefCount) >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// Actor bases from the 2019 symbols; only the members this function needs are named.
class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class T> class BSTEventSink { public: virtual ~BSTEventSink(); };

template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

// Layout not modelled (48 bytes).
struct OBJ_REFR
{
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
};
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;         // +0xB8
    OBJ_REFR data;                      // +0xC0
    LOADED_REF_DATA* pLoadedData;       // +0xF0
    BGSInventoryList* pInventoryList;   // +0xF8
    uint64_t uiUnknown100;              // meaning unknown
    unsigned short usRefScale;          // +0x108
    unsigned char eModelState;          // +0x10A
    bool bPredestroyed;                 // +0x10B
    uint32_t uiUnknown10C;              // meaning unknown
};

class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class TESPackage;
class CombatController;
class TESFaction;
class MagicItem;
class CastPowerItem;
class TESRace;
class Perks;
template <class T, class Owner> struct NiTFlags
{
    T flags;   // name is a guess
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool UsesLargeActorPathing() const;
    bool IsAnimationDriven() const;
    bool FightsInWater() const;
    unsigned char GetTraversalFlags() const;
    void DisableCollision() const;

    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    float fUpdateTargetTimer;                 // +0x2D4
    NiPoint3 EditorLocCoord;                  // +0x2D8
    NiPoint3 EditorLocRot;                    // +0x2E4
    TESForm* pEditorLocForm;                  // +0x2F0
    BGSLocation* pEditorLocation;             // +0x2F8
    AIProcess* pCurrentProcess;               // +0x300
    ActorMover* pActorMover;                  // +0x308
    BGSKeyword* pSpeakingAnimArchType;        // +0x310
    uint64_t uiUnknown318;                    // meaning unknown
    TESPackage* pInitialPackage;              // +0x320
    CombatController* pCombatController;      // +0x328
    TESFaction* pVendorFaction;               // +0x330
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360,
        uiUnknown368;                         // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;      // +0x370
    uint32_t uiUnknown378;                    // meaning unknown
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;   // +0x37C
    BSPointerHandle<Actor> hCurrentCombatTarget;          // +0x380
    BSPointerHandle<Actor> hMyKiller;                     // +0x384
    float fCheckMyDeadBodyTimer;              // +0x388
    float fVoiceTimer;                        // +0x38C
    float fVoiceLengthTotal;                  // +0x390
    float fUnderWaterTimer;                   // +0x394
    int iThiefCrimeStamp;                     // +0x398
    int iActionValue;                         // +0x39C
    float fTimeronAction;                     // +0x3A0
    AITimeStamp fCalculateVendorFactionTimer; // +0x3A4
    unsigned int iIntimidateBribeDayStamp;    // +0x3A8
    float fEquippedWeight;                    // +0x3AC
    uint64_t uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;   // meaning unknown
    ActorMagicCaster* pMagicCastersA[4];      // +0x3C8
    MagicItem* pSelectedSpell[4];             // +0x3E8
    CastPowerItem* pCastPowerItems;           // +0x408
    TESForm* pSelectedPower;                  // +0x410
    TESRace* pRace;                           // +0x418
    Perks* pPerks;                            // +0x420
    uint64_t uiUnknown428, uiUnknown430;      // meaning unknown
    uint32_t uiUnknown438;                    // meaning unknown
    unsigned int uiFlags;                     // +0x43C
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
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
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

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the thread's current behavior tree data

class CombatObject : public NiRefObject {};

class BSPathingCell;


class BSPathingStart : public BSPathingLocation
{
public:
    unsigned int uiUnknown30;  // meaning unknown
};

class BSPathingGoal
{
public:
    NiPoint3 ptUnknown00;         // meaning unknown
    float fUnknown0C;             // meaning unknown
    BSPathingLocation Unknown10;  // meaning unknown
    unsigned int uiUnknown40, uiUnknown44, uiUnknown48;  // meaning unknown
};

class BSPathingAvoidNodeArray;
class BSPathingRestrictions
{
public:
    BSPathingAvoidNodeArray* pUnknown00;  // meaning unknown
    unsigned int uiUnknown08, uiUnknown0C, uiUnknown10, uiUnknown14;  // meaning unknown
};

class BSPathingSearchParameters
{
public:
    unsigned int uiUnknown00, uiUnknown04;    // meaning unknown
    unsigned short uiUnknown08, uiUnknown0A;  // meaning unknown
};

class BSPathingLockData;
class BSPathingActorAttributes
{
public:
    float fUnknown00;                       // meaning unknown
    unsigned int uiUnknown04, uiUnknown08;  // meaning unknown
    BSPathingLockData* pUnknown10;                       // meaning unknown
    unsigned int uiUnknown18;               // meaning unknown
    unsigned char uiUnknown1C;              // flag bits, meaning unknown
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                          // +0x10
    BSPathingGoal Goal;                            // +0x48
    BSPathingRestrictions Restrictions;            // +0x98
    BSPathingSearchParameters SearchParameters;    // +0xB0
    BSPathingActorAttributes ActorAttributes;      // +0xC0
};

class CombatPathingRequest : public BSPathingRequest {};

class CombatPathController;

class CombatPath : public CombatObject
{
public:
    enum STATE {};
    enum SPEED {};

    // Placeholders for the virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual10(), UnknownVirtual18(), UnknownVirtual20(), UnknownVirtual28(), UnknownVirtual30();
    virtual void Start();
    virtual void UnknownVirtual40(), UnknownVirtual48(), UnknownVirtual50(), UnknownVirtual58(), UnknownVirtual60();
    virtual void UnknownVirtual68(), UnknownVirtual70(), UnknownVirtual78(), UnknownVirtual80();
    virtual CombatPathingRequest* UnknownVirtual88();  // returns the path's pathing request

    BSPointerHandle<Actor> hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatNavmeshSearch;

class CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicy() : pSearch(0) {}

    CombatNavmeshSearch* pSearch;  // name is a guess
};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyFindValidLocation(const NiPoint3& arLocation, unsigned char aucTraversalFlags)
        : ucTraversalFlags(aucTraversalFlags)
    {
        GoalLocation = arLocation;
    }

    NiPoint3 GoalLocation;
    unsigned char ucTraversalFlags;
};

class CombatPathUtilities
{
public:
    template <class GoalPolicy>
    static CombatPath* CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters);
};

extern float CombatPath_SMALL_RADIUS;  // 10.0

class CombatBehaviorFindValidLocation
{
public:
    NiPointer<CombatPath> spPath;  // name is a guess
};

class CombatBehaviorFindValidLocationLargeActor : public CombatBehaviorFindValidLocation
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x14116f3b0
void CombatBehaviorFindValidLocationLargeActor::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    if (spattacker.pPointer->UsesLargeActorPathing() && !spattacker.pPointer->IsAnimationDriven())
    {
        CombatPathingGoalPolicyFindValidLocation policy(
            NiPoint3_ZERO,
            spattacker.pPointer->GetTraversalFlags() & ~(spattacker.pPointer->FightsInWater() ? 0 : 2));
        spPath = CombatPathUtilities::CreateGenericPath(spattacker.pPointer, policy, CombatFlagsT<__int64>(0x405));
        float fValue = CombatPath_SMALL_RADIUS;
        spPath->UnknownVirtual88()->ActorAttributes.fUnknown00 = fValue;
        spPath->UnknownVirtual88()->ActorAttributes.uiUnknown1C |= 2;
        spPath->UnknownVirtual88()->ActorAttributes.uiUnknown1C &= ~0x10;
        spPath->Start();
        spattacker.pPointer->DisableCollision();
        spattacker.pPointer->uiFlags |= 0x100000;
    }
    else
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorFindValidLocationLargeActor_Enter

// @f4 0x14116f5d0  game/ai/combat/CombatBehaviorMisc.cpp:899
namespace ns_CombatBehaviorFindValidLocationLargeActor_Exit {


class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    void EnableCollision() const;
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    uint64_t uiUnknown178;  // not used here
    uint64_t uiUnknown180;  // not used here
    uint64_t uiUnknown188;  // not used here
    uint64_t uiUnknown190;  // not used here
    uint64_t uiUnknown198;  // not used here
    uint64_t uiUnknown1A0;  // not used here
    uint64_t uiUnknown1A8;  // not used here
    uint64_t uiUnknown1B0;  // not used here
    uint64_t uiUnknown1B8;  // not used here
    uint64_t uiUnknown1C0;  // not used here
    uint64_t uiUnknown1C8;  // not used here
    uint64_t uiUnknown1D0;  // not used here
    uint64_t uiUnknown1D8;  // not used here
    uint64_t uiUnknown1E0;  // not used here
    uint64_t uiUnknown1E8;  // not used here
    uint64_t uiUnknown1F0;  // not used here
    uint64_t uiUnknown1F8;  // not used here
    uint64_t uiUnknown200;  // not used here
    uint64_t uiUnknown208;  // not used here
    uint64_t uiUnknown210;  // not used here
    uint64_t uiUnknown218;  // not used here
    uint64_t uiUnknown220;  // not used here
    uint64_t uiUnknown228;  // not used here
    uint64_t uiUnknown230;  // not used here
    uint64_t uiUnknown238;  // not used here
    uint64_t uiUnknown240;  // not used here
    uint64_t uiUnknown248;  // not used here
    uint64_t uiUnknown250;  // not used here
    uint64_t uiUnknown258;  // not used here
    uint64_t uiUnknown260;  // not used here
    uint64_t uiUnknown268;  // not used here
    uint64_t uiUnknown270;  // not used here
    uint64_t uiUnknown278;  // not used here
    uint64_t uiUnknown280;  // not used here
    uint64_t uiUnknown288;  // not used here
    uint64_t uiUnknown290;  // not used here
    uint64_t uiUnknown298;  // not used here
    uint64_t uiUnknown2A0;  // not used here
    uint64_t uiUnknown2A8;  // not used here
    uint64_t uiUnknown2B0;  // not used here
    uint64_t uiUnknown2B8;  // not used here
    uint64_t uiUnknown2C0;  // not used here
    uint64_t uiUnknown2C8;  // not used here
    uint64_t uiUnknown2D0;  // not used here
    uint64_t uiUnknown2D8;  // not used here
    uint64_t uiUnknown2E0;  // not used here
    uint64_t uiUnknown2E8;  // not used here
    uint64_t uiUnknown2F0;  // not used here
    uint64_t uiUnknown2F8;  // not used here
    uint64_t uiUnknown300;  // not used here
    uint64_t uiUnknown308;  // not used here
    uint64_t uiUnknown310;  // not used here
    uint64_t uiUnknown318;  // not used here
    uint64_t uiUnknown320;  // not used here
    uint64_t uiUnknown328;  // not used here
    uint64_t uiUnknown330;  // not used here
    uint64_t uiUnknown338;  // not used here
    uint64_t uiUnknown340;  // not used here
    uint64_t uiUnknown348;  // not used here
    uint64_t uiUnknown350;  // not used here
    uint64_t uiUnknown358;  // not used here
    uint64_t uiUnknown360;  // not used here
    uint64_t uiUnknown368;  // not used here
    uint64_t uiUnknown370;  // not used here
    uint64_t uiUnknown378;  // not used here
    uint64_t uiUnknown380;  // not used here
    uint64_t uiUnknown388;  // not used here
    uint64_t uiUnknown390;  // not used here
    uint64_t uiUnknown398;  // not used here
    uint64_t uiUnknown3A0;  // not used here
    uint64_t uiUnknown3A8;  // not used here
    uint64_t uiUnknown3B0;  // not used here
    uint64_t uiUnknown3B8;  // not used here
    uint64_t uiUnknown3C0;  // not used here
    uint64_t uiUnknown3C8;  // not used here
    uint64_t uiUnknown3D0;  // not used here
    uint64_t uiUnknown3D8;  // not used here
    uint64_t uiUnknown3E0;  // not used here
    uint64_t uiUnknown3E8;  // not used here
    uint64_t uiUnknown3F0;  // not used here
    uint64_t uiUnknown3F8;  // not used here
    uint64_t uiUnknown400;  // not used here
    uint64_t uiUnknown408;  // not used here
    uint64_t uiUnknown410;  // not used here
    uint64_t uiUnknown418;  // not used here
    uint64_t uiUnknown420;  // not used here
    uint64_t uiUnknown428;  // not used here
    uint64_t uiUnknown430;  // not used here
    uint32_t uiUnknown438;  // not used here
    unsigned int uiFlags;  // +0x43C in the full Actor layout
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
    CombatHandlePtrProxy() : pPointer(0) {}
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


class CombatBehaviorController;
class CombatGroup;

class CombatBlackboard;
class TESCombatStyle;

class CombatController
{
public:
    enum COMBAT_STANCE : int {};

    uint64_t uiUnknown00;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown08;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown10;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown18;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown20;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown28;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown30;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown38;  // CombatEventSource base, meaning unknown
    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    NiPointer<Actor> spCachedAttacker;  // +0x178

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
};

class CombatBehaviorController
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    CombatController* pCombatController;  // +0x68
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    CombatBehaviorController* pController;  // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the thread's current behavior tree data

class CombatBehaviorFindValidLocation
{
};

class CombatBehaviorFindValidLocationLargeActor : public CombatBehaviorFindValidLocation
{
public:
    void Exit();
};

// src: PC_PDB_2019 0x14116f5d0
void CombatBehaviorFindValidLocationLargeActor::Exit()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    if (spattacker.pPointer)
    {
        spattacker.pPointer->EnableCollision();
        spattacker.pPointer->uiFlags &= ~0x100000;
    }
}
}   // namespace ns_CombatBehaviorFindValidLocationLargeActor_Exit

// @f4 0x14116f6a0  game/ai/combat/CombatBehaviorMisc.cpp:912
namespace ns_CombatBehaviorFindValidLocationOnNavmesh_Enter {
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

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool IsAnimationDriven() const;
	uint8_t GetTraversalFlags() const;
	float GetRadius() const;
	void DisableCollision() const;

	uint8_t pad30[0x43c - 0x30];
	uint32_t uiFlags43c;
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



extern const float real_7f7fffff;
extern const float CombatPath_DEFAULT_RADIUS;

struct FindTriangleForLocationFilter
{
	virtual bool Check();   // first virtual; the filter's destructor is not virtual
	uint64_t unk08;
};

class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
	FindTriangleForLocationTraversableFilter(uint8_t aucTraversalFlags, float afA, float afB);
	uint32_t uiFlags;
	float fA;
};

class BSPathingLocation
{
public:
	~BSPathingLocation();
	bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);

	NiPoint3 kPosition;
	uint8_t pad0c[0x38 - 0xc];
};

class Pathing
{
public:
	BSPathingLocation MakePathingLocation(const Actor* apActor);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

template <class T>
struct FlagHolder
{
	FlagHolder& operator=(T a) { Value = a; return *this; }
	T Value;
};
template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT(T aFlags) { Flags = aFlags; }
	FlagHolder<T> Flags;
};

class CombatPath
{
public:
	virtual ~CombatPath();
	virtual void DeleteThis();
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void Update();
	virtual void Queue();
	virtual void Start();

	void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
	void DecRef() { unsigned int uiCount = _InterlockedDecrement((long*)&uiRefCount); if (!uiCount) DeleteThis(); }
	uint32_t uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(T* apPtr)
	{
		T* pOld = pPtr;
		if (pOld != apPtr)
		{
			if (apPtr)
				apPtr->IncRef();
			pPtr = apPtr;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}
	operator T*() const { return pPtr; }
	T* operator->() const { return pPtr; }
	T* pPtr;
};

class CombatUtilities
{
public:
	static bool FindValidNavmeshLocation(BSPathingLocation& arLocation, float afRadius, uint8_t aucTraversalFlags, BSPathingLocation& arResult);
};

class CombatPathUtilities
{
public:
	static CombatPath* CreateStraightPath(Actor* apActor, const NiPoint3& arPoint, float afDistance, CombatFlagsT<__int64> aFlags);
};

class CombatBehaviorFindValidLocationOnNavmesh
{
public:
	void Enter();

	BSTSmartPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x14116f6a0
void CombatBehaviorFindValidLocationOnNavmesh::Enter()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	if (!spattacker.pPointer->IsAnimationDriven())
	{
		FindTriangleForLocationTraversableFilter filter(spattacker.pPointer->GetTraversalFlags(), real_7f7fffff, real_7f7fffff);
		BSPathingLocation location = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(spattacker.pPointer);
		if (location.ResolveToClosestNavmeshAndTriangle(filter))
		{
			CombatUtilities::FindValidNavmeshLocation(location, spattacker.pPointer->GetRadius(), spattacker.pPointer->GetTraversalFlags(), location);
			spPath = CombatPathUtilities::CreateStraightPath(spattacker.pPointer, location.kPosition, CombatPath_DEFAULT_RADIUS, CombatFlagsT<__int64>(5));
			spPath->Start();
			spattacker.pPointer->DisableCollision();
			spattacker.pPointer->uiFlags43c |= 0x100000;
		}
	}
	if (!spPath)
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace ns_CombatBehaviorFindValidLocationOnNavmesh_Enter

// @f4 0x14116f8c0  game/ai/combat/CombatBehaviorMisc.cpp:937
namespace ns_CombatBehaviorFindValidLocationOnNavmesh_Exit {


class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    void EnableCollision() const;
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    uint64_t uiUnknown178;  // not used here
    uint64_t uiUnknown180;  // not used here
    uint64_t uiUnknown188;  // not used here
    uint64_t uiUnknown190;  // not used here
    uint64_t uiUnknown198;  // not used here
    uint64_t uiUnknown1A0;  // not used here
    uint64_t uiUnknown1A8;  // not used here
    uint64_t uiUnknown1B0;  // not used here
    uint64_t uiUnknown1B8;  // not used here
    uint64_t uiUnknown1C0;  // not used here
    uint64_t uiUnknown1C8;  // not used here
    uint64_t uiUnknown1D0;  // not used here
    uint64_t uiUnknown1D8;  // not used here
    uint64_t uiUnknown1E0;  // not used here
    uint64_t uiUnknown1E8;  // not used here
    uint64_t uiUnknown1F0;  // not used here
    uint64_t uiUnknown1F8;  // not used here
    uint64_t uiUnknown200;  // not used here
    uint64_t uiUnknown208;  // not used here
    uint64_t uiUnknown210;  // not used here
    uint64_t uiUnknown218;  // not used here
    uint64_t uiUnknown220;  // not used here
    uint64_t uiUnknown228;  // not used here
    uint64_t uiUnknown230;  // not used here
    uint64_t uiUnknown238;  // not used here
    uint64_t uiUnknown240;  // not used here
    uint64_t uiUnknown248;  // not used here
    uint64_t uiUnknown250;  // not used here
    uint64_t uiUnknown258;  // not used here
    uint64_t uiUnknown260;  // not used here
    uint64_t uiUnknown268;  // not used here
    uint64_t uiUnknown270;  // not used here
    uint64_t uiUnknown278;  // not used here
    uint64_t uiUnknown280;  // not used here
    uint64_t uiUnknown288;  // not used here
    uint64_t uiUnknown290;  // not used here
    uint64_t uiUnknown298;  // not used here
    uint64_t uiUnknown2A0;  // not used here
    uint64_t uiUnknown2A8;  // not used here
    uint64_t uiUnknown2B0;  // not used here
    uint64_t uiUnknown2B8;  // not used here
    uint64_t uiUnknown2C0;  // not used here
    uint64_t uiUnknown2C8;  // not used here
    uint64_t uiUnknown2D0;  // not used here
    uint64_t uiUnknown2D8;  // not used here
    uint64_t uiUnknown2E0;  // not used here
    uint64_t uiUnknown2E8;  // not used here
    uint64_t uiUnknown2F0;  // not used here
    uint64_t uiUnknown2F8;  // not used here
    uint64_t uiUnknown300;  // not used here
    uint64_t uiUnknown308;  // not used here
    uint64_t uiUnknown310;  // not used here
    uint64_t uiUnknown318;  // not used here
    uint64_t uiUnknown320;  // not used here
    uint64_t uiUnknown328;  // not used here
    uint64_t uiUnknown330;  // not used here
    uint64_t uiUnknown338;  // not used here
    uint64_t uiUnknown340;  // not used here
    uint64_t uiUnknown348;  // not used here
    uint64_t uiUnknown350;  // not used here
    uint64_t uiUnknown358;  // not used here
    uint64_t uiUnknown360;  // not used here
    uint64_t uiUnknown368;  // not used here
    uint64_t uiUnknown370;  // not used here
    uint64_t uiUnknown378;  // not used here
    uint64_t uiUnknown380;  // not used here
    uint64_t uiUnknown388;  // not used here
    uint64_t uiUnknown390;  // not used here
    uint64_t uiUnknown398;  // not used here
    uint64_t uiUnknown3A0;  // not used here
    uint64_t uiUnknown3A8;  // not used here
    uint64_t uiUnknown3B0;  // not used here
    uint64_t uiUnknown3B8;  // not used here
    uint64_t uiUnknown3C0;  // not used here
    uint64_t uiUnknown3C8;  // not used here
    uint64_t uiUnknown3D0;  // not used here
    uint64_t uiUnknown3D8;  // not used here
    uint64_t uiUnknown3E0;  // not used here
    uint64_t uiUnknown3E8;  // not used here
    uint64_t uiUnknown3F0;  // not used here
    uint64_t uiUnknown3F8;  // not used here
    uint64_t uiUnknown400;  // not used here
    uint64_t uiUnknown408;  // not used here
    uint64_t uiUnknown410;  // not used here
    uint64_t uiUnknown418;  // not used here
    uint64_t uiUnknown420;  // not used here
    uint64_t uiUnknown428;  // not used here
    uint64_t uiUnknown430;  // not used here
    uint32_t uiUnknown438;  // not used here
    unsigned int uiFlags;  // +0x43C in the full Actor layout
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
    CombatHandlePtrProxy() : pPointer(0) {}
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


class CombatBehaviorController;
class CombatGroup;

class CombatBlackboard;
class TESCombatStyle;

class CombatController
{
public:
    enum COMBAT_STANCE : int {};

    uint64_t uiUnknown00;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown08;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown10;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown18;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown20;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown28;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown30;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown38;  // CombatEventSource base, meaning unknown
    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    NiPointer<Actor> spCachedAttacker;  // +0x178

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
};

class CombatBehaviorController
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    CombatController* pCombatController;  // +0x68
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    CombatBehaviorController* pController;  // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the thread's current behavior tree data

class CombatBehaviorFindValidLocation
{
};

class CombatBehaviorFindValidLocationOnNavmesh : public CombatBehaviorFindValidLocation
{
public:
    void Exit();
};

// src: PC_PDB_2019 0x14116f8c0
void CombatBehaviorFindValidLocationOnNavmesh::Exit()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    if (spattacker.pPointer)
    {
        spattacker.pPointer->EnableCollision();
        spattacker.pPointer->uiFlags &= ~0x100000;
    }
}
}   // namespace ns_CombatBehaviorFindValidLocationOnNavmesh_Exit

// @f4 0x141170790  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatState {
// CombatBehaviorTree_AddConditionalSequenceNode_CombatState: creates a node with CombatBehaviorTree_CreateConditionalNode_CombatState, names it "ConditionalNode - <name>", hands it the context, and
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

struct CombatBehaviorTreeNode
{
    uint8_t unknown000[0x8];
    BSFixedString Name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_ConditionalNode_s[];   // "ConditionalNode - %s"
CombatBehaviorTreeNode* CombatBehaviorTree_CreateConditionalNode_CombatState(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode_CombatState(Result* result, const char* apName, Creator* arCondition, Context* apNode)
{
    CombatBehaviorTreeNode* node = CombatBehaviorTree_CreateConditionalNode_CombatState(arCondition, 0);
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ConditionalNode_s, apName);
    node->Name.BSFixedString_operator_assign_2(BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatState

// @f4 0x141170ef0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorMisc {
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
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorMisc(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorMisc

// @f4 0x141170fe0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorMisc_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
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
// CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathingG in the 2019 PC symbols; placeholder name kept (template: CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorMisc_2(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorMisc_2

// @f4 0x1411710e0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyReturnToCombatArea {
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
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyReturnToCombatArea(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141171810  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyReturnToCombatArea {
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

struct CombatArea {
    virtual void V0();
    virtual void ReleaseThis();
    long m_uiRefCount;
};

struct SmartPtr2 {
    CombatArea* ptr;
    SmartPtr2(const SmartPtr2& o) {
        CombatArea* p = o.ptr;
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

struct SearchStdFlags {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags() : f0(0x10000), f4(0) {}
};

struct CombatPathingSearchPolicyStandard {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags flags;
    CombatPathingSearchPolicyStandard() : u00(0), u08(0), flags() {}
    CombatPathingSearchPolicyStandard(const CombatPathingSearchPolicyStandard& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone {
};

struct GoalBase {
    uint64_t u00, u08;
    uint16_t u10;
    GoalBase(const GoalBase& o) : u00(o.u00), u08(o.u08), u10(o.u10) {}
};
struct CombatPathingGoalPolicyReturnToCombatArea : GoalBase {
    float f18, f1c, f20;
    SmartPtr2 sp28;
    float f30, f34, f38;
    CombatPathingGoalPolicyReturnToCombatArea(const CombatPathingGoalPolicyReturnToCombatArea& o) : GoalBase(o), f18(o.f18), f1c(o.f1c), f20(o.f20), sp28(o.sp28), f30(o.f30), f34(o.f34), f38(o.f38) {}
};
struct Req {
    SmartPtr sp;
    CombatPathingGoalPolicyReturnToCombatArea goal;
    CombatPathingSearchPolicyStandard search;
    Req(const CombatPathingGoalPolicyReturnToCombatArea& g, const CombatPathingSearchPolicyStandard& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyReturnToCombatArea(void* actor, const Req& req, const void* dest, Flags flags);
// src: PC_PDB_2019 0x141171810
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyReturnToCombatArea(void* apActor, const CombatPathingGoalPolicyReturnToCombatArea& arGoalPolicy, const CombatPathingSearchPolicyStandard& arSearchPolicy, const void* arDestination, Flags aParameters) {
    Req req(arGoalPolicy, arSearchPolicy);
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyReturnToCombatArea(apActor, req, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141171fb0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_AITimeStamp {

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
    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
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


// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
// Q14: the handle is taken by reference to a copy the caller makes; taken by value, the save buffer is read
// ahead of the handle.
inline NiPointer<Actor> LookupActorByHandleRef(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: its BGSSaveGameBuffer base is at 0)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019 (AITimeStamp; 4 bytes)
class AITimeStamp
{
public:
    // src: PC_PDB_2019 0x140e8f180
    void SaveGame(BGSSaveGameBuffer* apBuffer) const;

    float fTime;                // 00
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 00, value 04, link 08)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* pNext;    // 08
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,Storage,HashPolicy,Allocator,8>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

// src: PC_PDB_2019 (<lambda_22b4460330db9b0fa76196f0e02b73c8>, a lambda of Game/AI/Combat/CombatBehaviorMisc.cpp)
// src: reasoned name (the closure type: it saves each unreachable target as the form ID of the actor behind its
// handle, then its time stamp, into the save buffer it captured by reference)
struct lambda_22b4460330db9b0fa76196f0e02b73c8
{
    BGSSaveFormBuffer*& rpBuffer;

    template <class Entry>
    void operator()(const Entry& arEntry) const
    {
        // Q14: the time stamp is bound to a reference before the actor is saved; naming arEntry.value at the call
        // leaves one saved register out and the frame shrinks.
        const AITimeStamp& rStamp = arEntry.value;
        // Save the target as the form ID of the actor its handle refers to; the holder drops the reference again.
        // Q14: the holder lives in a block of its own so the reference is dropped before the time stamp is saved;
        // without the block the time stamp is saved first.
        {
            BSPointerHandle<Actor> hTarget = arEntry.key;
            // Q14: the save buffer is read into a local after the handle copy; read at the call it is loaded
            // after the lookup, read before the handle copy it is loaded ahead of it.
            BGSSaveFormBuffer* pBuffer = rpBuffer;
            // Q14: the looked-up pointer is copied into a second holder that owns the release.
            BSScopedHandleRef<Actor> spref(LookupActorByHandleRef(hTarget));
            pBuffer->SaveFormID(spref, 0);
        }
        // Then save the time stamp the target was found unreachable at.
        rStamp.SaveGame(rpBuffer);
    }
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSTScatterTableEntry<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage> TargetEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<ActorHandle>, BSTScatterTableHeapAllocator<TargetEntry>, 8> > TargetTable;

// src: PC_PDB_2019 0x141171fb0
// Calls the functor for every used slot of the table.
template <>
template <>
void TargetTable::ForEachImpl<lambda_22b4460330db9b0fa76196f0e02b73c8>(
    const lambda_22b4460330db9b0fa76196f0e02b73c8& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        aFunctor(*it);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_AITimeStamp

// @f4 0x141174450  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyReturnToCombatArea {
// src: PC_PDB_2019 0x141174450
class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual void Fn00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch) throw(); // slot 8
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct SearchFlags { char pad[0xad]; bool bFlag; };
struct CombatPathBuilder { char pad[0x10]; SearchFlags* pFlags; };

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();
    char pad08[0x160];
    CombatPathBuilder* pSearchData;               // +0x168
    BSTSmartPointer<CombatPathingRequest> spRequest; // +0x170
    char pad178[0x50];
    unsigned int eState;                             // +0x1c8
    unsigned int pad1cc;
};

class CombatPathingGoalPolicyLocation
{
public:
    CombatPathingGoalPolicyLocation() : pSearch(0), pField28(0) {}
    void SetupGoal(CombatPathingRequest* apRequest) throw();
    CombatNavmeshSearch* pSearch;   // +0x00
    char pad08[0x20];
    void* pField28;                 // +0x28
    char pad30[0x10];
};

class CombatPathingGoalPolicyReturnToCombatArea : public CombatPathingGoalPolicyLocation
{
public:
    void Initialize(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        SetupGoal(apSearch->spRequest.pPtr);
        pSearch->pSearchData->pFlags->bFlag = true;
    }
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pField00(0), pField08(0), usField10(0), bField12(true), bField13(false), bField14(false) {}
    void Setup(CombatNavmeshSearch* apSearch) throw();
    CombatNavmeshSearch* pField00;
    CombatPathingRequest* pField08;
    unsigned short usField10;
    bool bField12;
    bool bField13;
    bool bField14;
};

template <class Goal, class Search> class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Search
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!spRequest->SetupSearch(this))
            eState = 2;
        Goal::Initialize(this);
        Search::Setup(this);
    }
};

template class CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>;
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141179d00  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFindValidLocation {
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
bool CombatPathRequest_Build_CombatPathingGoalPolicyFindValidLocation(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141179e70  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyReturnToCombatArea {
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
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141179fe0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindValidLocation {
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

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindValidLocation(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117a0e0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyReturnToCombatArea {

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

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyReturnToCombatArea(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117fb80  game/ai/combat/CombatBehaviorMisc.cpp:276
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorTreeCheckUnreachableTarget_Initialize {
#define BSTARRAY_SPECIAL_MEMBERS

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apFence);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

int BSsprintf(char* apBuffer, uint64_t auiSize, const char* apFormat, ...);

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);

    void* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

class CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode();
    virtual ~CombatBehaviorTreeNode();

    void AddChild(CombatBehaviorTreeNode* apChild);

    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    BSFixedString strName;
    BSTArray<CombatBehaviorTreeNode*> children;
};

template <class T>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNodeObject();
};

class CombatState {
public:
    uint32_t QUnreachableTargetCount() const;
};


template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F apFunc) : pFunc(apFunc) {}

    F pFunc;
};

template <class L, class R, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const L& arLeft, const R& arRight) : left(arLeft), right(arRight) {}

    L left;
    R right;
    Op op;
};

template <class E>
class CombatBehaviorExpression {
public:
    CombatBehaviorExpression(const E& arExpression) : expression(arExpression) {}

    E expression;
};

template <class T, class F>
CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<T, F>, int, OpGreaterThan> >
operator>(const CombatBehaviorMemberFunc<T, F>& arLeft, int aiRight)
{
    return CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<T, F>, int, OpGreaterThan>(arLeft, aiRight);
}

template <class E>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& arExpression) : expression(arExpression), bResult(false) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    E expression;
    bool bResult;
};

template <class E>
__forceinline CombatBehaviorTreeNode* CombatBehaviorConditional(const char* apName, const E& arExpression, CombatBehaviorTreeNode* apChild)
{
    CombatBehaviorTreeConditionalNode<E>* pNode = new CombatBehaviorTreeConditionalNode<E>(arExpression);
    char buffer[260];
    BSsprintf(buffer, 260, "ConditionalNode - %s", apName);
    pNode->strName = BSFixedString(buffer);
    pNode->AddChild(apChild);
    return apChild;
}

class CombatBehaviorCheckUnreachableTarget;
class CombatBehaviorSequence;
class CombatUnreachableTargetAddedEvent;
template <class T>
class CombatBehaviorWaitForEvent;

class CombatBehaviorTree {
public:
    class TreeBuilder : public BSTArray<CombatBehaviorTreeNode*> {
    public:
        TreeBuilder& operator,(const TreeBuilder& arBuilder);
        TreeBuilder& operator[](const TreeBuilder& arBuilder);
        CombatBehaviorTreeNode* CombatBehaviorTree_TreeBuilder_GetNode() const;
        CombatBehaviorTreeNode* GetNode() const { return CombatBehaviorTree_TreeBuilder_GetNode(); }
    };

    static TreeBuilder AddNode(const char* apName, CombatBehaviorTreeNode* apNode);

    virtual ~CombatBehaviorTree();

protected:
    void CreateTree(CombatBehaviorTreeNode* apRoot);

    void* pUnk08;
    CombatBehaviorTreeNode* pUnk10;
};

template <class E>
__forceinline CombatBehaviorTree::TreeBuilder CombatBehaviorConditionalNode(const char* apName, const E& arExpression, CombatBehaviorTreeNode* apChild)
{
    CombatBehaviorTreeConditionalNode<E>* pNode = new CombatBehaviorTreeConditionalNode<E>(arExpression);
    char buffer[260];
    BSsprintf(buffer, 260, "ConditionalNode - %s", apName);
    pNode->strName = BSFixedString(buffer);
    pNode->AddChild(apChild);
    return CombatBehaviorTree::AddNode(apName, apChild);
}

template <class T>
inline CombatBehaviorTreeNode* CreateNode()
{
    return new CombatBehaviorTreeNodeObject<T>;
}

class CombatBehaviorTreeCheckUnreachableTarget : public CombatBehaviorTree {
public:
    virtual void Initialize();
};

void CombatBehaviorTreeCheckUnreachableTarget::Initialize()
{
    CreateTree(
        (AddNode("Check Unreachable Target Sequence", CreateNode<CombatBehaviorSequence>())[
            CombatBehaviorConditionalNode("Check Unreachable Target Initial",
                                              CombatBehaviorMemberFunc<CombatState, uint32_t (CombatState::*)() const>(&CombatState::QUnreachableTargetCount) > 0,
                                              new CombatBehaviorTreeNodeObject<CombatBehaviorCheckUnreachableTarget>),
            AddNode("!Wait For Unreachable Target Event", new CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent> >)[
                AddNode("Check Unreachable Target", new CombatBehaviorTreeNodeObject<CombatBehaviorCheckUnreachableTarget>)
            ]
        ]).GetNode());
}
}   // namespace ns_CombatBehaviorTreeCheckUnreachableTarget_Initialize
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141180960  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindValidLocation {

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
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindValidLocation(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}

}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141180a00  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyReturnToCombatArea {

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
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}

}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x1411821e0  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea {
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
extern "C" void CombatPathingGoalPolicyReturnToCombatArea_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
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
    uint8_t goalPolicy[0x40];
    uint8_t searchPolicy[0x18];

    void SaveGame(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    {
        SaveWrapper w(apSaveGameBuffer);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    CombatPathingGoalPolicyReturnToCombatArea_SaveGame(goalPolicy, apSaveGameBuffer);
    CombatPathingSearchPolicyStandard_SaveGame(searchPolicy, apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141182340  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc_2 {
struct StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatSharedPathT_CombatCoveredPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(void* sub, void* s);
    void CombatPathDestinationLocation_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(StreamBuf* buf, void* s);
    void PathingStreamSaveGame_dtor(StreamBuf* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0xb8];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub1[1];
    uint8_t pad2[0x5f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(sub1, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        StreamBuf stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc_2

// @f4 0x141182420  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
void CombatSharedPathT_CombatPath_SaveGame(void* object, void* argument);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation(void* member, void* argument);
void PathingStreamSaveGame_ctor(void* local, void* argument);
void PathingStreamSaveGame_dtor(void* local);
void CombatPathManager_GetPath(void* context, void* object, void** result);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* counted);

struct Counted {
    long refCount;
};

struct Handler;

struct HandlerVTable {
    void* slot_00;
    void* slot_01;
    void* slot_02;
    void* slot_03;
    void* slot_04;
    void* slot_05;
    void* slot_06;
    void* slot_07;
    void* slot_08;
    void* slot_09;
    void* slot_0a;
    void* slot_0b;
    void* slot_0c;
    void (*Run)(Handler* self, Counted** result);
};

struct Handler {
    Handler(void* argument) { PathingStreamSaveGame_ctor(this, argument); }
    ~Handler() { PathingStreamSaveGame_dtor(this); }

    const HandlerVTable* vtable;
    void* field_08;
};

struct Owner {
    char field_00[0x80];
    int mode;
    char field_84[0x14];
    char field_98[8];
};

// Updates the object from an argument and, in one mode, runs a handler and releases its result.
void CombatPathT_SaveGame_CombatSharedPathT_CombatPathingGoalPolicyFindValidLocation(Owner* owner, void* apSaveGameBuffer) {
    CombatSharedPathT_CombatPath_SaveGame(owner, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation(owner->field_98, apSaveGameBuffer);
    if (owner->mode == 8) {
        Handler stream(apSaveGameBuffer);
        Counted* result = 0;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, reinterpret_cast<void**>(&result));
        stream.vtable->Run(&stream, &result);
        Counted* counted = result;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            BSPathingSolution_dtor(counted);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, counted, false);
        }
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x1411824f0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
struct StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatSharedPathT_CombatPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(void* sub, void* s);
    void CombatPathDestinationLocation_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(StreamBuf* buf, void* s);
    void PathingStreamSaveGame_dtor(StreamBuf* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0x80];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub1[1];
    uint8_t pad2[0x5f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(sub1, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        StreamBuf stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x1411825d0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

void BSPathingSolution_dtor(BSPathingSolution*) throw();

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R> class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pObject(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(p, false);
        }
    }
    T* pObject;
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite() throw();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void DoWriteNumericID();
    virtual void DoWritePathingRequest();
    virtual void WriteSmartPointer(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPointer) throw();   // slot 13
};

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) throw();
    virtual ~PathingStreamSaveGame() throw();

    BGSSaveGameBuffer* pBuffer;
};

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    char pad08[0x40 - 0x8];
    int iType;          // 0x40
};

class CombatCoveredPath : public CombatPath
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    char pad48[0x78 - 0x48];
};


template <class G, class S> class CombatPathRequestGeneric
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const throw();
    char pad00[0x30];
};


class CombatPathManager
{
public:
    bool GetPath(const CombatPath* apPath, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath) throw();
};
extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

template <class P, class R, class D>
class CombatPathT : public P, public R, public D
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard> FVLRequest;

// src: PC_PDB_2019 0x1411825d0
template <>
void CombatPathT<CombatCoveredPath, FVLRequest, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatCoveredPath::SaveGame(apSaveGameBuffer);
    FVLRequest::SaveGame(apSaveGameBuffer);
    if (iType == 8)
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath;
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->GetPath(this, sppath);
        BSPathingStreamWrite& rStream = stream;
        rStream.WriteSmartPointer(sppath);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141183e90  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation {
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

class CombatPathingGoalPolicyFindValidLocation;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141183e90
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141183f70  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea {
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

class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141183f70
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea

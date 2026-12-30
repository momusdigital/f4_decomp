// Functions of game/ai/movement/ActorMover in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "IMovementInterface.h"
#include "MemoryManager.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include "NiPoint4.h"
#include "NiPoint3A.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "Actor.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/IDebugText.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "AIProcess.h"
#include "SEX.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingStreamWrite.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"
#include "types/TESRace.h"
#include "types/BGSKeyword.h"

// @f4 0x140f1ff70  game/ai/movement/ActorMover.cpp:397
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_ActorMover_RequestRotateActor_NiPoint3 {
// src: PC_PDB_2019 0x140f1ff70 (ActorMover::RequestRotateActor, Game/AI/Movement/ActorMover.cpp:397-433)
// src: fnv_decomp src/fallout/ai/movement/actormover.cpp:491 (structure only); sibling 0x140f1fc80
// Layouts: PC_PDB_2019 (BSPathingRequest, BSPathingGoal, BSPathingStart, BSPathingFaceTarget, RACE_DATA, IMovementSetGoal)
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;
class BSPathingRequest;
class TESRace;

extern __declspec(thread) int etMemContextS;

struct AllocationTagScope
{
	int previous;
	AllocationTagScope(int tag)
	{
		previous = etMemContextS;
		etMemContextS = tag;
	}
	~AllocationTagScope() { etMemContextS = previous; }
};

template<class T> struct BSTSmartPointerIntrusiveRefCount
{
	static void Acquire(T* apData)
	{
		if (apData)
			_InterlockedIncrement(reinterpret_cast<long*>(&apData->uiRefCount));
	}
	static void Release(T* apData)
	{
		if (apData && _InterlockedDecrement(reinterpret_cast<long*>(&apData->uiRefCount)) == 0)
			delete apData;
	}
};

template<class T, template<class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
	BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCount<T>::Acquire(pPtr); }
	BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
	{
		if (arPtr.pPtr)
			RefCount<T>::Acquire(arPtr.pPtr);
	}
	template<class U> BSTSmartPointer(const BSTSmartPointer<U, RefCount>& arPtr) : pPtr(arPtr.pPtr) { RefCount<T>::Acquire(pPtr); }
	~BSTSmartPointer() { RefCount<T>::Release(pPtr); }
	T* operator->() const { return pPtr; }
	operator bool() const { return pPtr != 0; }

	T* pPtr;   // 0x0
};

// bspathfinding/bspathinglocation.h (0x30)
class BSPathingLocation
{
public:
	~BSPathingLocation();
	BSPathingLocation& operator=(const BSPathingLocation& arLocation);
	// inline in the game (listing: the client byte is read after the source is built and stored back after the copy)
	void SetLocation(const BSPathingLocation& arLocation)
	{
		unsigned char ucClientData = uiClientData;
		*this = arLocation;
		uiClientData = ucClientData;
	}

	NiPoint3 Location;              // 0x0
	const BSNavmeshInfo* pNavMesh;           // 0x10
	const void* pNavMeshes;         // 0x18
	BSPathingCell* spCell;                   // 0x20
	unsigned short usTriangle;      // 0x28
	unsigned char uiFlags;          // 0x2a
	unsigned char uiClientData;     // 0x2b
};

// bspathfinding/bspathingrequest.h: BSPathingFaceTarget (0x1c)
struct BSPathingFaceTarget
{
	enum FACE_TARGET_TYPE { FACE_TARGET_NONE, FACE_TARGET_ANGLE, FACE_TARGET_POINT, FACE_TARGET_POINT_HEADING };
	FACE_TARGET_TYPE eType;         // 0x0
	NiPoint3 Point;                 // 0x4
	float fAngle;                   // 0x10
	float fAngleToleranceCCW;       // 0x14
	float fAngleToleranceCW;        // 0x18
};

// bspathfinding/bspathingstart.h (0x38)
class BSPathingStart
{
public:
	void SetLocation(const BSPathingLocation& arLocation)
	{
		unsigned char ucClientData = Location.uiClientData;
		Location = arLocation;
		Location.uiClientData = ucClientData;
	}
	BSPathingLocation Location;     // 0x0
	float Tangent;                  // 0x30
};

// bspathfinding/bspathinggoal.h (0x50)
class BSPathingGoal
{
public:
	void SetTargetLocation(const BSPathingLocation& arLocation)
	{
		unsigned char ucClientData = Location.uiClientData;
		Location = arLocation;
		Location.uiClientData = ucClientData;
	}
	void SetFaceTarget(const BSPathingFaceTarget& arTarget);
	NiPoint3 TargetPoint;           // 0x0
	float fTargetAngleTolerance;    // 0xc
	BSPathingLocation Location;     // 0x10
	float fZDelta;                  // 0x40
	float fGoalRadius;              // 0x44
	float fNormalizedSpeedAtGoal;   // 0x48
};

// bspathfinding/bspathingrequest.h (0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
	virtual ~BSPathingRequest();
	BSPathingStart Start;                    // 0x10
	BSPathingGoal Goal;                      // 0x48
	unsigned char Restrictions[0x18];        // 0x98
	unsigned char SearchParameters[0xc];     // 0xb0
	unsigned char pad_0bc[0x4];
	float fRadius;                           // 0xc0 ActorAttributes
	float fHeight;                           // 0xc4
	float fFloatHeight;                      // 0xc8
	BSPathingLockData* spLockData;                        // 0xd0
	unsigned int uiData;                     // 0xd8
	unsigned char ucTraversalFlags;          // 0xdc
	unsigned char pad_0dd[0x140 - 0xdd];

	static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
	static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }
};

class PathingRequest : public BSPathingRequest
{
};

class PathingRequestRotate : public PathingRequest
{
public:
	PathingRequestRotate();
};

class IMovementSetGoal : public IMovementInterface
{
public:
	virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& arspRequest) = 0;
	static const BSFixedString TypeString;
};

class MovementControllerAI : public BSIntrusiveRefCounted
{
public:
	virtual ~MovementControllerAI();
	virtual void RegisterInterface();
	virtual void Unk02();
	virtual IMovementInterface* QueryMovementInterface(const BSFixedString& arName);
};

class MovementControllerNPC : public MovementControllerAI
{
};

class Pathing
{
public:
	BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// game/forms/tesrace.h (RACE_DATA at 0x180)
class TESRace
{
public:
	unsigned char pad_000[0x1d4];
	float fAngleTolerance;   // 0x1d4 (Data.fAngleTolerance)
};

class Actor
{
public:
	virtual void vf_000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
	virtual void InitComponent(); virtual void vf_005(); virtual void vf_006(); virtual void InitializeData();
	virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
	virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
	virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
	virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
	virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
	virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
	virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
	virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
	virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
	virtual void IsMagicItem(); virtual void IsWater(); virtual void vf_032(); virtual void vf_033();
	virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
	virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
	virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
	virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
	virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
	virtual void vf_04C(); virtual void vf_04D(); virtual void IsTalking(); virtual void ForceEditorLocation();
	virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
	virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
	virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
	virtual void vf_070(); virtual void vf_071(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
	virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
	virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
	virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf_08B();
	virtual void vf_08C(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual TESRace* GetVisualsRace();   // slot 145 (+0x488)
	virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes(); virtual void vf_0A1();
	virtual void vf_0A2(); virtual void GetCurrentBiped(); virtual void SetBiped(); virtual void AttachWeapon();
	virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList(); virtual void SetRunsInLow();
	virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity(); virtual void ApplyMovementDelta();
	virtual void SetActionComplete(); virtual void SetMovementComplete(); virtual void Disable(); virtual void ResetInventory();
	virtual void GetCurrent3D(); virtual void vf_0B3(); virtual void vf_0B4(); virtual void vf_0B5();
	virtual void vf_0B6(); virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest();
	virtual void GetSaveParentCell(); virtual void SetParentCell(); virtual void IsDead(); virtual void ProcessInWater();
	virtual void ApplyCurrent(); virtual void GetDecalGroup(); virtual void InitDefaultWornImpl(); virtual void HasKeywordHelper();
	virtual void PlayPickUpSound();
	virtual float GetHeading() const;   // slot 199 (+0x638)
	unsigned char pad_008[0xc8];
	NiPoint3 Pos;                       // 0xd0
	unsigned char pad_0dc[0x130 - 0xdc];
	unsigned int nMoveMode : 14;        // 0x130 (ActorState)
	unsigned int nFlyState : 3;
	bool IsFlying() const
	{
		unsigned int uiFlyState = nFlyState;
		return uiFlyState != 0 && uiFlyState != 5;
	}
	unsigned char GetTraversalFlags() const;
	const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class ActorMover
{
public:
	virtual ~ActorMover();
	bool RequestRotateActor(NiPoint3 aTargetPoint, float afAngleTolerance);
	Actor* pActor;   // 0x8
};

extern "C" const float DEG_TO_RAD_ActorMover;          // DEG_TO_RAD (PC_PDB_2019, ActorMover.obj)
extern "C" float fDefaultAngleTolerance_uValue_str;                // default rotate tolerance (5.0)
extern "C" Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;             // Pathing::pinstanceS (PC_PDB_2019)

bool ActorMover::RequestRotateActor(NiPoint3 aTargetPoint, float afAngleTolerance)
{
	bool bRetVal = false;
	if (afAngleTolerance == FLT_MIN)
		afAngleTolerance = pActor->GetVisualsRace() ? DEG_TO_RAD_ActorMover * pActor->GetVisualsRace()->fAngleTolerance : fDefaultAngleTolerance_uValue_str;

	NiPoint3 deltaToTarget;
	deltaToTarget = aTargetPoint - pActor->Pos;
	if (deltaToTarget.x != 0.0f || deltaToTarget.y != 0.0f)
	{
		float fDelta = pActor->GetHeading() - deltaToTarget.GetZAngleFromVector();
		if (fDelta > 3.14159274f)
			fDelta = fmodf(fDelta - -3.14159274f, 6.28318548f) - 3.14159274f;
		else if (fDelta < -3.14159274f)
			fDelta = fmodf(fDelta - -3.14159274f, 6.28318548f) + 3.14159274f;

		if (fabsf(fDelta) > afAngleTolerance)
		{
			AllocationTagScope tagScope(0x4a);
			BSTSmartPointer<PathingRequestRotate> spRequest(new PathingRequestRotate);
			spRequest->ucTraversalFlags = pActor->GetTraversalFlags();
			BSPathingLocation actorPathingLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor);
			spRequest->Start.SetLocation(actorPathingLocation);
			spRequest->Goal.SetTargetLocation(actorPathingLocation);

			BSPathingFaceTarget faceTarget = { pActor->IsFlying() ? BSPathingFaceTarget::FACE_TARGET_POINT_HEADING : BSPathingFaceTarget::FACE_TARGET_POINT, aTargetPoint, 0.0f, afAngleTolerance, afAngleTolerance };
			spRequest->Goal.SetFaceTarget(faceTarget);

			BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
			if (spController)
			{
				IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->QueryMovementInterface(IMovementSetGoal::TypeString));
				if (pSetGoal)
					pSetGoal->SetGoal(spRequest);
			}
			bRetVal = true;
		}
	}
	return bRetVal;
}
}   // namespace ns_ActorMover_RequestRotateActor_NiPoint3
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140f20350  game/ai/movement/ActorMover.cpp:537
namespace ns_ActorMover_RequestRotateActor_BSTSmartPointer_BSPathingRequest {
// src: PC_PDB_2019 0x140f20350
// src: fnv_decomp src/fallout/ai/movement/actormover.cpp:491 ActorMover::RequestRotateActor


class BSPathingAvoidNodeArray;
class Pathing;

extern BSFixedString IMovementQueryPathingState_TypeString; // IMovementQueryPathingState
extern BSFixedString IMovementSetGoal_TypeString; // IMovementSetGoal
extern const float real_00800000;   // FLT_MIN
extern const float DEG_TO_RAD_ActorMover;   // DEG_TO_RAD
extern const float fDefaultAngleTolerance_uValue_str;   // 5.0f
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;      // Pathing::pinstanceS
extern const NiPoint3 NiPoint3_INFINITY_POINT3; // FLT_MAX, FLT_MAX, FLT_MAX

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
            delete apObj;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<T>::Acquire(arOther.pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }
    T* Get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return Get() != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPathingLocation (private for dtor and operator=)
class BSPathingLocation
{
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    void SetKeepClientData(const BSPathingLocation& arOther)
    {
        unsigned char ucClientData = uiClientData;
        *this = arOther;
        uiClientData = ucClientData;
    }

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1,
        FACE_TARGET_POINT = 2,
        FACE_TARGET_POINT_HEADING = 3
    };

    BSPathingFaceTarget(FACE_TARGET_TYPE aeType, const NiPoint3& arPoint, float afAngle, float afAngleToleranceCCW, float afAngleToleranceCW)
        : eType(aeType), Point(arPoint), fAngle(afAngle), fAngleToleranceCCW(afAngleToleranceCCW), fAngleToleranceCW(afAngleToleranceCW)
    {
    }

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
public:
    void SetFaceTarget(const BSPathingFaceTarget& arTarget);
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = ucClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    float Tangent;
};





class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    static unsigned int GetClassType();
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    void* ActorAvoidanceParameters[4];
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    unsigned int MeanderSettings[5];
    void* OptionalStartArray[3];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
    unsigned char pad_013b[5];
};

class PathingRequest : public BSPathingRequest
{
};

class PathingRequestRotate : public PathingRequest
{
public:
    PathingRequestRotate();
};

class IMovementQueryPathingState : public IMovementInterface
{
public:
    enum REQUEST_QUERY_RESULT
    {
        REQUEST_QUERY_FALSE = 0,
        REQUEST_QUERY_TRUE = 1,
        REQUEST_QUERY_DONT_KNOW = 2
    };

    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual REQUEST_QUERY_RESULT DidRequestComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class MovementControllerAI : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    // non-const before const so VC2012 places non-const at slot 3 (+0x18)
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI
{
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 TESRace
struct RACE_DATA_View
{
    unsigned char pad0[0x54];
    float fAngleTolerance;
};

class TESRaceView
{
public:
    unsigned char pad0[0x180];
    RACE_DATA_View Data;
};

class ActorRaceVtableView
{
public:
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void v5(); virtual void v6(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v50(); virtual void v51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void v76(); virtual void v77(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void v112(); virtual void v113(); virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D();
    virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v139();
    virtual void v140(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel();
    virtual TESRaceView* GetRace();
};

const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& Actor_QMovementControllerNPC(const Actor* apActor);
unsigned char Actor_GetTraversalFlags(const Actor* apActor);

// src: PC_PDB_2019 0x140f20350
class ActorMover
{
public:
    virtual ~ActorMover();
    bool RequestRotateActor(float afTargetAngle, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance);

    Actor* pActor;
};

bool ActorMover::RequestRotateActor(float afTargetAngle, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance)
{
    bool bComplete = true;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(Actor_QMovementControllerNPC(pActor));
    if (spController)
    {
        IMovementQueryPathingState* pQueryPathingState = static_cast<IMovementQueryPathingState*>(spController->GetInterface(IMovementQueryPathingState_TypeString));
        if (pQueryPathingState)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
            pQueryPathingState->GetCurrentRequest(spcurrentRequest);
            if (spcurrentRequest && spcurrentRequest == arRequest)
            {
                bComplete = (pQueryPathingState->DidRequestComplete(arRequest) == IMovementQueryPathingState::REQUEST_QUERY_TRUE);
            }
            else
            {
                bComplete = false;
                IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->GetInterface(IMovementSetGoal_TypeString));
                if (pSetGoal)
                {
                    if (afAngleTolerance == real_00800000)
                    {
                        afAngleTolerance = reinterpret_cast<ActorRaceVtableView*>(pActor)->GetRace()
                            ? DEG_TO_RAD_ActorMover * reinterpret_cast<ActorRaceVtableView*>(pActor)->GetRace()->Data.fAngleTolerance
                            : fDefaultAngleTolerance_uValue_str;
                    }
                    BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount> spRotateRequest(new PathingRequestRotate());
                    spRotateRequest->ActorAttributes.ucTraversalFlags = Actor_GetTraversalFlags(pActor);
                    spRotateRequest->Start.Location.SetKeepClientData(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));
                    spRotateRequest->Goal.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));
                    BSPathingFaceTarget faceTarget(
                        BSPathingFaceTarget::FACE_TARGET_ANGLE,
                        NiPoint3_INFINITY_POINT3,
                        afTargetAngle,
                        afAngleTolerance,
                        afAngleTolerance);
                    spRotateRequest->Goal.SetFaceTarget(faceTarget);
                    pSetGoal->SetGoal(spRotateRequest);
                }
            }
        }
    }
    return !bComplete;
}
}   // namespace ns_ActorMover_RequestRotateActor_BSTSmartPointer_BSPathingRequest

// @f4 0x140f20650  game/ai/movement/ActorMover.cpp:483
namespace ns_ActorMover_RequestRotateActor_NiPoint3_BSTSmartPointer {
// src: PC_PDB_2019 0x140f20650
// src: fnv_decomp src/fallout/ai/movement/actormover.cpp:491 ActorMover::RequestRotateActor

class Actor;
class BSPathingAvoidNodeArray;
class BSPathingSolution;
class Pathing;

extern BSFixedString IMovementQueryPathingState_TypeString; // IMovementQueryPathingState
extern BSFixedString IMovementSetGoal_TypeString; // IMovementSetGoal
extern const float real_00800000;   // FLT_MIN
extern const float DEG_TO_RAD_ActorMover;   // DEG_TO_RAD
extern const float fDefaultAngleTolerance_uValue_str;   // 5.0f
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;      // Pathing::pinstanceS

void* AllocateDefaultAlignedBytes(size_t uiSize);

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
            delete apObj;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<T>::Acquire(arOther.pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }
    T* Get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return Get() != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPathingLocation (private for dtor and operator=)
class BSPathingLocation
{
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    void SetKeepClientData(const BSPathingLocation& arOther)
    {
        unsigned char ucClientData = uiClientData;
        *this = arOther;
        uiClientData = ucClientData;
    }

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1,
        FACE_TARGET_POINT = 2,
        FACE_TARGET_POINT_HEADING = 3
    };

    BSPathingFaceTarget(FACE_TARGET_TYPE aeType, const NiPoint3& arPoint, float afAngle, float afAngleToleranceCCW, float afAngleToleranceCW)
        : eType(aeType), Point(arPoint), fAngle(afAngle), fAngleToleranceCCW(afAngleToleranceCCW), fAngleToleranceCW(afAngleToleranceCW)
    {
    }

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
public:
    void SetFaceTarget(const BSPathingFaceTarget& arTarget);
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = ucClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    float Tangent;
};





class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    static unsigned int GetClassType();
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    void* ActorAvoidanceParameters[4];
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    unsigned int MeanderSettings[5];
    void* OptionalStartArray[3];
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
    unsigned char pad_013b[5];
};

class PathingRequest : public BSPathingRequest
{
};

class PathingRequestRotate : public PathingRequest
{
public:
    static void* operator new(size_t uiSize) { return AllocateDefaultAlignedBytes(uiSize); }
    PathingRequestRotate();
};

class IMovementQueryPathingState : public IMovementInterface
{
public:
    enum REQUEST_QUERY_RESULT
    {
        REQUEST_QUERY_FALSE = 0,
        REQUEST_QUERY_TRUE = 1,
        REQUEST_QUERY_DONT_KNOW = 2
    };

    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual REQUEST_QUERY_RESULT DidRequestComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class MovementControllerAI : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    // non-const before const so VC2012 places non-const at slot 3 (+0x18)
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI
{
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 TESRace
struct RACE_DATA_View
{
    unsigned char pad0[0x54];
    float fAngleTolerance;
};

class TESRaceView
{
public:
    unsigned char pad0[0x180];
    RACE_DATA_View Data;
};

class Actor
{
public:
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void v5(); virtual void v6(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v50(); virtual void v51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void v76(); virtual void v77(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void v112(); virtual void v113(); virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D();
    virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v139();
    virtual void v140(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel();
    virtual TESRaceView* GetVisualsRace();

    unsigned char pad_008[0x128];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;

    bool IsFlying() const
    {
        unsigned int uiFlyState = nFlyState;
        return uiFlyState != 0 && uiFlyState != 5;
    }

    unsigned char GetTraversalFlags() const;
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 0x140f20650
class ActorMover
{
public:
    virtual ~ActorMover();
    bool RequestRotateActor(NiPoint3 aTargetPoint, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance);

    Actor* pActor;
};

bool ActorMover::RequestRotateActor(NiPoint3 aTargetPoint, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afAngleTolerance)
{
    bool bComplete = true;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementQueryPathingState* pQueryPathingState = static_cast<IMovementQueryPathingState*>(spController->GetInterface(IMovementQueryPathingState_TypeString));
        if (pQueryPathingState)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
            pQueryPathingState->GetCurrentRequest(spcurrentRequest);
            if (spcurrentRequest && spcurrentRequest == arRequest)
            {
                bComplete = (pQueryPathingState->DidRequestComplete(arRequest) == IMovementQueryPathingState::REQUEST_QUERY_TRUE);
            }
            else
            {
                bComplete = false;
                IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->GetInterface(IMovementSetGoal_TypeString));
                if (pSetGoal)
                {
                    if (afAngleTolerance == real_00800000)
                    {
                        afAngleTolerance = pActor->GetVisualsRace()
                            ? DEG_TO_RAD_ActorMover * pActor->GetVisualsRace()->Data.fAngleTolerance
                            : fDefaultAngleTolerance_uValue_str;
                    }
                    BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount> spRotateRequest(new PathingRequestRotate());
                    spRotateRequest->ActorAttributes.ucTraversalFlags = pActor->GetTraversalFlags();
                    spRotateRequest->Start.Location.SetKeepClientData(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));
                    spRotateRequest->Goal.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));
                    BSPathingFaceTarget faceTarget(
                        pActor->IsFlying() ? BSPathingFaceTarget::FACE_TARGET_POINT_HEADING : BSPathingFaceTarget::FACE_TARGET_POINT,
                        aTargetPoint,
                        0.0f,
                        afAngleTolerance,
                        afAngleTolerance);
                    spRotateRequest->Goal.SetFaceTarget(faceTarget);
                    pSetGoal->SetGoal(spRotateRequest);
                }
            }
        }
    }
    return !bComplete;
}
}   // namespace ns_ActorMover_RequestRotateActor_NiPoint3_BSTSmartPointer

// @f4 0x140f21f20  game/ai/movement/ActorMover.cpp:1127
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ActorMover_AddFurnitureExitOptionalPathStarts {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
namespace DirectX {
    typedef __m128 XMVECTOR;
    __declspec(align(16)) struct XMVECTORF32 {
        union {
            float f[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };
    __declspec(align(16)) struct XMVECTORI32 {
        union {
            int i[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };
    extern const XMVECTORF32 g_XMIdentityR2;
    extern const XMVECTORF32 g_XMIdentityR3;
    extern const XMVECTORF32 g_XMNegateX;
    extern const XMVECTORI32 g_XMMask3;
    extern const XMVECTORI32 g_XMMaskW;
    __declspec(align(16)) struct XMMATRIX {
        XMVECTOR r[4];
        XMMATRIX() {}
    };
    const float XM_PI = 3.141592654f;
    const float XM_2PI = 6.283185307f;
    const float XM_1DIV2PI = 0.159154943f;
    const float XM_PIDIV2 = 1.570796327f;
    inline void XMScalarSinCos(float* pSin, float* pCos, float Value)
    {
        float quotient = XM_1DIV2PI * Value;
        if (Value >= 0.0f)
            quotient = (float)((int)(quotient + 0.5f));
        else
            quotient = (float)((int)(quotient - 0.5f));
        float y = Value - XM_2PI * quotient;
        float sign;
        if (y > XM_PIDIV2) {
            y = XM_PI - y;
            sign = -1.0f;
        } else if (y < -XM_PIDIV2) {
            y = -XM_PI - y;
            sign = -1.0f;
        } else {
            sign = +1.0f;
        }
        float y2 = y * y;
        *pSin = (((((-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f) * y2 + 0.0083333310f) * y2 - 0.16666667f) * y2 + 1.0f) * y;
        float p = ((((-2.6051615e-07f * y2 + 2.4760495e-05f) * y2 - 0.0013888378f) * y2 + 0.041666638f) * y2 - 0.5f) * y2 + 1.0f;
        *pCos = sign * p;
    }
    inline XMMATRIX XMMatrixRotationZ(float Angle)
    {
        float SinAngle;
        float CosAngle;
        XMScalarSinCos(&SinAngle, &CosAngle, Angle);
        XMVECTOR vSin = _mm_set_ss(SinAngle);
        XMVECTOR vCos = _mm_set_ss(CosAngle);
        vCos = _mm_unpacklo_ps(vCos, vSin);
        XMMATRIX M;
        M.r[0] = vCos;
        vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
        vCos = _mm_mul_ps(vCos, g_XMNegateX);
        M.r[1] = vCos;
        M.r[2] = g_XMIdentityR2;
        M.r[3] = g_XMIdentityR3;
        return M;
    }
}
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    AlignedPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    const AlignedPoint3A& operator=(const AlignedPoint3A& pt) { _mm_store_ps(&x, pt); return *this; }
    operator __m128() const { return _mm_load_ps(&x); }
    AlignedPoint3A operator+(const AlignedPoint3A& pt) const { return AlignedPoint3A(_mm_add_ps(*this, pt)); }
    AlignedPoint3A operator*(float f) const { return AlignedPoint3A(_mm_mul_ps(*this, _mm_set1_ps(f))); }
};
class NiMatrix3 {
public:
    void SetRows(const DirectX::XMMATRIX& kMatrix)
    {
        *reinterpret_cast<__m128*>(&m_pEntry[0]) = kMatrix.r[0];
        *reinterpret_cast<__m128*>(&m_pEntry[1]) = kMatrix.r[1];
        *reinterpret_cast<__m128*>(&m_pEntry[2]) = kMatrix.r[2];
    }
    void MakeZRotation(float fAngle) { SetRows(DirectX::XMMatrixRotationZ(-fAngle)); }
    float GetEntry(unsigned r, unsigned c) const { return m_pEntry[r].m_pt[c]; }
    AlignedPoint3A TransformVector(const NiPoint3& pt) const {
        AlignedPoint3A kResult;
        kResult.x = pt.x * m_pEntry[0].m_pt[0] + pt.y * m_pEntry[1].m_pt[0] + pt.z * m_pEntry[2].m_pt[0];
        kResult.y = pt.x * m_pEntry[0].m_pt[1] + pt.y * m_pEntry[1].m_pt[1] + pt.z * m_pEntry[2].m_pt[1];
        kResult.z = pt.x * m_pEntry[0].m_pt[2] + pt.y * m_pEntry[1].m_pt[2] + pt.z * m_pEntry[2].m_pt[2];
        return kResult;
    }
    bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;
    NiPoint4 m_pEntry[3];
};
// Q14: a by-value wrapper around a vector and its product. The first row of the transform product below goes through it
// and the other rows do not; the form is chosen for the operand order, not known from the game
struct NiSimd { __m128 m; };
static inline __m128 Mul(NiSimd a, NiSimd b) { return _mm_mul_ps(a.m, b.m); }
class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}
    NiTransform operator*(const NiTransform& xform) const
{
  struct { __m128 r0, r1, r2, t; } tmp;
  const NiSimd r0 = { _mm_load_ps(m_Rotate.m_pEntry[0].m_pt) };
  const NiSimd r1 = { _mm_load_ps(m_Rotate.m_pEntry[1].m_pt) };
  const NiSimd r2 = { _mm_load_ps(m_Rotate.m_pEntry[2].m_pt) };
  const __m128 x0 = _mm_load_ps(xform.m_Rotate.m_pEntry[0].m_pt);
  const __m128 x1 = _mm_load_ps(xform.m_Rotate.m_pEntry[1].m_pt);
  const NiSimd xr0 = { _mm_shuffle_ps(x0, x0, 0x00) };
  const NiSimd yr0 = { _mm_shuffle_ps(x0, x0, 0x55) };
  const NiSimd zr0 = { _mm_shuffle_ps(x0, x0, 0xaa) };
  tmp.r0 = Mul(xr0, r0);
  tmp.r0 = _mm_add_ps(tmp.r0, Mul(yr0, r1));
  tmp.r0 = _mm_add_ps(tmp.r0, Mul(zr0, r2));
  const __m128 x2 = _mm_load_ps(xform.m_Rotate.m_pEntry[2].m_pt);
  tmp.r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(x1, x1, 0x00), r0.m), _mm_mul_ps(_mm_shuffle_ps(x1, x1, 0x55), r1.m)), _mm_mul_ps(_mm_shuffle_ps(x1, x1, 0xaa), r2.m));
  tmp.r2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(x2, x2, 0x00), r0.m), _mm_mul_ps(_mm_shuffle_ps(x2, x2, 0x55), r1.m)), _mm_mul_ps(_mm_shuffle_ps(x2, x2, 0xaa), r2.m));
  const __m128 t = _mm_load_ps(&xform.m_Translate.x);
  const __m128 o = _mm_load_ps(&m_Translate.x);
  tmp.t = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(t, t, 0x00), r0.m), _mm_mul_ps(_mm_shuffle_ps(t, t, 0x55), r1.m)), _mm_mul_ps(_mm_shuffle_ps(t, t, 0xaa), r2.m));
  const __m128 w = _mm_and_ps(t, DirectX::g_XMMaskW);
  tmp.t = _mm_or_ps(_mm_and_ps(tmp.t, DirectX::g_XMMask3), w);
  tmp.t = _mm_add_ps(_mm_mul_ps(tmp.t, _mm_shuffle_ps(o, o, 0xff)), _mm_and_ps(o, DirectX::g_XMMask3));
  NiTransform result;
  _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, tmp.r0);
  _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, tmp.r1);
  _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, tmp.r2);
  _mm_store_ps(&result.m_Translate.x, tmp.t);
  return result;
}
    AlignedPoint3A operator*(const NiPoint3& kPoint) const
    {
        AlignedPoint3A kResult;
        kResult = m_Rotate.TransformVector(kPoint) * m_fScale + m_Translate;
        return kResult;
    }
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiQuaternion {
public:
    void FromEulerAnglesXYZ(float fX, float fY, float fZ);
    void ToRotation(NiMatrix3& mat) const;
    float m_fW, m_fX, m_fY, m_fZ;
};
class TESFurniture;
class TESObjectREFR;
class Actor;
class ReferenceKeywordInterface {
public:
    virtual void unk_vfunc_000();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const;
};
class TESForm {
public:
    virtual void unk_vfunc_000();
    virtual void unk_vfunc_001();
    virtual void unk_vfunc_002();
    virtual void unk_vfunc_003();
    virtual void unk_vfunc_004();
    virtual void unk_vfunc_005();
    virtual void unk_vfunc_006();
    virtual void unk_vfunc_007();
    virtual void unk_vfunc_008();
    virtual void unk_vfunc_009();
    virtual void unk_vfunc_00a();
    virtual void unk_vfunc_00b();
    virtual void unk_vfunc_00c();
    virtual void unk_vfunc_00d();
    virtual void unk_vfunc_00e();
    virtual void unk_vfunc_00f();
    virtual void unk_vfunc_010();
    virtual void unk_vfunc_011();
    virtual void unk_vfunc_012();
    virtual void unk_vfunc_013();
    virtual void unk_vfunc_014();
    virtual void unk_vfunc_015();
    virtual void unk_vfunc_016();
    virtual void unk_vfunc_017();
    virtual void unk_vfunc_018();
    virtual void unk_vfunc_019();
    virtual void unk_vfunc_01a();
    virtual void unk_vfunc_01b();
    virtual void unk_vfunc_01c();
    virtual void unk_vfunc_01d();
    virtual void unk_vfunc_01e();
    virtual void unk_vfunc_01f();
    virtual void unk_vfunc_020();
    virtual void unk_vfunc_021();
    virtual void unk_vfunc_022();
    virtual void unk_vfunc_023();
    virtual void unk_vfunc_024();
    virtual void unk_vfunc_025();
    virtual void unk_vfunc_026();
    virtual void unk_vfunc_027();
    virtual void unk_vfunc_028();
    virtual void unk_vfunc_029();
    virtual void unk_vfunc_02a();
    virtual void unk_vfunc_02b();
    virtual void unk_vfunc_02c();
    virtual void unk_vfunc_02d();
    virtual void unk_vfunc_02e();
    virtual void unk_vfunc_02f();
    virtual void unk_vfunc_030();
    virtual void unk_vfunc_031();
    virtual void unk_vfunc_032();
    virtual void unk_vfunc_033();
    virtual void unk_vfunc_034();
    virtual void unk_vfunc_035();
    virtual void unk_vfunc_036();
    virtual void unk_vfunc_037();
    virtual void unk_vfunc_038();
    virtual void unk_vfunc_039();
    virtual void unk_vfunc_03a();
    virtual void unk_vfunc_03b();
    virtual void unk_vfunc_03c();
    virtual void unk_vfunc_03d();
    virtual void unk_vfunc_03e();
    virtual void unk_vfunc_03f();
    virtual void unk_vfunc_040();
    virtual void unk_vfunc_041();
    virtual void unk_vfunc_042();
    virtual void unk_vfunc_043();
    virtual void unk_vfunc_044();
    virtual void unk_vfunc_045();
    virtual void unk_vfunc_046();
    virtual void unk_vfunc_047();
    virtual void unk_vfunc_048();
    uint64_t unk008, unk010, unk018;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void unk_vfunc_049();
    virtual void unk_vfunc_04a();
    virtual void unk_vfunc_04b();
    virtual void unk_vfunc_04c();
    virtual void unk_vfunc_04d();
    virtual void unk_vfunc_04e();
    virtual void unk_vfunc_04f();
    virtual void unk_vfunc_050();
    virtual void unk_vfunc_051();
    virtual void unk_vfunc_052();
    virtual void unk_vfunc_053();
    virtual void unk_vfunc_054();
    virtual void unk_vfunc_055();
    virtual void unk_vfunc_056();
    virtual void unk_vfunc_057();
    virtual void unk_vfunc_058();
    virtual void unk_vfunc_059();
    virtual void unk_vfunc_05a();
    virtual void unk_vfunc_05b();
    virtual void unk_vfunc_05c();
    virtual void unk_vfunc_05d();
    virtual void unk_vfunc_05e();
    virtual void unk_vfunc_05f();
    virtual void unk_vfunc_060();
    virtual void unk_vfunc_061();
    virtual void unk_vfunc_062();
    virtual void unk_vfunc_063();
    virtual void unk_vfunc_064();
    virtual void unk_vfunc_065();
    virtual void unk_vfunc_066();
    virtual float GetActorWidthOrRefDiameter() const;
    virtual void unk_vfunc_068();
    virtual void unk_vfunc_069();
    virtual void unk_vfunc_06a();
    virtual void unk_vfunc_06b();
    virtual void unk_vfunc_06c();
    virtual void unk_vfunc_06d();
    virtual void unk_vfunc_06e();
    virtual void unk_vfunc_06f();
    virtual void unk_vfunc_070();
    virtual void unk_vfunc_071();
    virtual void unk_vfunc_072();
    virtual void unk_vfunc_073();
    virtual void unk_vfunc_074();
    virtual void unk_vfunc_075();
    virtual void unk_vfunc_076();
    virtual void unk_vfunc_077();
    virtual void unk_vfunc_078();
    virtual void unk_vfunc_079();
    virtual void unk_vfunc_07a();
    virtual void unk_vfunc_07b();
    virtual void unk_vfunc_07c();
    virtual void unk_vfunc_07d();
    virtual void unk_vfunc_07e();
    virtual void unk_vfunc_07f();
    virtual void unk_vfunc_080();
    virtual void unk_vfunc_081();
    virtual void unk_vfunc_082();
    virtual void unk_vfunc_083();
    virtual void unk_vfunc_084();
    virtual void unk_vfunc_085();
    virtual void unk_vfunc_086();
    virtual void unk_vfunc_087();
    virtual void unk_vfunc_088();
    virtual void unk_vfunc_089();
    virtual void unk_vfunc_08a();
    virtual void unk_vfunc_08b();
    virtual void unk_vfunc_08c();
    virtual void unk_vfunc_08d();
    virtual void unk_vfunc_08e();
    virtual void unk_vfunc_08f();
    virtual void unk_vfunc_090();
    virtual const TESRace* GetVisualsRace() const;
    uint64_t unk030, unk038, unk040, unk048;
    ReferenceKeywordInterface keywords;
    uint64_t unk058, unk060, unk068, unk070, unk078, Goal_Location_usTriangle, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    NiPoint3 angle;
    unsigned locationFlags;
    NiPoint3 location;
    TESFurniture* baseFurniture;
    uint64_t unk0e8, unk0f0, unk0f8, unk100, unk108;
    bool IsFurniture() const;
    float GetScale() const;
};
class Actor : public TESObjectREFR {
public:
    uint64_t unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    AIProcess* pCurrentProcess;
    SEX GetAnimationSex() const;
};
class BSFurnitureMarker {
public:
    NiPoint3 position;
    BGSKeyword* actorKeyword;
    float heading;
    unsigned allowedAnimations;
};
class TESFurniture {
public:
    const BSFurnitureMarker* GetMarker(unsigned);
};
struct FurnitureHandle {
    unsigned bits;
    FurnitureHandle() {}
    explicit FurnitureHandle(unsigned value) : bits(value) {}
};
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
    bool IsValid(unsigned int aiAge) const { return (iHandleEntryBits & 0x4000000) && (iHandleEntryBits & 0x3e00000) == aiAge; }
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// The object a handle refers to (GetSmartPointer of the handle manager).
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const FurnitureHandle& arHandle, NiPointer<TESObjectREFR>& arspSmartPointerOut)
{
    if (arHandle.bits)
    {
        const unsigned int uiEntryIndex = arHandle.bits & 0x1fffff;
        const unsigned int uiEntryAge = arHandle.bits & 0x3e00000;
        const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        arspSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
        {
            arspSmartPointerOut = 0;
        }
    }
    else
    {
        arspSmartPointerOut = 0;
    }
    return arspSmartPointerOut != 0;
}
extern "C" FurnitureHandle* AIProcess_GetOccupiedFurniture(AIProcess*, FurnitureHandle*);
extern "C" unsigned AIProcess_GetOccupiedFurnitureMarkerID(AIProcess*);
extern "C" const BGSKeyword* InteractionUtils_GetFurnitureAllowExitThroughGeometryKeyword();
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned reserve)
    {
        const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        this->InitialReserve(allocator, reserve, sizeof(T));
    }
    ~BSScrapArray() { Release(); }
    void Release()
    {
        T* p = static_cast<T*>(this->QBuffer());
        if (p) {
            DestroyItems(p, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
    void DestroyItems(T* p, unsigned count)
    {
        for (unsigned i = 0; i < count; ++i, ++p)
            p->~T();
    }
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};
extern const BSFixedString FixedStrings_strSyncFootLeftEvent, FixedStrings_strSyncFootRightEvent;
struct EVENT_COLLECT_FILTER {
    unsigned animationFilter;
    bool defaultCheckConditions;
    explicit EVENT_COLLECT_FILTER(unsigned);
};
class BGSAnimationSubGraphDataSingleton {
public:
    enum Role { kFurniture = 2 };
};
namespace AnimationSystemUtils {
    struct UtilsClipData {
        uint64_t unk00, unk08, unk10, unk18;
        ~UtilsClipData();
    };
    bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData>&, const BSFixedString&, float&, bool);
    bool GetAnimationEndpoint(float, const BSScrapArray<UtilsClipData>&, NiPoint3&, NiPoint3&, float&,
                             NiPoint3&, NiPoint3&, NiPoint3&, NiPoint3&);
}
namespace InteractionUtils {
    struct InteractionData {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> clips;
        void* interaction;
        BSFixedString eventName;
        void* eventData;
    };
    bool CollectInteractionData(const TESRace&, SEX, bool, BGSAnimationSubGraphDataSingleton::Role, unsigned,
                                const TESObjectREFR*, const TESObjectREFR&, const EVENT_COLLECT_FILTER*,
                                BSScrapArray<InteractionData>&);
}
namespace InteractionUtils {
    bool SphereCast(const NiPoint3& arStart, const NiPoint3& arEnd, bool, const TESObjectREFR& arRef, float, float, bool,
                    TESObjectREFR**, bool);
}
class BSPathingLocation {
public:
    NiPoint3 position;
    const BSNavmeshInfo* navMesh;
    const void* navMeshes;
    BSPathingCell* cell;
    unsigned short triangle;
    unsigned char flags;
    unsigned char clientData;
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
};
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectREFR*);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
class BSPathingRequest {
public:
    uint64_t unk000, unk008;
    BSPathingLocation start;
    float startAngle;
    uint32_t unk044;
    uint64_t unk048, unk050;
    NiPoint3 goal;
    uint32_t unk064;
    uint64_t unk068, unk070, unk078;
    uint16_t Goal_Location_usTriangle;
    unsigned char requestFlags;
    uint8_t Goal_Location_uiClientData;
    uint32_t unk084, unk088;
    float goalRadius;
    uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8,
        unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    bool useImmediateStart, useFurnitureExit;
    void AddOptionalStart(const BSPathingLocation& arLocation, bool abUseAngle, float afAngle, bool abWalk);
    void SetStart(const BSPathingLocation& location)
    {
        const unsigned char clientData = start.clientData;
        start = location;
        start.clientData = clientData;
    }
    void SetStartAngle(float afAngle)
    {
        startAngle = afAngle;
        unsigned char& flags = start.clientData;
        flags &= ~2;
        flags |= 1;
    }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pointer;
    T* operator->() const { return pointer; }
};
class ActorMover {
public:
    static void AddFurnitureExitOptionalPathStarts(
        Actor&, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&, bool);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
// src: PC_PDB_2019 0x140f21f20
void ActorMover::AddFurnitureExitOptionalPathStarts(
    Actor& arActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
    bool abPreferWalkingExits)
{
    AIProcess* const pProcess = arActor.pCurrentProcess;
    FurnitureHandle hOccupied;
    FurnitureHandle hFurniture(pProcess ? FurnitureHandle(*AIProcess_GetOccupiedFurniture(pProcess, &hOccupied)) :
                                          FurnitureHandle(BSUntypedPointerHandle_21_5_hNull));
    NiPointer<TESObjectREFR> spfurniture;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hFurniture, spfurniture);
    if (!spfurniture)
        return;
    bool bPreferWalkingExits = abPreferWalkingExits;
    bool bNeedStart = true;
    bool bWalks;
    bool bUseStart;
    bool bHaveBackup = false;
    bool bBackupWalks = false;
    float fbackupAngle = 0.0f;
    NiPoint3 backupPoint(NiPoint3::ZERO);
    TESFurniture* pFurniture;
    const BSFurnitureMarker* pMarker;
    if (spfurniture->IsFurniture() && (pFurniture = spfurniture->baseFurniture) != 0 &&
        (pMarker = pFurniture->GetMarker(AIProcess_GetOccupiedFurnitureMarkerID(pProcess))) != 0) {
        EVENT_COLLECT_FILTER filter(pMarker->allowedAnimations);
        {
        NiTransform furnXForm;
        furnXForm.m_Rotate.MakeZRotation(spfurniture->angle.z);
        furnXForm.m_Translate = spfurniture->location;
        // Q14: the scale is set again, here and for the two transforms below, although the constructor sets it
        furnXForm.m_fScale = 1.0f;
        BSScrapArray<InteractionUtils::InteractionData> exitData(9);
            const TESRace* pRace = arActor.GetVisualsRace();
            if (pRace)
                InteractionUtils::CollectInteractionData(*pRace, arActor.GetAnimationSex(), false,
                    BGSAnimationSubGraphDataSingleton::kFurniture, 0x4a, &arActor, *spfurniture, &filter, exitData);
            if (bPreferWalkingExits) {
                bPreferWalkingExits = false;
                float ftime;
                for (unsigned i = 0; i < exitData.size; ++i) {
                    if (AnimationSystemUtils::GetEventTimeFromClipData(exitData[i].clips, FixedStrings_strSyncFootLeftEvent, ftime, false) ||
                        AnimationSystemUtils::GetEventTimeFromClipData(exitData[i].clips, FixedStrings_strSyncFootRightEvent, ftime, false)) {
                        bPreferWalkingExits = true;
                        break;
                    }
                }
            }
            for (unsigned i = 0; i < exitData.size; ++i) {
                NiTransform markerXForm;
                markerXForm.m_Translate = pMarker->position;
                markerXForm.m_Rotate.MakeZRotation(pMarker->heading);
                markerXForm.m_fScale = 1.0f;
                float fendTime = 0.0f;
                NiPoint3 endPoint(NiPoint3::ZERO);
                NiPoint3 endRotation(NiPoint3::ZERO);
                NiPoint3 startVelocity(NiPoint3::ZERO);
                NiPoint3 endVelocity(NiPoint3::ZERO);
                NiPoint3 startRotationSpeed(NiPoint3::ZERO);
                NiPoint3 endRotationSpeed(NiPoint3::ZERO);
                NiPoint3 startPt;
                if (!AnimationSystemUtils::GetAnimationEndpoint(arActor.GetScale(), exitData[i].clips, endPoint,
                        endRotation, fendTime, startVelocity, endVelocity, startRotationSpeed, endRotationSpeed))
                    continue;
                NiTransform idleXForm;
                idleXForm.m_Translate = endPoint;
                NiQuaternion quat;
                quat.FromEulerAnglesXYZ(endRotation.x, endRotation.y, endRotation.z);
                quat.ToRotation(idleXForm.m_Rotate);
                idleXForm.m_fScale = 1.0f;
                const NiTransform endPointXForm = furnXForm * markerXForm * idleXForm;
                float fangleZ, fangleX, fangleY;
                endPointXForm.m_Rotate.ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
                float funused = 0.0f;
                if (AnimationSystemUtils::GetEventTimeFromClipData(exitData[i].clips, FixedStrings_strSyncFootLeftEvent, funused, false) ||
                    AnimationSystemUtils::GetEventTimeFromClipData(exitData[i].clips, FixedStrings_strSyncFootRightEvent, funused, false)) {
                    bWalks = true;
                    const BSPathingRequest* pRequest = aspRequest.pointer;
                    const float fdx = pRequest->goal.x - pRequest->start.position.x;
                    const float fdy = pRequest->goal.y - pRequest->start.position.y;
                    const float fdist = idleXForm.m_Translate.Length() + pRequest->goalRadius;
                    if (fdist * fdist >= fdy * fdy + fdx * fdx) {
                        bUseStart = false;
                        if (!bNeedStart)
                            continue;
                    } else {
                        bUseStart = true;
                    }
                } else {
                    bWalks = false;
                    bUseStart = true;
                }
                if (!spfurniture->keywords.HasKeyword(InteractionUtils_GetFurnitureAllowExitThroughGeometryKeyword(), 0)) {
                    // Q14: the point is converted to its unaligned type before it is assigned
                    startPt = NiPoint3(furnXForm * pMarker->position);
                    if (InteractionUtils::SphereCast(startPt, endPointXForm.m_Translate, false, *spfurniture,
                            arActor.GetActorWidthOrRefDiameter(), 0.0f, false, 0, false))
                        continue;
                }
                if (!bWalks && bPreferWalkingExits)
                    continue;
                if (bNeedStart) {
                    if (bUseStart) {
                        aspRequest->SetStart(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(endPointXForm.m_Translate, &arActor));
                        if (bWalks) {
                            aspRequest->SetStartAngle(fangleZ);
                            aspRequest->start.clientData |= 8;
                        }
                        bNeedStart = false;
                    } else {
                        backupPoint = endPointXForm.m_Translate;
                        fbackupAngle = fangleZ;
                        bHaveBackup = true;
                        bBackupWalks = bWalks;
                    }
                } else if (bWalks) {
                    aspRequest->AddOptionalStart(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(endPointXForm.m_Translate, &arActor),
                        true, fangleZ, true);
                } else {
                    aspRequest->AddOptionalStart(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(endPointXForm.m_Translate, &arActor),
                        false, -1.0f, false);
                }
            }
        }
        if (!bNeedStart || bHaveBackup) {
            if (bNeedStart) {
                aspRequest->SetStart(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(backupPoint, &arActor));
                if (bBackupWalks)
                    aspRequest->SetStartAngle(fbackupAngle);
            }
            aspRequest->useImmediateStart = false;
            aspRequest->useFurnitureExit = true;
            return;
        }
    }
    if (bPreferWalkingExits)
        AddFurnitureExitOptionalPathStarts(arActor, aspRequest, false);
    else
        aspRequest->requestFlags |= 2;
}
}   // namespace ns_ActorMover_AddFurnitureExitOptionalPathStarts
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

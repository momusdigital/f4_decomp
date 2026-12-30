// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "AITimeStamp.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include <float.h>
#include "shared/HandleManager.h"
#include "shared/IProcedureTreeExecState.h"
#include "SEX.h"
#include "types/TESRace.h"
#include "types/PackageTarget.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshInfo.h"
#include "types/Calendar.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/BSPathingNode.h"

// @f4 0x1406f46d0  shared/ai/BGSProcedureSandbox.cpp:2911
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BGSProcedureSandboxExecState_ProcessHigh {
// src: PC_PDB_2019 0x1406f46d0 (function name, parameter and local names, class layouts)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Private stand-ins until include/ has the types.

class Actor;
class AIProcess;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

template <class THandleObject, class THandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};


namespace BGSSandbox
{
    enum STATE { STATE_START = 0, STATE_CHOOSE = 1, STATE_APPROACH = 2, STATE_ACTIVE = 3, STATE_FIND_FURNITURE = 4 };
    enum PROCEDURE { PROCEDURE_SIT = 0, PROCEDURE_SLEEP = 1, PROCEDURE_EAT = 2, PROCEDURE_IDLE = 3, PROCEDURE_WANDER = 4, PROCEDURE_IDLE_MARKER = 5, PROCEDURE_DIALOGUE = 6 };
}

extern float fSandBoxRadiusHysteresis_uValue_str;
extern const float BSPathingRequest_fDefaultActorRadiusC;
extern float fSandBoxDelayEvalSeconds_uValue_str;
extern float AITimer_fTimer;
extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context

void* AllocateDefaultAlignedBytes(size_t auiSize);

template<class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject) { if (apObject) _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); return apObject; }   // Q14: the engine's intrusive count, written through its field
    static void Release(T* apObject)   // Q14: as above
    {
        if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
};

template<class T, template<class> class Traits> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr) { Traits<T>::Acquire(arRhs.pPtr); }
    ~BSTSmartPointer() { Traits<T>::Release(pPtr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = Traits<T>::Acquire(arRhs.pPtr);
            Traits<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apObject);
    void reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            Traits<T>::Release(pOld);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};


class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    void SetSandboxClientData()
    {
        uiClientData &= ~1;
        uiClientData |= 2;
    }
    unsigned char uiClientData;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pBuffer = static_cast<T*>(Allocator::QBuffer());
        if (pBuffer)
        {
            const unsigned int uiCount = size;   // Q14: the item count is read once
            for (unsigned int i = 0; i < uiCount; ++i)
                pBuffer[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return Allocator::QBuffer()[auiIndex]; }
};

class BSPathingGoal
{
public:
    BSPathingLocation Location;
    float fHeading;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetClassType() const;

    unsigned int uiRefCount;
    uint32_t unknown00c;
    BSPathingGoal kGoal;
    uint64_t unknown048;
    uint64_t unknown050;
    BSPathingLocation kStart;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t ActorAttributes_spLockData_pPtr;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t spDefaultParameters_pPtr;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    BSTArray<BSPathingGoal, BSTArrayHeapAllocator> AlternateGoalsA;
    uint64_t unknown138;
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
};

namespace PathingRequestClosePoint
{
    unsigned int GetClassType();
}
namespace PathingRequestStopMoving
{
    unsigned int GetClassType();
}

class BSPathingNode
{
public:
    BSPathingLocation Location;
    uint64_t spActionAtNode_pPtr;
    NiPoint3 Tangent;
    uint32_t unknown044;
};

class BSPathingSolution
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    float ComputeDetailedPathLength() const;
    // Q14: the first and the last node of the path, or none
    BSPathingNode* GetFirstNode() { return CurrentPathingNodes.QSize() == 0 ? 0 : &CurrentPathingNodes[0]; }
    BSPathingNode* GetLastNode() { return CurrentPathingNodes.QSize() == 0 ? 0 : &CurrentPathingNodes[CurrentPathingNodes.QSize() - 1]; }

    unsigned int uiRefCount;
    uint32_t unknown004;
    uint64_t unknown008[17];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

// The curve between two path nodes, from their positions and tangents.
class BSPathingSpline
{
public:
    BSPathingSpline();
    void SetKeys(const NiPoint3& arPoint0, const NiPoint3& arTangent0, const NiPoint3& arPoint1, const NiPoint3& arTangent1, bool abUnknown);
    // @f4-second-body 0x1406c7e70
    void Interpolate(float afTime, NiPoint3& arPoint)
    {
        const NiPoint3 kFirst = A * afTime;
        const NiPoint3 kSecond = (kFirst + B) * afTime;
        arPoint = (kSecond + C) * afTime;
        if (fPlaneScale != 3.402823466e+38f)
            arPoint.z = (arPoint.x * PlaneNormal.x + arPoint.y * PlaneNormal.y) * PlaneNormal.z * fPlaneScale;
        arPoint += D;
    }

    NiPoint3 A;
    NiPoint3 B;
    NiPoint3 C;
    NiPoint3 D;
    NiPoint3 PlaneNormal;
    float fPlaneScale;
};

class BSActorPathingMessage
{
public:
    BSActorPathingMessage();

    int eResult;
    uint32_t unknown004;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
};

// The allocator holds the buffer and comes before the size.  layout: ??_GBSActorPathingMessageQueue 0x14000da30
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    void* QBuffer() { return (uiLocalCapacity & 0x80000000) ? LocalBuffer : pHeapBuffer; }

    unsigned int uiLocalCapacity;
    union
    {
        void* pHeapBuffer;
        unsigned char LocalBuffer[24];
    };
};

class BSActorPathingMessageArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase   // BSTSmallArray<BSActorPathingMessage, 1>
{
public:
    ~BSActorPathingMessageArray()
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

class BSActorPathingMessageQueue
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    bool TryPop(BSActorPathingMessage& arMessage);

    unsigned int uiRefCount;
    BSActorPathingMessageArray kMessages;
};


// Q14: the engine's scoped write lock (locks at construction, unlocks a held lock at scope exit)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class ExtraDataList
{
public:
    uint64_t unknown000;
    uint64_t ExtraData_pHead;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    BSReadWriteLock kLock;
};

class TESFormStandIn
{
public:
    virtual ~TESFormStandIn();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknown190();
    virtual void unknown198();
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
    virtual void unknown260();
    virtual void unknown268();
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
    virtual void unknown380();
    virtual void unknown388();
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
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESRace* GetVisualsRace() const;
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
    virtual void unknown508();
    virtual void unknown510();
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
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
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
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESFormStandIn, public BSHandleRefObject
{
public:
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t pSinksA_pBuffer;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    TESObjectCELL* pParentCell;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t data_pObjectReference;
    uint64_t unknown0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* pExtraList;
    uint64_t unknown108;
};

class MagicTargetStandIn
{
public:
    virtual ~MagicTargetStandIn();
    uint64_t unknown008;
    uint64_t unknown010;
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void unknownState008();
    virtual void unknownState010();
    virtual void unknownState018();
    virtual void unknownState020();
    virtual void unknownState028();
    virtual void unknownState030();
    virtual void unknownState038();
    virtual void unknownState040();
    virtual void unknownState048();
    virtual void unknownState050();
    virtual void unknownState058();
    virtual void unknownState060();
    virtual void unknownState068();
    virtual void unknownState070();
    virtual void unknownState078();
    virtual void unknownState080();
    virtual void unknownState088();
    virtual void unknownState090();
    virtual void unknownState098();
    virtual void unknownState0a0();
    virtual void unknownState0a8();
    virtual void unknownState0b0();
    virtual void unknownState0b8();
    virtual void unknownState0c0();
    virtual void unknownState0c8();
    virtual void unknownState0d0();
    virtual void unknownState0d8();
    virtual void unknownState0e0();
    virtual void unknownState0e8();
    virtual void unknownState0f0();
    virtual void unknownState0f8();
    virtual void unknownState100();
    virtual void unknownState108();
    virtual void unknownState110();
    virtual void unknownState118();
    virtual unsigned int GetSitSleepState() const;
    uint64_t unknown008;
};

class MovementControllerNPC;
class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
    virtual void SetGoal();
    virtual void SetRequestRestrictions();
    virtual void SetPathingSolution(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);

    static const BSFixedString TypeString;
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void unknown010();
    virtual IMovementSetGoal* QueryInterface(const BSFixedString& arType);
};

class Actor : public TESObjectREFR, public MagicTargetStandIn, public ActorState
{
public:
    void GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) const;
    bool IsWaitingOnPath() const;
    bool IsPathing() const;
    bool DidPathingFail() const;
    bool IsPathingComplete() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest, const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afSpeed, BSPathingAvoidNodeArray* apAvoidNodes, bool abUnknown);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool IsInSittingSleepingState(bool abUnknown);
    void InitiateMovementBlockedPackage();
    SEX GetAnimationSex() const;

    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t pSinksA_pBuffer;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    uint64_t unknown1c8;
    uint64_t unknown1d0;
    uint64_t unknown1d8;
    uint64_t unknown1e0;
    uint64_t unknown1e8;
    uint64_t unknown1f0;
    uint64_t unknown1f8;
    uint64_t unknown200;
    uint64_t unknown208;
    uint64_t unknown210;
    uint64_t unknown218;
    uint64_t unknown220;
    uint64_t unknown228;
    uint64_t unknown230;
    uint64_t unknown238;
    uint64_t unknown240;
    uint64_t unknown248;
    uint64_t unknown250;
    uint64_t unknown258;
    uint64_t unknown260;
    uint64_t unknown268;
    uint64_t unknown270;
    uint64_t unknown278;
    uint64_t unknown280;
    uint64_t unknown288;
    uint64_t unknown290;
    uint64_t unknown298;
    uint64_t unknown2a0;
    uint64_t unknown2a8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unknown2b8;
    uint64_t unknown2c0;
    uint64_t unknown2c8;
    uint64_t unknown2d0;
    uint64_t unknown2d8;
    uint64_t unknown2e0;
    uint64_t unknown2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* pCurrentProcess;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone() const;
    virtual void RecycleChildren() const;
    virtual void IsInSameSpaceAs() const;
    virtual void GetRefDistanceSqFrom() const;
    virtual void IsRefAt() const;
    virtual void GetOrientation() const;
    virtual const NiPoint3* GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetRadius() const;
    virtual float GetMinSpeed() const;
};

class AIProcess
{
public:
    const IAIWorldLocation* GetSandboxLocation() const;
    void SetSandboxLocation(const IAIWorldLocation* apLocation);
    bool StopCurrentIdle(Actor& arActor, bool abUnknown1, bool abUnknown2);
    void DelayPackAndProcEval(float afDelay);
    void SetActorsAnimation(Actor* apActor, int aiAnimation, bool abUnknown);
    ObjectRefHandle GetOccupiedFurniture() const;
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }   // Q14: the cell's interior flag bit
    uint64_t unknown000;
    uint64_t SourceFiles_pArray;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t strFullName_StringData_pData;
    uint64_t unknown030;
    uint64_t unknown038;
    unsigned char cCellFlags;
};

class Pathing;
TESObjectCELL* Pathing_GetCell(Pathing* apPathing, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arspCell);
TESWorldSpace* Pathing_GetWorldSpace(Pathing* apPathing, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arspCell);
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;

extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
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

    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

template<class TManager> class BSPointerHandleSmartPointer;
// Q14: our own stand-in for the engine's handle smart pointer (the look-up fills the pointer when it is built)
template<class T, class TManager> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, TManager> > : public NiPointer<T>
{
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
};
typedef BSPointerHandleSmartPointer<RefHandleManager> RefSmartPointer;

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class SubgraphIdentifier
{
public:
    SubgraphIdentifier* SubgraphIdentifier_ctor_BSSubGraphDataTypes();   // Q14: the default constructor, called through its address name (the map has no constructor name)
    uint64_t uiIdentifier;
};

namespace InteractionUtils
{
    struct EntryPoint
    {
        NiPoint3 kLocation;
        const void* pFurnitureMarker;
        SubgraphIdentifier kSubgraph;
        float fHeading;
        float fOffsetY;
        float fOffsetZ;
    };

    struct MarkerData
    {
        unsigned int uiMarkerIndex;
        BSScrapArray<EntryPoint> EntryPointsA;
    };

    bool GetAllAvailableEntryPoints(TESObjectREFR& arRef, const TESRace& arRace, SEX aeSex, bool abUnknown1, bool abUnknown2, TESObjectREFR& arFurniture, BSScrapArray<MarkerData>& arMarkersA);
}

struct SandBoxTarget
{
    ObjectRefHandle hTarget;
    BGSSandbox::PROCEDURE eProcedure;
    unsigned int uiFailed;
    unsigned int uiFurnitureIndex;
    int iScore;
};

struct SandboxFurnitureInfo
{
    int iAttemptIndex;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    InteractionUtils::EntryPoint kEntry;
    unsigned int uiMarkerIndex;
    unsigned int uiTargetIndex;
    uint64_t unknown048;
};

class BGSProcessParams
{
public:
    Actor* pActor;
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& arParams, IProcedureTreeExecState& arExecState, bool abSuccessCompletesPackage)
        : rParams(arParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false), bSuccessCompletesPackage(abSuccessCompletesPackage)
    {
    }
    bool QFailed() const { return bNodeDone && !bNodeSucceeded; }
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext);
    void SetPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

class BGSProcedureEatExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext);
};

class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext, bool abUnknown);
    void SetTimeRemaining(float afTime);
};

class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext);
};

extern float fMaxFurnitureApproachAngleToMaintainSpeed_uValue_str;
extern float fFurnitureWalkingEntryMinAcceptableDistance_uValue_str;
extern float fApproximateDistanceToWalkSpeedFromStanding_uValue_str;

float GetAngleDelta(float afAngle1, float afAngle2);

namespace
{
    // Q14: takes the heading of a goal that has one of its own, when the path starts at that goal
    inline void CheckGoalHeading(const BSPathingLocation& arLocation, float afGoalHeading, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution, float& arfHeading, bool& arbHasClientGoal)
    {
        if ((arLocation.uiClientData & 3) == 1)
        {
            const BSPathingNode* pFirstNode = arspSolution->GetFirstNode();
            if (fabsf(arLocation.Location.x - pFirstNode->Location.Location.x) < 1.0f && fabsf(arLocation.Location.y - pFirstNode->Location.Location.y) < 1.0f)
                arfHeading = afGoalHeading;
            arbHasClientGoal = true;
        }
    }

    // True when the path neither turns too sharply at its ends nor is too long.
    // @f4-second-body 0x1406fb0b0
    bool PathIsSmooth(Actor* apActor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> aspSolution, float afHeading)
    {
        bool bSmooth = true;
        if (apActor && aspSolution && aspSolution->CurrentPathingNodes.QSize() > 1)
        {
            BSPathingSpline kSpline;
            const unsigned int uiNode = aspSolution->CurrentPathingNodes.QSize() - 2;
            const BSPathingNode& rNode = aspSolution->CurrentPathingNodes[uiNode];
            const BSPathingNode& rNextNode = aspSolution->CurrentPathingNodes[uiNode + 1];
            kSpline.SetKeys(rNode.Location.Location, rNode.Tangent, rNextNode.Location.Location, rNextNode.Tangent, false);
            NiPoint3 kPoint;
            kSpline.Interpolate(0.95f, kPoint);
            NiPoint3 kDirection;
            kDirection = aspSolution->GetLastNode()->Location.Location - kPoint;
            if (kDirection.x != 0.0f || kDirection.y != 0.0f)
            {
                if (fabsf(GetAngleDelta(afHeading, kDirection.GetZAngleFromVector())) >= fMaxFurnitureApproachAngleToMaintainSpeed_uValue_str)
                    bSmooth = false;
                bool bHasClientGoal = false;
                if (bSmooth)
                {
                    if (apActor->pCurrentProcess && apActor->pCurrentProcess->GetOccupiedFurniture().iBits != 0)
                    {
                        float fHeading = 3.402823466e+38f;
                        CheckGoalHeading(aspRequest->kGoal.Location, aspRequest->kGoal.fHeading, aspSolution, fHeading, bHasClientGoal);
                        for (unsigned int uiGoal = 0; uiGoal < aspRequest->AlternateGoalsA.QSize() && fHeading == 3.402823466e+38f; ++uiGoal)
                            CheckGoalHeading(aspRequest->AlternateGoalsA[uiGoal].Location, aspRequest->AlternateGoalsA[uiGoal].fHeading, aspSolution, fHeading, bHasClientGoal);
                        if (fHeading == 3.402823466e+38f)
                        {
                            if (bHasClientGoal)
                                bSmooth = false;
                        }
                        else
                        {
                            const BSPathingNode& rFirstNode = aspSolution->CurrentPathingNodes[0];
                            const BSPathingNode& rSecondNode = aspSolution->CurrentPathingNodes[1];
                            kSpline.SetKeys(rFirstNode.Location.Location, rFirstNode.Tangent, rSecondNode.Location.Location, rSecondNode.Tangent, false);
                            kSpline.Interpolate(0.1f, kDirection);
                            kDirection = kDirection - aspSolution->GetFirstNode()->Location.Location;
                            if ((kDirection.x != 0.0f || kDirection.y != 0.0f) && fabsf(GetAngleDelta(fHeading, kDirection.GetZAngleFromVector())) >= 0.7f)
                                bSmooth = false;
                        }
                    }
                    if (bSmooth)
                    {
                        float fMaxLength = fFurnitureWalkingEntryMinAcceptableDistance_uValue_str;
                        if (!bHasClientGoal)
                            fMaxLength += fApproximateDistanceToWalkSpeedFromStanding_uValue_str;
                        if (fMaxLength > aspSolution->ComputeDetailedPathLength())
                            bSmooth = false;
                    }
                }
            }
        }
        return bSmooth;
    }
}

// Q14: the thread's memory context, set for a scope
struct ScopedMemoryContext
{
    ScopedMemoryContext(unsigned int auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiOldContext; }

    unsigned int uiOldContext;
};

inline bool UsesFurniture(BGSSandbox::PROCEDURE aeProcedure)   // Q14: the furniture procedures (eat, wander, idle marker)
{
    switch (aeProcedure)
    {
    case BGSSandbox::PROCEDURE_EAT:
    case BGSSandbox::PROCEDURE_WANDER:
    case BGSSandbox::PROCEDURE_IDLE_MARKER:
        return true;
    default:
        return false;
    }
}

inline bool WorksWithoutTarget(BGSSandbox::PROCEDURE aeProcedure)   // Q14: the procedures that run without a target reference (eat, wander)
{
    switch (aeProcedure)
    {
    case BGSSandbox::PROCEDURE_EAT:
    case BGSSandbox::PROCEDURE_WANDER:
        return true;
    default:
        return false;
    }
}

inline float SqrLength(const NiPoint3& arPoint)
{
    return arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z;
}

inline float MaxFloat(float afA, float afB)   // Q14: the larger of two values, passed by value
{
    return afA > afB ? afA : afB;
}

inline AITimeStamp MakeTimeStamp(float afTime)   // Q14: a time stamp built from a time
{
    AITimeStamp kStamp;
    kStamp.fTimeStamp = afTime;
    return kStamp;
}

class BGSPackageDataRef
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t NameAndFlags;
    uint64_t Pointer;
};

class BGSProcedureSandboxExecState : public IProcedureTreeExecState
{
protected:
    bool UpdateIsActorAtLocation(Actor& arActor);
    unsigned int PickProcedure(BGSProcessContext& arContext, Actor& arActor, bool abUnknown1, unsigned int auiTarget, bool abUnknown2);
    bool ShouldPickNewProcedure(Actor* apActor);
    bool MoveToNextLocation(Actor& arActor);
    bool ForgetTargetAndPickProcedure(BGSProcessContext& arContext, Actor& arActor);
    void SetProcedureAndTarget(BGSProcessContext& arContext, BGSSandbox::PROCEDURE aeProcedure, ObjectRefHandle ahTarget);
    void ProcessHigh(BGSProcessContext& arContext);
private:
    bool GenerateAndSubmitPathRequestToRandomFurniture(Actor* apActor);

public:
    BGSSandbox::STATE eState;
    BSTArray<SandBoxTarget, BSTArrayHeapAllocator> PotentialTargets;
    BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator> PotentialFurnitures;
    const IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathToFurnitureQueue;
    int iNumPendingPathRequests;
    unsigned int uiBitFlag;
    BGSSandbox::PROCEDURE eProcedure;
    IProcedureTreeExecState* pProcedureExecState;
    BGSPackageDataRef TargetWrapper;
    float fProcedureDuration;
    float fLastTimeChanged;
    AITimeStamp NextTimeToChangeLocations;
    AITimeStamp NextTimeToScanWorld;
    AITimeStamp AtLocationLongEnough;
    int iIdleMarkers;
    float HeightUp;
    float HeightDown;
    ObjectRefHandle hCurrentTargetObject;
    unsigned char cCurrentTargetMarker;
    ObjectRefHandle hPrevTargetObject;
    unsigned int iActivityStartDay;
    float fActivityStartHour;
    float fActivityDuration;
    float fEnergy;
    float fMinWanderDist;
    int eActivity;
    unsigned char ucProcedureWeight[7];
    bool bStarted;
    bool bShouldPickNewProcedure;
    bool bChair;
    bool bBed;
    bool bWanderPreferred;
    bool bMightHaveNextLocation;
    bool bReservationWasStolen;
    bool bUseOwnedOnly;
    bool bSceneFiller;
};

inline float RemainingTime(float afTimeStamp)   // Q14: the time left until a stamp, against the current AI time
{
    return afTimeStamp - AITimer_fTimer;
}

// src: PC_PDB_2019 0x1406f46d0
void BGSProcedureSandboxExecState::ProcessHigh(BGSProcessContext& arContext)
{
    Actor* pActor = arContext.rParams.pActor;
    AIProcess* pProcess = pActor->pCurrentProcess;

    if (spPathRequest)
    {
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
        pActor->GetCurrentPathingRequest(spcurrentRequest);
        if (spPathRequest.pPtr != spcurrentRequest.pPtr && !pActor->IsWaitingOnPath())
        {
            if (spcurrentRequest && pActor->IsPathing())
            {
                unsigned int uiClassType = spcurrentRequest->GetClassType();
                if (uiClassType != PathingRequestClosePoint::GetClassType() && uiClassType != PathingRequestStopMoving::GetClassType())
                    spPathRequest.reset();
            }
            else
            {
                spPathRequest.reset();
            }
        }
    }

    if (pProcess)
    {
        float fRadius = pLocation->GetRadius();
        if (!pActor->pCurrentProcess->GetSandboxLocation())
            pActor->pCurrentProcess->SetSandboxLocation(pLocation);
        bool bAtLocation = UpdateIsActorAtLocation(*pActor);
        RefSmartPointer sptarget((ObjectRefHandle(hCurrentTargetObject)));
        bool bMoveToLocation = false;
        bool bForget = false;
        if (!spPathRequest)
        {
            bMoveToLocation = !bAtLocation;
        }
        else
        {
            const BSPathingLocation& rLocation = spPathRequest->kStart;
            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> splocCell = rLocation.GetCell();
            TESObjectCELL* pCell = Pathing_GetCell(BSTSingletonSDMBase_pinstanceS_Pathing, splocCell);
            TESWorldSpace* pWorldSpace = Pathing_GetWorldSpace(BSTSingletonSDMBase_pinstanceS_Pathing, splocCell);
            if (pCell && !pCell->IsInterior())
                pCell = 0;
            TESWorldSpace* pSandboxWorldSpace = pLocation->GetWorldSpace();
            TESObjectCELL* pSandboxCell = pLocation->GetCell();
            if (pSandboxCell && !pSandboxCell->IsInterior())
                pSandboxCell = 0;
            bool bSameSpace = false;
            if (!pSandboxCell)
            {
                if (!pCell && pSandboxWorldSpace == pWorldSpace)
                    bSameSpace = true;
            }
            else if (pSandboxCell == pCell)
            {
                bSameSpace = true;
            }
            float fMaxDistance = fSandBoxRadiusHysteresis_uValue_str + fRadius;
            if (bSameSpace && fRadius >= 0.0f)
            {
                NiPoint3 kOffset = rLocation.Location;
                kOffset -= *pLocation->GetPosition();
                bMoveToLocation = SqrLength(kOffset) > fMaxDistance * fMaxDistance;
            }
        }

        if (bMoveToLocation)
        {
            if (!pActor->IsWaitingOnPath() && BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->CheckAndLogPermissionForPathing())
            {
                ScopedMemoryContext kMemoryContext(0x4a);
                float fSpeed = MaxFloat(pLocation->GetMinSpeed(), BSPathingRequest_fDefaultActorRadiusC);
                spPathRequest = new PathingRequest;
                const IAIWorldLocation* pTargetLocation = pLocation;
                pActor->BuildRequest(spPathRequest, *pTargetLocation->GetPosition(), pTargetLocation->GetCell(), pTargetLocation->GetWorldSpace(), fSpeed, 0, false);
                spPathRequest->kStart.SetSandboxClientData();
                pActor->SetPathfindingGoal(spPathRequest);
                eState = BGSSandbox::STATE_START;
            }
            return;
        }
        else
        {
            unsigned int eSitState = pActor->GetSitSleepState();
            switch (eState)
            {
            case BGSSandbox::STATE_START:
                if (!pActor->IsPathing() || !(RemainingTime(AtLocationLongEnough.fTimeStamp) > 0.0f))
                    eState = BGSSandbox::STATE_CHOOSE;
                break;

            case BGSSandbox::STATE_CHOOSE:
                fLastTimeChanged = BSTSingletonSDMBase_pinstanceS_Calendar->GetHour();
                if ((eProcedure == BGSSandbox::PROCEDURE_EAT || eProcedure == BGSSandbox::PROCEDURE_IDLE) && eSitState == 3 && hCurrentTargetObject == pActor->pCurrentProcess->GetOccupiedFurniture())
                {
                    eState = BGSSandbox::STATE_ACTIVE;
                }
                else
                {
                    if (pActor->IsInSittingSleepingState(false))
                        pProcess->StopCurrentIdle(*pActor, false, true);
                    eState = BGSSandbox::STATE_APPROACH;
                }
                // fall through: the approach checks run at once
            case BGSSandbox::STATE_APPROACH:
                switch (eProcedure)
                {
                case BGSSandbox::PROCEDURE_SIT:
                case BGSSandbox::PROCEDURE_IDLE:
                case BGSSandbox::PROCEDURE_DIALOGUE:
                    fLastTimeChanged = BSTSingletonSDMBase_pinstanceS_Calendar->GetHour();
                    if (eSitState == 3 && hCurrentTargetObject == pActor->pCurrentProcess->GetOccupiedFurniture())
                    {
                        float fDelay = fProcedureDuration < fSandBoxDelayEvalSeconds_uValue_str ? fProcedureDuration : fSandBoxDelayEvalSeconds_uValue_str;   // Q14: the delay is taken before the state changes
                        eState = BGSSandbox::STATE_ACTIVE;
                        pProcess->DelayPackAndProcEval(fDelay);
                    }
                    break;
                case BGSSandbox::PROCEDURE_SLEEP:
                    fLastTimeChanged = BSTSingletonSDMBase_pinstanceS_Calendar->GetHour();
                    if (eSitState == 7 && hCurrentTargetObject == pActor->pCurrentProcess->GetOccupiedFurniture())
                    {
                        float fDelay = fProcedureDuration < fSandBoxDelayEvalSeconds_uValue_str ? fProcedureDuration : fSandBoxDelayEvalSeconds_uValue_str;   // Q14: the delay is taken before the state changes
                        eState = BGSSandbox::STATE_ACTIVE;
                        pProcess->DelayPackAndProcEval(fDelay);
                    }
                    break;
                case BGSSandbox::PROCEDURE_EAT:
                    if (eSitState - 1 <= 2 && hCurrentTargetObject == pActor->pCurrentProcess->GetOccupiedFurniture())
                    {
                        float fDelay = fProcedureDuration < fSandBoxDelayEvalSeconds_uValue_str ? fProcedureDuration : fSandBoxDelayEvalSeconds_uValue_str;   // Q14: the delay is taken before the state changes
                        eState = BGSSandbox::STATE_ACTIVE;
                        pProcess->DelayPackAndProcEval(fDelay);
                    }
                    break;
                case BGSSandbox::PROCEDURE_WANDER:
                    eState = BGSSandbox::STATE_ACTIVE;
                    break;
                case BGSSandbox::PROCEDURE_IDLE_MARKER:
                    fLastTimeChanged = BSTSingletonSDMBase_pinstanceS_Calendar->GetHour();
                    break;
                }
                // fall through: the active state runs at once
            case BGSSandbox::STATE_ACTIVE:
                if (eProcedure == BGSSandbox::PROCEDURE_IDLE && eSitState == 3 && hCurrentTargetObject == pActor->pCurrentProcess->GetOccupiedFurniture())
                {
                    SetProcedureAndTarget(arContext, BGSSandbox::PROCEDURE_EAT, hCurrentTargetObject);
                }
                else if (BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->CheckPermissionForPathing() && ShouldPickNewProcedure(pActor))
                {
                    if (MoveToNextLocation(*pActor))
                    {
                        ScopedMemoryContext kMemoryContext(0x4a);
                        float fSpeed = MaxFloat(pLocation->GetMinSpeed(), BSPathingRequest_fDefaultActorRadiusC);
                        // Q14: both arms are equal on purpose. The original keeps bAtLocation alive here, but the condition it tested is not known.
                        if (bAtLocation)
                            BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->LogPathing();
                        else
                            BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->LogPathing();
                        spPathRequest = new PathingRequest;
                        const IAIWorldLocation* pTargetLocation = pLocation;
                        pActor->BuildRequest(spPathRequest, *pTargetLocation->GetPosition(), pTargetLocation->GetCell(), pTargetLocation->GetWorldSpace(), fSpeed, 0, false);
                        spPathRequest->kStart.SetSandboxClientData();
                        pActor->SetPathfindingGoal(spPathRequest);
                        pProcess->StopCurrentIdle(*pActor, false, true);
                        eState = BGSSandbox::STATE_CHOOSE;
                        NextTimeToScanWorld = MakeTimeStamp(-3.402823466e+38f);
                        break;
                    }
                    PickProcedure(arContext, *pActor, false, 0xffffffff, false);
                }
                {
                    RefSmartPointer spsandboxTarget((ObjectRefHandle(hCurrentTargetObject)));
                    bool bContinue;
                    if (spsandboxTarget || WorksWithoutTarget(eProcedure))
                    {
                        bContinue = true;
                        switch (eProcedure)
                        {
                        case BGSSandbox::PROCEDURE_SIT:
                        case BGSSandbox::PROCEDURE_IDLE:
                        case BGSSandbox::PROCEDURE_DIALOGUE:
                        {
                            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spactorRequest;
                            pActor->GetCurrentPathingRequest(spactorRequest);
                            if (spactorRequest.pPtr != spPathRequest.pPtr || !pActor->DidPathingFail())
                            {
                                BGSProcedureSitSleepExecState* pSitSleep = static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState);
                                BGSProcessContext sitContext(arContext.rParams, *pSitSleep, false);
                                pSitSleep->Process(sitContext);
                                pActor->GetCurrentPathingRequest(spPathRequest);
                            }
                            break;
                        }
                        case BGSSandbox::PROCEDURE_SLEEP:
                        {
                            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spactorRequest;
                            pActor->GetCurrentPathingRequest(spactorRequest);
                            if (spactorRequest.pPtr != spPathRequest.pPtr || !pActor->DidPathingFail())
                            {
                                BGSProcedureSitSleepExecState* pSitSleep = static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState);
                                BGSProcessContext sleepContext(arContext.rParams, *pSitSleep, false);
                                pSitSleep->Process(sleepContext);
                                pActor->GetCurrentPathingRequest(spPathRequest);
                            }
                            break;
                        }
                        case BGSSandbox::PROCEDURE_EAT:
                            if ((pActor->GetSitSleepState() == 3 && hCurrentTargetObject == pActor->pCurrentProcess->GetOccupiedFurniture()) || !pActor->IsPathing())
                            {
                                BGSProcedureEatExecState* pEat = static_cast<BGSProcedureEatExecState*>(pProcedureExecState);
                                BGSProcessContext eatContext(arContext.rParams, *pEat, false);
                                pEat->Process(eatContext);
                                pActor->GetCurrentPathingRequest(spPathRequest);
                                bContinue = !eatContext.bNodeDone;
                            }
                            break;
                        case BGSSandbox::PROCEDURE_WANDER:
                        {
                            BGSProcedureWanderExecState* pWander = static_cast<BGSProcedureWanderExecState*>(pProcedureExecState);
                            bContinue = false;
                            if (bAtLocation)
                            {
                                BGSProcessContext wanderContext(arContext.rParams, *pWander, false);
                                pWander->Process(wanderContext, false);
                                BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spactorRequest;
                                pActor->GetCurrentPathingRequest(spactorRequest);
                                if (spactorRequest && spactorRequest->GetClassType() != PathingRequestClosePoint::GetClassType() && spactorRequest.pPtr != spPathRequest.pPtr)
                                    spPathRequest = spactorRequest;
                                bContinue = !wanderContext.bNodeDone;
                            }
                            else if (pActor->DidPathingFail())
                            {
                                spPathRequest = BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>();
                                pWander->SetTimeRemaining(0.0f);
                                eState = BGSSandbox::STATE_CHOOSE;
                                pActor->InitiateMovementBlockedPackage();
                            }
                            break;
                        }
                        case BGSSandbox::PROCEDURE_IDLE_MARKER:
                        {
                            BGSProcedureUseIdleMarkerExecState* pUseIdleMarker = static_cast<BGSProcedureUseIdleMarkerExecState*>(pProcedureExecState);
                            BGSProcessContext useIdleMarkerContext(arContext.rParams, *pUseIdleMarker, false);
                            pUseIdleMarker->Process(useIdleMarkerContext);
                            pActor->GetCurrentPathingRequest(spPathRequest);
                            if (eState == BGSSandbox::STATE_APPROACH && pActor->IsPathingComplete())
                            {
                                float fDelay = fProcedureDuration < fSandBoxDelayEvalSeconds_uValue_str ? fProcedureDuration : fSandBoxDelayEvalSeconds_uValue_str;
                                eState = BGSSandbox::STATE_ACTIVE;
                                pProcess->DelayPackAndProcEval(fDelay);
                            }
                            bContinue = !useIdleMarkerContext.QFailed();
                            break;
                        }
                        default:
                            bContinue = false;
                            break;
                        }
                    }
                    else
                    {
                        bContinue = false;
                    }
                    if (eState != BGSSandbox::STATE_FIND_FURNITURE && (!bContinue || (spPathRequest && pActor->DidPathingFail())))
                        bForget = !ForgetTargetAndPickProcedure(arContext, *pActor);
                }
                break;

            case BGSSandbox::STATE_FIND_FURNITURE:
            {
                bool bPickNow = false;
                if ((unsigned int)iNumPendingPathRequests <= 2)
                {
                    unsigned int uiNewRequests = 5 - iNumPendingPathRequests;
                    for (unsigned int uiRequest = 0; uiRequest < uiNewRequests; ++uiRequest)
                        GenerateAndSubmitPathRequestToRandomFurniture(pActor);
                    if (iNumPendingPathRequests == 0)
                        bPickNow = true;
                }
                if (iNumPendingPathRequests > 0)
                {
                    BSActorPathingMessage pathMessage;
                    while (spPathToFurnitureQueue && spPathToFurnitureQueue->TryPop(pathMessage))
                    {
                        --iNumPendingPathRequests;
                        for (unsigned int uiIndex = 0; uiIndex < PotentialFurnitures.QSize(); ++uiIndex)
                        {
                            if (PotentialFurnitures[uiIndex].spPathRequest.pPtr == pathMessage.spRequest.pPtr)
                            {
                                RefSmartPointer sptargetFurn(PotentialTargets[PotentialFurnitures[uiIndex].uiTargetIndex].hTarget);
                                bool bUsePath = false;
                                if (sptargetFurn && pathMessage.eResult == 0)
                                {
                                    InteractionUtils::EntryPoint targetEntry;
                                    targetEntry.kSubgraph.SubgraphIdentifier_ctor_BSSubGraphDataTypes();
                                    targetEntry = PotentialFurnitures[uiIndex].kEntry;
                                    bUsePath = PathIsSmooth(pActor, pathMessage.spRequest, pathMessage.spSolution, targetEntry.fHeading);
                                }
                                if (bUsePath)
                                {
                                    eState = BGSSandbox::STATE_APPROACH;
                                    PickProcedure(arContext, *pActor, false, PotentialFurnitures[uiIndex].uiTargetIndex, true);
                                    spPathToFurnitureQueue.reset();
                                    iNumPendingPathRequests = 0;
                                    if (UsesFurniture(eProcedure))
                                    {
                                        bForget = true;
                                    }
                                    else
                                    {
                                        spPathRequest = pathMessage.spRequest;
                                        IMovementSetGoal* pSetGoal = pActor->QMovementControllerNPC()->QueryInterface(IMovementSetGoal::TypeString);
                                        if (pSetGoal)
                                            pSetGoal->SetPathingSolution(pathMessage.spSolution, pathMessage.spRequest);
                                        static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetPathRequest(spPathRequest);
                                    }
                                }
                                else
                                {
                                    PotentialFurnitures[uiIndex].spPathRequest.reset();
                                }
                                uiIndex = PotentialFurnitures.QSize();
                            }
                        }
                    }
                }
                else
                {
                    bPickNow = true;
                }
                if (!bPickNow)
                    break;
                eState = BGSSandbox::STATE_APPROACH;
                unsigned int uiTarget = PickProcedure(arContext, *pActor, false, 0xffffffff, false);
                if (uiTarget == 0xffffffff)
                    break;
                if (pProcess->GetOccupiedFurniture() == ObjectRefHandle(PotentialTargets[uiTarget].hTarget) || UsesFurniture(PotentialTargets[uiTarget].eProcedure))
                {
                    if (!UsesFurniture(PotentialTargets[uiTarget].eProcedure))
                        eState = BGSSandbox::STATE_ACTIVE;
                    PickProcedure(arContext, *pActor, false, uiTarget, false);
                    break;
                }
                {
                    BSScrapArray<InteractionUtils::MarkerData> markersA;
                    bool bFound = false;
                    RefSmartPointer spref((ObjectRefHandle(PotentialTargets[uiTarget].hTarget)));
                    eState = BGSSandbox::STATE_APPROACH;
                    if (spref)
                    {
                        BSAutoWriteLock kLock(&spref->pExtraList->kLock);
                        TESRace* pRace = pActor->GetVisualsRace();
                        if (pRace)
                            InteractionUtils::GetAllAvailableEntryPoints(*pActor, *pRace, pActor->GetAnimationSex(), false, true, *spref, markersA);
                    }
                    if (markersA.QSize() == 0)
                    {
                        PotentialTargets[uiTarget].uiFailed = 1;
                    }
                    else
                    {
                        for (unsigned int uiMarker = 0; uiMarker < markersA.QSize() && !bFound; ++uiMarker)
                        {
                            for (unsigned int uiEntry = 0; uiEntry < markersA[uiMarker].EntryPointsA.QSize() && !bFound; ++uiEntry)
                            {
                                InteractionUtils::MarkerData& rMarker = markersA[uiMarker];
                                if (rMarker.EntryPointsA[uiEntry].fOffsetY == 3.402823466e+38f && rMarker.EntryPointsA[uiEntry].fOffsetZ == 3.402823466e+38f)
                                {
                                    bFound = true;
                                    SandboxFurnitureInfo& rFurniture = PotentialFurnitures[PotentialTargets[uiTarget].uiFurnitureIndex];
                                    rFurniture.kEntry = rMarker.EntryPointsA[uiEntry];
                                    rFurniture.uiMarkerIndex = rMarker.uiMarkerIndex;
                                }
                            }
                        }
                    }
                    if (bFound)
                        PickProcedure(arContext, *pActor, false, uiTarget, true);
                    else
                        bForget = true;
                }
                break;
            }
            }

            if (bForget)
            {
                spPathRequest = BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>();
                if (pActor->IsInSittingSleepingState(false))
                {
                    pProcess->StopCurrentIdle(*pActor, false, true);
                    pActor->InitiateGetUpPackage();
                }
                else
                {
                    pActor->InitiateMovementBlockedPackage();
                }
            }
            else if (pActor->IsPathing())
            {
                pProcess->SetActorsAnimation(pActor, 0x41, true);
            }
        }
    }
    else
    {
        arContext.SetNodeFailed();
    }
}
}   // namespace ns_BGSProcedureSandboxExecState_ProcessHigh
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1406fb0b0  shared/ai/BGSProcedureSandbox.cpp:2779
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PathIsSmooth {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSPathingSpline {
public:
    BSPathingSpline();
    void SetKeys(const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&, bool);
    void Interpolate(float, NiPoint3&);
    NiPoint3 c3, c2, c1, c0, SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

template<class T, class Alloc>
class PathArray : public BSTArray<T, Alloc> {
public:
    T& operator[](unsigned i) const { return static_cast<T*>(this->data)[i]; }
    __forceinline T* front() const { return !this->size ? 0 : &(*this)[0]; }
    __forceinline T* back() const { return !this->size ? 0 : &(*this)[this->size - 1]; }
};


class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    ~BSPathingSolution();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    float ComputeDetailedPathLength() const;
    char virtualNodes[0x90 - sizeof(BSIntrusiveRefCounted)];
    PathArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

class BSPathingStart {
public:
    BSPathingLocation Location;
    float Tangent;

    __forceinline void CheckStart(BSPathingSolution* path, float& angle, bool& hasStart) const {
        if ((Location.uiClientData & 3) == 1) {
            const NiPoint3& first = path->CurrentPathingNodes.front()->Location.Location;
            if (fabsf(Location.Location.x - first.x) < 1.0f && fabsf(Location.Location.y - first.y) < 1.0f)
                angle = Tangent;
            hasStart = true;
        }
    }
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    char goalAndSettings[0x120 - 0x48];
    PathArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
};

template<class T, template<class> class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer&);
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0)
            delete ptr;
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
// The member returns its handle through the second argument.
extern RefHandle* AIProcess_GetOccupiedFurniture(const AIProcess* self, RefHandle* result);
extern float GetAngleDelta(float afStartAngle, float afTargetAngle);
extern const float fFurnitureWalkingEntryMinAcceptableDistance_uValue_str;
extern const float fApproximateDistanceToWalkSpeedFromStanding_uValue_str;

namespace {
// src: PC_PDB_2019 0x1406fb0b0
bool PathIsSmooth(Actor* apActor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest,
                  BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath, float fTargetEntryAngle) {
    bool smooth = true;
    if (apActor && spPath.pPtr && spPath->CurrentPathingNodes.size > 1) {
        BSPathingSpline spline;
        unsigned segment = spPath->CurrentPathingNodes.size - 2;
        const BSPathingNode& penultimate = spPath->CurrentPathingNodes[segment];
        const BSPathingNode& last = spPath->CurrentPathingNodes[segment + 1];
        spline.SetKeys(penultimate.Location.Location, penultimate.Tangent, last.Location.Location, last.Tangent, false);

        const float t = 0.95f;
        NiPoint3 sample = ((spline.c3 * t + spline.c2) * t + spline.c1) * t;
        if (spline.fOneOverDeltaSqrXYLength != FLT_MAX)
            sample.z = (sample.x * spline.SplineDelta.x + sample.y * spline.SplineDelta.y)
                * spline.SplineDelta.z * spline.fOneOverDeltaSqrXYLength;
        sample += spline.c0;
        NiPoint3 vpathEndDir;
        vpathEndDir = spPath->CurrentPathingNodes.back()->Location.Location - sample;
        if (vpathEndDir.x != 0 || vpathEndDir.y != 0) {
            if (fabsf(GetAngleDelta(fTargetEntryAngle, vpathEndDir.GetZAngleFromVector())) >= 0.18f)
                smooth = false;
            bool hasStart = false;
            RefHandle furniture;
            if (smooth && apActor->pCurrentProcess && AIProcess_GetOccupiedFurniture(apActor->pCurrentProcess, &furniture)->iBits) {
                float angle = FLT_MAX;
                spRequest->Start.CheckStart(spPath.pPtr, angle, hasStart);
                for (unsigned i = 0; i < spRequest->OptionalStartArray.size && angle == FLT_MAX; ++i) {
                    if ((spRequest->OptionalStartArray[i].Location.uiClientData & 3) == 1) {
                        const NiPoint3& first = spPath->CurrentPathingNodes.front()->Location.Location;
                        if (fabsf(spRequest->OptionalStartArray[i].Location.Location.x - first.x) < 1.0f &&
                            fabsf(spRequest->OptionalStartArray[i].Location.Location.y - first.y) < 1.0f)
                            angle = spRequest->OptionalStartArray[i].Tangent;
                        hasStart = true;
                    }
                }
                if (angle == FLT_MAX) {
                    if (hasStart)
                        smooth = false;
                } else {
                    const BSPathingNode& first = spPath->CurrentPathingNodes[0];
                    const BSPathingNode& second = spPath->CurrentPathingNodes[1];
                    spline.SetKeys(first.Location.Location, first.Tangent, second.Location.Location, second.Tangent, false);
                    spline.Interpolate(0.1f, vpathEndDir);
                    vpathEndDir = vpathEndDir - spPath->CurrentPathingNodes.front()->Location.Location;
                    if ((vpathEndDir.x != 0 || vpathEndDir.y != 0) &&
                        fabsf(GetAngleDelta(angle, vpathEndDir.GetZAngleFromVector())) >= 0.7f)
                        smooth = false;
                }
            }
            if (smooth) {
                float minLength = fFurnitureWalkingEntryMinAcceptableDistance_uValue_str;
                if (!hasStart)
                    minLength += fApproximateDistanceToWalkSpeedFromStanding_uValue_str;
                if (spPath->ComputeDetailedPathLength() < minLength)
                    smooth = false;
            }
        }
    }
    return smooth;
}
}
}   // namespace ns_PathIsSmooth
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

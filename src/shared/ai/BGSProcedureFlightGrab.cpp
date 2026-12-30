// Functions of shared/ai/BGSProcedureFlightGrab in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCounted.h"
#include "BSFixedString.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "TESForm.h"
#include "shared/BSPathingRequest.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/CustomActorPackageData.h"
#include "enums/BSContainer.h"
#include "enums/FLY_STATE.h"
#include "TESObjectREFR.h"

// @f4 0x1406d8760  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureFlightGrab_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406d8780  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureFlightGrab_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureFlightGrab_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406d87c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureFlightGrab_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406d87d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureFlightGrab_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFlightGrab_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_3917b636_operator_call

// @f4 0x1406d8820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFlightGrab_lambda_4b841932_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};



extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedureFlightGrab_lambda_4b841932_operator_call(void* unused, Record** aHandle)
{
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_4b841932_operator_call

// @f4 0x1406d8870  shared/ai/BGSProcedureFlightGrab.cpp:65
namespace ns_BGSProcedureFlightGrab_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureFlightGrab@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrab {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureFlightGrab::GetNumParamsExpected()
{
    return 2;
}
}   // namespace ns_BGSProcedureFlightGrab_GetNumParamsExpected

// @f4 0x1406d8880  shared/ai/BGSProcedureFlightGrab.cpp:125
namespace ns_BGSProcedureFlightGrab_InitActorLocation {
class BGSProcedureFlightGrab;
struct BGSVisitProceduresInitActorLocation;
struct BGSProcessContext;
struct Object3;
struct Object4;
struct BGSProcessParams;
struct Object6;
struct Actor;
struct PathingRequest;
struct NiRefObject;

struct BGSVisitProceduresInitActorLocation
{
    uint8_t pad0[0x1f];
    unsigned char bLookingForSafePos; // +0x1f
    unsigned char bAllowMovingToSafePos; // +0x20
};

struct BGSProcessContext
{
    BGSProcessParams* rParams; // +0x0
    Object3* rExecState; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    PathingRequest* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0xd0];
    float md0; // +0xd0
    float md4; // +0xd4
    float md8; // +0xd8
};

struct BGSProcessParams
{
    Actor* rProcessingActor; // +0x0
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x97];
    void* mb8; // +0xb8
};

struct Actor
{
    virtual void vf1();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf76();
    virtual void vf77();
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
    virtual void vf112();
    virtual void vf113();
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
    virtual void vf139();
    virtual void vf140();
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
    virtual void vf161();
    virtual void vf162();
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
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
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
    virtual float GetHeading();
};

struct PathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct StackObj40
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};


extern void* TaskQueueInterface_pInstance;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TESObjectREFR_MoveRefToNewSpace(void*, void*, void*);
void* TESObjectREFR_GetWorldSpace(void*);
void* BGSProcedureFlightGrab_UpdateExecState(void*, BGSProcessContext*, BGSVisitProceduresInitActorLocation*);
void* TaskQueueInterface_QueueActorSetPosition(void*, void*, void*, void*, float, unsigned char, unsigned char);
void* Actor_StartFlight(void*, int);

void BGSProcedureFlightGrab_InitActorLocation(void* apArg1, BGSProcessContext* arContext, BGSVisitProceduresInitActorLocation* apArg3)
{
    Object4* tmp;
    StackObj40 elevatedPos;
    if (apArg3->bLookingForSafePos != 0)
    {
        apArg3->bAllowMovingToSafePos = 0;
        return;
    }
    Object3* value = arContext->rExecState;
    BGSProcedureFlightGrab_UpdateExecState(apArg1, arContext, apArg3);
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&value->m8, &tmp);
    unsigned __int64 value23 = (unsigned __int64)arContext;
    void* value24 = tmp;
    if (tmp != 0)
    {
        Actor* value5 = arContext->rParams->rProcessingActor;
        Object6* value8 = (Object6*)tmp;
        elevatedPos.m0 = tmp->md0;
        elevatedPos.m4 = tmp->md4;
        elevatedPos.m8 = tmp->md8 + 1e+03f;

        TESObjectREFR_SetLocationOnReference(value5, &elevatedPos);
        void* value10 = value8->mb8;
        void* result4 = TESObjectREFR_GetWorldSpace(value8);
        void* value12 = TaskQueueInterface_pInstance;
        float result5 = value5->GetHeading();
        TaskQueueInterface_QueueActorSetPosition(value12, value5, value10, &elevatedPos, result5, 0, 0);
        Actor_StartFlight(value5, FLY_STATE_CRUISING);
        TESObjectREFR_MoveRefToNewSpace(value5, value10, result4);
        union { Object6* value19; unsigned char pad_1[4]; }; value19 = value8;
        if (value->m10 != 0)
        {
            PathingRequest* value17 = value->m10;
            value->m10 = 0;
            if (_InterlockedDecrement((long*)&value17->uiRefCount) == 0)
            {
                value17->vf0(-1 + 2);
            }
            value19 = (Object6*)tmp;
        }
        NiRefObject* sub = (NiRefObject*)&value19->m20;
        long result10 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (((result10) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value23 = result10;
        value24 = value19;
    }
}
}   // namespace ns_BGSProcedureFlightGrab_InitActorLocation

// @f4 0x1406d8a10  shared/ai/BGSProcedureFlightGrab.cpp:186
extern "C" {
    bool Actor_DoesFly(void* param1);
}

void BGSProcedureFlightGrab_InitActorAnimPose(void* self, void** arContext) {
    void* arg_rax_ptr = *arContext;
    void* arg_rbx_ptr = arContext;

    void* arg_rcx_ptr = *(void**)arg_rax_ptr;
    if (Actor_DoesFly(arg_rcx_ptr)) {
        void* arg_rax_offset8 = *(void**)((uint8_t*)arg_rbx_ptr + 8);
        ((uint8_t*)arg_rax_offset8)[0x18] = 1;
    }
}

// @f4 0x1406d8a40  shared/ai/BGSProcedureFlightGrab.cpp:211
struct BGSProcedureFlightGrab_Process_Data
{
    uint8_t unk00[0x2c];
    int32_t state; // 0x2c
};

struct BGSProcedureFlightGrab_Process_Object;
void BGSProcedureFlightGrab_ProcessHigh(BGSProcedureFlightGrab_Process_Object* object, BGSProcedureFlightGrab_Process_Data** data);
void BGSProcedureFlightGrab_ProcessLow(BGSProcedureFlightGrab_Process_Object* object, BGSProcedureFlightGrab_Process_Data** data);

// Reasoned: dispatches on the data's state: 0-1 and 2-3.
struct BGSProcedureFlightGrab_Process_Object
{
    void BGSProcedureFlightGrab_Process(BGSProcedureFlightGrab_Process_Data** data);
};

void BGSProcedureFlightGrab_Process_Object::BGSProcedureFlightGrab_Process(BGSProcedureFlightGrab_Process_Data** data)
{
    switch ((*data)->state)
    {
    case 0:
    case 1:
        BGSProcedureFlightGrab_ProcessHigh(this, data);
        break;
    case 2:
    case 3:
        BGSProcedureFlightGrab_ProcessLow(this, data);
        break;
    }
}

// @f4 0x1406d8a70  shared/ai/BGSProcedureFlightGrab.cpp:70
namespace ns_BGSProcedureFlightGrab_InitSDM {
class BGSProcedureFlightGrab; // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>   ProcedureFlightGrabCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;
extern "C" uint64_t      autoRegBGSProcedureFlightGrab;
extern "C" uint32_t      S17_BGSProcedureFlightGrab;
extern "C" void          atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureFlightGrabFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes.Assign( "FlightGrab" );

    if ( ( S17_BGSProcedureFlightGrab & 1 ) == 0 )
    {
        S17_BGSProcedureFlightGrab |= 1;
        void* self = new ( &autoRegBGSProcedureFlightGrab )
            AutoRegisterFactory<ProcedureFlightGrabCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureFlightGrab )
            AutoRegisterCreator<BGSProcedureFlightGrab, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab );
    }
}
}   // namespace ns_BGSProcedureFlightGrab_InitSDM

// @f4 0x1406d9550  shared/ai/BGSProcedureFlightGrab.cpp:358
namespace ns_BGSProcedureFlightGrabExecState_ctor {
struct BGSProcedureFlightGrabExecState
{
	void** pVtable;
	unsigned int hTarget;
	char pad0c[0x4];
	unsigned __int64 spPathRequest;
	unsigned short u18;
};
extern void* BGSProcedureFlightGrabExecState_vftable[];

BGSProcedureFlightGrabExecState* BGSProcedureFlightGrabExecState_ctor(BGSProcedureFlightGrabExecState* apThis)
{
	apThis->pVtable = BGSProcedureFlightGrabExecState_vftable;
	apThis->hTarget = 0;
	apThis->spPathRequest = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_BGSProcedureFlightGrabExecState_ctor

// @f4 0x1406d9580  shared/ai/BGSProcedureFlightGrab.cpp:527
namespace ns_BGSProcedureFlightGrabExecState_dtor {
extern "C" void* BGSProcedureFlightGrabExecState_vftable;
extern "C" void* IProcedureTreeExecState_vftable;

struct PathingRequest {
    virtual void Release(uint32_t flags);
    long uiRefCount;
};

struct BGSProcedureFlightGrabExecState {
    void* vtable;
    uint64_t unk08;
    PathingRequest* spPathRequest;
};

extern "C" void BGSProcedureFlightGrabExecState_dtor(BGSProcedureFlightGrabExecState* self)
{
    self->vtable = &BGSProcedureFlightGrabExecState_vftable;
    PathingRequest* ref = self->spPathRequest;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0) {
            ref->Release(1);
        }
    }
    self->vtable = &IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureFlightGrabExecState_dtor

// @f4 0x1406d95d0  shared/ai/BGSProcedureFlightGrab.cpp:533
namespace ns_BGSProcedureFlightGrabExecState_RecycleChildren {
// src: RTTI .?AVBGSProcedureFlightGrabExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrabExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureFlightGrabExecState::RecycleChildren()
{
}
}   // namespace ns_BGSProcedureFlightGrabExecState_RecycleChildren

// @f4 0x1406d95e0  shared/ai/BGSProcedureFlightGrab.cpp:366
namespace ns_BGSProcedureFlightGrabExecState_CleanUp {
extern "C" void Actor_StartFlight(void* self, int mode);

class PathingRequest;
struct BGSProcedureFlightGrabExecState {
    uint8_t unk00[0x10];
    PathingRequest* spPathRequest;
    uint8_t bInitInFlight;
    uint8_t bGrabStarted;
};

extern "C" void BGSProcedureFlightGrabExecState_CleanUp(BGSProcedureFlightGrabExecState* self, void** arContext)
{
    if (self->bInitInFlight != 0 || self->bGrabStarted != 0) {
        void* obj = *arContext;
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(obj);
        if (rax != nullptr) {
            self->bInitInFlight = 0;
            self->bGrabStarted = 0;
            Actor_StartFlight(*arContext, FLY_STATE_CRUISING);
        }
    }
    void* ptr = self->spPathRequest;
    if (ptr != nullptr) {
        self->spPathRequest = nullptr;
        RefCounted* rc = reinterpret_cast<RefCounted*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            delete reinterpret_cast<TESObjectREFR*>(ptr);
        }
    }
}
}   // namespace ns_BGSProcedureFlightGrabExecState_CleanUp

// @f4 0x1406d9660  shared/ai/BGSProcedureFlightGrab.cpp:491
namespace ns_BGSProcedureFlightGrabExecState_SaveGame {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};



// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void DoWriteNumericID();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};




// src: PC_PDB_2019 (BGSProcedureFlightGrabExecState)
class BGSProcedureFlightGrabExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    ObjectRefHandle hTarget;                                // 08
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 10
    bool bInitInFlight;                                     // 18
    bool bGrabStarted;                                      // 19
};

// src: PC_PDB_2019 0x1406d9660
void BGSProcedureFlightGrabExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    ObjectRefPointer target = LookupRef(hTarget);
    apSaveGameBuffer->SaveFormID(target.m_pointer, 0);
    if (target.m_pointer)
        target.m_pointer->DecRefHandle();
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(bInitInFlight);
    apSaveGameBuffer->Write(bGrabStarted);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureFlightGrabExecState_SaveGame

// @f4 0x1406d9790  shared/ai/BGSProcedureFlightGrab.cpp:505
namespace ns_BGSProcedureFlightGrabExecState_LoadGame {
struct PathingRequest
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Stream;

struct BSPathingStreamRead
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c();
    virtual void ReadObject(PathingRequest** out);     // slot 13 (+0x68)
};

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(Stream* stream, void* dest) throw();
void PathingStreamLoadGame_ctor(void* reader, Stream* stream) throw();
void PathingStreamLoadGame_dtor(void* reader) throw();
void BGSLoadGameBuffer_LoadDataEndian(Stream* stream, void* dest, uint32_t a, uint32_t b) throw();

class BGSProcedureFlightGrabExecState
{
public:
    void LoadGame(Stream* stream) throw();

    uint8_t pad00[8];
    uint8_t base[8];                // 0x08
    PathingRequest* object;    // 0x10
    bool flagA;                     // 0x18
    bool flagB;                     // 0x19
};

void BGSProcedureFlightGrabExecState::LoadGame(Stream* apLoadGameBuffer) throw()
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, base);
    uint64_t stream[2];
    BSPathingStreamRead* reader = (BSPathingStreamRead*)stream;
    PathingStreamLoadGame_ctor(stream, apLoadGameBuffer);
    PathingRequest* sprequest = 0;
    reader->ReadObject(&sprequest);
    PathingRequest* p = sprequest;
    PathingRequest* old = object;
    if (p != old)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Delete(1);
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &flagA, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &flagB, 1, 1);
    PathingRequest* last = sprequest;
    if (last && _InterlockedDecrement(&last->refCount) == 0)
        last->Delete(1);
    PathingStreamLoadGame_dtor(stream);
}
}   // namespace ns_BGSProcedureFlightGrabExecState_LoadGame

// @f4 0x1406d9870  shared/ai/BGSProcedureFlightGrab.cpp:520
namespace ns_BGSProcedureFlightGrabExecState_InitLoadGame {
// src: RTTI .?AVBGSProcedureFlightGrabExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrabExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureFlightGrabExecState::InitLoadGame()
{
}
}   // namespace ns_BGSProcedureFlightGrabExecState_InitLoadGame

// @f4 0x1406d9880  game/ai/AIProcess.h:1380
void* BGSProcedureFlightGrab_lambda_8e906526_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1406d9890  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureFlightGrab_lambda_8e906526_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFlightGrab_lambda_8e906526_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_8e906526_operator_call

// @f4 0x1406d98c0  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureFlightGrab_lambda_2460296e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFlightGrab_lambda_2460296e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_2460296e_operator_call

// @f4 0x1406d98f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureFlightGrab_lambda_769b800b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFlightGrab_lambda_769b800b_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_769b800b_operator_call

// @f4 0x1406d9970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureFlightGrab_lambda_71224f94_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFlightGrab_lambda_71224f94_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_71224f94_operator_call

// @f4 0x1406d9a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFlightGrab_lambda_dc1428d4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureFlightGrab_lambda_dc1428d4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_dc1428d4_operator_call

// @f4 0x1406d9a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFlightGrab_lambda_dc1428d4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureFlightGrab_lambda_dc1428d4_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_dc1428d4_helper_func_cdecl

// @f4 0x1406d9a90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFlightGrab_lambda_bc558ebe_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFlightGrab_lambda_bc558ebe_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_bc558ebe_operator_call

// @f4 0x1406d9ae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFlightGrab_lambda_bc558ebe_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFlightGrab_lambda_bc558ebe_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_bc558ebe_helper_func_cdecl

// @f4 0x1406d9b60  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureFlightGrab_lambda_31664758_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureFlightGrab_lambda_31664758_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_31664758_operator_call

// @f4 0x1406d9ba0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureFlightGrab_lambda_c883d716_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureFlightGrab_lambda_c883d716_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_c883d716_operator_call

// @f4 0x1406d9be0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureFlightGrab_lambda_1a938e01_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureFlightGrab_lambda_1a938e01_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFlightGrab_lambda_1a938e01_operator_call

// @f4 0x1406d9c30  bssystem/BSTSmartPointer.h:224
namespace ns_BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFly {
struct PathingRequest
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

PathingRequest** BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFly(PathingRequest** apThis, PathingRequest* const* aRhs)
{
	PathingRequest* pNew = *aRhs;
	PathingRequest* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->uiRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequest_PathingRequestFly

// @f4 0x1406d9c70  bssystem/BSTSmartPointer.h:224
namespace ns_BSTSmartPointer_operator_assign_PathingRequestFlyAction {
struct PathingRequest
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

PathingRequest** BSTSmartPointer_operator_assign_PathingRequestFlyAction(PathingRequest** apThis, PathingRequest* const* aRhs)
{
	PathingRequest* pNew = *aRhs;
	PathingRequest* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->uiRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequestFlyAction

// @f4 0x1406d9cb0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureFlightGrab {
// vtables of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>, ...> and
// AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureFlightGrab;
extern const void* const AutoRegisterCreator_vftable_BGSProcedureFlightGrab;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<...>> (constructor): registers the
// creator under its name with the procedure factory manager.
const void** AutoRegisterCreator_BGSProcedureFlightGrab(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureFlightGrab;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSProcedureFlightGrab;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureFlightGrab

// @f4 0x1406d9d00  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureFlightGrab {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureFlightGrab;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureFlightGrab(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureFlightGrab;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureFlightGrab

// @f4 0x1406d9d50
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  params;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_ctor

// @f4 0x1406d9e00  shared/ai/BGSProcedureFlightGrab.h:50
namespace ns_BGSProcedureFlightGrab_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFlightGrab)



void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureFlightGrab : public BGSProcedureBase
{
public:
    BGSProcedureFlightGrab();
};

BGSProcedureFlightGrab::BGSProcedureFlightGrab()
{
}
}   // namespace ns_BGSProcedureFlightGrab_ctor

// @f4 0x1406d9f10
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFlightGrab {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFlightGrab(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFlightGrab

// @f4 0x1406d9f60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFlightGrab {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFlightGrab(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFlightGrab

// @f4 0x1406d9fb0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFlightGrabParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureFlightGrabParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFlightGrabParamTypes

// @f4 0x1406da010
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureFlightGrabExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureFlightGrabExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureFlightGrabExecState

// @f4 0x1406da060
namespace ns_BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFlightGrab_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_scalar_deleting_dtor

// @f4 0x1406da0b0
namespace ns_BGSProcedureFlightGrab_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureFlightGrab, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFlightGrab
{
public:
	virtual ~BGSProcedureFlightGrab() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureFlightGrab_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureFlightGrab::BGSProcedureFlightGrab_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureFlightGrab::~BGSProcedureFlightGrab();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureFlightGrab_scalar_deleting_dtor

// @f4 0x1406da110
namespace ns_BGSProcedureFlightGrabExecState_scalar_deleting_dtor {
extern "C" {
    extern uint64_t BGSProcedureFlightGrabExecState_vftable;
    extern uint64_t IProcedureTreeExecState_vftable;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
}

struct PathingRequest {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct BGSProcedureFlightGrabExecState {
    void** vtable;
    uint64_t unk08;
    PathingRequest* spPathRequest_pPtr;
};

extern "C" BGSProcedureFlightGrabExecState* BGSProcedureFlightGrabExecState_scalar_deleting_dtor(BGSProcedureFlightGrabExecState* self, uint32_t flags)
{
    self->vtable = (void**)&BGSProcedureFlightGrabExecState_vftable;
    PathingRequest* obj = self->spPathRequest_pPtr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*Dtor)(PathingRequest*, int);
            Dtor dtor = reinterpret_cast<Dtor>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    self->vtable = (void**)&IProcedureTreeExecState_vftable;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSProcedureFlightGrabExecState_scalar_deleting_dtor

// @f4 0x1406da250  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureFlightGrab_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406da270  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFlightGrabParamTypes {
extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureFlightGrabParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureFlightGrabParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFlightGrabParamTypes

// @f4 0x1406da290  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFlightGrabParamTypes {
extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureFlightGrabParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureFlightGrabParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFlightGrabParamTypes

// @f4 0x1406da2b0  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureFlightGrabParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureFlightGrabParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureFlightGrabParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406da2d0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureFlightGrabParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureFlightGrabParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes(uint32_t iparamIndex)
{
    kProcedureFlightGrabParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFlightGrabParamTypes

// @f4 0x1406da2f0  shared/ai/BGSProcessContext.h:99
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
    uint8_t unk1E;
    uint8_t unk1F;
};

unsigned int BGSVisitProceduresInitActorLocation_QLookingForSafePos(UnkObject* self) {
    return self->unk1F;
}

// @f4 0x1406da300  shared/ai/BGSProcedure.h:313
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;
}

// @f4 0x1406da310  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureFlightGrabExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;

class BGSProcedureFlightGrabExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureFlightGrabExecState

// @f4 0x1406da320  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFlightGrabParamTypes_QTypeS

// @f4 0x1406da330  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFly_Release {
struct PathingRequestFly
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestFly_Release(PathingRequestFly* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFly_Release

// @f4 0x1406da350  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyAction_Release {
struct PathingRequestFlyAction
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestFlyAction_Release(PathingRequestFlyAction* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyAction_Release

// @f4 0x1406da370  shared/pathfinding/searches/PathingRequestFlyAction.h:109
namespace ns_PathingRequestFlyAction_SetActionType {
struct PathingRequestFlyAction {
    char m_pad[0x160];
    int eActionType;
    void SetActionType(int v);
};

void PathingRequestFlyAction::SetActionType(int aeActionType) { eActionType = aeActionType; }
}   // namespace ns_PathingRequestFlyAction_SetActionType

// @f4 0x1406da380  shared/ai/BGSProcessContext.h:108
namespace ns_BGSVisitProceduresInitActorLocation_SetAllowMovingToSafePos {
struct BGSVisitProceduresInitActorLocation
{
    uint8_t unk00[0x20];
    uint8_t bAllowMovingToSafePos; // 0x20
    void SetAllowMovingToSafePos(bool value);
};

// Sets the 8-bit field at offset 0x20.
void BGSVisitProceduresInitActorLocation::SetAllowMovingToSafePos(bool abAllowMovingToSafePos)
{
    bAllowMovingToSafePos = abAllowMovingToSafePos;
}
}   // namespace ns_BGSVisitProceduresInitActorLocation_SetAllowMovingToSafePos

// @f4 0x1406da390  shared/pathfinding/searches/PathingRequestFlyAction.h:193
struct PathingRequestFlyAction {
    char m_pad[0x190];
    unsigned char bDisableCollisionChecks;
    void SetDisableCollisionChecks(bool v);
};

void PathingRequestFlyAction::SetDisableCollisionChecks(bool v) { bDisableCollisionChecks = v; }

// @f4 0x1406da3a0  shared/pathfinding/searches/PathingRequestFly.h:100
namespace ns_PathingRequestFly_SetRef {
struct PathingRequestFly
{
    void PathingRequestFly_SetRef(const uint32_t& value);

    uint8_t unk00[0x140];
    uint32_t hRef; // 0x140
};

// Sets the value.
void PathingRequestFly::PathingRequestFly_SetRef(const uint32_t& ahRef)
{
    this->hRef = ahRef;
}
}   // namespace ns_PathingRequestFly_SetRef

// @f4 0x1406da3b0  shared/pathfinding/searches/PathingRequestFlyAction.h:123
namespace ns_PathingRequestFlyAction_SetTarget {
struct PathingRequestFlyAction
{
    void PathingRequestFlyAction_SetTarget(const uint32_t& value);

    uint8_t unk00[0x164];
    uint32_t hTarget; // 0x164
};

// Sets the value.
void PathingRequestFlyAction::PathingRequestFlyAction_SetTarget(const uint32_t& ahTarget)
{
    this->hTarget = ahTarget;
}
}   // namespace ns_PathingRequestFlyAction_SetTarget

// @f4 0x142a5aa70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab

// @f4 0x142a5aaa0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFlightGrab(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5aab0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab

// @f4 0x142a5aac0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab

// @f4 0x142a5aad0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab

// @f4 0x142a5aae0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab);
}

// @f4 0x142a5aaf0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab

// @f4 0x142a5ab10  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab

// @f4 0x142a5ab30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab

// @f4 0x142a5ab50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab

// @f4 0x142a5ab70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab

// @f4 0x142a5ab90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142a5abb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab

// @f4 0x142a5abd0  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab);
}

// @f4 0x142a5abf0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab

// @f4 0x142a5ac10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab

// @f4 0x142a5ac30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab

// @f4 0x142a5ac50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142a5ac70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab

// @f4 0x142a5ac90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureFlightGrab {
extern float DEG_1_BGSProcedureFlightGrab;
extern float real_41700000;
extern float DEG_15_BGSProcedureFlightGrab;

void init_DEG_15_BGSProcedureFlightGrab()
{
	DEG_15_BGSProcedureFlightGrab = real_41700000 * DEG_1_BGSProcedureFlightGrab;
}
}   // namespace ns_init_DEG_15_BGSProcedureFlightGrab

// @f4 0x142a5acb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureFlightGrab {
extern float DEG_TO_RAD_BGSProcedureFlightGrab;
extern float DEG_1_BGSProcedureFlightGrab;

void init_DEG_1_BGSProcedureFlightGrab()
{
    DEG_1_BGSProcedureFlightGrab = DEG_TO_RAD_BGSProcedureFlightGrab;
}
}   // namespace ns_init_DEG_1_BGSProcedureFlightGrab

// @f4 0x142a5acd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureFlightGrab[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFlightGrab()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureFlightGrab, 0);
}

// @f4 0x142a5ace0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFlightGrab {
extern float fHk2BSScaleSC_BGSProcedureFlightGrab;
extern float fBS2HkScaleSC_BGSProcedureFlightGrab;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureFlightGrab()
{
    fBS2HkScaleSC_BGSProcedureFlightGrab = 1.0f / fHk2BSScaleSC_BGSProcedureFlightGrab;
    return 1.0f / fHk2BSScaleSC_BGSProcedureFlightGrab;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFlightGrab

// @f4 0x142a5ad00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab {
extern float DEG_15_BGSProcedureFlightGrab;
extern float fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab()
{
    fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab = DEG_15_BGSProcedureFlightGrab;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFlightGrab

// @f4 0x142a5ad20  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab {
extern float DEG_15_BGSProcedureFlightGrab;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab = DEG_15_BGSProcedureFlightGrab;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFlightGrab

// @f4 0x142a5ad40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFlightGrab {
extern float DEG_1_BGSProcedureFlightGrab;
extern float fSmallAngleS_BGSProcedureFlightGrab;

void init_Movement_Constants_fSmallAngleS_BGSProcedureFlightGrab()
{
    fSmallAngleS_BGSProcedureFlightGrab = DEG_1_BGSProcedureFlightGrab;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFlightGrab

// @f4 0x142a5ad60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFlightGrab {
extern float DEG_1_BGSProcedureFlightGrab;
extern float fSmallAngleSpeedS_BGSProcedureFlightGrab;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFlightGrab()
{
    fSmallAngleSpeedS_BGSProcedureFlightGrab = DEG_1_BGSProcedureFlightGrab;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFlightGrab

// @f4 0x142a5ad80  shared/ai/BGSProcedureFlightGrab.cpp:59
namespace ns_init_kProcedureFlightGrabParamTypes {
int atexit_atonexit(void (*func)());

struct PackageDataTypeCheck
{
    const void* const* vtable;
};

extern uint32_t BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern PackageDataTypeCheck BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern const void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern const void* BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();

extern PackageDataTypeCheck* kProcedureFlightGrabParamTypes_0_pTypeCheck;
extern bool kProcedureFlightGrabParamTypes_0_bRequired;
extern const char* kProcedureFlightGrabParamTypes_1_pParamName;
extern PackageDataTypeCheck* kProcedureFlightGrabParamTypes_1_pTypeCheck;
extern bool kProcedureFlightGrabParamTypes_1_bRequired;

void init_kProcedureFlightGrabParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance.vtable = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureFlightGrabParamTypes_0_bRequired = true;
    kProcedureFlightGrabParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureFlightGrabParamTypes_1_pParamName = "DisableCollisionChecks";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFlightGrabParamTypes_1_bRequired = true;
    kProcedureFlightGrabParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}
}   // namespace ns_init_kProcedureFlightGrabParamTypes

// @f4 0x142a5ae20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFlightGrab {
extern float fBS2HkScaleSC_BGSProcedureFlightGrab;
extern float vBS2HkScaleSC_BGSProcedureFlightGrab;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureFlightGrab;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureFlightGrab;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureFlightGrab()
{
	vBS2HkScaleSC_BGSProcedureFlightGrab = fBS2HkScaleSC_BGSProcedureFlightGrab;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureFlightGrab = fBS2HkScaleSC_BGSProcedureFlightGrab;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureFlightGrab = fBS2HkScaleSC_BGSProcedureFlightGrab;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFlightGrab

// @f4 0x142a5ae50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFlightGrab {
extern float fHk2BSScaleSC_BGSProcedureFlightGrab;
extern float vHk2BSScaleSC_BGSProcedureFlightGrab;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureFlightGrab;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureFlightGrab;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureFlightGrab()
{
	vHk2BSScaleSC_BGSProcedureFlightGrab = fHk2BSScaleSC_BGSProcedureFlightGrab;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureFlightGrab = fHk2BSScaleSC_BGSProcedureFlightGrab;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureFlightGrab = fHk2BSScaleSC_BGSProcedureFlightGrab;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFlightGrab

// @f4 0x142bb9fa0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFlightGrab()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bba000
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFlightGrab

// @f4 0x142bba010
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFlightGrab

// @f4 0x142bba020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFlightGrab

// @f4 0x142bba030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFlightGrab

// @f4 0x142bba040
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFlightGrab

// @f4 0x142bba050
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSProcedureFlightGrab

// @f4 0x142bba060
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFlightGrab

// @f4 0x142bba070
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState); }

// @f4 0x142bba080
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFlightGrab

// @f4 0x142bba090
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142bba0a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFlightGrab

// @f4 0x142bba0b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab

// @f4 0x142bba0c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFlightGrab

// @f4 0x142bba0d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFlightGrab

// @f4 0x142bba0e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFlightGrab

// @f4 0x142bba0f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bba100
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFlightGrab

// @f4 0x142bba110
namespace ns_atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureFlightGrab;

void atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab()
{
    autoRegBGSProcedureFlightGrab = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureFlightGrab_InitSDM_autoRegBGSProcedureFlightGrab

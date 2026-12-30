// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <string.h>
#include <intrin.h>
#include <math.h>
#include "shared/FixedString.h"
#include "fields/AIProcess.h"
#include "types/MiddleLowProcessData.h"
#include "BSFaceGenAnimationData.h"
#include "enums/BGSBodyPartDefs.h"

// @f4 0x140e725c0  game/ai/AIProcess_MiddleHigh.cpp:2196
namespace ns_AIProcess_GenerateStanceData {
// src: PC_PDB_2019 0x140e725c0

enum ACTOR_STANCE { ACTOR_STANCE_COUNT = 6 };
enum ACTOR_STANCE_MODIFIER { ACTOR_STANCE_MODIFIER_COUNT = 2 };

unsigned int GetStanceKey(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeModifier);

// AnimationStanceNodeLocationData<NiPoint3>'s unset location
extern "C" NiPoint3 NiPoint3_ZERO;
// the stance height used when an actor has no data for a stance
extern "C" float real_bf800000;

template <class T>
class AnimationStanceNodeLocationData {
public:
    ~AnimationStanceNodeLocationData();

    T Location;
    char pad0C[0x18];
};

struct AnimationStanceData {
    unsigned int uiKey;
    AnimationStanceNodeLocationData<NiPoint3> LocationData;
};

class AnimationStanceDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void clear() {
        AnimationStanceData* pData = (AnimationStanceData*)data;
        if (pData) {
            unsigned int uiSize = size;
            for (unsigned int i = 0; i < uiSize; ++i) pData[i].LocationData.~AnimationStanceNodeLocationData();
            Deallocate();
            size = 0;
        }
    }
    unsigned int find(unsigned int auiKey) const {
        unsigned int uiIndex = 0xFFFFFFFF;
        unsigned int uiSize = size;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i) {
            if (auiKey == ((const AnimationStanceData*)data)[i].uiKey) uiIndex = i;
        }
        return uiIndex;
    }
};

class IAnimationStanceData {
public:
    virtual void Unk_00();
    virtual void AddNodeLocationData();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void GetStanceData(void* apGraph, AnimationStanceDataArray& arStanceData);
};

class MiddleHighProcessData {
public:
    char pad00[0x350];
    IAnimationStanceData* pStanceDataProvider;   // 0x350
    AnimationStanceDataArray StanceData;                // 0x358
    float fStanceHeight[6][2];                          // 0x370
    float fStanceBaseHeight;                            // 0x3a0
};

class TESRace {
public:
    char pad00[0x278];
    float fHeightScale;                                 // 0x278
};

class TESObjectREFR {
public:
    float GetScale() const;

    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void Unk_32();
    virtual void Unk_33();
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
    virtual void Unk_4C();
    virtual void Unk_4D();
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
    virtual void Unk_70();
    virtual void Unk_71();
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
    virtual void* GetAnimationGraph(unsigned int auiIndex) const;   // 0x458
    virtual void Unk_8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESRace* GetVisualsRace() const;                        // 0x488
};

class Actor : public TESObjectREFR {
public:
    float GetHeight() const;
};

class AIProcess;

struct EquippedItemHeightFunctor {
    const Actor* const* ppActor;
};

void AIProcess_ForEachEquippedItem_lambda_88b1d2a3(AIProcess* apThis, unsigned char aucSlotCount, const EquippedItemHeightFunctor& arFunctor);
struct ClearEquippedItemHeightFunctor {};

void AIProcess_ForEachEquippedWeapon_lambda_282d8ff6(AIProcess* apThis, const ClearEquippedItemHeightFunctor& arFunctor);

class AIProcess {
public:
    void GenerateStanceData(const Actor& arActor);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;                 // 0x08
};

void AIProcess::GenerateStanceData(const Actor& arActor) {
    if (!pMiddleHigh) return;
    void* pGraph = arActor.GetAnimationGraph(0);
    MiddleHighProcessData* pData = pMiddleHigh;
    if (pData->pStanceDataProvider && pGraph) {
        pData->pStanceDataProvider->GetStanceData(pGraph, pData->StanceData);
        const Actor* pActor = &arActor;
        EquippedItemHeightFunctor functor = {&pActor};
        AIProcess_ForEachEquippedItem_lambda_88b1d2a3(this, 43, functor);
        float fHeight = arActor.GetHeight();
        float fRaceScale = arActor.GetVisualsRace()->fHeightScale;
        float fRaceHeight = arActor.GetScale() * fRaceScale;
        float fBase;
        if (fRaceHeight > 0.0f && fHeight - fRaceHeight > 0.0f) {
            fBase = fHeight - fRaceHeight;
        } else {
            fBase = 0.0f;
        }
        float fDefault = real_bf800000;
        pMiddleHigh->fStanceBaseHeight = fBase;
        for (unsigned int uiStance = 0; uiStance < ACTOR_STANCE_COUNT; ++uiStance) {
            for (unsigned int uiModifier = 0; uiModifier < ACTOR_STANCE_MODIFIER_COUNT; ++uiModifier) {
                unsigned int uiKey = GetStanceKey((ACTOR_STANCE)uiStance, (ACTOR_STANCE_MODIFIER)uiModifier);
                float fValue;
                MiddleHighProcessData* pMH = pMiddleHigh;
                const NiPoint3* pLocation = 0;
                if (pMH) {
                    unsigned int uiIndex = pMH->StanceData.find(uiKey);
                    if (uiIndex < pMH->StanceData.size) {
                        pLocation = &((AnimationStanceData*)pMH->StanceData.data)[uiIndex].LocationData.Location;
                    }
                }
                if (pLocation && (NiPoint3_ZERO.x != pLocation->x || NiPoint3_ZERO.y != pLocation->y ||
                                  NiPoint3_ZERO.z != pLocation->z)) {
                    fValue = pMH->fStanceBaseHeight + pLocation->z;
                    if (fValue >= fHeight) fValue = fHeight;
                } else {
                    fValue = fDefault;
                }
                pMH->fStanceHeight[uiStance][uiModifier] = fValue;
            }
        }
    } else {
        pData->StanceData.clear();
        AIProcess_ForEachEquippedWeapon_lambda_282d8ff6(this, ClearEquippedItemHeightFunctor());
        float (*pHeight)[2] = pMiddleHigh->fStanceHeight;
        const size_t halfStanceCount = ACTOR_STANCE_COUNT / 2;
        memset(pHeight, 0, halfStanceCount * sizeof(*pHeight));
        memset(pHeight + halfStanceCount, 0, (ACTOR_STANCE_COUNT - halfStanceCount) * sizeof(*pHeight));
    }
}
}   // namespace ns_AIProcess_GenerateStanceData

// @f4 0x140e73f80  game/ai/AIProcess_MiddleHigh.cpp:4198
namespace ns_AIProcess_UpdateKnockState {
struct Actor;
struct AIProcess;
struct SceneObject;
struct AnimationGraph;
struct AnimationData;
struct ActionQueue;
struct ActionSource;


struct SceneObject
{
    unsigned char objectState[0xa0];
    NiPoint3 position;
    unsigned char childState[0x7c];
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childCount;

    SceneObject* GetAt(uint32_t index) const { return index < childCount ? children[index] : 0; }
    SceneObject* GetAtR(uint32_t index) const { return index >= childCount ? 0 : children[index]; }
};

struct AnimationGraph
{
    struct Operations
    {
        void (*destroy)(AnimationGraph*, unsigned int);
    };

    const Operations* operations;
    volatile long references;

    void Release()
    {
        if (!_InterlockedDecrement(&references))
            operations->destroy(this, 1);
    }
};

struct IAnimationGraphManagerHolder
{
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetGraph(AnimationGraph** graph);
};

struct ActorOperations
{
    void* formOperations[14];
    void (*setTransition)(Actor*, uint32_t);
    void* actorOperations[82];
    void (*resetAnimation)(Actor*, uint32_t);
    void* animationOperations[42];
    void* (*getAnimationRoot)(Actor*);
    void* transitionOperations[51];
    bool (*blocksTransition)(Actor*, bool);
};

struct ActorHead
{
    const ActorOperations* operations;
    unsigned char formFields[0x40];
    IAnimationGraphManagerHolder graph;
    unsigned char actorState[0xb0];
    ActionQueue* queue;
    unsigned char transitionFields[0x20];
};

struct ActorState
{
    void* stateOperations;
    uint32_t actorStateFlags;
    uint32_t moreFlags;

    void SetKnockState(uint32_t knockState)
    {
        actorStateFlags &= 0xfe1fffff;
        actorStateFlags |= (knockState & 0xf) << 21;
    }
};

struct Actor : ActorHead, ActorState
{
    unsigned char conditionState[0x198];
    uint32_t conditionFlags;

    bool IsHighFlagSet() const { return (conditionFlags >> 31) & 1; }
};

struct bhkCharacterController
{
    unsigned char runtimeState[0x300];
    uint8_t flags;
};

struct MiddleHighProcessData
{
    unsigned char baseState[0x3e0];
    bhkCharacterController* runtime;
    unsigned char actionState[0x48];
    float knockTimer;
};

struct AIProcess
{
    MiddleLowProcessData* operations;
    MiddleHighProcessData* pMiddleHigh;

    void UpdateKnockState(Actor& arActor);
};

struct CollisionObject;

struct Settings
{
    unsigned char settingsTable[0xb5c];
    uint32_t blockedForm;
};

extern FixedString FixedStrings_strBip01Spine;
extern const float real_bf800000;
extern const float fExplosionKnockStateExplodeDownTime_uValue_str;
extern float appTimer_fDelta;
extern Settings* pPlayer_2;
extern ActionSource* TaskQueueInterface_pInstance;

void BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(AnimationGraph* graph, bool* hasRagdoll);
void BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraints(AnimationGraph* graph, bool* constraintsUpdated);
void* TESObjectREFR_Get3D(Actor* actor);
SceneObject* ActorUtils_GetBodyPart3D_Actor(Actor* actor, const uint32_t* index, bool allowCached, uint32_t flags);
const char* BSFixedString_QString(const FixedString* name);
CollisionObject* TESObjectREFR_GetActorBone(Actor* actor, void* root, const char* name);
bool bhkUtilFunctions_GetFaceUp(CollisionObject* collision, uint32_t mode);
float NiPoint3_GetZAngleFromVector(const NiPoint3* movedir);
void Actor_SetHeading_float(Actor* actor, float angle);
void ExtraDataList_SetRagDollData(ActionQueue* queue, uint32_t kind);
uint32_t* TESObjectREFR_GetHandle(Actor* actor, uint32_t* form);
bool Actor_IsRagdollAtRest(Actor* actor);
void TaskQueueInterface_QueueGetUpFromKnock(ActionSource* source, Actor* actor);
AnimationData* Actor_GetBodyPartData(Actor* actor);
const FixedString* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(AnimationData* data, uint32_t index);
void* BSUtilities_GetObjectByName(void* root, const FixedString* name, bool recurse, bool includeHidden);
BSFaceGenAnimationData* AIProcess_GetFaceAnimationData(AIProcess* controller, Actor* actor);
void BSFaceGenAnimationData_SetDead(BSFaceGenAnimationData* event, bool active, uint32_t flags);
void SetupKnockOutCharController(Actor* actor);

void AIProcess::UpdateKnockState(Actor& arActor)
{
    if (!pMiddleHigh)
        return;

    const uint32_t knockState = (arActor.actorStateFlags >> 21) & 0xf;
    if (!knockState)
        return;

    bool hasRagdollFunc = false;
    AnimationGraph* graph = 0;
    if (arActor.graph.GetGraph(&graph))
        BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(graph, &hasRagdollFunc);
    if (graph)
        graph->Release();

    switch (knockState)
    {
    case 5:
        if (!hasRagdollFunc)
        {
            void* root = TESObjectREFR_Get3D(&arActor);
            const uint32_t parentIndex = 0x12;
            SceneObject* parent = ActorUtils_GetBodyPart3D_Actor(&arActor, &parentIndex, false, 0);
            if (parent)
            {
                SceneObject* child = parent->childCount <= 0 ? 0 : parent->children[0];
                const uint32_t targetIndex = 1;
                SceneObject* target = ActorUtils_GetBodyPart3D_Actor(&arActor, &targetIndex, false, 0);
                if (target)
                {
                    const MiddleHighProcessData* current = pMiddleHigh;

                    NiPoint3 movedir = {target->position.x - child->position.x,
                                   target->position.y - child->position.y,
                                   target->position.z - child->position.z};
                    bhkCharacterController* runtime = 0;
                    if (current)
                        runtime = current->runtime;
                    if (!(runtime->flags & 1))
                    {
                        const char* name = BSFixedString_QString(&FixedStrings_strBip01Spine);
                        CollisionObject* collision = TESObjectREFR_GetActorBone(&arActor, root, name);
                        if (collision && bhkUtilFunctions_GetFaceUp(collision, 0))
                        {
                            movedir.x *= real_bf800000;
                            movedir.y *= real_bf800000;
                            movedir.z *= real_bf800000;
                        }
                    }
                    arActor.SetKnockState(0);
                    if (movedir.x != 0.0f || movedir.y != 0.0f)
                        Actor_SetHeading_float(&arActor, NiPoint3_GetZAngleFromVector(&movedir));
                }
            }

            bool updateRagdollConstraintsFunc = false;
            AnimationGraph* currentGraph = 0;
            if (arActor.graph.GetGraph(&currentGraph))
                BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraints(currentGraph, &updateRagdollConstraintsFunc);
            if (currentGraph)
                currentGraph->Release();

            arActor.SetKnockState(6);
        }
        arActor.operations->setTransition(&arActor, 4);
        ExtraDataList_SetRagDollData(arActor.queue, 0);
        break;

    case 3:
        if ((arActor.actorStateFlags & 0x1e0000) == 0xe0000)
            break;
    case 1:
        if (!arActor.operations->blocksTransition(&arActor, true) &&
            !arActor.IsHighFlagSet())
        {
            const uint32_t blockedForm = pPlayer_2->blockedForm;
            uint32_t form;
            if (*TESObjectREFR_GetHandle(&arActor, &form) != blockedForm &&
                (Actor_IsRagdollAtRest(&arActor) || !(pMiddleHigh->knockTimer > 0.0f)))
            {
                arActor.SetKnockState(8);
                TaskQueueInterface_QueueGetUpFromKnock(TaskQueueInterface_pInstance, &arActor);
                pMiddleHigh->knockTimer = 0.0f;
                break;
            }
        }
        pMiddleHigh->knockTimer -= appTimer_fDelta;
        break;

    case 2:
    case 4:
        if (!hasRagdollFunc)
        {
            AnimationData* animation = Actor_GetBodyPartData(&arActor);
            if (animation)
            {
                const FixedString* name = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(animation, BGSBodyPartDefs::LIMB_TORSO);
                if (name && BSFixedString_QString(name))
                {
                    void* root = arActor.operations->getAnimationRoot(&arActor);
                    if (BSUtilities_GetObjectByName(root, name, true, true))
                        break;
                }
            }
        }

        arActor.operations->resetAnimation(&arActor, 0);
        pMiddleHigh->knockTimer = fExplosionKnockStateExplodeDownTime_uValue_str;
        arActor.SetKnockState(knockState == 4 ? 3 : 1);

        BSFaceGenAnimationData* event = AIProcess_GetFaceAnimationData(this, &arActor);
        if (event && !event->bDead)
            BSFaceGenAnimationData_SetDead(event, true, 0);
        SetupKnockOutCharController(&arActor);
        break;
    }
}
}   // namespace ns_AIProcess_UpdateKnockState

// @f4 0x140e75800  game/ai/AIProcess_MiddleHigh.cpp:4868
struct AIProcess_CalculateAndStoreWalkingFurnitureEntryInfo_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" void AIProcess_CalculateAndStoreWalkingFurnitureEntryInfo(AIProcess_CalculateAndStoreWalkingFurnitureEntryInfo_Struct* self, float a, float b)
{
    uint8_t* p = self->unk08;
    if (b < a) {
        p[0x4B6] = 0;
        p = self->unk08;
        *reinterpret_cast<float*>(p + 0x41C) = b;
    } else {
        p[0x4B6] = 1;
        p = self->unk08;
        *reinterpret_cast<float*>(p + 0x41C) = a;
    }
}

// @f4 0x140e79ea0  game/ai/AIProcess_MiddleHigh.cpp:6625
namespace ns_AIProcess_CheckRangeWaypointIdleTimer {
extern float AITimer_fTimer;

struct Actor
{
    char pad00[0x464];
    float value;
};

struct AIProcess
{
    bool AIProcess_CheckRangeWaypointIdleTimer();

    char pad00[8];
    Actor* actor;     // 0x08
};

bool AIProcess::AIProcess_CheckRangeWaypointIdleTimer()
{
    if (actor)
    {
        if (actor->value - AITimer_fTimer <= 0.0f)
            return true;
    }
    return false;
}
}   // namespace ns_AIProcess_CheckRangeWaypointIdleTimer

// @f4 0x140e7a670  game/ai/AIProcess_MiddleHigh.cpp:6501
// src: PC_PDB_2019 0x140e7a670 (declaration types; members are read and written at byte offsets)

void AIProcess_UpdateHitReactionTimer(uint8_t*, float);
void AIProcess_EndDeferredKill(uint8_t*, bool, uint8_t*);
void AIProcess_UpdateMountDismountTimer(uint8_t*, uint8_t*, float);

void AIProcess_UpdateTimers(uint8_t* self, uint8_t* arActor, float afDelta)
{
    float v0;
    uint64_t v1;
    float v2;
    uint64_t v3;
    uint64_t t0;
    float t1;
    uint64_t t2;
    uint64_t t3;
    float t4;
    uint64_t t5;
    if ((*(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh != (uint64_t)0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x488) > 0)) {
            if (((*(uint32_t*)(arActor + 0x130) & 0x1c000) == 0)) {
                if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x4b5) == (uint8_t)0x0)) {
                    *(float*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x454) = (*(float*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x454) - afDelta);
                    if (!(0.0f < *(float*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x454))) {
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x454) = 0;
                        AIProcess_EndDeferredKill(self, false, arActor);
                    }
                }
            }
        }
    }
    t0 = *(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh;
    if ((t0 != (uint64_t)0)) {
        t1 = *(float*)((uint8_t*)(uint8_t*)t0 + 0x458);
        if (!(t1 <= 0.0f)) {
            *(float*)((uint8_t*)(uint8_t*)t0 + 0x458) = (t1 - afDelta);
            t2 = *(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh;
            if (!(0.0f < *(float*)((uint8_t*)(uint8_t*)t2 + 0x458))) {
                *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x458) = 0;
                *(uint32_t*)(arActor + 0x43c) = (*(uint32_t*)(arActor + 0x43c) & 0xffffbfffu);
            }
            v0 = (t1 - afDelta);
        } else {
            v0 = t1;
        }
        v1 = t2;
    } else {
        v1 = (uint64_t)0;
    }
    t3 = *(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh;
    if ((t3 != (uint64_t)0)) {
        t4 = *(float*)((uint8_t*)(uint8_t*)t3 + 0x45c);
        if (!(t4 <= 0.0f)) {
            *(float*)((uint8_t*)(uint8_t*)t3 + 0x45c) = (t4 - afDelta);
            t5 = *(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh;
            if (!(0.0f < *(float*)((uint8_t*)(uint8_t*)t5 + 0x45c))) {
                *(uint32_t*)((uint8_t*)(uint8_t*)t5 + 0x45c) = 0;
                *(uint32_t*)(arActor + 0x134) = (*(uint32_t*)(arActor + 0x134) & 0xfffffdffu);
            }
            v2 = (t4 - afDelta);
        } else {
            v2 = t4;
        }
        v3 = t5;
    } else {
        v3 = (uint64_t)0;
    }
    AIProcess_UpdateMountDismountTimer(self, arActor, afDelta);
    AIProcess_UpdateHitReactionTimer(self, afDelta);
}

// @f4 0x140e817d0  game/ai/AIProcess_MiddleHigh.cpp:8982
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float fMovementBlockedTimer_uValue_str;

struct Timing
{
    uint8_t unk00[8];
    void* link;
    uint8_t unk10[0x10];
    float value;
};

struct Parent
{
    uint8_t unk00[0x60];
    Timing timing;
};

struct Child;

struct Node
{
    uint8_t unk00[8];
    Parent* parent;
    uint8_t unk10[8];
    Timing timing;
};

float Calendar_GetTimeScale(void* clock);
float Calendar_GetHour(void* clock);
void AIProcess_AddToProcedureIndexRunning(Node* node, void* arg, int flag);
void TESPackage_SetIsCreated(Child* child, bool flag);

static bool HasMoved(float now, float start)
{
    return fabsf(now - start) >= fMovementBlockedTimer_uValue_str;
}

void AIProcess_ProcessMovementBlocked(Node* node, void* arg)
{
    bool refresh = true;
    if (Calendar_GetTimeScale(BSTSingletonSDMBase_pinstanceS_Calendar) > 0.0f)
    {
        Parent* parent = node->parent;
        float start;
        if (parent)
        {
            Timing* timing = parent->timing.link ? &parent->timing : &node->timing;
            start = timing->value;
        }
        else
            start = node->timing.value;
        float now = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
        refresh = fabsf(now - start) >= fMovementBlockedTimer_uValue_str;
    }
    if (refresh)
    {
        AIProcess_AddToProcedureIndexRunning(node, arg, 1);
        if (node->timing.link)
            TESPackage_SetIsCreated((Child*)node->timing.link, true);
    }
}

// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "AIProcess.h"
#include "BSExtraData.h"
#include "types/BaseExtraList.h"
#include "types/CombatController.h"
#include "types/CastPowerItem.h"
#include "types/TESFaction.h"
#include "enums/BGSBodyPartDefs.h"
#include "enums/COL_LAYER.h"
#include "hknpCollisionTypes.h"

// @f4 0x140da0660  game/ai/Actor.cpp:18764
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("VF")
namespace ns_Actor_FinishLoadGame {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template<class F> struct PtrTo { typedef F* T; };
#define VF(F, p, o) (*(PtrTo<F>::T)(*(uint8_t**)(p) + (o)))

struct bhkRagdollPenetrationUtil { virtual void Delete(uint32_t flag); long refCount; };

class ExtraDataList {
public:
    uint8_t pad00[0x08];
    uint8_t extraData[0x18];
    BSReadWriteLock lock;
};

class hknpBSWorld;
class bhkWorld {
public:
    uint8_t pad00[0x60];
    hknpBSWorld* spWorldNP;
};

class TESObjectCELL { public: bhkWorld* GetHavokWorld(); };
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);

class BGSLoadFormBuffer {
public:
    void* vftable;
    uint8_t pad08[0x38];
    uint32_t uiChangeFlags;
};

struct TESRace {
    uint8_t pad00[0x1a0];
    uint32_t uiFlags;
};

class TESPackage {
public:
    uint8_t pad00[0x2a];
    uint16_t usPackFlags;
};

class TESFurniture;
struct TESNPC {
    uint8_t pad00[0x68];
    uint8_t actorBaseData[0x08];
    uint32_t uiTemplateUseFlags;
    uint8_t pad74[0x144];
    TESRace* pRace;
    uint8_t pad1c0[0xe8];
    TESFurniture* pPowerArmorRef;
    uint8_t pad2b0[0x18];
    TESFaction* pCrimeFaction;
};

struct bhkCharacterController {
    uint8_t pad00[0x334];
    uint32_t uiZeroLo;
    uint32_t uiZeroHi;
};

struct ProcessLists {
    uint8_t pad00[0x217];
    uint8_t bFlag217;
};

struct SaveLoadManager {
    uint8_t pad00[0x360];
    uint32_t uiFlags;
};

struct ActorValueSingleton {
    uint8_t pad00[0xc8];
    void* pAV_C8;
    uint8_t padD0[0x38];
    void* pAV_108;
    uint8_t pad110[0x1a0];
    void* pAV_2B0;
};

struct TESForm {
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

struct ActorStateSub {
    void* vftable;
    uint32_t uiState1;
    uint32_t uiState2;
};

struct SubObj {
    void* vftable;
};

struct ActorValueOwnerSub {
    virtual void Slot00();
    virtual float GetValue(void* av);
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot28();
    virtual void ModValue(int mod, void* av, float val);
};

class MovementControllerNPC;
class Actor {
public:
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad08[0x08];
    uint32_t uiFormFlags;           // +0x010
    uint32_t iFormID;               // +0x014
    uint8_t pad18[0x02];
    uint8_t cFormType;              // +0x01a
    uint8_t pad1b[0x0d];
    uint32_t uiHandleRefCount;      // +0x028
    uint8_t pad2c[0x1c];
    SubObj animGraphHolder;         // +0x048
    uint8_t pad50[0x08];
    ActorValueOwnerSub actorValueOwner; // +0x058
    uint8_t pad60[0x58];
    TESObjectCELL* pParentCell;     // +0x0b8
    uint8_t padC0[0x20];
    TESNPC* pBaseForm;              // +0x0e0
    uint8_t padE8[0x18];
    ExtraDataList* spExtraList;     // +0x100
    uint8_t pad108[0x18];
    uint8_t magicTargetFlags;       // +0x120
    uint8_t pad121[0x07];
    ActorStateSub actorState;       // +0x128
    uint8_t pad138[0x198];
    struct Flags32 { uint32_t v; void Set(uint32_t b) { v |= b; } void Clear(uint32_t b) { v &= ~b; } } m_uFlags; // +0x2d0
    uint8_t pad2d4[0x2c];
    AIProcess* pCurrentProcess;     // +0x300
    uint8_t pad308[0x10];
    MovementControllerNPC* spMovementController;     // +0x318
    uint8_t pad320[0x08];
    CombatController* pCombatController;        // +0x328
    uint8_t pad330[0x48];
    uint32_t eCriticalStage;        // +0x378
    uint8_t pad37c[0x10];
    uint32_t fVoiceTimer;           // +0x38c
    uint8_t pad390[0x38];
    void* pMagicCastersA[4];        // +0x3c8
    void* pSelectedSpell[4];        // +0x3e8
    CastPowerItem* pCastPowerItems;          // +0x408
    TESForm* pSelectedPower;       // +0x410
    TESRace* pRace;                 // +0x418
    uint8_t pad420[0x1c];
    uint32_t uiFlags;               // +0x43c
    uint8_t pad440[0x38];
    uint32_t iLastSeenTime;         // +0x478
    uint8_t pad47c[0x0c];
    uint8_t bRaceSwitchPending;     // +0x488
    uint8_t cSoundCallBackSet;      // +0x489
};

struct CFilter {
    union { uint32_t raw; struct { uint16_t layer; uint16_t group; } s; };
    CFilter() : raw(0) {}
};
struct ActionDataVal {
    union { float fData; int iData; uint32_t uiData; };
    ActionDataVal(float v = 0.0f) : fData(v) {}
};
struct IdlePair { void* a; void* b; IdlePair() : a(0), b(0) {} };
struct EmptyLambda { uint8_t v; };
struct AdditionFlags { uint8_t m_storage; AdditionFlags(uint8_t x = 0) : m_storage(x) {} };

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern uint32_t iCombatUnloadedActorLastSeenTimeLimit_uValue_str;
extern Actor* pPlayer_2;
extern SaveLoadManager* pSaveLoadGame;
extern const float real_3f000000;
extern const float real_40a00000;
extern const float real_42960000;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint8_t FixedStrings_strLimbNodeName;
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* hkContainerHeapAllocator_s_alloc;
extern void* TaskQueueInterface_pInstance;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern uint8_t ManualGraphChange;

void TESObjectREFR_FinishLoadGame(Actor* a, BGSLoadFormBuffer* ld);
void AIProcess_FinishLoadGame(AIProcess* p, BGSLoadFormBuffer* ld);
void CombatController_FinishLoadGame(void* p, BGSLoadFormBuffer* ld);
uint32_t Calendar_GetHoursPassed(void* p);
void* TESObjectREFR_Get3D(Actor* a);
int Actor_GetDesiredProcessLevel(Actor* a);
void Actor_MovetoMiddleLow(Actor* a);
void Actor_MovetoLow(Actor* a, int v);
float Calendar_GetHour(void* p);
void AIProcess_SetLastTimeProcessed(AIProcess* p, float t, int v);
void ProcessLists_RemoveActorFromTempChangeList(ProcessLists* m, Actor* a);
void ProcessLists_AddActorToTempChangeList(ProcessLists* m, Actor* a);
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* out, Actor* a);
void ProcessLists_RemoveReference(ProcessLists* m, uint32_t* h, int lvl);
void AIProcess_dtor(AIProcess* p);
void AIProcess_SetSleepingTimer(AIProcess* p, float v);
void AIProcess_StartMountDismountTimer(AIProcess* p);
void AIProcess_ForEachEquippedWeapon_lambda_8c509d59(AIProcess* p, void* fn);
void AIProcess_SetWeaponBonesCulled(AIProcess* p, Actor* a, bool b, int v);
Actor* TESForm_GetFormByNumericID(uint32_t id);
void Actor_ChangeProcessLevel_PROCESS_TYPE(Actor* a, int v);
bhkCharacterController* AIProcess_GetCharController(AIProcess* p);
void bhkCharacterController_SetWorld(bhkCharacterController* cc, bhkWorld* w);
void* AIProcess_GetPoseBound(AIProcess* p);
bool TESObjectREFR_GetEditorDead(Actor* a);
void TESObjectREFR_MoveToEditorLocation(Actor* a, int x, int y);
bool AIProcess_GetRagdollPenetrationUtil(AIProcess* p, bhkRagdollPenetrationUtil** out);

void bhkRagdollPenetrationUtil_Initialize(bhkRagdollPenetrationUtil* m, void* obj, uint32_t group);
void* BaseExtraList_GetExtraData(void* list, uint8_t type);
bool BaseExtraList_HasExtra(void* list, uint8_t type);
void ExtraAttachedArrows3D_FinishLoadGame(void* x, void* obj);
bool Actor_ShouldBeRagdolled(Actor* a);
void BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor(bhkRagdollPenetrationUtil* m, bool* v);
void BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollGraphSyncFunctor(bhkRagdollPenetrationUtil* m, struct Ev2* v);
void NiAVObject_Update(void* obj, void* s);
void BSAnimationGraphManager_ForEachAnimationGraph_SyncFromTargetFunctor(bhkRagdollPenetrationUtil* m, uint8_t* v);
void BSAnimationGraphManager_ForEachAnimationGraph_InitRagdollFunctor(bhkRagdollPenetrationUtil* m, uint8_t* v);
void Actor_ForEachAttackState_lambda_86b9eb0a(Actor* a, Actor** fn);
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* p);
void hknpBSWorld_markForWrite(void* w);
void hknpBSWorld_unmarkForRead(void* w);
void hknpBSWorld_unmarkForWrite(void* w);
void BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff(void* obj, bhkWorld** fn);
bool TESObjectREFR_GetDismembered(Actor* a, int v);
void* BSUtilities_GetObjectByName(void* obj, uint8_t* name, bool x, bool y);
void BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e(void* obj, const EmptyLambda& t);
bool Actor_IsOnMount(Actor* a);
void bhkUtilFunctions_SetLayerAndGroup(void* obj, int layer, uint32_t group);
void bhkWorld_SetMotion(void* obj, int mode, bool x, bool y, bool z);
void BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollInWorldCacheValue(bhkRagdollPenetrationUtil* m, struct Ev2* v);
uint8_t* hkLifoAllocator_allocateFromNewSlab(void* heap, int n);
void hkLifoAllocator_slowBlockFree(void* heap, void* p, int n);
bool AIProcess_GetShouldWeaponsBeCulled(AIProcess* p);
void BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137(void* obj, void* fn);
void hknpWorld_addBodies(void* w, void* data, int n, int mode, AdditionFlags x = 0);
void BSAnimationGraphManager_ForEachAnimationGraph_ChangeMotionOnAttachments(bhkRagdollPenetrationUtil* m, struct EvInt* v);
void BSAnimationGraphManager_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor(bhkRagdollPenetrationUtil* m, uint8_t* v);
void BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraints(bhkRagdollPenetrationUtil* m, uint8_t* v);
void BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor(bhkRagdollPenetrationUtil* m, uint8_t* v);
void bhkWorld_RemoveObjects(void* obj, bool x, int y);
void BSAnimationGraphManager_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor(bhkRagdollPenetrationUtil* m, uint8_t* v);
void bhkWorld_AddObjects(bhkWorld* w, void* obj, bool x, bool y, int z, bool q, void* r);
void bhkUtilFunctions_SetLayerAndSync(void* obj, int layer, bool x);
void AIProcess_CloseEyesInstantly(AIProcess* p, Actor* a);
void TaskQueueInterface_QueueActorApplyCriticalStage(void* m, Actor* a);
void Actor_UpdateCombatData(Actor* a);
void Actor_UpdateDismemberedLimbVel(Actor* a);
uint32_t AIProcess_GetOccupiedFurnitureMarkerID(AIProcess* p);
void Actor_StopInteractingQuick(Actor* a, bool x, bool y, bool z);
void AIProcess_ClearPerks(AIProcess* p);
ActorValueSingleton* BSTSingletonImplicit_ActorValue_QInstance();
void ActorUtils_CalculateDamageTypeResistances(Actor* a);
void Actor_ClearAnimationStates(Actor* a);
void AIProcess_StartStaggerTimer(AIProcess* p);
void ActorSounds_UpdateAwakeSound(Actor* a);
void MagicItem_Preload(void* p);
void Actor_SetSelectedSpell(Actor* a, uint32_t i, int v);
void Actor_SetSelectedPower(Actor* a, int v);
void TaskQueueInterface_QueueSendRaceSwitchComplete(void* m, Actor* a);
void Actor_ForceUpdateCachedMovementType(Actor* a);
void AIProcess_UpdateWeaponCullState(AIProcess* p, Actor* a);
bool AIProcess_IsDefaultSubgraphFinishedLoading(AIProcess* p, Actor* a);
void AIProcess_ClearUnusedDefaultAnimationSet(AIProcess* p, Actor* a);
void* TESObjectREFR_GetHandle(Actor* a, uint32_t* out);
bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(void* m, void* h);
uint8_t AIProcess_GetArchetypeChangeType(AIProcess* p);
void* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor();
void* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype();
void* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();
bool BGSAnimationSystemUtils_RunActionOnActor_bool(Actor* a, void* data, bool x);
void AIProcess_SetArchetypeChangeType(AIProcess* p, uint8_t* v);
uint8_t AIProcess_IsItemEquipQueued(AIProcess* p);
void Actor_PollItemEquip(Actor* a, uint8_t v);
void BGSAnimationSystemUtils_CheckActorAfterLoadAndInitializeIfNecessary(Actor* a);
void Actor_CalculateEssentialProtected(Actor* a);
void BGSAnimationSystemUtils_ReleaseUnrecoverableSubgraphsForLoadedActor(Actor* a);
void MovementControllerNPC_FinishLoadGame(void* p);
bool TESActorBaseData_GetUsesLeveledTemplate(void* p, uint32_t v);
int Actor_GetFactionRank(Actor* a, void* x, int v);
bool PowerArmor_QActorInPowerArmor(Actor* a);
void* PowerArmor_GetFrameKeyword();
int TESObjectREFR_GetKeywordItemCount(Actor* a, void* x, int v, bool b, void* p);
void PowerArmor_SwitchToPowerArmor(Actor* a, int x, int y);
bool CombatFormulas_IsConditionCrippled(Actor* a, void* x);

struct Ev2 { uint8_t a; uint8_t b; };
struct EvInt { int a; uint8_t b; };

void ActionInput_dtor(void* input);
class __declspec(novtable) ActionInput_ctor_ {
public:
    ActionInput_ctor_(int type, Actor* actor, void* action, void* target, ActionDataVal h);
    ~ActionInput_ctor_() { ActionInput_dtor(this); }
    virtual void Unk00();
    void* f08; void* f10; void* f18; uint32_t f20;
};
struct ActionOutput {
    BSFixedString f00; BSFixedString f08; uint32_t f10; IdlePair f18; uint32_t f28;
    ActionOutput() : f10(0), f18(), f28(0) {}
};
class BGSActionData : public ActionInput_ctor_, public ActionOutput {
public:
    BGSActionData(int type, Actor* actor, void* action, void* target = 0, ActionDataVal h = 0.0f)
        : ActionInput_ctor_(type, actor, action, target, h), uiFlags(0) {}
    virtual ~BGSActionData() { }
    uint32_t uiFlags;
};
class TESActionData : public BGSActionData {
public:
    TESActionData(int type, Actor* actor, void* action, void* target = 0, ActionDataVal h = 0.0f) : BGSActionData(type, actor, action, target, h) {}
    virtual ~TESActionData() { }
    void DoIt();
};

static inline void Release(bhkRagdollPenetrationUtil* p) { if (p) { if (_InterlockedDecrement(&p->refCount) == 0) p->Delete(1); } }
template<class V, void (*F)(bhkRagdollPenetrationUtil*, V*)> static inline void Visit(SubObj* holder, V* v)
{
    bhkRagdollPenetrationUtil* m = 0;
    if (VF(bool (*)(SubObj*, bhkRagdollPenetrationUtil**), holder, 0x20)(holder, &m))
        F(m, v);
    Release(m);
}

struct ReadLockGuard {
    BSReadWriteLock* lock;
    ReadLockGuard(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    void Release() { if (lock) lock->UnlockRead(); }
};
static inline void* ExtraGet(ExtraDataList* list, uint8_t type)
{ ReadLockGuard g(&list->lock); void* r = BaseExtraList_GetExtraData(&list->extraData, type); g.Release(); return r; }
static inline bool ExtraHas(ExtraDataList* list, uint8_t type)
{ ReadLockGuard g(&list->lock); bool r = BaseExtraList_HasExtra(&list->extraData, type); g.Release(); return r; }

static inline bhkCharacterController* GetController(Actor* a) { AIProcess* p = a->pCurrentProcess; return p ? AIProcess_GetCharController(p) : 0; }
struct Ctrl { CFilter bhkNPCollisionObject_GetCollisionFilterInfo(); };
static inline int State(Actor* a) { ActorStateSub* s = &a->actorState; return VF(int (*)(ActorStateSub*), s, 0x120)(s); }
static inline bool IsDead(Actor* a, bool b) { return VF(bool (*)(Actor*, bool), a, 0x600)(a, b); }

struct LocalArr { void* data; int size; int cap; uint8_t* local; int n; int Cap() const { return cap & 0x3fffffff; } };
static inline void BufFree(void* al, void* p, int n) { VF(void (*)(void*, void*, int), al, 0x20)(al, p, n); }
struct LifoHeap { void* v; void* f08; int slab; uint8_t* cur; uint8_t* end; uint8_t* first; };
struct ArrFn { bhkWorld* w; bool b40; bool b41; LocalArr* arr; };
struct NiUpdateData {
    float fTime; void* pCamera; uint32_t Flags; uint32_t RenderObjects; uint32_t FadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
struct LifeFn { Actor* a; bool* pb; };

static inline int Level(Actor* a) { AIProcess* p = a->pCurrentProcess; return p ? p->ucProcessLevel : -1; }

// src: PC_PDB_2019 0x140da0660
void Actor::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* a = this;
    BGSLoadFormBuffer* ld = apLoadGameBuffer;
    TESObjectREFR_FinishLoadGame(a, ld);
    AIProcess* proc = a->pCurrentProcess;
    if (proc) {
        AIProcess_FinishLoadGame(proc, ld);
        if (a->pCombatController) {
            CombatController_FinishLoadGame(a->pCombatController, ld);
            if (a->iLastSeenTime != 0) {
                uint32_t wait = iCombatUnloadedActorLastSeenTimeLimit_uValue_str;
                if (Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_Calendar) > a->iLastSeenTime + wait)
                    VF(void (*)(Actor*), a, 0x800)(a);
            }
        }
        uint32_t fl = a->uiFormFlags;
        if ((bool)((fl >> 11) & 1) || (bool)((fl >> 5) & 1)) {
            int lvl = Level(a);
            uint32_t h;
            if ((a->uiHandleRefCount & 0x3ff) == 0) h = BSUntypedPointerHandle_21_5_hNull;
            else BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&h, a);
            ProcessLists_RemoveReference(BSTSingletonSDMBase_pinstanceS_ProcessLists, &h, lvl);
            AIProcess* p = a->pCurrentProcess;
            if (p) {
                AIProcess_dtor(p);
                MemoryManager::Instance().Deallocate(p, false);
            }
            a->pCurrentProcess = 0;
        } else if (!TESObjectREFR_Get3D(a) && a != pPlayer_2) {
            if (Level(a) == 0 || Level(a) == 1) {
                int r = Actor_GetDesiredProcessLevel(a);
                if ((uint32_t)(r - 2) <= 1) {
                    if ((bool)((pSaveLoadGame->uiFlags >> 1) & 1)) {
                        if (r == 2) Actor_MovetoMiddleLow(a);
                        else Actor_MovetoLow(a, 0);
                        AIProcess_SetLastTimeProcessed(a->pCurrentProcess, Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - real_3f000000, 0);
                        ProcessLists_RemoveActorFromTempChangeList(BSTSingletonSDMBase_pinstanceS_ProcessLists, a);
                    } else {
                        ProcessLists_AddActorToTempChangeList(BSTSingletonSDMBase_pinstanceS_ProcessLists, a);
                    }
                }
            }
        }
        if (State(a) == 7) {
            if (a->pCurrentProcess && (bool)((a->uiFlags >> 8) & 1))
                AIProcess_SetSleepingTimer(a->pCurrentProcess, real_40a00000);
            else
                a->uiFlags |= 0x20000;
        }
        if (a->pCurrentProcess) {
            if ((bool)((a->uiFlags >> 3) & 1)) AIProcess_StartMountDismountTimer(a->pCurrentProcess);
            bool bdrawn = (int)((a->actorState.uiState2 >> 1) & 7) >= 3;
            LifeFn fn; fn.a = a; fn.pb = &bdrawn;
            AIProcess_ForEachEquippedWeapon_lambda_8c509d59(a->pCurrentProcess, &fn);
            AIProcess_SetWeaponBonesCulled(a->pCurrentProcess, a, bdrawn == 0, 2);
        }
    }
    if (!(bool)((a->m_uFlags.v >> 8) & 1)) {
        if (!GetSayToTopicInfoExtraData(a->spExtraList)) {
            Actor* f = TESForm_GetFormByNumericID(a->iFormID);
            if (f) {
                Actor* x = f->cFormType == 0x41 ? f : 0;
                if (x) {
                    x->cSoundCallBackSet = 1;
                    x->m_uFlags.Set(0x10000000);
                }
            }
        }
    }
    if ((bool)((pSaveLoadGame->uiFlags >> 1) & 1)) {
        uint32_t fl = a->uiFormFlags;
        if (!(bool)((fl >> 11) & 1) && !(bool)((fl >> 5) & 1))
            Actor_ChangeProcessLevel_PROCESS_TYPE(a, Actor_GetDesiredProcessLevel(a));
    } else if (BSTSingletonSDMBase_pinstanceS_ProcessLists->bFlag217 != 0) {
        a->uiFlags |= 0x10000000;
    }
    if (IsDead(a, true)) {
        bhkCharacterController* cc = GetController(a);
        if (cc) bhkCharacterController_SetWorld(cc, 0);
        void* y = a->pCurrentProcess ? AIProcess_GetPoseBound(a->pCurrentProcess) : 0;
        if (y) VF(void (*)(void*), y, 0x178)(y);
    }
    bool full;
    if (!(bool)((ld->uiChangeFlags >> 2) & 1) && (IsDead(a, true) || (a->actorState.uiState1 & 0x1e0000) == 0x20000))
        full = true;
    else
        full = false;
    bhkCharacterController* cc = GetController(a);
    if (full && TESObjectREFR_GetEditorDead(a)) {
        if (cc) { cc->uiZeroLo = 0; cc->uiZeroHi = 0; }
        TESObjectREFR_MoveToEditorLocation(a, 0, 0);
    }
    VF(void (*)(Actor*), a, 0x950)(a);
    void* obj = TESObjectREFR_Get3D(a);
    float zero = 0.0f;
    if (obj) {
        if (full) {
            bhkRagdollPenetrationUtil* spragdollPenUtil = 0;
            if (a->pCurrentProcess) {
                if (AIProcess_GetRagdollPenetrationUtil(a->pCurrentProcess, &spragdollPenUtil)) {
                    Ctrl* fc = (Ctrl*)GetController(a);
                    bhkRagdollPenetrationUtil_Initialize(spragdollPenUtil, obj, (fc ? fc->bhkNPCollisionObject_GetCollisionFilterInfo() : CFilter()).s.group);
                }
            }
            Release(spragdollPenUtil);
        }
        void* x98 = ExtraGet(a->spExtraList, 0x98);
        if (x98) ExtraAttachedArrows3D_FinishLoadGame(x98, obj);
        bool pc = Actor_ShouldBeRagdolled(a);
        if (pc) {
            bool attemptAddRagdoll = false;
            Visit<bool, BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor>(&a->animGraphHolder, &attemptAddRagdoll);
        }
        Ev2 syncFunc; syncFunc.b = pc; syncFunc.a = 0;
        Visit<Ev2, BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollGraphSyncFunctor>(&a->animGraphHolder, &syncFunc);
        NiUpdateData UpdateData;
        NiAVObject_Update(obj, &UpdateData);
        if (full) {
            uint8_t syncTransfFunc = 0;
            Visit<uint8_t, BSAnimationGraphManager_ForEachAnimationGraph_SyncFromTargetFunctor>(&a->animGraphHolder, &syncTransfFunc);
            uint8_t initRagdollFunc = 0;
            Visit<uint8_t, BSAnimationGraphManager_ForEachAnimationGraph_InitRagdollFunctor>(&a->animGraphHolder, &initRagdollFunc);
        }
        Actor* self = a;
        Actor_ForEachAttackState_lambda_86b9eb0a(a, &self);
    }
    VF(void (*)(Actor*, bool), a, 0x280)(a, true);
    bhkWorld* world;
    if (a->pParentCell && (world = a->pParentCell->GetHavokWorld()) != 0) {
        bool rag = a->pRace ? (bool)((a->pRace->uiFlags >> 18) & 1) : false;
        bool pc = Actor_ShouldBeRagdolled(a);
        TESPackage* q = a->pCurrentProcess ? AIProcess_GetPackageThatIsRunning_2(a->pCurrentProcess) : 0;
        bool big = (q && (bool)((q->usPackFlags >> 13) & 1)) ? true : false;
        bool keyed = false;
        bool attach = true;
        bool moving = State(a) != 0;
        if (moving || (a->actorState.uiState2 & 1) || (a->actorState.uiState1 & 0x1e00000) == 0xc00000 || big || (rag && !pc)) {
            bool t = true;
            attach = t;
            keyed = t;
            if ((a->actorState.uiState1 & 0x1e00000) == 0xc00000)
                { if (IsDead(a, false)) attach = false; }
        } else if (pc) {
            attach = false;
            keyed = true;
        }
        int mode = 1;
        void* hk;
        if (bhkAutoWorldMark_UseEmptyMarks == 0) {
            hk = world->spWorldNP;
            if (hk) hknpBSWorld_markForWrite(hk);
        } else {
            hk = 0;
            mode = 2;
        }
        if (obj) {
            bhkWorld* wfn = world;
            BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff(obj, &wfn);
            int layer = (State(a) != 0 || rag) ? 0x21 : 8;
            if (pc) layer = !IsDead(a, true) ? 8 : 0x20;
            int motion = pc ? 1 : 2;
            void* extra = TESObjectREFR_GetDismembered(a, BGSBodyPartDefs::LIMB_COUNT) ? BSUtilities_GetObjectByName(obj, &FixedStrings_strLimbNodeName, true, true) : 0;
            BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e(extra, EmptyLambda());
            uint32_t grp;
            if (!Actor_IsOnMount(a)) {
                Ctrl* fc2 = (Ctrl*)GetController(a);
                grp = (fc2 ? fc2->bhkNPCollisionObject_GetCollisionFilterInfo() : CFilter()).s.group;
            } else grp = 0;
            bhkUtilFunctions_SetLayerAndGroup(obj, layer, grp);
            bhkWorld_SetMotion(obj, motion, true, false, true);
            if (keyed) {
                Ev2 updateRagdollInWorldCacheFunc; updateRagdollInWorldCacheFunc.b = 0; updateRagdollInWorldCacheFunc.a = moving == 0;
                Visit<Ev2, BSAnimationGraphManager_ForEachAnimationGraph_SetRagdollInWorldCacheValue>(&a->animGraphHolder, &updateRagdollInWorldCacheFunc);
                LocalArr ragdollBodyForAddA;
                ragdollBodyForAddA.data = 0; ragdollBodyForAddA.size = 0; ragdollBodyForAddA.cap = 0x80000000; ragdollBodyForAddA.n = 0x14;
                LifoHeap* heap = (LifoHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
                uint8_t* blk = heap->cur;
                uint8_t* next = blk + 0x80;
                if (0x80 <= heap->slab && next <= heap->end) heap->cur = next;
                else blk = hkLifoAllocator_allocateFromNewSlab(heap, 0x80);
                ragdollBodyForAddA.data = blk; ragdollBodyForAddA.local = blk; ragdollBodyForAddA.cap = 0x80000014;
                bool hasX = (a->pCurrentProcess && AIProcess_GetShouldWeaponsBeCulled(a->pCurrentProcess)) ? true : false;
                ArrFn fn;
                fn.b41 = hasX;
                fn.arr = &ragdollBodyForAddA; fn.w = world; fn.b40 = moving;
                BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137(obj, &fn);
                hknpWorld_addBodies(world->spWorldNP, ragdollBodyForAddA.data, ragdollBodyForAddA.size, 2);
                if (pc) {
                    if (!IsDead(a, true)) {
                        EvInt changeMotionFunc; changeMotionFunc.b = 0; changeMotionFunc.a = 2;
                        Visit<EvInt, BSAnimationGraphManager_ForEachAnimationGraph_ChangeMotionOnAttachments>(&a->animGraphHolder, &changeMotionFunc);
                        uint8_t removeAttachmentsFunc = 0;
                        Visit<uint8_t, BSAnimationGraphManager_ForEachAnimationGraph_RemoveAttachmentsFromWorldFunctor>(&a->animGraphHolder, &removeAttachmentsFunc);
                    }
                    uint8_t updateRagdollConstraintsFunc = 0;
                    Visit<uint8_t, BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraints>(&a->animGraphHolder, &updateRagdollConstraintsFunc);
                    uint8_t func = 0;
                    Visit<uint8_t, BSAnimationGraphManager_ForEachAnimationGraph_UpdateRagdollConstraintStateFunctor>(&a->animGraphHolder, &func);
                }
                uint8_t* loc = ragdollBodyForAddA.local;
                ragdollBodyForAddA.size = loc == ragdollBodyForAddA.data ? 0 : ragdollBodyForAddA.size;
                int bytes = (ragdollBodyForAddA.n * 4 + 0x7f) & ~0x7f;
                LifoHeap* heap2 = (LifoHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
                int rounded = (bytes + 0xf) & ~0xf;
                if (bytes <= heap2->slab && loc + rounded == heap2->cur && heap2->first != loc) heap2->cur = loc;
                else hkLifoAllocator_slowBlockFree(heap2, loc, rounded);
                ragdollBodyForAddA.size = 0;
                if (ragdollBodyForAddA.cap >= 0)
                    BufFree(&hkContainerHeapAllocator_s_alloc, ragdollBodyForAddA.data, ragdollBodyForAddA.Cap() * 4);
            } else {
                bhkWorld_RemoveObjects(obj, true, 0);
                uint8_t removeRagdollFunc = 0;
                Visit<uint8_t, BSAnimationGraphManager_ForEachAnimationGraph_RemoveRagdollFromWorldFunctor>(&a->animGraphHolder, &removeRagdollFunc);
            }
            if (extra) {
                bhkWorld_AddObjects(a->pParentCell->GetHavokWorld(), extra, true, false, 0, true, 0);
                bhkWorld_SetMotion(extra, hknpMotionPropertiesId::PRESET_DYNAMIC, true, true, false);
                bhkUtilFunctions_SetLayerAndSync(extra, L_DEADBIP, true);
            }
        }
        if (cc) bhkCharacterController_SetWorld(cc, attach ? world : 0);
        if (hk) {
            if (mode == 0) hknpBSWorld_unmarkForRead(hk);
            else hknpBSWorld_unmarkForWrite(hk);
        }
    }
    VF(void (*)(Actor*), a, 0x7d8)(a);
    if (State(a) == 7 || (a->actorState.uiState1 & 0x1e0000) == 0x60000 || IsDead(a, false)) {
        if (a->pCurrentProcess) AIProcess_CloseEyesInstantly(a->pCurrentProcess, a);
    }
    if (a->eCriticalStage != ACS_NONE && VF(void* (*)(Actor*), a, 0x460)(a))
        TaskQueueInterface_QueueActorApplyCriticalStage(TaskQueueInterface_pInstance, a);
    Actor_UpdateCombatData(a);
    Actor_UpdateDismemberedLimbVel(a);
    if (a->pCurrentProcess && !Actor_IsOnMount(a)) {
        uint32_t updateRagdollInWorldCacheFunc = (a->actorState.uiState2 >> 18) & 3;
        if (updateRagdollInWorldCacheFunc != 1 && updateRagdollInWorldCacheFunc != 3 && State(a) != 0 && AIProcess_GetOccupiedFurnitureMarkerID(a->pCurrentProcess) == 0xffffffffu)
            Actor_StopInteractingQuick(a, true, true, true);
    }
    void** it = a->pMagicCastersA;
    for (size_t n = 4; n; --n) {
        if (*it) VF(void (*)(void*, BGSLoadFormBuffer*), *it, 0xd8)(*it, ld);
        ++it;
    }
    if (a->pCurrentProcess) AIProcess_ClearPerks(a->pCurrentProcess);
    VF(void (*)(Actor*), a, 0x868)(a);
    a->pRace = a->pBaseForm->pRace;
    ActorValueSingleton* av = BSTSingletonImplicit_ActorValue_QInstance();
    ActorValueOwnerSub* avo = &a->actorValueOwner;
    if (avo->GetValue(av->pAV_108) > zero)
        a->magicTargetFlags |= 2;
    ActorUtils_CalculateDamageTypeResistances(a);
    if (!(bool)((pSaveLoadGame->uiFlags >> 1) & 1) && !obj)
        Actor_ClearAnimationStates(a);
    if (ExtraHas(a->spExtraList, 0x92)) a->m_uFlags.Set(8);
    else a->m_uFlags.Clear(8);
    if ((bool)((a->actorState.uiState2 >> 9) & 1) && a->pCurrentProcess)
        AIProcess_StartStaggerTimer(a->pCurrentProcess);
    ActorSounds_UpdateAwakeSound(a);
    void** slot = a->pSelectedSpell;
    for (uint32_t i = 0; i < 4; ++i) {
        if (*slot && obj) MagicItem_Preload(*slot);
        else Actor_SetSelectedSpell(a, i, 0);
        ++slot;
    }
    TESForm* amm = a->pSelectedPower;
    if (amm) {
        if (obj) { if (amm->cFormType == 0x19) MagicItem_Preload(amm); }
        else Actor_SetSelectedPower(a, 0);
    }
    if (a->bRaceSwitchPending & 1) TaskQueueInterface_QueueSendRaceSwitchComplete(TaskQueueInterface_pInstance, a);
    Actor_ForceUpdateCachedMovementType(a);
    if (a->pCurrentProcess) {
        AIProcess_UpdateWeaponCullState(a->pCurrentProcess, a);
        if (obj) {
            if (a->pCurrentProcess && AIProcess_IsDefaultSubgraphFinishedLoading(a->pCurrentProcess, a)) {
                AIProcess_ClearUnusedDefaultAnimationSet(a->pCurrentProcess, a);
                bool flag = false;
                uint32_t f = a->actorState.uiState2;
                if (!((int)((f >> 1) & 7) >= 3) && !(f & 0xc0000) && !Actor_ShouldBeRagdolled(a)) {
                    void* g = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
                    uint32_t hh;
                    if (!BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(g, TESObjectREFR_GetHandle(a, &hh))) {
                        SubObj* gh = &a->animGraphHolder;
                        if (!VF(bool (*)(SubObj*, uint8_t*, bool*), gh, 0xa8)(gh, &ManualGraphChange, &flag) || !flag) {
                            uint8_t st = AIProcess_GetArchetypeChangeType(a->pCurrentProcess);
                            if (st) {
                                void* act = st == 1 ? AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor() : AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype();
                                bool failed;
                                {
                                    TESActionData d(2, a, act);
                                    failed = !BGSAnimationSystemUtils_RunActionOnActor_bool(a, &d, true);
                                }
                                if (failed) {
                                    TESActionData d2(2, a, AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState());
                                    d2.DoIt();
                                }
                            }
                        }
                    }
                }
                uint8_t z = 0;
                AIProcess_SetArchetypeChangeType(a->pCurrentProcess, &z);
            }
            Actor_PollItemEquip(a, AIProcess_IsItemEquipQueued(a->pCurrentProcess));
        }
        BGSAnimationSystemUtils_CheckActorAfterLoadAndInitializeIfNecessary(a);
    }
    if ((bool)((a->m_uFlags.v >> 9) & 1)) ProcessLists_AddActorToTempChangeList(BSTSingletonSDMBase_pinstanceS_ProcessLists, a);
    Actor_CalculateEssentialProtected(a);
    BGSAnimationSystemUtils_ReleaseUnrecoverableSubgraphsForLoadedActor(a);
    if (a->spMovementController) MovementControllerNPC_FinishLoadGame(a->spMovementController);
    TESNPC* base = a->pBaseForm;
    if (base && (bool)((base->uiTemplateUseFlags >> 5) & 1) && !TESActorBaseData_GetUsesLeveledTemplate(&base->actorBaseData, 0xffffffffu)) {
        void* pk = a->pBaseForm->pCrimeFaction;
        if (pk && Actor_GetFactionRank(a, pk, 0) == -1)
            a->pBaseForm->pCrimeFaction = 0;
    }
    if (PowerArmor_QActorInPowerArmor(a)) {
        if (TESObjectREFR_GetKeywordItemCount(a, PowerArmor_GetFrameKeyword(), ARMO_ID, true, 0) == 0 && a->pBaseForm && a->pBaseForm->pPowerArmorRef != 0)
            PowerArmor_SwitchToPowerArmor(a, 0, 0);
    }
    a->fVoiceTimer = 0;
    if (VF(uint8_t (*)(BGSLoadFormBuffer*), ld, 8)(ld) < 0x41) {
        if (CombatFormulas_IsConditionCrippled(a, BSTSingletonImplicit_ActorValue_QInstance()->pAV_C8)) {
            ActorValueSingleton* av2 = BSTSingletonImplicit_ActorValue_QInstance();
            ActorValueOwnerSub* owner = &a->actorValueOwner;
            owner->ModValue(1, av2->pAV_2B0, real_42960000);
        }
    }
}
}   // namespace ns_Actor_FinishLoadGame
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("VF")

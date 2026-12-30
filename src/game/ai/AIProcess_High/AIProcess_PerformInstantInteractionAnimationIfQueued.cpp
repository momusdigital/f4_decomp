#include "AIProcess.h"
#include "Actor.h"
#include "shared/ProcessLists.h"
#include "shared/SubgraphHandle.h"
#include "types/BGSKeyword.h"

class TES;
class TESFurniture;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum IO_TASK_PRIORITY {};
enum SIT_SLEEP_STATE { kSleeping = 7 };


template <> class BSTSmallArray<SubgraphHandle, 2> {
    uint32_t capacity;
    union {
        SubgraphHandle* heapData;
        SubgraphHandle inlineData[2];
    };
    uint32_t size;
};

// src: modding community (MiddleHighProcessData fields used here)
struct MiddleHighProcessData {
    unsigned char otherAIData[0x2b8];
    BSTSmallArray<SubgraphHandle, 2>* pSubgraphHandles;
    unsigned char otherAnimationData[0x3a8 - 0x2c0];
    ObjectRefHandle occupiedFurniture;
    unsigned char otherFurnitureData[0x4b8 - 0x3ac];
    bool queuedInstantInteractionAnimation;
    bool queuedModifyInitialAnimationPose;
};

struct SitSleepQueries {
    void* otherFunctions[36];
    SIT_SLEEP_STATE (*GetSitSleepState)(const ActorState*);
};

struct FurnitureKeywordQueries {
    void (*Destroy)(IKeywordFormBase*, unsigned int);
    bool (*HasKeyword)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
};

class RetainedFurniture {
public:
    explicit RetainedFurniture(TESObjectREFR* apFurniture) : pFurniture(apFurniture) {}
    ~RetainedFurniture()
    {
        if (pFurniture) {
            pFurniture->DecRefCount();
        }
    }
private:
    TESObjectREFR* pFurniture;
};

extern TES* tes_2;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern const unsigned int BSUntypedPointerHandle_21_5_hNull;
extern const float real_3e4ccccd;

IO_TASK_PRIORITY TES_GetCellPriority(TES*, const TESObjectCELL*, NiPoint3*);
ActorHandle* Actor_GetActorHandle(Actor*, ActorHandle*);
bool ProcessLists_QInInitAnimationPositionQueue(const ProcessLists*, const ActorHandle&);
bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(const Actor&, const BSTSmallArray<SubgraphHandle, 2>&, const IO_TASK_PRIORITY&);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle&, TESObjectREFR*&);
void AIProcess_SetupAnimationForSitSleep(AIProcess*, Actor&, TESObjectREFR*);
bool BGSAnimationSystemUtils_InitializeActorInstant(Actor&, bool);
bool TESObjectREFR_IsFurniture(const TESObjectREFR*);
bool TESFurniture_CanSleepOn(TESFurniture*);
void AIProcess_CloseEyesInstantly(AIProcess*, Actor&);
void AIProcess_SetSleepingTimer(AIProcess*, float);
const BGSKeyword* PowerArmor_GetFurnitureKeyword();
ObjectRefHandle* PowerArmor_GetArmorFurnitureHandle(ObjectRefHandle*, const Actor&);
bool TESObjectREFR_ActivateRef(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int, bool, bool, bool);
void SendAnimObjectEnterEvents(Actor&, TESObjectREFR* const&);
void Actor_StopInteractingQuick(Actor*, bool, bool, bool);

inline TESFurniture* GetFurnitureBase(const TESObjectREFR& arObject)
{
    return reinterpret_cast<TESFurniture*>(arObject.data.pObjectReference);
}

inline bool IsInInteractionSetupQueue(Actor& arActor)
{
    // Q14: Read the process lists before acquiring the actor handle.
    const ProcessLists* pProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    ActorHandle hActor;
    const ActorHandle& rHandle = *Actor_GetActorHandle(&arActor, &hActor);
    return ProcessLists_QInInitAnimationPositionQueue(pProcessLists, rHandle);
}

// src: PC_PDB_2019 0x140e38850
bool AIProcess::PerformInstantInteractionAnimationIfQueued(Actor& arActor, bool abAlwaysPerform)
{
    bool bPerformed = false;
    const IO_TASK_PRIORITY epriority = TES_GetCellPriority(tes_2, arActor.pParentCell, nullptr);
    if (pMiddleHigh && (abAlwaysPerform || pMiddleHigh->queuedInstantInteractionAnimation)) {
        if (abAlwaysPerform || !IsInInteractionSetupQueue(arActor)) {
            enum { kInteractionSubgraph = 5 };
            if (BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(arActor, pMiddleHigh->pSubgraphHandles[kInteractionSubgraph], epriority)) {
                TESObjectREFR* spfurniture = nullptr;
                TESFurniture* pBed = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pMiddleHigh->occupiedFurniture, spfurniture);
                TESObjectREFR* const pFurniture = spfurniture;
                // The event helper borrows the resolved pointer. Keep ownership in the scoped reference.
                const RetainedFurniture retainFurniture(pFurniture);
                if (!pFurniture || pFurniture->eModelState != 1) {
                    pMiddleHigh->queuedInstantInteractionAnimation = false;
                    if (pFurniture) {
                        AIProcess_SetupAnimationForSitSleep(this, arActor, pFurniture);
                        enum { kInstantInteractionFlags = 0x20000 };
                        arActor.uiFlags |= kInstantInteractionFlags;
                        if (BGSAnimationSystemUtils_InitializeActorInstant(arActor, true)) {
                            pBed = TESObjectREFR_IsFurniture(pFurniture) ? GetFurnitureBase(*pFurniture) : nullptr;
                            if (pBed && TESFurniture_CanSleepOn(pBed)) {
                                AIProcess_CloseEyesInstantly(this, arActor);
                            }
                            const ActorState& rState = arActor;
                            const auto* pSleepQueries = *reinterpret_cast<const SitSleepQueries* const*>(&rState);
                            if (pSleepQueries->GetSitSleepState(&rState) == kSleeping) {
                                AIProcess_SetSleepingTimer(this, real_3e4ccccd);
                            }
                            bPerformed = true;
                            const BGSKeyword* pKeyword = PowerArmor_GetFurnitureKeyword();
                            const IKeywordFormBase& rKeywords = *pFurniture;
                            const auto* pQueries = *reinterpret_cast<const FurnitureKeywordQueries* const*>(&rKeywords);
                            if (pQueries->HasKeyword(&rKeywords, pKeyword, nullptr)) {
                                ObjectRefHandle hArmor;
                                if (PowerArmor_GetArmorFurnitureHandle(&hArmor, arActor)->iBits != BSUntypedPointerHandle_21_5_hNull) {
                                    TESObjectREFR_ActivateRef(pFurniture, &arActor, nullptr, 1, false, false, false);
                                }
                            }
                            pMiddleHigh->queuedModifyInitialAnimationPose = false;
                            SendAnimObjectEnterEvents(arActor, spfurniture);
                        }
                    }
                    if (!bPerformed) {
                        Actor_StopInteractingQuick(&arActor, true, true, true);
                    }
                }
            }
        }
    }
    return bPerformed;
}



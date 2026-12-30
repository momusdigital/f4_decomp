// Functions of game/ai/ActorStateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "shared/BGSEquipIndex.h"
#include "ActorValueOwner.h"

// @f4 0x140e24290  game/ai/ActorStateManager.cpp:320
class ActorValueInfo;
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
template <class T> class NiPointer {
public:
    NiPointer() : p(0) {}
    ~NiPointer() {
        T *ptr = p;
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            ptr->DeleteThis();
    }
    operator T *() const { return p; }
    T *operator->() const { return p; }
    T *p;
};
class BGSAttackData : public NiRefObject {
public:
    char name[0x28 - 0x10];
    unsigned int flags;
    bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class BGSAttackDataMap : public NiRefObject {
public:
    bool FindAttackData(const BSFixedString &arEvent, NiPointer<BGSAttackData> &arspAttackData) const;
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
template <class T> class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T *ptr = p;
        if (ptr) {
            unsigned int uiCount = _InterlockedDecrement(&ptr->refCount);
            if (uiCount == 0)
                delete ptr;
        }
    }
    T *p;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT {
public:
    T *pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
class AIProcess {
public:
    char pad000[0x18b];
    bool b18b;
    bool b18c;
};
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void v76();
    virtual void v77();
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
    virtual void v112();
    virtual void v113();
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
    virtual void v139();
    virtual void v140();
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
    virtual void v161();
    virtual void v162();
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
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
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
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();
    virtual void v257();
    virtual void v258();
    virtual void v259();
    virtual void v260();
    virtual void v261();
    virtual void v262();
    virtual void v263();
    virtual void v264();
    virtual void v265();
    virtual void v266();
    virtual void v267();
    virtual void v268();
    virtual void v269();
    virtual void v270();
    char pad08[0x12];
    unsigned char cFormType;
};
class Actor : public TESObjectREFR {
public:
    virtual bool IsPowerAttackCoolingDown() const;
    const NiPointer<BGSAttackDataMap> &GetAttackDataMap() const;
    const ActorValueInfo &GetActionCostActorValue() const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    char pad20[0x58 - 0x20];
    ActorValueOwner avOwner;
    char pad60[0x328 - 0x60];
    AIProcess *currentProcess;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *TESObjectREFR_pPlayerRefr;

class CombatFormulas {
public:
    static float CalcAttackActionPointsDrain(ActorValueOwner *apActor, BGSAttackData *apAttackData, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
};
namespace SendHUDMessage {
void SendFlashMeterMessage(const ActorValueInfo &arActorValue);
}

class BGSActionData {
public:
    virtual ~BGSActionData();
    TESObjectREFR *pSource;
    char pad10[0x24 - 0x10];
    BGSEquipIndex EquipIndex;
    BSFixedString strAttack;
    char pad30[0x38 - 0x30];
    int iResult;
};

namespace ActorStateManager {
// src: PC_PDB_2019 0x140e24290
bool TestInterpretedAction(BGSActionData &arData)
{
    bool bResult = true;
    TESObjectREFR *pSource = arData.pSource;
    if (pSource) {
        Actor *pActor = pSource->cFormType == 0x41 ? static_cast<Actor *>(pSource) : 0;
        if (pActor) {
            AIProcess *pProcess = pActor->currentProcess;
            if (!pProcess || pProcess->b18c || pProcess->b18b) {
                NiPointer<BGSAttackData> spattackData;
                pActor->GetAttackDataMap()->FindAttackData(arData.strAttack, spattackData);
                if (spattackData) {
                    const ActorValueInfo &rCost = pActor->GetActionCostActorValue();
                    if (spattackData->GetFlag(2) && pActor->IsPowerAttackCoolingDown()) {
                        if (pActor == TESObjectREFR_pPlayerRefr)
                            SendHUDMessage::SendFlashMeterMessage(rCost);
                        arData.iResult = -1;
                        bResult = false;
                    } else {
                        BGSObjectInstanceT<TESObjectWEAP> weapon = pActor->GetCurrentWeapon(arData.EquipIndex);
                        float fDrain = CombatFormulas::CalcAttackActionPointsDrain(&pActor->avOwner, spattackData, weapon);
                        float fCurrent = pActor->avOwner.GetActorValue(rCost);
                        if (fDrain > 0.0f && !(fCurrent > 0.0f && fCurrent >= fDrain)) {
                            if (pActor == TESObjectREFR_pPlayerRefr)
                                SendHUDMessage::SendFlashMeterMessage(rCost);
                            arData.iResult = -1;
                            bResult = false;
                        }
                    }
                }
            }
        }
    } else {
        bResult = false;
    }
    return bResult;
}
}

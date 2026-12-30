// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "types/ActorMover.h"
#include "types/BGSLocation.h"
#include "types/ExtraDataList.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d77c50  game/ai/Actor.cpp:28032
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_WarpTo {
#define NIPOINT3_SPECIAL_MEMBERS

class Actor;
class TESObjectCELL;
class AIProcess {
public:
  void ComputeLastTimeProcessed();
  bool CheckforNewPackage(Actor *, bool);
  void ClearKnockState(Actor &arActor, bool aQueryMobilityForKnockState);
};
class TESWorldSpace {
public:
  TESObjectCELL *GetSkyCell();
  TESObjectCELL *GetCellFromWorldCoord(const NiPoint3 &) const;
  bool PlayerFollowersCantWarpHere() const;
};
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *, bool);
};
class TaskQueueInterface {
public:
  void QueueActorStopCombat(Actor &);
  void QueueActorSetPosition(Actor *apActor, TESObjectCELL *apCell,
                             NiPoint3 const &aLocation, float afHeading,
                             bool abUpdatePitchRoll, bool aUpdate3dPosition);
};

class TESObjectCELL : public TESForm {
public:
  bool PlayerFollowersCantWarpHere() const;
  char cellState[0x20];
  unsigned char cCellFlags;
  bool IsSkyCell() const { return (iFormFlags >> 13) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  static void MoveRefToNewSpace(TESObjectREFR *, TESObjectCELL *,
                                TESWorldSpace *);
  BGSLocation *GetCurrentLocation() const;
  char referenceState[0x88];
  TESObjectCELL *pParentCell;
  struct {
    NiPoint3 angle;
    float angleAlignment;
    NiPoint3 location;
  } data;
  char loadedState[0x24];
  ExtraDataList *spExtraList;
  void SetPosition(const NiPoint3 &position, bool update) {
    struct PositionMethods {
      void *preceding[202];
      void (*SetPosition)(TESObjectREFR *, const NiPoint3 &, bool);
    };
    (*reinterpret_cast<PositionMethods *const *>(this))
        ->SetPosition(this, position, update);
  }
  TESWorldSpace *GetWorldspace();
};
struct ActorState {
  struct Methods {
    void *preceding[36];
    int (*GetSitSleepState)(ActorState *);
  } *methods;
};
class MovementInterface {
public:
  struct Methods {
    void *destructor;
    void (*Warp)(MovementInterface *);
  } *methods;
};
class MovementControllerNPC {
public:
  struct Methods {
    void *preceding[3];
    MovementInterface *(*GetInterface)(MovementControllerNPC *, const void *);
    void *other[2];
    void (*Clear)(MovementControllerNPC *);
  } *methods;
};
class Actor : public TESObjectREFR {
public:
  void EndInterruptPackage(bool bNotRunOnceDialogue);
  ActorMover *GetCurrentActorMover() const;
  void SetRotation(NiPoint3 const &arRot);
  void StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d);
  bool CanInteractionTeleport();
  bool IsInPlayerFollowerWarpRestrictedArea() const;
  bool IsFollowing(Actor *apLeader);
  char magicTarget[0x128 - sizeof(TESObjectREFR)];
  ActorState actorState;
  char actorData[0x300 - 0x130];
  AIProcess *pCurrentProcess;
  char processData[16];
  MovementControllerNPC *spMovementController;
  void WarpTo(const NiPoint3 &arPos, float fHeading, float fPitch,
              TESObjectCELL *apInterior, TESWorldSpace *apWorld,
              bool abUpdateData, bool abFromMount,
              bool abIgnorePlayerFollowerWarpRestrictions);
};
class PlayerCharacter : public Actor {
public:
  char playerState[0xdfc - sizeof(Actor)];
  bool : 3;
  bool bTransporting : 1;
  unsigned char travelState[2];
  bool : 4;
  bool bPositioning : 1;
};
extern PlayerCharacter *pPlayer_2;
extern TES *tes_2;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern __declspec(thread) unsigned etMemContextS;
extern char IMovementSetStaticAvoider_TypeString;
extern float AIProcess_GetRoll(AIProcess const *self);
namespace TESObjectREFR_Events {
void SendActorLocationChange(const NiPointer<TESObjectREFR> &, BGSLocation *,
                             BGSLocation *);
}


// src: PC_PDB_2019 0x140d77c50
void Actor::WarpTo(const NiPoint3 &arPos, float fHeading, float fPitch,
                   TESObjectCELL *apInterior, TESWorldSpace *apWorld,
                   bool abUpdateData, bool abFromMount,
                   bool abIgnorePlayerFollowerWarpRestrictions) {
  if (!abIgnorePlayerFollowerWarpRestrictions && IsFollowing(pPlayer_2) &&
      !IsInPlayerFollowerWarpRestrictedArea()) {
    if ((apWorld && apWorld->PlayerFollowersCantWarpHere()) ||
        (apInterior && apInterior->PlayerFollowersCantWarpHere()))
      return;
  }
  if (!abFromMount && actorState.methods->GetSitSleepState(&actorState) &&
      !CanInteractionTeleport())
    StopInteractingQuick(true, true, true);
  if (pCurrentProcess)
    pCurrentProcess->ClearKnockState(*this, false);
  TESWorldSpace *oldWorld = GetWorldspace();
  BGSLocation *oldLocation = GetCurrentLocation();
  SetPosition(arPos, true);
  TESObjectCELL *cell = 0;
  if (apInterior && (apInterior->cCellFlags & 1))
    cell = apInterior;
  else if (apWorld)
    cell = pParentCell && pParentCell->IsSkyCell()
               ? apWorld->GetSkyCell()
               : apWorld->GetCellFromWorldCoord(arPos);
  SetRotation(NiPoint3(fPitch,
                       pCurrentProcess ? AIProcess_GetRoll(pCurrentProcess) : 0.0f,
                       fHeading));
  if (!cell || !tes_2->IsCellLoaded(cell, true) ||
      pPlayer_2->bPositioning || pPlayer_2->bTransporting)
    spExtraList->AddBadPositionExtra();
  MoveRefToNewSpace(this, apInterior, apWorld);
  if (oldWorld && GetWorldspace() == oldWorld &&
      oldLocation != GetCurrentLocation()) {
    NiPointer<TESObjectREFR> spref(this);
    TESObjectREFR_Events::SendActorLocationChange(spref, oldLocation,
                                                  GetCurrentLocation());
  }
  if (tes_2->IsCellLoaded(cell, true))
    TaskQueueInterface_pInstance->QueueActorSetPosition(this, cell, data.location, fHeading,
                                         true, false);
  if (abUpdateData) {
    if (AIProcess *process = pCurrentProcess) {
      unsigned savedContext = etMemContextS;
      etMemContextS = 0x4a;
      GetCurrentActorMover()->ClearPath();
      etMemContextS = savedContext;
      TaskQueueInterface_pInstance->QueueActorStopCombat(*this);
      EndInterruptPackage(false);
      process->ComputeLastTimeProcessed();
      process->CheckforNewPackage(this, true);
    }
    if (spMovementController)
      spMovementController->methods->Clear(spMovementController);
  }
  if (spMovementController) {
    MovementInterface *warp = spMovementController->methods->GetInterface(
        spMovementController, &IMovementSetStaticAvoider_TypeString);
    if (warp)
      warp->methods->Warp(warp);
  }
}
}   // namespace ns_Actor_WarpTo
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

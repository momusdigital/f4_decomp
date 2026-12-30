#include "Actor.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "f4_common.h"
#include "shared/CombatBlackboardKey.h"
#include "NiPointer.h"

class CombatCoverEdge {
public:
  float GetHeading() const;
  unsigned char hEdgeAndVertices[0x30];
  NiPoint3 Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
enum ACTOR_STANCE { kCrouching = 1 };
class CombatCoverLocation : public NiRefObject {
public:
  CombatCoverEdge CoverEdge;
  unsigned char CoverEdgeSegment[0x1c];
  NiPoint3 CoverLocation, AttackLocation, ThreatLocation;
  unsigned hActor;
  ACTOR_STANCE eActorStance;
  unsigned Flags;
  bool IsAttackStance() const { return eActorStance >= 2 && eActorStance <= 5; }
  const NiPoint3 &GetPosition() const {
    return IsAttackStance() ? AttackLocation : CoverLocation;
  }
  bool TestFlag(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
};
class CombatBlackboard {
public:
  template <class T>
  void Set(const CombatBlackboardKey<T> &, const T &);
};
enum COMBAT_STANCE { kCoverStance = 3 };
class CombatController {
public:
  void ForceStance(COMBAT_STANCE);
  unsigned char combatState[0x58];
  CombatBlackboard *pCombatBlackboard;
};
// The call takes the actor first and passes the heading as the fifth argument.
extern bool Actor_EnterCover(Actor *, ACTOR_STANCE, bool, const NiPoint3 &, float);
struct ActionInput {
  struct Data {
    union {
      float fData;
      int iData;
      unsigned uiData;
    };
    Data(float value = 0.0f) : fData(value) {}
  };
};
template <> class NiPointer<CombatCoverLocation> {
public:
  CombatCoverLocation *m_pObject;
};
extern CombatBlackboardKey<NiPointer<CombatCoverLocation>> CombatCurrentCoverLocationKey;
extern BSFixedString FixedStrings_strPartialCover;
extern unsigned char StartEnteringCoverLocation(Actor *, const CombatCoverLocation *);
extern bool CombatCoverLocation_QHasAttackLocation(CombatCoverLocation *);
class CombatAnimation {
public:
  enum ANIM { kEnterCrouch = 12, kLowerWeapon = 22 };
  static bool Execute(Actor *, ANIM, ActionInput::Data);
};

// The third argument is masked and passed in its low byte only.
extern bool IAnimationGraphManagerHolder_SetGraphVariable_bool(IAnimationGraphManagerHolder *, const BSFixedString &,
                          bool);

namespace CombatCoverActorUtilities {
// src: PC_PDB_2019 0x141010d80
bool EnterCoverLocation(Actor *apActor, CombatCoverLocation *apCoverLocation) {
  CombatController *controller = apActor->pCombatController;
  bool entered = true;
  if (!controller || !StartEnteringCoverLocation(apActor, apCoverLocation))
    return false;
  if (apCoverLocation->IsAttackStance()) {
    if (apActor->nGunState == 6 || apActor->nGunState == 8) {
      CombatAnimation::Execute(apActor, CombatAnimation::kLowerWeapon, 0.0f);
    }
    ACTOR_STANCE stance = apCoverLocation->eActorStance;
    const CombatCoverEdge &edge = apCoverLocation->CoverEdge;
    const NiPoint3 &location = apCoverLocation->GetPosition();
    bool direction = apCoverLocation->TestFlag(3);
    entered =
        Actor_EnterCover(apActor, stance, direction, location, edge.GetHeading());
    if (entered) {
      IAnimationGraphManagerHolder_SetGraphVariable_bool(apActor, FixedStrings_strPartialCover, apCoverLocation->TestFlag(10));
      apActor->uiFlags |= 1u << 20;
      reinterpret_cast<unsigned &>(apActor->m_uFlags) |= 1u << 4;
    }
  } else if (apCoverLocation->eActorStance == kCrouching) {
    ACTOR_STANCE stance = apCoverLocation->eActorStance;
    const CombatCoverEdge &edge = apCoverLocation->CoverEdge;
    const NiPoint3 &location = apCoverLocation->GetPosition();
    bool direction = apCoverLocation->TestFlag(3);
    entered =
        Actor_EnterCover(apActor, stance, direction, location, edge.GetHeading());
    if (entered) {
      if (!CombatCoverLocation_QHasAttackLocation(apCoverLocation))
        reinterpret_cast<unsigned &>(apActor->m_uFlags) |= 16;
      else
        reinterpret_cast<unsigned &>(apActor->m_uFlags) &= ~16u;
    } else if (apActor->nStance != 1) {
      entered =
          CombatAnimation::Execute(apActor, CombatAnimation::kEnterCrouch, 0.0f);
    } else {
      entered = true;
    }
  }
  if (!entered)
    return entered;
  {
    CombatBlackboard *board = controller->pCombatBlackboard;
    // Hold the location through Set and release the same reference afterward.
    NiPointer<CombatCoverLocation> location = {apCoverLocation};
    apCoverLocation->IncRefCount();
    board->Set(CombatCurrentCoverLocationKey, location);
    apCoverLocation->DecRefCount();
    controller->ForceStance(kCoverStance);
  }
  return entered;
}
} // namespace CombatCoverActorUtilities

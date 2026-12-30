#include "Setting.h"
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Actor.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include <math.h>
#include <xmmintrin.h>

#include "NiPointer.h"
#include "types/CombatState.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class ResolvedActor {
public:
  NiPointer<Actor> owner;
  Actor *actor;
  explicit ResolvedActor(ActorHandle handle) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, owner);
    actor = owner;
  }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
class CombatController {
public:
  unsigned char pad_0000[0x48];
  CombatState *pState; // 0x48
};
struct PlayerCharacterView {
  unsigned char pad_0000[0x720];
  NiPoint3 LOFLocation; // 0x720
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacterView *pPlayer_2;
extern const float real_3f000000;
extern float DEG_90_CombatPositionMap;
extern float DEG_360_CombatPositionMap;
extern float DEG_180_CombatPositionMap;
extern float DEG_1_CombatPositionMap;
extern float TWOPI_CombatPositionMap;
extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;
extern SettingT<GameSettingCollection> fCombatPositionAngleBuffer;
extern float Actor_GetWidth(const Actor *self);
extern float Actor_GetAimHeading(const Actor *self);
extern float Actor_GetRadius(const Actor *self);
extern bool Actor_IsInCombatWithActor(const Actor *self, Actor *apActor);

struct CombatPosition {
  void SetActorRadius(Actor *actor) {
    float radius = Actor_GetRadius(actor);
    fRadius = radius + fCombatPositionRadiusBuffer.Float();
  }
  float Radius() const { return fRadius; }
  NiPoint3 Location;
  float fRadius;
  void Copy(const CombatPosition &arOther) {
    Location.x = arOther.Location.x;
    Location.y = arOther.Location.y;
    Location.z = arOther.Location.z;
    fRadius = arOther.fRadius;
  }
};
struct Key {
  ActorHandle hActor;
  unsigned int ePosition;
  Key() : hActor(BSUntypedPointerHandle_21_5_hNull), ePosition(0) {}
  Key &operator=(const Key &other) {
    if (&other != this)
      hActor = other.hActor;
    ePosition = other.ePosition;
    return *this;
  }
};
struct PositionEntry {
  Key key;
  CombatPosition value;
  PositionEntry *pNext;
};
struct PositionIterator {
  PositionEntry *pCurrent, *pLimit;
  PositionIterator(PositionEntry *apFirst, PositionEntry *apEnd) : pCurrent(apFirst), pLimit(apEnd) {}
  ~PositionIterator() {}
  bool IsEmpty() const { return pCurrent < pLimit && !pCurrent->pNext; }
  void SkipEmpty() {
    while (IsEmpty())
      ++pCurrent;
  }
  void Get(Key &arKey, CombatPosition &arValue) const {
    if (pCurrent) {
      arKey = pCurrent->key;
      arValue.Copy(pCurrent->value);
    }
  }
  void Advance() {
    do {
      ++pCurrent;
    } while (pCurrent < pLimit && !pCurrent->pNext);
  }
  bool operator!=(const PositionIterator &arOther) const { return pCurrent != arOther.pCurrent; }
};
struct PositionTable {
  char allocatorAndPolicy[12];
  unsigned int uiCapacity;
  char allocationState[24];
  PositionEntry *pEntries;
  PositionIterator begin() const {
    PositionIterator it(0, 0);
    if (pEntries) {
      it.pCurrent = pEntries;
      it.pLimit = pEntries + uiCapacity;
      it.SkipEmpty();
    }
    return it;
  }
  PositionIterator end() const {
    PositionEntry *pFinish = pEntries ? pEntries + uiCapacity : 0;
    return PositionIterator(pFinish, pFinish);
  }
};
struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock &arLock);
  ~BSAutoReadLock();
};
inline BSAutoReadLock::BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) {
  arLock.LockForRead();
}
inline BSAutoReadLock::~BSAutoReadLock() {
  if (pLock)
    pLock->UnlockRead();
}

static inline void Subtract(NiPoint3A &arResult, const NiPoint3A &arA, const NiPoint3 &arB) {
  __declspec(align(16)) NiPoint3A b;
  static_cast<NiPoint3 &>(b) = arB;
  _mm_store_ps(&arResult.x, _mm_sub_ps(_mm_load_ps(&arA.x), _mm_load_ps(&b.x)));
}
static inline float Dot2(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y;
}
static inline float CrossXYDot(const NiPoint3 &a, const NiPoint3 &b, const NiPoint3 &v) {
  NiPoint3 c = a.Cross(b);
  return c.x * v.x + c.y * v.y;
}
static inline float NormalizeAngle(float afAngle) {
  float fAngle = fmodf(afAngle, DEG_360_CombatPositionMap);
  if (fAngle < 0.0f)
    fAngle += DEG_360_CombatPositionMap;
  return fAngle;
}
static inline bool IsVertical(const NiPoint3 &v) {
  return v.x == 0.0f && v.y == 0.0f;
}
static inline float VectorAngle(const NiPoint3 &arVector, float afDefault) {
  if (IsVertical(arVector))
    return afDefault;
  return arVector.GetZAngleFromVector();
}
static inline float AngleDifference(float afAngle, float afBase, float &arfSign) {
  float fDiff = afAngle - afBase;
  arfSign = 0.0f;
  if (fDiff != 0.0f) {
    arfSign = 1.0f;
    if (fDiff < 0.0f) {
      if (fDiff > -3.1415927f) {
        fDiff = -fDiff;
        arfSign = -1.0f;
      } else
        fDiff += TWOPI_CombatPositionMap;
    } else if (fDiff > 3.1415927f) {
      arfSign = -1.0f;
      fDiff = TWOPI_CombatPositionMap - fDiff;
    }
  }
  return fabsf(fDiff);
}

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
public:
  PositionTable Map;
  mutable BSReadWriteLock Lock;
  void CalculateUnreservedArc(Actor *apActor, const NiPoint3 &arTargetLocation, float afDistance,
                              float &arfLeftAngle, float &arfRightAngle) const;
};

// src: PC_PDB_2019 0x1408c0ab0
void CombatPositionMap::CalculateUnreservedArc(Actor *apActor, const NiPoint3 &arTargetLocation, float afDistance,
                                               float &arfLeftAngle, float &arfRightAngle) const {
  float fMaxAngle = DEG_90_CombatPositionMap;
  arfRightAngle = fMaxAngle;
  arfLeftAngle = fMaxAngle;
  __declspec(align(16)) NiPoint3A actorTargetVecA;
  Subtract(actorTargetVecA, apActor->data.Location, arTargetLocation);
  NiPoint3 actorTargetVec(actorTargetVecA.x, actorTargetVecA.y, actorTargetVecA.z);
  float fActorAngle;
  if (IsVertical(actorTargetVec))
    fActorAngle = NormalizeAngle(Actor_GetAimHeading(apActor) - DEG_180_CombatPositionMap);
  else
    fActorAngle = actorTargetVec.GetZAngleFromVector();
  actorTargetVec.Unitize();
  CombatPosition position;
  position.SetActorRadius(apActor);
  float fInvDistance = 1.0f / afDistance;
  float fInnerDistance = afDistance - position.Radius();
  float fOuterDistance = position.Radius() + afDistance;
  float fRadiusAngle = position.Radius() * fInvDistance + fCombatPositionAngleBuffer.Float() * DEG_1_CombatPositionMap;
  float fWidthAngle =
      Actor_GetWidth(apActor) * real_3f000000 * fInvDistance + fCombatPositionAngleBuffer.Float() * DEG_1_CombatPositionMap;
  BSAutoReadLock lock(Lock);
  PositionIterator it = Map.begin();
  Actor *pActor = apActor;
  while (it != Map.end()) {
    Key positionKey;
    CombatPosition reservedPosition;
    it.Get(positionKey, reservedPosition);
    it.Advance();
    ResolvedActor spreservedActor(positionKey.hActor);
    Actor *pReservedActor = spreservedActor.actor;
    if (pReservedActor) {
      if (pReservedActor != pActor && !Actor_IsInCombatWithActor(pActor, pReservedActor)) {
        NiPoint3 reservedPositionTargetVec = reservedPosition.Location - arTargetLocation;
        float fDistanceSq = reservedPositionTargetVec.SqrXYLength();
        if (Dot2(reservedPositionTargetVec, actorTargetVec) > 0.0f) {
          float fReach = reservedPosition.fRadius + fOuterDistance;
          if (fDistanceSq < fReach * fReach) {
            NiPoint3 side = actorTargetVec.UnitCross(NiPoint3::UNIT_Z);
            __declspec(align(16)) NiPoint3A actorVec;
            Subtract(actorVec, pActor->data.Location, reservedPosition.Location);
            bool bRight = Dot2(actorVec, side) > 0.0f;
            float fSign = bRight ? 1.0f : -1.0f;
            float fReservedDistance = sqrtf(fDistanceSq);
            float fAngle = reservedPositionTargetVec.GetZAngleFromVector() +
                           reservedPosition.fRadius / fReservedDistance * fSign;
            float fPad =
                fReservedDistance < fInnerDistance - reservedPosition.fRadius ? fWidthAngle : fRadiusAngle;
            float fUnused;
            float fArc = AngleDifference(fAngle, fActorAngle, fUnused) - fPad;
            if (bRight) {
              if (fArc < arfRightAngle)
                arfRightAngle = fArc;
            } else if (fArc < arfLeftAngle)
              arfLeftAngle = fArc;
          }
        }
        NiPoint3 reservedLOFLocation;
        bool bHasLOF;
        if (pReservedActor == TESObjectREFR_pPlayerRefr && static_cast<int>(pReservedActor->nWeaponState) >= 3) {
          reservedLOFLocation = pPlayer_2->LOFLocation;
          bHasLOF = true;
        } else
          bHasLOF = pReservedActor->pCombatController &&
                    pReservedActor->pCombatController->pState->GetTargetLastVisibleLocation(reservedLOFLocation);
        if (bHasLOF) {
          float fHalfWidth = Actor_GetWidth(pReservedActor) * real_3f000000;
          NiPoint3 lofTargetVec = reservedLOFLocation - arTargetLocation;
          float fInner = fInnerDistance - fHalfWidth;
          fInner *= fInner;
          if (fDistanceSq > fInner || lofTargetVec.Dot(lofTargetVec) > fInner) {
            NiPoint3 lofVec = reservedLOFLocation - reservedPosition.Location;
            float fLengthSq = lofVec.SqrXYLength();
            float fInvLengthSq = 1.0f / fLengthSq;
            NiPoint3 toTarget = -reservedPositionTargetVec;
            float fDot = Dot2(toTarget, lofVec);
            float fSegmentDistanceSq;
            if (fDot < 0.0f)
              fSegmentDistanceSq = (reservedPosition.Location - arTargetLocation).SqrXYLength();
            else if (fDot > fLengthSq)
              fSegmentDistanceSq = lofTargetVec.SqrXYLength();
            else
              fSegmentDistanceSq = reservedPositionTargetVec.SqrXYLength() - fDot * fDot * fInvLengthSq;
            float fReach = fHalfWidth + fOuterDistance;
            if (fSegmentDistanceSq < fReach * fReach) {
              NiPoint3 side = lofVec.UnitCross(NiPoint3::UNIT_Z);
              __declspec(align(16)) NiPoint3A actorVec;
              Subtract(actorVec, pActor->data.Location, reservedPosition.Location);
              bool bSide = Dot2(actorVec, side) > 0.0f;
              float fSign = bSide ? 1.0f : -1.0f;
              NiPoint3 offset;
              offset.x = side.x * fHalfWidth * fSign;
              offset.y = side.y * fHalfWidth * fSign;
              offset.z = side.z * fHalfWidth * fSign;
              NiPoint3 lofStart = reservedPosition.Location + offset;
              NiPoint3 startTargetVec = arTargetLocation - lofStart;
              bool bTargetSide = CrossXYDot(reservedPositionTargetVec, NiPoint3::UNIT_Z, lofVec) > 0.0f;
              bool bFar = bTargetSide == bSide;
              float fCircle = bFar ? fOuterDistance : fInnerDistance;
              float fB = Dot2(startTargetVec, lofVec);
              float fC = startTargetVec.SqrXYLength();
              float fDisc = (fB * fB * fInvLengthSq - fC + fCircle * fCircle) * fInvLengthSq;
              if (!(fDisc > 0.0f))
                fDisc = 0.0f;
              float fRoot = sqrtf(fDisc);
              fB *= fInvLengthSq;
              bool bToward = actorTargetVec.x * lofVec.x + actorTargetVec.y * lofVec.y > 0.0f;
              bool bLeft = bToward != bSide;
              if (bToward)
                fB += fRoot;
              else
                fB -= fRoot;
              NiPoint3 lofIntersectionVec = lofVec * fB;
              lofIntersectionVec = lofStart + lofIntersectionVec;
              lofIntersectionVec -= arTargetLocation;
              float fSide;
              float fArc = AngleDifference(VectorAngle(lofIntersectionVec, fActorAngle), fActorAngle, fSide);
              fArc =
                  (static_cast<int>(bLeft) == static_cast<int>(fSide < 0.0f) ? -1.0f : 1.0f) * fArc - fRadiusAngle;
              if (!bLeft) {
                if (fArc < arfRightAngle)
                  arfRightAngle = fArc;
              } else if (fArc < arfLeftAngle)
                arfLeftAngle = fArc;
            }
          }
        }
      }
    }
  }
}

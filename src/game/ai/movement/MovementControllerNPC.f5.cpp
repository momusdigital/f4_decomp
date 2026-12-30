// Functions of game/ai/movement/MovementControllerNPC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "enums/SyncPointTypes.h"

// @f4 0x140f28370  game/ai/movement/MovementControllerNPC.cpp:919
class IAnimationGraphManagerHolder {};
class SpeedQuery;
struct SpeedMethods {
  void *queryMethods[5];
  float (*speed)(const SpeedQuery *);
};
class SpeedQuery {
public:
  SpeedMethods *methods;
};
class MovementActor {
public:
  char reference[0x48];
  IAnimationGraphManagerHolder graph;
  char actorState[0x128 - 0x49];
  SpeedQuery speedQuery;
};
extern void BSTObjectArenaScrapAllocBase_ctor(void *self);
class ChunkQueue : private BSTObjectArenaScrapAllocBase {
  struct Page;
  Page *head, **next, *tail, *freePages;
  char *end, *begin;
  unsigned size;

public:
  ChunkQueue()
      : head(0), next(&head), tail(0), freePages(0), end(0), begin(0), size(0) {
  }
  ~ChunkQueue();
};
struct ActiveSyncInfo {
  ChunkQueue otherSyncInfo;
  float currentAnimTime, animSpeedMult, totalAnimTime;
  ActiveSyncInfo() {
    currentAnimTime = 0.0f;
    animSpeedMult = 1.0f;
    totalAnimTime = -1.0f;
  }
};
extern bool AnimationSystemUtils_GetActiveSyncInfo(const IAnimationGraphManagerHolder &arHolder,
                          void *arReturnVal);
extern bool AnimationSystemUtils_CalculateSpeedAdjustToSyncAnimationCycles(float afRequestedSpeedC, float afCurrentDistToAnimC,
                          void *arCurrentSyncInfoC,
                          float afTimeBeforeTargetFootfallC,
                          void *arClosestSyncC, float &arfReturnedSpeedDelta);
extern float fMaxSpeedPercentageDifferenceToAttemptFootSyncS_uValue_str;
class MovementControllerNPC {
  char movementState[0x58];
  MovementActor *actor;

public:
  virtual bool GetAdjustedSpeedForIdle(float, float, const float (&)[4],
                                       float &) const;
};
// src: PC_PDB_2019 0x140f28370
bool MovementControllerNPC::GetAdjustedSpeedForIdle(
    float afRequestedSpeedC, float afCurrentDistToAnimC,
    const float (&arSyncAnimTimesC)[4], float &arfAdjustedSpeed) const {
  bool result = true;
  arfAdjustedSpeed = FLT_MAX;
  unsigned eearliestType = SyncPointCount;
  float earliest = -FLT_MAX;
  for (unsigned i = 0; i < 4; ++i) {
    float t = arSyncAnimTimesC[i];
    if (t >= 0.0f && (earliest == -FLT_MAX || t < earliest)) {
      earliest = t;
      eearliestType = i;
    }
  }
  if (actor && earliest >= 0.0f) {
    float speed = actor->speedQuery.methods->speed(&actor->speedQuery);
    ActiveSyncInfo syncInfo;
    if (fabsf(afRequestedSpeedC - speed) < fMaxSpeedPercentageDifferenceToAttemptFootSyncS_uValue_str * afRequestedSpeedC &&
        AnimationSystemUtils_GetActiveSyncInfo(*(actor ? &actor->graph : 0), &syncInfo)) {
      float fspeedAdjustment = 0.0f;
      result = AnimationSystemUtils_CalculateSpeedAdjustToSyncAnimationCycles(afRequestedSpeedC, afCurrentDistToAnimC, &syncInfo,
                             earliest, &eearliestType, fspeedAdjustment);
      arfAdjustedSpeed = afRequestedSpeedC + fspeedAdjustment;
    }
  }
  return result;
}

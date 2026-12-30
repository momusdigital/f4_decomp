// Functions of game/ai/combat/Hazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/TESObjectCELL.h"
#include "types/ActorCause.h"

// @f4 0x140fbb520  game/ai/combat/Hazard.cpp:470
namespace ns_Hazard_Spawn {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 UnitCross(const NiPoint3 &) const throw();
  bool operator==(const NiPoint3 &v) const {
    return x == v.x && y == v.y && z == v.z;
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  float w;
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
};
class NiMatrix3 {
public:
  float entry[3][4];
};
struct BGSHazardData {
  char settings[20];
  unsigned flags;
  bool IsFlagSet(unsigned bit) const { return (flags >> bit) & 1; }
};
class BGSHazard {
public:
  char formState[196];
  float fRadius;
  BGSHazardData *GetData() throw();
};
struct SpawnData {
  BGSHazard *pHazard;
  TESObjectCELL *pCell;
  NiPoint3 Location, ImpactNormal, ForwardVector;
  ActorCause *pActorCause;
  float fDuration, fRadius, fMagnitude;
  bool bMustSpawn, bPersistent, bIgnoreRadiusCheck;
};
class ProcessLists {
public:
  float GetSystemTimeClock() throw();
};
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};
extern const NiPoint3 NiPoint3_ZERO;
extern float fLastSpawnTime;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern bool PerformRadiusCheck(const SpawnData &) throw();
extern void BSUtilities_GetRotationZToVectorTranspose(const NiPoint3A &, NiMatrix3 &) throw();
class TESObjectREFR {
public:
  static void *operator new(size_t) throw();
  void SetOrientation(const NiMatrix3 &) throw();
  char refData[272];
};
class Hazard : public TESObjectREFR {
public:
  char hazardState[16];
  float fLifetime, fTargetTimer, fRadius, fMagnitude;
  char remaining[32];
  Hazard(BGSHazard *, TESObjectCELL *, const NiPoint3 &, ActorCause *) throw();
  void Initialize() throw();
  class Manager {
  public:
    void CheckHazardLimit(const SpawnData &) throw();
    void Add(Hazard *) throw();
  };
  static Hazard *Spawn(const SpawnData &) throw();
};
extern Hazard::Manager *BSTSingletonSDMBase_pinstanceS_Hazard;
// src: PC_PDB_2019 0x140fbb520
Hazard *Hazard::Spawn(const SpawnData &arSpawnData) throw() {
  MemoryContext context(0x5b);
  Hazard *result = 0;
  if (arSpawnData.pHazard && arSpawnData.pCell) {
    bool canSpawn = arSpawnData.bMustSpawn;
    if (!canSpawn)
      canSpawn = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetSystemTimeClock() - fLastSpawnTime >= 0.1f;
    if (canSpawn && !PerformRadiusCheck(arSpawnData)) {
      BSTSingletonSDMBase_pinstanceS_Hazard->CheckHazardLimit(arSpawnData);
      if (arSpawnData.pHazard)
        result = new Hazard(arSpawnData.pHazard, arSpawnData.pCell,
                            arSpawnData.Location, arSpawnData.pActorCause);
      if (result) {
        if (arSpawnData.pHazard->GetData()->IsFlagSet(2)) {
          const float nx = arSpawnData.ImpactNormal.x;
          if (!(nx == NiPoint3_ZERO.x &&
                arSpawnData.ImpactNormal.y == NiPoint3_ZERO.y &&
                arSpawnData.ImpactNormal.z == NiPoint3_ZERO.z)) {
            NiMatrix3 rotation;
            if (NiPoint3_ZERO == arSpawnData.ForwardVector)
              BSUtilities_GetRotationZToVectorTranspose(arSpawnData.ImpactNormal, rotation);
            else {
              NiPoint3 LeftVec =
                  arSpawnData.ImpactNormal.UnitCross(arSpawnData.ForwardVector);
              NiPoint3 newForwardVec =
                  LeftVec.UnitCross(arSpawnData.ImpactNormal);
              rotation.entry[0][1] = -LeftVec.y;
              rotation.entry[0][2] = -LeftVec.z;
              rotation.entry[0][0] = -LeftVec.x;
              rotation.entry[0][3] = 0;
              rotation.entry[1][0] = newForwardVec.x;
              rotation.entry[1][1] = newForwardVec.y;
              rotation.entry[1][2] = newForwardVec.z;
              rotation.entry[1][3] = 0;
              rotation.entry[2][0] = nx;
              rotation.entry[2][1] = arSpawnData.ImpactNormal.y;
              rotation.entry[2][2] = arSpawnData.ImpactNormal.z;
              rotation.entry[2][3] = 0;
            }
            result->SetOrientation(rotation);
          }
        }
        result->Initialize();
        float now = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetSystemTimeClock();
        if (arSpawnData.bPersistent) {
          fLastSpawnTime = now;
          result->fLifetime = -1.f;
        } else {
          fLastSpawnTime = now;
          if (arSpawnData.fDuration > 0)
            result->fLifetime = arSpawnData.fDuration;
        }
        result->fRadius = arSpawnData.fRadius > 0
                              ? arSpawnData.fRadius
                              : arSpawnData.pHazard->fRadius;
        result->fMagnitude = arSpawnData.fMagnitude;
        BSTSingletonSDMBase_pinstanceS_Hazard->Add(result);
      }
    }
  }
  return result;
}
}   // namespace ns_Hazard_Spawn

// @f4 0x140fbc0c0  game/ai/combat/Hazard.cpp:1027
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x108];
	float f120;
	char pad124[0x24];
	unsigned int u148;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern unsigned __int64 TaskQueueInterface_pInstance;
unsigned char TESDataHandler_IsFormIDCreated(unsigned __int64, unsigned int);
void TaskQueueInterface_QueueKillHazard(unsigned __int64, Object*);

void Hazard_HandleExpiredReference(Object* apThis)
{
	unsigned char u142 = TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apThis->u14);
	if ((unsigned char)u142)
	{
	if (0.0f <= apThis->f120)
	{
	unsigned int u1482 = apThis->u148;
	if (!((unsigned char)(u1482 >> 3) & 1))
	{
	apThis->u148 = u1482 | 8;
	TaskQueueInterface_QueueKillHazard(TaskQueueInterface_pInstance, apThis);
	return;
	}
	}
	}
}

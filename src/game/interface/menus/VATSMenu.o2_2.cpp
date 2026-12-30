// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_VATSMenu
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "Actor.h"
#include "AIProcess.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x140bd4620  game/interface/menus/VATSMenu.cpp:248
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_VATSMenu
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// GetPoseBound takes the process as its only argument and returns the bound object.
extern bhkNPCollisionObject *AIProcess_GetPoseBound(const AIProcess *self);

namespace VATSMenuPrivate {
static inline AIProcess *GetProcess(const Actor &actor) {
  return actor.pCurrentProcess;
}

static __forceinline void HavokToWorld(NiPoint3 &arPos, const hkVector4f &center) {
  const float worldScale = 69.9912491f;
  const float x = center.getComponent(0).getReal();
  arPos.x = x * worldScale;
  const float y = center.getComponent(1).getReal();
  arPos.y = y * worldScale;
  const float z = center.getComponent(2).getReal();
  arPos.z = z * worldScale;
}

// src: PC_PDB_2019 0x140bd4620
void GetTargetPosition(const TESObjectREFR &arTarget, NiPoint3 &arPos) {
  const TESObjectREFR *pActor = arTarget.cFormType == 0x41 ? &arTarget : 0;
  AIProcess *pProcess = pActor ? GetProcess(static_cast<const Actor &>(arTarget)) : 0;
  if (pProcess) {
    bhkNPCollisionObject *pBound = AIProcess_GetPoseBound(pProcess);
    hkAabb aabb;
    if (pBound && pBound->GetAabb(aabb)) {
      hkVector4f center;
      center.setAdd(aabb.m_max, aabb.m_min);
      center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
      HavokToWorld(arPos, center);
      return;
    }
  }
  arPos = arTarget.data.Location;
}
} // namespace VATSMenuPrivate
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

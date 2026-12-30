// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/XMMATRIX.h"
#include "AIProcess.h"
#include "NiAVObject.h"
#include "types/BGSKeyword.h"
#include "types/TESObjectCELL.h"
#include "hknpCollisionTypes.h"

// @f4 0x140d78420  game/ai/Actor.cpp:13884
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_Actor_KillDying {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;
class hknpBSWorld;
class bhkWorld {
public:
  char wrapperData[0x60];
  hknpBSWorld *world;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern const NiPoint3 NiPoint3_ZERO, NiPoint3_UNIT_Y;
extern SettingT<GameSettingCollection> fDeathForceForceMin;
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long uiRefCount;
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->uiRefCount))
      delete old;
  }
};
struct IAnimationGraphManagerHolder {
  virtual ~IAnimationGraphManagerHolder();
  virtual void NotifyAnimationGraphImpl();
  virtual void ModifyInitialAnimationStateImpl();
  virtual void GetAnimationGraphProjectName();
  virtual bool GetAnimationGraphManagerImpl(
      BSTSmartPointer<BSAnimationGraphManager> &) const;
};
struct IKeywordFormBase {
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *, void *) const;
};
class TESRace {
public:
  char raceData[0x1a0];
  unsigned iFlags;
  bool TestFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
struct ActorMethods {
  void *referenceMethods[199];
  float (*GetHeading)(const Actor *);
};
class TESObjectREFR : public TESForm {
public:
  char referenceBase[0x48 - sizeof(TESForm)];
  IAnimationGraphManagerHolder animHolder;
  IKeywordFormBase keywords;
  char cellData[0xb8 - 0x58];
  TESObjectCELL *pParentCell;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - 0xc0];
  unsigned nMoveMode : 14, nFlyState : 3, nLifeState : 4, nKnockState : 4;
  unsigned stateFlags : 18, nInteractingState : 2;
  char processData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  char raceData[0x418 - 0x308];
  TESRace *pRace;
  virtual void KillDying();
};
extern class BGSKeyword const *InteractionUtils_GetStayInFurnitureOnDeathKeyword();
extern class NiAVObject *TESObjectREFR_Get3D(TESObjectREFR const *self);
extern void BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(void *self, void *arFunctor);
extern bool TESHavokUtilities_NotifyReferenceOfDynamicMovement(class TESObjectREFR const &arRefr, bool aEnable);
extern class bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self);
extern void hknpBSWorld_markForWrite(hknpBSWorld const *self);
extern bool bhkWorld_SetMotion(class NiAVObject *apObject, int aeType,
                          bool abRecurse, bool abForce, bool abAllowActivate);
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern void bhkUtilFunctions_AddVelocity_NiPoint3(class NiAVObject *apObject,
                          class NiPoint3 const &aVelocity, bool abReset);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);
struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
class NiPoint4 {
public:
  struct NiPoint4Struct {
    float x, y, z, w;
  };
  union {
    NiPoint4Struct v;
    float pt[4];
  };
};
class __declspec(align(16)) NiMatrix3 {
public:
  NiPoint4 entry[3];
  NiPoint3 Rotate(const NiPoint3 &p) const {
    NiPoint3 v;
    v.x = p.x * entry[0].pt[0] + p.y * entry[1].pt[0] + p.z * entry[2].pt[0];
    v.y = p.x * entry[0].pt[1] + p.y * entry[1].pt[1] + p.z * entry[2].pt[1];
    v.z = p.x * entry[0].pt[2] + p.y * entry[1].pt[2] + p.z * entry[2].pt[2];
    return v;
  }
};

extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
static inline void XMStoreFloat3x4A(NiMatrix3 *pDestination,
                                    const XMMATRIX &M) {
  _mm_store_ps(&pDestination->entry[0].v.x, M.r[0]);
  _mm_store_ps(&pDestination->entry[1].v.x, M.r[1]);
  _mm_store_ps(&pDestination->entry[2].v.x, M.r[2]);
}
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
  float fSinAngle, fCosAngle;
  DirectX_XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
  __m128 vSin = _mm_set_ss(fSinAngle);
  __m128 vCos = _mm_set_ss(fCosAngle);
  XMMATRIX M;
  __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
  M.r[0] = vTemp;
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
  M.r[1] = _mm_mul_ps(vTemp, DirectX_g_XMNegateX);
  M.r[2] = DirectX_g_XMIdentityR2;
  M.r[3] = _mm_set_ps(1, 0, 0, 0);
  return M;
}

namespace RagdollSystemUtils {
struct HasRagdollFunctor {
  bool bHasRagdoll;
};
} // namespace RagdollSystemUtils

// src: PC_PDB_2019 0x140d78420
void Actor::KillDying() {
  if (!pCurrentProcess || nLifeState != 1 ||
      (pRace ? pRace->TestFlag(9) : false))
    return;
  if (nInteractingState == 2 &&
      static_cast<IKeywordFormBase *>(&keywords)->HasKeyword(InteractionUtils_GetStayInFurnitureOnDeathKeyword(),
                                                             0))
    return;
  NiAVObject *model = TESObjectREFR_Get3D(this);
  if (model) {
    RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct = {false};
    {
      BSTSmartPointer<BSAnimationGraphManager> manager;
      if (static_cast<IAnimationGraphManagerHolder *>(&animHolder)
              ->GetAnimationGraphManagerImpl(manager))
        BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(manager.ptr, &hasRagdollFunct);
    }
    if (!hasRagdollFunct.bHasRagdoll)
      TESHavokUtilities_NotifyReferenceOfDynamicMovement(*this, true);
    bhkWorld *world = pParentCell ? TESObjectCELL_GetbhkWorld(pParentCell) : 0;
    if (world) {
      WorldLock lock(world);
      bhkWorld_SetMotion(model, hknpMotionPropertiesId::PRESET_DYNAMIC, true, true, true);
      NiPoint3 direction = NiPoint3_ZERO;
      NiMatrix3 rotation;
      XMStoreFloat3x4A(
          &rotation,
          XMMatrixRotationZ(-(*reinterpret_cast<ActorMethods *const *>(this))
                                 ->GetHeading(this)));
      NiPoint3 aligned = rotation.Rotate(NiPoint3_UNIT_Y);
      const float scale = fDeathForceForceMin.uValue.f;
      direction.x = aligned.x * scale;
      direction.y = aligned.y * scale;
      direction.z = aligned.z * scale;
      bhkUtilFunctions_AddVelocity_NiPoint3(model, direction, false);
    }
    AddChange(4);
  }
}
}   // namespace ns_Actor_KillDying
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// Functions of game/ai/animation/FootIKUtils in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiMatrix3.h"
#include <math.h>
#include <immintrin.h>
#include "NiPointer.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "types/BSAnimationGraphManager.h"
#include "types/hknpCharacterState.h"
#include "types/hknpCharacterContext.h"
#include "types/bhkCharacterController.h"
#include "types/VATS.h"
#include "types/BGSFootIkRaycastInterfaceDB.h"

// @f4 0x140fa1100  game/ai/animation/FootIKUtils.cpp:156
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut =
        static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// Local vector copies use the full aligned value, including the fourth lane.
class __declspec(align(16)) AlignedPoint : public NiPoint3A {
public:
  AlignedPoint(const NiPoint3 &p) : NiPoint3A(p) {}
  AlignedPoint(const NiPoint3A &p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); }
  AlignedPoint(const AlignedPoint &p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); }
  AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
  AlignedPoint &operator=(const AlignedPoint &p) {
    _mm_store_ps(&x, _mm_load_ps(&p.x));
    return *this;
  }
  operator __m128() const { return _mm_load_ps(&x); }
  AlignedPoint operator+(const NiPoint3A &o) const {
    return _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&o.x));
  }
  AlignedPoint operator-(const NiPoint3A &o) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&o.x));
  }
  AlignedPoint operator*(float f) const { return _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(f)); }
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  void FromRotation(const NiMatrix3 &);
  NiQuaternion &operator*=(const NiQuaternion &);
  void ToRotation(NiMatrix3 &) const;
};
template <> class BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> {
public:
  BSAnimationGraphManager *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    BSAnimationGraphManager *p = pPtr;
    if (p && p->DecRef() == 0)
      delete p;
  }
};
typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> ManagerPtr;
// The fourth slot after the destructor receives an output pointer and returns a boolean.
struct GraphHolderMethods {
  void (*earlier[4])();
  bool (*GetAnimationGraphManagerImpl)(IAnimationGraphManagerHolder *, ManagerPtr &);
};
static __forceinline bool GetAnimationGraphManager(IAnimationGraphManagerHolder &holder,
                                                   ManagerPtr &manager) {
  const GraphHolderMethods *methods = *reinterpret_cast<const GraphHolderMethods **>(&holder);
  return methods->GetAnimationGraphManagerImpl(&holder, manager);
}
extern bhkCharacterController *Actor_GetCharController(const Actor *);
// The handle result goes through a hidden buffer after the object pointer.
extern ObjectRefHandle *TESObjectREFR_GetHandle(TESObjectREFR *, ObjectRefHandle *);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *, const NiPoint3 &);
extern BGSFootIkRaycastInterfaceDB *BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
extern const NiPoint3 NiPoint3_ZERO;
extern const __m128 g_vectorfConstants_32_m128_f32_0, DirectX_g_XMInfinity, xmm_42000000420000004200000042000000;
extern float appTimer_fDelta;
extern bool FootIKUtils_bFootIKFeedback_uValue_str, TES_bCollisionDisable;
extern Actor *TESObjectREFR_pPlayerRefr;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;

static __forceinline float Clamp(const float &v, const float &lo, const float &hi) {
  return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&v), _mm_load_ss(&lo)), _mm_load_ss(&hi)));
}
namespace FootIKUtils {
extern const float real_3f000000;
// The shared flags field stores one aligned 32-bit word as bytes.
static __forceinline bool IsActorFlagSet(const Actor &actor, unsigned bit) {
  return ((*reinterpret_cast<const unsigned *>(actor.m_uFlags) >> bit) & 1) != 0;
}
struct FootIKUtilFunctor {
  NiPoint3A FootIKError;
  __m128 FootIKAlignment;
  bool bTranslError, bRotError, bHitSomething, bOnStairs, bHumanGraph, bIsPlayer;
};
// The graph visitor passes a single functor reference through the template wrapper.
struct VisithkbGraphFunctor {
  FootIKUtilFunctor &rFunctor;
};
extern void BSAnimationGraphManager_VisitActiveGraph_FootIKUtils(BSAnimationGraphManager *, const VisithkbGraphFunctor &);
static __forceinline __m128 SquaredLength3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
  sq = _mm_add_ss(sq, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  return _mm_add_ss(sq, yz);
}
// src: PC_PDB_2019 0x140fa1100
bool ApplyFootIKErrorFeedback(Actor &arActor) {
  bool success = false;
  bool bcastHit = false;
  if (FootIKUtils_bFootIKFeedback_uValue_str && !TES_bCollisionDisable && BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB->GetCastResults(arActor, bcastHit)) {
    bhkCharacterController *pCharCon = Actor_GetCharController(&arActor);
    ManagerPtr spmanager;
    if (pCharCon && arActor.pParentCell && GetAnimationGraphManager(arActor, spmanager)) {
      bool bOnGround = pCharCon->Context.getState() == 0;
      AlignedPoint charConLoc(NiPoint3_ZERO);
      pCharCon->GetPredictedPosition(charConLoc);
      FootIKUtilFunctor footIKFunc;
      footIKFunc.FootIKError.x = NiPoint3_ZERO.x;
      footIKFunc.FootIKError.y = NiPoint3_ZERO.y;
      footIKFunc.FootIKError.z = NiPoint3_ZERO.z;
      footIKFunc.FootIKAlignment = g_vectorfConstants_32_m128_f32_0;
      footIKFunc.bTranslError = false;
      footIKFunc.bRotError = false;
      footIKFunc.bHitSomething = false;
      footIKFunc.bOnStairs = (pCharCon->iFlags & 0x1000000) != 0;
      footIKFunc.bHumanGraph = false;
      footIKFunc.bIsPlayer = &arActor == TESObjectREFR_pPlayerRefr;
      VisithkbGraphFunctor visithkbGraphFunctor = {footIKFunc};
      BSAnimationGraphManager_VisitActiveGraph_FootIKUtils(spmanager.pPtr, visithkbGraphFunctor);
      const __m128 predicted = charConLoc;
      AlignedPoint newLoc = predicted;
      bool bSuppressFeedback = (pCharCon->iFlags >> 17) & 1;
      if (footIKFunc.bTranslError && bOnGround && !bSuppressFeedback) {
        bool bUseFootIK = bcastHit && footIKFunc.bHitSomething && !IsActorFlagSet(arActor, 18);
        float fRate = appTimer_fDelta;
        ObjectRefHandle handle;
        const ObjectRefHandle &h = *TESObjectREFR_GetHandle(&arActor, &handle);
        NiPointer<TESObjectREFR> hactor;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, hactor);
        VATS *vats = BSTSingletonSDMBase_pinstanceS_VATS;
        if (vats->eMode == VATS::VATS_PLAYBACK && hactor == vats->spVATSTarget)
          fRate *= vats->GetUpdateMult(hactor);
        float fScale;
        if (bUseFootIK) {
          fScale = 1.0f;
        } else {
          fScale = Clamp(fRate * 0.5f * 30.0f, 0.0f, 1.0f);
        }
        AlignedPoint curLocC = arActor.data.Location;
        AlignedPoint diffC =
            (bUseFootIK ? curLocC + footIKFunc.FootIKError : AlignedPoint(predicted)) - curLocC;
        newLoc = curLocC + diffC * fScale;
        if (footIKFunc.bHumanGraph) {
          AlignedPoint charConRefrDiff = _mm_sub_ps(newLoc, predicted);
          const NiPoint3A &offset = charConRefrDiff;
          if (_mm_cvtss_f32(SquaredLength3(offset)) > 1024.0f) {
            __m128 sum = SquaredLength3(charConRefrDiff);
            __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
            __m128 unit = _mm_div_ps(charConRefrDiff, length);
            __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
            __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
            unit = _mm_and_ps(_mm_and_ps(unit, nonzero), finite);
            AlignedPoint sepDir = _mm_mul_ps(unit, xmm_42000000420000004200000042000000);
            newLoc = AlignedPoint(_mm_add_ps(sepDir, predicted));
          }
        }
      }
      TESObjectREFR_SetLocationOnReference(&arActor, newLoc);
      bool bApplyRotation = footIKFunc.bRotError && bcastHit && bOnGround;
      bool calculatePitch = !bApplyRotation && !bSuppressFeedback;
      pCharCon->bCalculatePitch = calculatePitch;
      if (bApplyRotation && !bSuppressFeedback) {
        NiMatrix3 tempM;
        tempM.FromEulerAnglesZXY(arActor.data.Angle.z, pCharCon->fPitchAngle, pCharCon->fRollAngle);
        NiQuaternion cur3dRotQ;
        cur3dRotQ.FromRotation(tempM);
        NiQuaternion new3DRotQ;
        new3DRotQ.m_fX = footIKFunc.FootIKAlignment.m128_f32[0];
        new3DRotQ.m_fY = footIKFunc.FootIKAlignment.m128_f32[1];
        new3DRotQ.m_fZ = footIKFunc.FootIKAlignment.m128_f32[2];
        new3DRotQ.m_fW = footIKFunc.FootIKAlignment.m128_f32[3];
        new3DRotQ *= cur3dRotQ;
        new3DRotQ.ToRotation(tempM);
        NiPoint3 new3DRotE;
        tempM.ToEulerAnglesZXY(new3DRotE.z, new3DRotE.x, new3DRotE.y);
        float fx = pCharCon->fPitchAngle;
        float blend = real_3f000000;
        float fy = pCharCon->fRollAngle;
        if (fabsf(fy - new3DRotE.y) > 0.005f)
          pCharCon->fRollAngle = (new3DRotE.y - fy) * blend + fy;
        if (fabsf(fx - new3DRotE.x) > 0.005f)
          pCharCon->fPitchAngle = (new3DRotE.x - fx) * blend + fx;
      }
    }
    success = true;
  }
  return success;
}
} // namespace FootIKUtils
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

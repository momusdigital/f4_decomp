// Functions of game/ai/animation/FootIKUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "NiPoint3A.h"
#include "types/PlayerCamera.h"

// @f4 0x140fa1b80  game/ai/animation/FootIKUtils.cpp:67
class hkbFootIkDriver {
public:
  hkBool getHitSomething() const;
};
struct CharacterData {
  char model[0x98];
  void *footIKInfo;
};
struct hkbCharacterSetup {
  char characterFields[0x40];
  CharacterData *m_data;
};
class BShkbAnimationGraph {
public:
  char characterState[0x220];
  hkbFootIkDriver *footIKDriver;
  char graphState[0x18];
  hkbCharacterSetup *character;
  char controls[0x181];
  bool bFootIKEnabled;
};
extern BSFixedString humanoidFootIKDisableNameSC, WorldFromModelFeedbackGainSC, footIKPlantedGainSC, FixedStrings_strSpeed,
    errorOutTranslationNameSC, alignWithGroundRotationNameSC;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float appTimer_fDelta;
extern const float real_3f333333;
extern __m128 hkVector4fComparison_maskToComparison_16_FootIKUtils, xmm_7fffffff7fffffff7fffffff7fffffff, g_vectorfConstants_2_m128_f32_0;
extern bool BShkbAnimationGraph_GetVariableImpl_bool(const BShkbAnimationGraph *, const BSFixedString &,
                          bool &);
extern bool PlayerCamera_QCameraEquals(const PlayerCamera *, unsigned);
extern bool BShkbAnimationGraph_SetVariableImpl_float(BShkbAnimationGraph *, const BSFixedString &, float);
extern bool BShkbAnimationGraph_GetVariableImpl_float(const BShkbAnimationGraph *, const BSFixedString &,
                          float &);
extern void hkbFootIkDriver_setDisabled(hkbFootIkDriver *, hkBool);
extern void hkbFootIkDriver_getErrorOutTranslation(const hkbFootIkDriver *, hkVector4f &);
extern void hkbFootIkDriver_getAlignWithGroundRotation(const hkbFootIkDriver *, hkQuaternionf &);
extern bool BShkbAnimationGraph_GetVariableImpl_NiPoint3(const BShkbAnimationGraph *, const BSFixedString &,
                          NiPoint3 &);
extern bool BShkbAnimationGraph_GetVariableImpl_hkQuaternionf(const BShkbAnimationGraph *, const BSFixedString &,
                          hkQuaternionf &);
namespace BSContainer {
enum ForEachResult { Continue };
}
namespace FootIKUtils {
struct FootIKUtilFunctor {
  __declspec(align(16)) NiPoint3A FootIKError;
  hkQuaternionf FootIKAlignment;
  bool bTranslError, bRotError, bHitSomething, bOnStairs, bHumanGraph,
      bIsPlayer;
  BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
};
// src: PC_PDB_2019 0x140fa1b80
BSContainer::ForEachResult
FootIKUtilFunctor::operator()(BShkbAnimationGraph &arhkbGraph) {
  if (arhkbGraph.bFootIKEnabled) {
    if (arhkbGraph.character && arhkbGraph.character->m_data &&
        arhkbGraph.character->m_data->footIKInfo && arhkbGraph.footIKDriver) {
      bool bdisableFootIK = false;
      float fspeed = 0;
      if (BShkbAnimationGraph_GetVariableImpl_bool(&arhkbGraph, humanoidFootIKDisableNameSC, bdisableFootIK)) {
        if (bIsPlayer) {
          if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12))
            BShkbAnimationGraph_SetVariableImpl_float(&arhkbGraph, WorldFromModelFeedbackGainSC, 0.1f);
          else
            BShkbAnimationGraph_SetVariableImpl_float(&arhkbGraph, WorldFromModelFeedbackGainSC, 0.6f);
        }
        bHumanGraph = true;
        if (!bdisableFootIK) {
          BShkbAnimationGraph_GetVariableImpl_float(&arhkbGraph, FixedStrings_strSpeed, fspeed);
          if (fspeed >= 200.f)
            BShkbAnimationGraph_SetVariableImpl_float(&arhkbGraph, footIKPlantedGainSC, real_3f333333);
        }
        hkbFootIkDriver_setDisabled(arhkbGraph.footIKDriver, bdisableFootIK);
      }
      if (!bdisableFootIK) {
        hkVector4f hkFootIKError;
        hkFootIKError.m_quad = g_vectorfConstants_2_m128_f32_0;
        hkbFootIkDriver_getErrorOutTranslation(arhkbGraph.footIKDriver, hkFootIKError);
        hkbFootIkDriver_getAlignWithGroundRotation(arhkbGraph.footIKDriver, FootIKAlignment);
        if (fspeed < 200.f) {
          float curGain = 0;
          BShkbAnimationGraph_GetVariableImpl_float(&arhkbGraph, footIKPlantedGainSC, curGain);
          __m128 masked = _mm_and_ps(hkVector4fComparison_maskToComparison_16_FootIKUtils, hkFootIKError.m_quad);
          masked = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
          masked = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0xb1), masked);
          if (_mm_cvtss_f32(_mm_and_ps(masked, xmm_7fffffff7fffffff7fffffff7fffffff)) > 0.1f) {
            float raised = appTimer_fDelta + curGain;
            curGain = raised < real_3f333333 ? raised : real_3f333333;
          } else {
            float lowered = curGain - appTimer_fDelta;
            curGain = lowered > 0.2f ? lowered : 0.2f;
          }
          BShkbAnimationGraph_SetVariableImpl_float(&arhkbGraph, footIKPlantedGainSC, curGain);
        }
        _mm_store_ps(&FootIKError.x, hkFootIKError.m_quad);
        bHitSomething = arhkbGraph.footIKDriver->getHitSomething();
        bTranslError = true;
        bRotError = true;
      }
    } else {
      bTranslError = BShkbAnimationGraph_GetVariableImpl_NiPoint3(&arhkbGraph, errorOutTranslationNameSC, FootIKError);
      bRotError = BShkbAnimationGraph_GetVariableImpl_hkQuaternionf(&arhkbGraph, alignWithGroundRotationNameSC, FootIKAlignment);
      bHitSomething = true;
    }
  }
  return BSContainer::Continue;
}
} // namespace FootIKUtils

// Functions of Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fcac40  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierUtils.cpp:15
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbComputeRotationToTargetModifierUtils_modifyInternal {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkbComputeRotationToTargetModifier {
public:
  char m_modifierData[0x60];
  hkQuaternionf m_rotationOut;
  hkVector4f m_targetPosition;
  hkVector4f m_currentPosition;
  hkQuaternionf m_currentRotation;
  hkVector4f m_localAxisOfRotation;
  hkVector4f m_localFacingDirection;
  hkBool m_resultIsDelta;
};

class hkbComputeRotationToTargetModifierUtils {
public:
  static void modifyInternal(hkbComputeRotationToTargetModifier &mod);
};

// src: PC_PDB_2019 0x141fcac40
void hkbComputeRotationToTargetModifierUtils::modifyInternal(hkbComputeRotationToTargetModifier &mod) {
  hkVector4f dirWS;
  dirWS.setSub(mod.m_targetPosition, mod.m_currentPosition);
  hkVector4f dirLS;
  dirLS.setRotatedInverseDir(mod.m_currentRotation, dirWS);
  const hkVector4f axis = mod.m_localAxisOfRotation;
  dirLS.subMul(axis.dot<3>(dirLS), axis);
  dirLS.normalize<3>();
  if (dirLS.isOk<3>()) {
    hkVector4f faceLS = mod.m_localFacingDirection;
    faceLS.subMul(faceLS.dot<3>(axis), axis);
    faceLS.normalize<3>();
    if (faceLS.isOk<3>()) {
      hkQuaternionf delta;
      if (dirLS.dot<3>(faceLS).getReal() >= -0.9999f) {
        hkQuaternionUtil::_computeShortestRotation(faceLS, dirLS, delta);
      } else {
        mod.m_localAxisOfRotation.normalize<3>();
        delta.m_vec = mod.m_localAxisOfRotation;
      }
#ifdef __clang__
      if (mod.m_resultIsDelta) {
#else
      if (mod.m_resultIsDelta != nullptr) {
#endif
        mod.m_rotationOut = delta;
      } else {
        auto t1 = mod.m_currentRotation;
        mod.m_rotationOut.setMul(t1, delta);
      }
    }
  }
}
}   // namespace ns_hkbComputeRotationToTargetModifierUtils_modifyInternal
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

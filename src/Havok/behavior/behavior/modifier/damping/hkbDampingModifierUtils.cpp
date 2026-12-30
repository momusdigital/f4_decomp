// Functions of Havok/behavior/behavior/modifier/damping/hkbDampingModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb1d0  Havok/behavior/behavior/modifier/damping/hkbDampingModifierUtils.cpp:14
namespace ns_hkbDampingModifierUtils_modifyInternal {
// src: PC_PDB_2019 0x141fcb1d0


typedef uint8_t hkBool;

class hkbModifier {
public:
    uint8_t pad[0x58];
};

class hkbDampingModifier : public hkbModifier {
public:
    float m_kP;
    float m_kI;
    float m_kD;
    hkBool m_enableScalarDamping;
    hkBool m_enableVectorDamping;
    float m_rawValue;
    float m_dampedValue;
    hkVector4f m_rawVector;
    hkVector4f m_dampedVector;
    hkVector4f m_vecErrorSum;
    hkVector4f m_vecPreviousError;
    float m_errorSum;
    float m_previousError;
    uint32_t pad2[2];
};

class hkbDampingModifierUtils {
public:
    static void modifyInternal(hkbDampingModifier& mod);
};

void hkbDampingModifierUtils::modifyInternal(hkbDampingModifier& mod) {
    if (mod.m_enableScalarDamping) {
        float error = mod.m_rawValue - mod.m_dampedValue;
        float errorSum = mod.m_errorSum + error;
        mod.m_errorSum = errorSum;
        float errorDiff = error - mod.m_previousError;
        mod.m_dampedValue += (mod.m_kI * errorSum) + (mod.m_kP * error) + (mod.m_kD * errorDiff);
        mod.m_previousError = error;
    }

    if (mod.m_enableVectorDamping) {
        hkVector4f error;
        error.setSub(mod.m_rawVector, mod.m_dampedVector);
        mod.m_vecErrorSum.add(error);
        hkVector4f errorDiff;
        errorDiff.setSub(error, mod.m_vecPreviousError);
        hkVector4f iTerm;
        iTerm.setMul(mod.m_kI, mod.m_vecErrorSum);
        hkVector4f dTerm;
        dTerm.setMul(mod.m_kD, errorDiff);
        mod.m_dampedVector.addMul(error, mod.m_kP);
        mod.m_dampedVector.add(iTerm);
        mod.m_dampedVector.add(dTerm);
        mod.m_vecPreviousError = error;
    }
}
}   // namespace ns_hkbDampingModifierUtils_modifyInternal

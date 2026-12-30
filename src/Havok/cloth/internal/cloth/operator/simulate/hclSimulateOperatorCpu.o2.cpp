// Functions of Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include "types/hclShape.h"

// @f4 0x141ec0250  Havok/cloth/cloth/collide/hclCollidable.inl:48
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
// hclCollidable_stepForward: 390 bytes.
// Real name (PC_PDB_2019): hclCollidable::_stepForward
// Declaration: void hclCollidable::_stepForward(float step)
// Decorated: ?_stepForward@hclCollidable@@QEAAXM@Z
// Locals: rotation, dq
// Original source file: Havok/Cloth/Internal/Cloth/Operator/Simulate/hclSimulateOperatorCpu.cpp
// Tag it: // src: PC_PDB_2019 0x141ec0250   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141ec0250` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x141ec0250


class hclCollidable : public hkReferencedObject
{
public:
    void _stepForward(float step);

    hkStringPtr m_name;                 // 10
    hkTransformf m_transform;           // 20
    hkVector4f m_linearVelocity;        // 60
    hkVector4f m_angularVelocity;       // 70
    hkBool m_pinchDetectionEnabled;     // 80
    char m_pinchDetectionPriority;      // 81
    float m_pinchDetectionRadius;       // 84
    const hclShape* m_shape;            // 88
};

void hclCollidable::_stepForward(float step)
{
    m_transform.getTranslation().addMul(hkSimdFloat32(step), m_linearVelocity);

    hkQuaternionf rotation;
    rotation.set(m_transform.getRotation());

    // small-angle approximation of the half-angle rotation
    hkQuaternionf dq;
    dq.m_vec.setMul(hkSimdFloat32(step * 0.5f), m_angularVelocity);
    const float x = dq.m_vec.lengthSquared<3>().getReal() * 0.4052847f;
    const float x2 = x * x;
    dq.m_vec(3) = 1.0f - x * 0.822948f - x2 * 0.130529f - x * 0.044408f * x2;

    rotation.setMul(dq, rotation);
    rotation.m_vec.normalize<4, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    m_transform.getRotation().set(rotation);
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

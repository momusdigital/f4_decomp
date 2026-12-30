// Functions of Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkpAngFrictionConstraintAtom.h"
#include "types/hkpConstraintMotor.h"
#include "types/hkpConstraintAtom.h"

// @f4 0x14192fa20  Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData.cpp:17
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkpRagdollConstraintData_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline


// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;

class hkpConstraintMotor;

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    hkBool m_enabled;                // +02
    unsigned char m_padding[13];
};
struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom {
    hkBool m_isEnabled;                      // +02
    short m_initializedOffset;               // +04
    short m_previousTargetAnglesOffset;      // +06
    hkMatrix3f m_target_bRca;                // +10
    hkpConstraintMotor* m_motors[3];         // +40
};
struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom {
    unsigned char m_isEnabled;               // +02
    unsigned char m_twistAxis;               // +03
    unsigned char m_refAxis;                 // +04
    float m_minAngle;                        // +08
    float m_maxAngle;                        // +0C
    float m_angularLimitsTauFactor;          // +10
    unsigned char m_padding[12];
};
struct hkpConeLimitConstraintAtom : public hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum MeasurementMode { ZERO_WHEN_VECTORS_ALIGNED = 0, ZERO_WHEN_VECTORS_PERPENDICULAR = 1 };
    unsigned char m_isEnabled;               // +02
    unsigned char m_twistAxisInA;            // +03
    unsigned char m_refAxisInB;              // +04
    unsigned char m_angleMeasurementMode;    // +05
    unsigned char m_memOffsetToAngleOffset;  // +06
    float m_minAngle;                        // +08
    float m_maxAngle;                        // +0C
    float m_angularLimitsTauFactor;          // +10
    unsigned char m_padding[12];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    unsigned char m_padding[14];
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A ragdoll joint: a ball socket with twist and cone limits, friction and motors.
// src: PC_PDB_2019 (class name, field names and types of 0x14192fa20)
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    // The atoms of the joint, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        // src: PC_PDB_2019 (bound name)
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkpRagdollMotorConstraintAtom m_ragdollMotors;        // +A0
        hkpAngFrictionConstraintAtom m_angFriction;           // +100
        hkpTwistLimitConstraintAtom m_twistLimit;             // +110
        hkpConeLimitConstraintAtom m_coneLimit;               // +130
        hkpConeLimitConstraintAtom m_planesLimit;             // +150
        hkpBallSocketConstraintAtom m_ballSocket;             // +170
    };

    hkpRagdollConstraintData();

    // src: PC_PDB_2019 (bound name)
    void setConeLimitStabilization(hkBool enable);

    Atoms m_atoms;    // +20
};

// Sets the default ragdoll joint: identity frames, no motors, twist within 30 degrees, a wide cone, narrow planes.
// src: PC_PDB_2019 0x14192fa20
hkpRagdollConstraintData::hkpRagdollConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();

    m_atoms.m_angFriction.m_firstFrictionAxis = 0;
    m_atoms.m_angFriction.m_numFrictionAxes = 3;
    m_atoms.m_angFriction.m_maxFrictionTorque = 0.0f;

    m_atoms.m_ragdollMotors.m_isEnabled = false;
    m_atoms.m_ragdollMotors.m_initializedOffset = 0x90;
    m_atoms.m_ragdollMotors.m_previousTargetAnglesOffset = 0x94;
    m_atoms.m_ragdollMotors.m_target_bRca.setIdentity();
    m_atoms.m_ragdollMotors.m_motors[0] = 0;
    m_atoms.m_ragdollMotors.m_motors[1] = 0;
    m_atoms.m_ragdollMotors.m_motors[2] = 0;

    m_atoms.m_twistLimit.m_twistAxis = 0;
    m_atoms.m_twistLimit.m_refAxis = 1;
    m_atoms.m_twistLimit.m_minAngle = -0.5236f;
    m_atoms.m_twistLimit.m_maxAngle = 0.5236f;
    m_atoms.m_twistLimit.m_angularLimitsTauFactor = 0.8f;

    m_atoms.m_coneLimit.m_twistAxisInA = 0;
    m_atoms.m_coneLimit.m_refAxisInB = 0;
    m_atoms.m_coneLimit.m_angleMeasurementMode = hkpConeLimitConstraintAtom::ZERO_WHEN_VECTORS_ALIGNED;
    m_atoms.m_coneLimit.m_minAngle = -100.0f;
    m_atoms.m_coneLimit.m_maxAngle = 1.0f;
    m_atoms.m_coneLimit.m_angularLimitsTauFactor = 0.8f;
    setConeLimitStabilization(true);

    m_atoms.m_planesLimit.m_twistAxisInA = 0;
    m_atoms.m_planesLimit.m_refAxisInB = 1;
    m_atoms.m_planesLimit.m_angleMeasurementMode = hkpConeLimitConstraintAtom::ZERO_WHEN_VECTORS_PERPENDICULAR;
    m_atoms.m_planesLimit.m_minAngle = -0.025f;
    m_atoms.m_planesLimit.m_maxAngle = 0.025f;
    m_atoms.m_planesLimit.m_angularLimitsTauFactor = 0.8f;
}
}   // namespace ns_hkpRagdollConstraintData_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192fbb0  Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData.cpp:246
namespace ns_hkpRagdollConstraintData_dtor {
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
class __declspec(novtable) hkpConstraintData : public hkReferencedObject {
public:
    virtual ~hkpConstraintData() {}
    uint64_t m_userData;   // 10
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    virtual ~hkpRagdollConstraintData();
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    hkpConstraintMotor* m_motors[3];   // 100 (atoms.ragdollMotors)
};

// src: PC_PDB_2019 0x14192fbb0
hkpRagdollConstraintData::~hkpRagdollConstraintData() {
    for (int i = 0; i < 3; i++) {
        if (m_motors[i])
            m_motors[i]->removeReference();
    }
}
}   // namespace ns_hkpRagdollConstraintData_dtor

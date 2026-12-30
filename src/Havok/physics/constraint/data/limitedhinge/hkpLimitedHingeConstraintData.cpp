// Functions of Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/Vector4.h"
#include "shared/hkObj.h"
#include "shared/hkpSolverResults.h"
#include "fields/hkpLimitedHingeConstraintData.h"
#include "types/hkpAngFrictionConstraintAtom.h"
#include "types/hkp2dAngConstraintAtom.h"

// @f4 0x14192a690  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkpLimitedHingeConstraintData(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x14192a6c0  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:59
struct GridLayout
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    uint32_t unkA0;
    int16_t unkA4;
    int16_t unkA6;
    int16_t unkA8;
};

GridLayout* hkpLimitedHingeConstraintData_Atoms_ctor(GridLayout* layout, int preset)
{
    layout->unkA4 = -1;
    layout->unkA6 = -1;
    layout->unkA8 = -1;

    if (preset)
    {
        layout->unkA4 = 0x50;
        layout->unkA6 = 0x54;
        layout->unkA8 = 0x20;
    }

    return layout;
}

// @f4 0x14192a880  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:109
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpLimitedHingeConstraintData_setInBodySpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hkTransformf
{
	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
	hkVector4f m_translation;
};

struct Atoms
{
	unsigned short m_type; // hkpConstraintAtom::m_type // src: PDB 1.10.155
	hkTransformf m_transformA;
	hkTransformf m_transformB;
};

struct hkpLimitedHingeConstraintData
{
	char m_base[0x20]; // hkpConstraintData base subobject // src: PDB 1.10.155
	Atoms m_atoms;

	void setInBodySpace(const hkVector4f& pivotA, const hkVector4f& pivotB,
		const hkVector4f& axisA, const hkVector4f& axisB,
		const hkVector4f& axisAPerp, const hkVector4f& axisBPerp); // src: PC_PDB_2019 0x14192a880
};

void hkpLimitedHingeConstraintData::setInBodySpace(const hkVector4f& pivotA, const hkVector4f& pivotB,
	const hkVector4f& axisA, const hkVector4f& axisB,
	const hkVector4f& axisAPerp, const hkVector4f& axisBPerp)
{
	hkTransformf& transformB = m_atoms.m_transformB;
	hkTransformf& transformA = m_atoms.m_transformA;

	const __m128 col0 = axisA.m_quad;
	transformA.m_col0.m_quad = col0;
	transformA.m_col0.normalize<3>();

	const __m128 col1 = axisAPerp.m_quad;
	transformA.m_col1.m_quad = col1;
	hkVector4f normalizedCol1;
	normalizedCol1.m_quad = col1;
	normalizedCol1.normalize<3>();
	transformA.m_col1 = normalizedCol1;

	transformA.m_col2.setCross(transformA.m_col0, transformA.m_col1);
	transformA.m_translation = pivotA;

	const __m128 bcol0 = axisB.m_quad;
	transformB.m_col0.m_quad = bcol0;
	transformB.m_col0.normalize<3>();

	const __m128 bcol1 = axisBPerp.m_quad;
	transformB.m_col1.m_quad = bcol1;
	hkVector4f normalizedBCol1;
	normalizedBCol1.m_quad = bcol1;
	normalizedBCol1.normalize<3>();
	transformB.m_col1 = normalizedBCol1;

	transformB.m_col2.setCross(transformB.m_col0, transformB.m_col1);
	transformB.m_translation = pivotB;
}
}   // namespace ns_hkpLimitedHingeConstraintData_setInBodySpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192aa60  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:82
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpLimitedHingeConstraintData_setInWorldSpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
    struct Atoms {
        struct Transforms {
            unsigned short m_type;
            hkTransformf m_transformA, m_transformB;
        } m_transforms;
    } m_atoms;
public:
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x14192aa60
void hkpLimitedHingeConstraintData::setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform,
    const hkVector4f& pivot, const hkVector4f& axisIn)
{
    hkVector4f axis = axisIn;
    axis.normalize<3>();
    hkVector4f perpToAxle1;
    hkVector4Util::calculatePerpendicularVector(axis, perpToAxle1);
    perpToAxle1.normalize<3>();
    hkVector4f perpToAxle2;
    perpToAxle2.setCross(axis, perpToAxle1);

    m_atoms.m_transforms.m_transformA.getRotation().getColumn<0>().setRotatedInverseDir(bodyATransform.getRotation(), axis);
    m_atoms.m_transforms.m_transformA.getRotation().getColumn<1>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle1);
    m_atoms.m_transforms.m_transformA.getRotation().getColumn<2>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle2);
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivot);
    m_atoms.m_transforms.m_transformB.getRotation().getColumn<0>().setRotatedInverseDir(bodyBTransform.getRotation(), axis);
    m_atoms.m_transforms.m_transformB.getRotation().getColumn<1>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle1);
    m_atoms.m_transforms.m_transformB.getRotation().getColumn<2>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle2);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivot);
}
}   // namespace ns_hkpLimitedHingeConstraintData_setInWorldSpace
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192aca0  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:170
namespace ns_hkpLimitedHingeConstraintData_setMotor {
struct hkpLimitedHingeConstraintData;

class hkpConstraintMotor;
struct hkpLimitedHingeConstraintData
{
    uint8_t pad0[0xd0];
    void* m_atoms_m_angMotor_m_motor; // +0xd0
    void setMotor(hkpConstraintMotor* apArg2);
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkpLimitedHingeConstraintData::setMotor(hkpConstraintMotor* motor)
{
    if (motor != 0)
    {
        HkAddReference(motor);
    }
    if (m_atoms_m_angMotor_m_motor != 0)
    {
        HkRemoveReference(m_atoms_m_angMotor_m_motor);
    }
    m_atoms_m_angMotor_m_motor = motor;
}
}   // namespace ns_hkpLimitedHingeConstraintData_setMotor

// @f4 0x14192ad30  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:155
void hkpLimitedHingeConstraintData_setMotorEnabled(int64_t self,uint64_t *runtimeIn,char isEnabled)
{
  ((fields::hkpLimitedHingeConstraintData *)self)->m_atoms_m_angMotor_m_isEnabled_m_bool = isEnabled;
  *(bool *)&((fields::hkpLimitedHingeConstraintData *)self)->m_atoms_m_angFriction_m_isEnabled = isEnabled == '\0';
  if (runtimeIn != (uint64_t *)0x0) {
    *runtimeIn = 0;
    runtimeIn[1] = 0;
    runtimeIn[2] = 0;
    runtimeIn[3] = 0;
  }
  return;
}

// @f4 0x14192ad70  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:214
namespace ns_hkpLimitedHingeConstraintData_getType {
struct hkpLimitedHingeConstraintData
{
    int hkpLimitedHingeConstraintData_getType();
};

int hkpLimitedHingeConstraintData::hkpLimitedHingeConstraintData_getType()
{
    return 2;
}
}   // namespace ns_hkpLimitedHingeConstraintData_getType

// @f4 0x14192ad80  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:197
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_OFFSET_OF")
namespace ns_hkpLimitedHingeConstraintData_isValid {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline


// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;

// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
class hkpConstraintMotor;

// The byte offset of a member, computed as Havok does.  src: modding community (Havok headers)
#define HK_OFFSET_OF(CLASS, MEMBER) int(reinterpret_cast<unsigned __int64>(&(reinterpret_cast<CLASS*>(16)->MEMBER)) - 16)

struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum SolvingMethod {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1
    };
    unsigned short m_type;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    hkBool m_enabled;                // +02
    float m_maxLinImpulse;           // +04
    float m_maxAngImpulse;           // +08
    float m_maxAngle;                // +0C
};
struct hkpAngMotorConstraintAtom : public hkpConstraintAtom {
    hkBool m_isEnabled;                                 // +02
    unsigned char m_motorAxis;                          // +03
    short m_initializedOffset;                          // +04
    short m_previousTargetAngleOffset;                  // +06
    short m_correspondingAngLimitSolverResultOffset;    // +08
    float m_targetAngle;                                // +0C
    hkpConstraintMotor* m_motor;                        // +10
    unsigned char m_padding[16];                        // +18
};
struct hkpAngLimitConstraintAtom : public hkpConstraintAtom {
    unsigned char m_isEnabled;               // +02
    unsigned char m_limitAxis;               // +03
    float m_minAngle;                        // +04
    float m_maxAngle;                        // +08
    float m_angularLimitsTauFactor;          // +0C
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    unsigned char m_solvingMethod;           // +02
    unsigned char m_padding[13];
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A hinge with an angle limit, friction and an optional motor.  src: PC_PDB_2019 (class name)
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    // The solver rows of the hinge, in order.  src: modding community (Havok headers)
    enum {
        SOLVER_RESULT_MOTOR = 0,
        SOLVER_RESULT_MOTOR_INTERNAL = 1,
        SOLVER_RESULT_FRICTION = 2,
        SOLVER_RESULT_FRICTION_INTERNAL = 3,
        SOLVER_RESULT_LIMIT = 4,
        SOLVER_RESULT_ANG_0 = 5,
        SOLVER_RESULT_ANG_1 = 6,
        SOLVER_RESULT_LIN_0 = 7,
        SOLVER_RESULT_LIN_1 = 8,
        SOLVER_RESULT_LIN_2 = 9,
        SOLVER_RESULT_MAX = 10
    };

    // The block of solver state kept for each constraint instance.  src: modding community (Havok headers);
    // offsets src: reasoned (from the stores)
    struct Runtime {
        hkpSolverResults m_solverResults[SOLVER_RESULT_MAX];    // +00
        unsigned char m_initialized;                            // +50
        float m_previousTargetAngle;                            // +54
    };

    // The atoms of the hinge, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        // src: PC_PDB_2019 (bound name)
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkpAngMotorConstraintAtom m_angMotor;                 // +A0
        hkpAngFrictionConstraintAtom m_angFriction;           // +C8
        hkpAngLimitConstraintAtom m_angLimit;                 // +D8
        hkp2dAngConstraintAtom m_2dAng;                       // +E8
        hkpBallSocketConstraintAtom m_ballSocket;             // +F8
    };

    hkpLimitedHingeConstraintData();

    // src: PC_PDB_2019 (bound name)
    virtual hkBool isValid() const;

    Atoms m_atoms;    // +20
};

// The hinge is usable when stabilized solving has its setup atom, both frames are rotations and a running motor
// has its angle limit.  src: PC_PDB_2019 0x14192ad80
hkBool hkpLimitedHingeConstraintData::isValid() const
{
    if (m_atoms.m_ballSocket.m_solvingMethod == hkpConstraintAtom::METHOD_STABILIZED && !m_atoms.m_setupStabilization.m_enabled)
    {
        return false;
    }

    return m_atoms.m_transforms.m_transformA.m_rotation.isOrthonormal() && m_atoms.m_transforms.m_transformB.m_rotation.isOrthonormal()
        && (!m_atoms.m_angMotor.m_isEnabled || m_atoms.m_angLimit.m_isEnabled);
}
}   // namespace ns_hkpLimitedHingeConstraintData_isValid
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_OFFSET_OF")

// @f4 0x14192ae20  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:184
namespace ns_hkpLimitedHingeConstraintData_getConstraintInfo {
struct hkpLimitedHingeConstraintData;

struct hkpLimitedHingeConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpLimitedHingeConstraintData_getConstraintInfo(hkpLimitedHingeConstraintData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x108, infoOut);
}
}   // namespace ns_hkpLimitedHingeConstraintData_getConstraintInfo

// @f4 0x14192ae40  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:130
namespace ns_hkpLimitedHingeConstraintData_setBreachImpulse {
// src: PC_PDB_2019 0x14192ae40
// hkpLimitedHingeConstraintData: layout from the PDB (size 0x130), base hkpConstraintData at 0,
// m_atoms at +0x20. The stored field lives at +0x120.
struct hkpLimitedHingeConstraintData {
    char pad00[0x120];
    float m_breachImpulse;   // +0x120
};

void hkpLimitedHingeConstraintData_setBreachImpulse(hkpLimitedHingeConstraintData* self, float breachImpulse) {
    self->m_breachImpulse = breachImpulse;
}
}   // namespace ns_hkpLimitedHingeConstraintData_setBreachImpulse

// @f4 0x14192ae50  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:135
namespace ns_hkpLimitedHingeConstraintData_getBreachImpulse {
struct hkpLimitedHingeConstraintData;

struct hkpLimitedHingeConstraintData
{
    uint8_t pad0[0x120];
    float m_atoms_m_ballSocket_m_breachImpulse; // +0x120
};


float hkpLimitedHingeConstraintData_getBreachImpulse(const hkpLimitedHingeConstraintData* apArg1)
{
    return apArg1->m_atoms_m_ballSocket_m_breachImpulse;
}
}   // namespace ns_hkpLimitedHingeConstraintData_getBreachImpulse

// @f4 0x14192ae60  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:140
namespace ns_hkpLimitedHingeConstraintData_setBodyToNotify {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkpLimitedHingeConstraintData
{
    uint8_t unknown000[0x11b];
    uint8_t bodyToNotify;
};

void hkpLimitedHingeConstraintData_setBodyToNotify(hkpLimitedHingeConstraintData* object, int bodyIdx)
{
    object->bodyToNotify = (uint8_t)(1 << bodyIdx);
}
}   // namespace ns_hkpLimitedHingeConstraintData_setBodyToNotify

// @f4 0x14192ae80  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:148
namespace ns_hkpLimitedHingeConstraintData_getNotifiedBodyIndex {
struct hkpLimitedHingeConstraintData
{
    uint8_t unk00[0x11b];
    uint8_t m_atoms_m_ballSocket_m_bodiesToNotify;
};

uint32_t hkpLimitedHingeConstraintData_getNotifiedBodyIndex(const hkpLimitedHingeConstraintData* object)
{
    return object->m_atoms_m_ballSocket_m_bodiesToNotify >> 1;
}
}   // namespace ns_hkpLimitedHingeConstraintData_getNotifiedBodyIndex

// @f4 0x14192ae90  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:222
namespace ns_hkpLimitedHingeConstraintData_setSolvingMethod {
// src: PC_PDB_2019 0x14192ae90
// hkpLimitedHingeConstraintData::setSolvingMethod
// Selects the solving mode by setting the two atom bytes.

class hkpConstraintAtom
{
public:
	enum SolvingMethod
	{
		SOLVING_METHOD_0 = 0,
		SOLVING_METHOD_1 = 1
	};
};

class hkpLimitedHingeConstraintData
{
public:
	virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);

	char m_prefix[0xaa];        // 0x8 .. 0xb1
	unsigned char m_atomByte;   // 0xb2
	char m_gap[0x67];           // 0xb3 .. 0x119
	unsigned char m_flagByte;   // 0x11a
};

void hkpLimitedHingeConstraintData::setSolvingMethod(hkpConstraintAtom::SolvingMethod method)
{
	switch (method)
	{
	case hkpConstraintAtom::SOLVING_METHOD_0:
		m_atomByte = 1;
		m_flagByte = 0;
		break;
	case hkpConstraintAtom::SOLVING_METHOD_1:
		m_atomByte = 0;
		m_flagByte = 1;
		break;
	}
}
}   // namespace ns_hkpLimitedHingeConstraintData_setSolvingMethod

// @f4 0x14192aec0  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:251
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x124];
    int m124; // +0x124
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* hkpLimitedHingeConstraintData_getInertiaStabilizationFactor(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    int value = apArg1->m124;
    apArg2->m0 = 0;
    apArg3->m0 = value;
    return apArg2;
}

// @f4 0x14192aee0  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:260
namespace ns_hkpLimitedHingeConstraintData_setInertiaStabilizationFactor {
extern const float real_3f800000;

class hkpLimitedHingeConstraintData
{
public:
    virtual hkResult setInertiaStabilizationFactor(float inertiaStabilizationFactorIn);

    char pad20[0x104];
    float m_inertiaStabilizationFactor;
};

inline float ClampFloat(float value, float lo, float hi)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&lo)), _mm_load_ss(&hi)));
}

// src: PC_PDB_2019 0x14192aee0
hkResult hkpLimitedHingeConstraintData::setInertiaStabilizationFactor(float inertiaStabilizationFactorIn)
{
    float value = ClampFloat(inertiaStabilizationFactorIn, 0.0f, real_3f800000);
    *((float*)((uint8_t*)this + 0x124)) = value;
    hkResult result;
    result.m_enum = (hkResultEnum)0;
    return result;
}
}   // namespace ns_hkpLimitedHingeConstraintData_setInertiaStabilizationFactor

// @f4 0x14192af30  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.cpp:189
namespace ns_hkpLimitedHingeConstraintData_getRuntimeInfo {
class hkpLimitedHingeConstraintData;
struct RuntimeInfo;

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime; // +0x0
    int m_numSolverResults; // +0x4
};


void hkpLimitedHingeConstraintData_getRuntimeInfo(const hkpLimitedHingeConstraintData* apArg1, void* wantRuntime, RuntimeInfo* infoOut)
{
    infoOut->m_numSolverResults = 0xa;
    infoOut->m_sizeOfExternalRuntime = 0x60;
}
}   // namespace ns_hkpLimitedHingeConstraintData_getRuntimeInfo

// @f4 0x14192af40  Havok/common/base/types/hkBaseTypes.h:753
// Writes a 16-bit value through the given pointer and returns the pointer.
uint16_t* hkEnum_hkpConstraintAtom_AtomType_unsigned_short_ctor_hkpLimitedHingeConstraintData(uint16_t* dst, uint16_t value)
{
    *dst = value;
    return dst;
}

// @f4 0x14192af50  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x14192af50  hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>::hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>()
struct hkEnum_hkpConstraintAtom_AtomType_unsigned_short_ctor_hkpLimitedHingeConstraintData_2
{
    hkEnum_hkpConstraintAtom_AtomType_unsigned_short_ctor_hkpLimitedHingeConstraintData_2();
};

hkEnum_hkpConstraintAtom_AtomType_unsigned_short_ctor_hkpLimitedHingeConstraintData_2::hkEnum_hkpConstraintAtom_AtomType_unsigned_short_ctor_hkpLimitedHingeConstraintData_2()
{
}

// @f4 0x14192af60  Havok/common/base/types/hkBaseTypes.h:753
struct Obj { unsigned char f; Obj(int e); };
Obj::Obj(int e) { f = (unsigned char)e; }

// @f4 0x14192af70  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x14192af70  hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>::hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>()
struct hkEnum_hkpConstraintAtom_SolvingMethod_unsigned_char_ctor
{
    hkEnum_hkpConstraintAtom_SolvingMethod_unsigned_char_ctor();
};

hkEnum_hkpConstraintAtom_SolvingMethod_unsigned_char_ctor::hkEnum_hkpConstraintAtom_SolvingMethod_unsigned_char_ctor()
{
}

// @f4 0x14192af80  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.h:66
namespace ns_hkpLimitedHingeConstraintData_Atoms_ctor {
// src: PC_PDB_2019 0x14192af80



struct hkpConstraintAtom {
    enum AtomType {
        TYPE_INVALID = 0,
        TYPE_BRIDGE,
        TYPE_SET_LOCAL_TRANSFORMS,
        TYPE_SET_LOCAL_TRANSLATIONS,
        TYPE_SET_LOCAL_ROTATIONS,
        TYPE_BALL_SOCKET,
        TYPE_STIFF_SPRING,
        TYPE_LIN,
        TYPE_LIN_SOFT,
        TYPE_LIN_LIMIT,
        TYPE_LIN_FRICTION,
        TYPE_LIN_MOTOR,
        TYPE_2D_ANG,
        TYPE_ANG,
        TYPE_ANG_LIMIT,
        TYPE_TWIST_LIMIT,
        TYPE_CONE_LIMIT,
        TYPE_ANG_FRICTION,
        TYPE_ANG_MOTOR,
        TYPE_RAGDOLL_MOTOR,
        TYPE_PULLEY,
        TYPE_OVERWRITE_PIVOT,
        TYPE_CONTACT,
        TYPE_SETUP_STABILIZATION
    };

    uint16_t m_type;
    hkpConstraintAtom(AtomType type) : m_type(type) {}
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    uint8_t m_pad[142];

    hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
};

struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    hkBool  m_enabled;
    float   m_maxAngle;
    float   m_maxLinearImpulse;
    float   m_maxAngularImpulse;

    hkpSetupStabilizationAtom()
        : hkpConstraintAtom(TYPE_SETUP_STABILIZATION),
          m_enabled(0),
          m_maxAngle(3.402820018375656e+38f),
          m_maxLinearImpulse(3.402820018375656e+38f),
          m_maxAngularImpulse(1.8446726481523507e+19f)
    {}
};

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom {
    hkBool  m_isEnabled;
    uint8_t m_motorAxis;
    int16_t m_initializedOffset;
    int16_t m_previousTargetAngleOffset;
    int16_t m_correspondingAngLimitSolverResultOffset;
    uint8_t m_pad[30];

    hkpAngMotorConstraintAtom()
        : hkpConstraintAtom(TYPE_ANG_MOTOR),
          m_isEnabled(true),
          m_initializedOffset(-1),
          m_previousTargetAngleOffset(-1),
          m_correspondingAngLimitSolverResultOffset(-1)
    {}
};

struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom {
    hkBool  m_isEnabled;
    uint8_t m_firstFrictionAxis;
    uint8_t m_numFrictionAxes;
    uint8_t m_pad[11];

    hkpAngFrictionConstraintAtom()
        : hkpConstraintAtom(TYPE_ANG_FRICTION),
          m_isEnabled(true),
          m_numFrictionAxes(1)
    {}
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom {
    hkBool  m_isEnabled;
    uint8_t m_pad[13];

    hkpAngLimitConstraintAtom()
        : hkpConstraintAtom(TYPE_ANG_LIMIT),
          m_isEnabled(true)
    {}
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    uint8_t m_pad[14];

    hkp2dAngConstraintAtom()
        : hkpConstraintAtom(TYPE_2D_ANG)
    {}
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    uint8_t   m_solvingMethod;
    uint8_t   m_bodiesToNotify;
    hkUFloat8 m_velocityStabilizationFactor;
    uint8_t   m_pad5;
    float     m_maxImpulse;
    float     m_inertiaStabilizationFactor;
    uint8_t   m_pad10[8];

    hkpBallSocketConstraintAtom()
        : hkpConstraintAtom(TYPE_BALL_SOCKET),
          m_solvingMethod(1),
          m_bodiesToNotify(0)
    {
        m_velocityStabilizationFactor = 1.0f;
        m_pad5 = 0;
    }
};

struct hkpLimitedHingeConstraintData {
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom           m_setupStabilization;
        hkpAngMotorConstraintAtom           m_angMotor;
        hkpAngFrictionConstraintAtom        m_angFriction;
        hkpAngLimitConstraintAtom           m_angLimit;
        hkp2dAngConstraintAtom              m_2dAng;
        hkpBallSocketConstraintAtom         m_ballSocket;

        Atoms();
    };
};

hkpLimitedHingeConstraintData::Atoms::Atoms()
{
    m_ballSocket.m_maxImpulse = 3.402820018375656e+38f;
    m_ballSocket.m_inertiaStabilizationFactor = 0.0f;
}
}   // namespace ns_hkpLimitedHingeConstraintData_Atoms_ctor

// @f4 0x14192b060  Havok/common/base/types/hkUFloat8.h:69
namespace ns_hkUFloat8_ctor {
// src: PC_PDB_2019 0x14192b060
//
// hkUFloat8::hkUFloat8: the value is stored through the assignment operator, so
// the constructor only has to hand it the float.

class hkUFloat8
{
public:
	hkUFloat8(float f);
	hkUFloat8& operator=(const float& f);

	unsigned char m_value;   // +0
};

hkUFloat8::hkUFloat8(float f)
{
	*this = f;
}
}   // namespace ns_hkUFloat8_ctor

// @f4 0x14192b150  Havok/physics/constraint/atom/hkpConstraintAtom.h:374
namespace ns_hkpBallSocketConstraintAtom_ctor {
extern float real_3f800000;

struct hkpBallSocketConstraintAtom {
    uint32_t flags;
    uint8_t m_velocityStabilizationFactor;
    uint8_t m_enableLinearImpulseLimit;
    uint16_t unk06;
    uint64_t limit;
};

void hkUFloat8_operator_assign_float(void* context, float* value);

hkpBallSocketConstraintAtom* hkpBallSocketConstraintAtom_ctor(hkpBallSocketConstraintAtom* config)
{
    float initial = real_3f800000;
    config->flags = 0x10005;
    hkUFloat8_operator_assign_float((uint8_t*)config + 4, &initial);
    config->m_enableLinearImpulseLimit = 0;
    config->limit = 0x7f7fffee;
    return config;
}
}   // namespace ns_hkpBallSocketConstraintAtom_ctor

// @f4 0x14192b230  Havok/physics/constraint/data/hkpConstraintData.h:93
namespace ns_hkpConstraintData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkpConstraintData : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x14192b230 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkpConstraintData::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkpConstraintData_operator_delete

// @f4 0x14192b280  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.h:87
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpLimitedHingeConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14192b2f0
namespace ns_hkpConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpConstraintData_scalar_deleting_dtor

// @f4 0x14192b350
namespace ns_hkpLimitedHingeConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpLimitedHingeConstraintData_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkpLimitedHingeConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpLimitedHingeConstraintData_scalar_deleting_dtor

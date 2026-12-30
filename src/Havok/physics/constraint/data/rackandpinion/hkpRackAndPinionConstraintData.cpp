// Functions of Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <new>
#include "types/hkpConstraintAtom.h"
#include "types/hkpConstraintData.h"

// @f4 0x141f769d0  Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData.cpp:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpRackAndPinionConstraintData_setInWorldSpace {
// src: rebuilt from the listing and PDB layouts; hkVector4Util::calculatePerpendicularVector, rotateInversePoints per Havok 2014 SDK hkVector4Util.inl (HK_FORCE_INLINE, in prelude)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkpRackAndPinionConstraintAtom;
class hkpRackAndPinionConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
// havok/source/physics/constraint/atom/hkpconstraintatom.h:1254  (size 0x10)
struct hkpRackAndPinionConstraintAtom : public hkpConstraintAtom
{
    float m_pinionRadiusOrScrewPitch;   // 0x4
    hkBool m_isScrew;   // 0x8
    char m_memOffsetToInitialAngleOffset;   // 0x9
    char m_memOffsetToPrevAngle;   // 0xa
    char m_memOffsetToRevolutionCounter;   // 0xb
    unsigned char m_padding[4];   // 0xc
};
// havok/source/physics/constraint/atom/hkpconstraintatom.h:507  (size 0x90)
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;   // 0x10
    hkTransformf m_transformB;   // 0x50
};
// Havok/physics/constraint/data/rackandpinion/hkprackandpinionconstraintdata.h:30  (size 0xc0)
class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    struct Atoms;
    enum Type { TYPE_PINION = 0, TYPE_SCREW = 1 };
    // Havok/physics/constraint/data/rackandpinion/hkprackandpinionconstraintdata.h:65  (size 0xa0)
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;   // 0x0
        hkpRackAndPinionConstraintAtom m_rackAndPinion;   // 0x90
    };
    void setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & pinionARotationPivot, hkVector4f const & pinionARotationAxis, hkVector4f const & rackBShiftAxis, float pinionRadiusOrScrewPitch, hkpRackAndPinionConstraintData::Type type);   // the target
    hkpRackAndPinionConstraintData::Atoms m_atoms;   // 0x20
};

void hkpRackAndPinionConstraintData::setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & pinionARotationPivot, hkVector4f const & pinionARotationAxis, hkVector4f const & rackBShiftAxis, float pinionRadiusOrScrewPitch, hkpRackAndPinionConstraintData::Type type)
{
    {
        hkVector4f baseA[3];
        hkVector4f baseB[3];

        baseA[0] = pinionARotationAxis;
        baseB[0] = rackBShiftAxis;
        hkVector4Util::calculatePerpendicularVector(baseA[0], baseA[1]);
        hkVector4Util::calculatePerpendicularVector(baseB[0], baseB[1]);
        baseA[1].normalize<3>();
        baseB[1].normalize<3>();
        baseA[2].setCross(baseA[0], baseA[1]);
        baseB[2].setCross(baseB[0], baseB[1]);

        hkVector4f* dstRotationA = &m_atoms.m_transforms.m_transformA.getRotation().getColumn(0);
        hkVector4f* dstRotationB = &m_atoms.m_transforms.m_transformB.getRotation().getColumn(0);
        hkVector4Util::rotateInversePoints(bodyATransform.getRotation(), baseA, 3, dstRotationA);
        hkVector4Util::rotateInversePoints(bodyBTransform.getRotation(), baseB, 3, dstRotationB);
    }

    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pinionARotationPivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pinionARotationPivot);

    m_atoms.m_rackAndPinion.m_pinionRadiusOrScrewPitch = pinionRadiusOrScrewPitch;
    m_atoms.m_rackAndPinion.m_isScrew = (type == TYPE_SCREW);
}
}   // namespace ns_hkpRackAndPinionConstraintData_setInWorldSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f76d40  Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData.cpp:75
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpRackAndPinionConstraintData_setInBodySpace {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: original reciprocal square root constants
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree



// src: PC_PDB_2019 symbols and the two local transforms
struct hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

// src: PC_PDB_2019 symbols and the rack and pinion settings
struct hkpRackAndPinionConstraintAtom : hkpConstraintAtom
{
    hkReal m_pinionRadiusOrScrewPitch;
    hkBool m_isScrew;
};

// src: PC_PDB_2019 0x141f76d40
class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    // src: reasoned from the constraint modes
    enum Type
    {
        TYPE_RACK_AND_PINION,
        TYPE_SCREW
    };

    void setInBodySpace(const hkVector4f& pinionARotationPivotInA,
        const hkVector4f& pinionARotationPivotInB, const hkVector4f& pinionARotationAxisInA,
        const hkVector4f& rackBShiftAxisInB, float pinionRadiusOrScrewPitch, Type type);

private:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpRackAndPinionConstraintAtom m_rackAndPinion;
    };

    Atoms m_atoms;
};

// src: PC_PDB_2019 0x141f76d40
void hkpRackAndPinionConstraintData::setInBodySpace(const hkVector4f& pinionARotationPivotInA,
    const hkVector4f& pinionARotationPivotInB, const hkVector4f& pinionARotationAxisInA,
    const hkVector4f& rackBShiftAxisInB, float pinionRadiusOrScrewPitch, Type type)
{
    hkTransformf& transformA = m_atoms.m_transforms.m_transformA;
    hkTransformf& transformB = m_atoms.m_transforms.m_transformB;
    hkRotationf& rotationA = transformA.getRotation();
    hkRotationf& rotationB = transformB.getRotation();

    rotationA.setColumn<0>(pinionARotationAxisInA);
    rotationB.setColumn<0>(rackBShiftAxisInB);

    hkVector4Util::calculatePerpendicularVector(rotationA.getColumn<0>(), rotationA.getColumn<1>());
    hkVector4Util::calculatePerpendicularVector(rotationB.getColumn<0>(), rotationB.getColumn<1>());
    rotationA.getColumn<1>().normalize<3>();
    rotationB.getColumn<1>().normalize<3>();
    rotationA.getColumn<2>().setCross(rotationA.getColumn<0>(), rotationA.getColumn<1>());
    rotationB.getColumn<2>().setCross(rotationB.getColumn<0>(), rotationB.getColumn<1>());

    transformA.setTranslation(pinionARotationPivotInA);
    // Q14: Read the second pivot before updating the rack and pinion settings.
    const hkVector4f pivotB = pinionARotationPivotInB;
    m_atoms.m_rackAndPinion.m_pinionRadiusOrScrewPitch = pinionRadiusOrScrewPitch;
    transformB.setTranslation(pivotB);
    m_atoms.m_rackAndPinion.m_isScrew = (type == TYPE_SCREW);
}
}   // namespace ns_hkpRackAndPinionConstraintData_setInBodySpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f76f70  Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData.cpp:116
namespace ns_hkpRackAndPinionConstraintData_getType {

class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    // src: PC_PDB_2019 0x141f76f70
    virtual int getType() const;
};

int hkpRackAndPinionConstraintData::getType() const
{
    return 0x15;
}
}   // namespace ns_hkpRackAndPinionConstraintData_getType

// @f4 0x141f76f80  Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData.cpp:109
namespace ns_hkpRackAndPinionConstraintData_isValid {


namespace hkMath
{
    __forceinline float fabs(const float& r)
    {
        __m128 v = _mm_load_ss(&r);
        return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1)));
    }
    __forceinline __m128 quadFabs(__m128 v)
    {
        return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    }
    __forceinline bool equal(float x, float y, float tolerance2 = 1.192092896e-07f)
    {
        __m128 vx = _mm_load_ss(&x);
        __m128 vy = _mm_load_ss(&y);
        __m128 vt = _mm_load_ss(&tolerance2);
        __m128 d = quadFabs(_mm_sub_ss(vx, vy));
        return !_mm_ucomigt_ss(d, vt);
    }
}

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
    char pad08[0x18];
};

class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    char pad20[0x10];
    hkRotationf m_rotationA;   // +0x30
    __m128 m_translationA;     // +0x60
    hkRotationf m_rotationB;   // +0x70
    __m128 m_translationB;     // +0xa0
    char padb0[4];
    float m_pinionRadiusOrScrewPitch; // +0xb4
    char padb8[8];
    virtual hkBool isValid() const;
};

hkBool hkpRackAndPinionConstraintData::isValid() const
{
    return m_rotationA.isOrthonormal() && m_rotationB.isOrthonormal() && !hkMath::equal(0.0f, m_pinionRadiusOrScrewPitch);
}
}   // namespace ns_hkpRackAndPinionConstraintData_isValid

// @f4 0x141f77030  Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData.cpp:121
namespace ns_hkpRackAndPinionConstraintData_getConstraintInfo {
struct hkpRackAndPinionConstraintData;

struct hkpRackAndPinionConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpRackAndPinionConstraintData_getConstraintInfo(hkpRackAndPinionConstraintData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xa0, infoOut);
}
}   // namespace ns_hkpRackAndPinionConstraintData_getConstraintInfo

// @f4 0x141f77050  Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData.cpp:126
namespace ns_hkpRackAndPinionConstraintData_getRuntimeInfo {
class hkpRackAndPinionConstraintData;
struct RuntimeInfo;

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime; // +0x0
    int m_numSolverResults; // +0x4
};


void hkpRackAndPinionConstraintData_getRuntimeInfo(const hkpRackAndPinionConstraintData* apArg1, void* wantRuntime, RuntimeInfo* infoOut)
{
    infoOut->m_numSolverResults = 1;
    infoOut->m_sizeOfExternalRuntime = 0x14;
}
}   // namespace ns_hkpRackAndPinionConstraintData_getRuntimeInfo

// @f4 0x141f77060  Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData.h:69
// A partially initialised description record: two 16-bit type codes.  src: reasoned name
struct Record {
    uint16_t first;           // 0x00
    uint8_t pad002[0x8e];     // 0x02
    uint16_t second;          // 0x90
};

// Fills in the two type codes and returns the record.  src: reasoned name
Record* hkpRackAndPinionConstraintData_Atoms_ctor(Record* self)
{
    self->first = 2;
    self->second = 0x15;
    return self;
}

// @f4 0x141f77080  Havok/physics/constraint/atom/hkpConstraintAtom.h:1261
namespace ns_hkpRackAndPinionConstraintAtom_ctor {
struct hkpRackAndPinionConstraintAtom
{
	unsigned short m_type;
};


hkpRackAndPinionConstraintAtom* hkpRackAndPinionConstraintAtom_ctor(hkpRackAndPinionConstraintAtom* apThis)
{
	apThis->m_type = 0x15;
	return apThis;
}
}   // namespace ns_hkpRackAndPinionConstraintAtom_ctor

// @f4 0x141f77090  Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData.h:74
void* hkpRackAndPinionConstraintData_Atoms_getAtoms(void* value)
{
    return value;
}

// @f4 0x141f770a0  Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData.h:77
// src: reasoned - constant getter
int hkpRackAndPinionConstraintData_Atoms_getSizeOfAllAtoms()
{
    return 0xa0;
}

// Functions of Havok/physics/constraint/data/wheelfriction/hkpWheelFrictionConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f77f60  Havok/physics/constraint/data/wheelfriction/hkpWheelFrictionConstraintData.cpp:29
struct Object {
    uint8_t unk00[0xd8];
    void* unkD8;
};

bool* hkpWheelFrictionConstraintData_isValid(Object* object, bool* out)
{
    *out = object->unkD8 != 0;
    return out;
}

// @f4 0x141f77f80  Havok/physics/constraint/data/wheelfriction/hkpWheelFrictionConstraintData.cpp:35
namespace ns_hkpWheelFrictionConstraintData_getType {
class hkpWheelFrictionConstraintData {
public:
    virtual int getType() const;
};

// src: PC_PDB_2019 0x141f77f80
int hkpWheelFrictionConstraintData::getType() const
{
    return 20;
}
}   // namespace ns_hkpWheelFrictionConstraintData_getType

// @f4 0x141f77f90  Havok/physics/constraint/data/wheelfriction/hkpWheelFrictionConstraintData.cpp:45
namespace ns_hkpWheelFrictionConstraintData_getRuntimeInfo {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

typedef unsigned char hkBool;

struct hkpWheelFrictionConstraintData;

class hkpConstraintData
{
public:
    struct RuntimeInfo
    {
        uint32_t unknown000;
        uint32_t unknown004;
    };
};

void hkpWheelFrictionConstraintData_getRuntimeInfo(const hkpWheelFrictionConstraintData* object, hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut)
{
    infoOut.unknown004 = 0;
    infoOut.unknown000 = (wantRuntime != 0);
}
}   // namespace ns_hkpWheelFrictionConstraintData_getRuntimeInfo

// @f4 0x141f77fb0  Havok/physics/constraint/data/wheelfriction/hkpWheelFrictionConstraintData.cpp:59
namespace ns_hkpWheelFrictionConstraintData_getConstraintInfo {
struct hkpWheelFrictionConstraintData;

struct hkpWheelFrictionConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpWheelFrictionConstraintData_getConstraintInfo(hkpWheelFrictionConstraintData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xc0, infoOut);
}
}   // namespace ns_hkpWheelFrictionConstraintData_getConstraintInfo

// @f4 0x141f77fd0  Havok/physics/constraint/data/wheelfriction/hkpWheelFrictionConstraintData.cpp:64
namespace ns_hkpWheelFrictionConstraintData_setInWorldSpace {
struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

struct hkpWheelFrictionConstraintData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_userData;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    hkVector4f m_atoms_m_transforms_m_transformA;
    hkVector4f m_atoms_m_transforms_m_transformA_m_rotation_m_col1;
    hkVector4f m_atoms_m_transforms_m_transformA_m_rotation_m_col2;
    hkVector4f m_atoms_m_transforms_m_transformA_m_translation;
    hkVector4f m_atoms_m_transforms_m_transformB;
    hkVector4f m_atoms_m_transforms_m_transformB_m_rotation_m_col1;
    hkVector4f m_atoms_m_transforms_m_transformB_m_rotation_m_col2;
    hkVector4f m_atoms_m_transforms_m_transformB_m_translation;
    void setInWorldSpace(void* context1, void* context2, void* extra, const hkVector4f& a, const hkVector4f& b);
};

void hkVector4f_setRotatedInverseDir_hkMatrix3f(void* dest, void* context, const hkVector4f* value);
void hkVector4f_setTransformedInversePos_hkTransformf(void* dest, void* context, void* value);

void hkpWheelFrictionConstraintData::setInWorldSpace(void* bodyATransform, void* bodyBTransform, void* contact, const hkVector4f& forward, const hkVector4f& side)
{
    __m128 up;
    __m128 va = _mm_load_ps(&forward.x);
    __m128 vb = _mm_load_ps(&side.x);
    __m128 other = _mm_shuffle_ps(va, va, 0xc9);
    other = _mm_mul_ps(other, vb);
    __m128 temp = _mm_shuffle_ps(vb, vb, 0xc9);
    temp = _mm_mul_ps(temp, va);
    temp = _mm_sub_ps(temp, other);
    up = _mm_shuffle_ps(temp, temp, 0xc9);

    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformA, bodyATransform, (const hkVector4f*)&up);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformA_m_rotation_m_col1, bodyATransform, &forward);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformA_m_rotation_m_col2, bodyATransform, &side);
    hkVector4f_setTransformedInversePos_hkTransformf(&m_atoms_m_transforms_m_transformA_m_translation, bodyATransform, contact);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformB, bodyBTransform, (const hkVector4f*)&up);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformB_m_rotation_m_col1, bodyBTransform, &forward);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformB_m_rotation_m_col2, bodyBTransform, &side);
    hkVector4f_setTransformedInversePos_hkTransformf(&m_atoms_m_transforms_m_transformB_m_translation, bodyBTransform, contact);
}
}   // namespace ns_hkpWheelFrictionConstraintData_setInWorldSpace

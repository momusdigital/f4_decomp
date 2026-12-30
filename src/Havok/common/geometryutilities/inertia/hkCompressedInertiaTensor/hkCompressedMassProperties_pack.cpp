#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

extern "C" {
extern const __m128 hkVector4fComparison_maskToComparison_8_hkCompressedInertiaTensor;
extern const __m128 hkVector4fComparison_maskToComparison_16_hkCompressedInertiaTensor;
extern const __m128 hkIntVector_setConvertF32toS32_two31;
extern const hkUint32 hkPackedUnitVector_m_offset_2[4];
}

struct hkMassProperties {
    hkFloat32 m_mass;
    hkFloat32 m_volume;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

class hkInertiaTensorComputer {
public:
    static void convertInertiaTensorToPrincipleAxis(hkMatrix3f& inertia, hkRotationf& majorAxisSpace);
};

struct hkCompressedMassProperties {
    void pack(const hkMassProperties& massProperties);

    struct PackedMajorAxis : hkPackedUnitVector<4> {
        void pack(const hkQuaternionf& rotation)
        {
            const hkVector4f scale = hkVector4f::getConstant<HK_QUADREAL_PACK16_UNIT_VEC>();
            const __m128 scaled = _mm_mul_ps(rotation.m_vec.m_quad, scale.m_quad);
            const __m128 positiveOverflow = _mm_cmpge_ps(scaled, hkIntVector_setConvertF32toS32_two31);
            const __m128i truncated = _mm_cvttps_epi32(scaled);
            hkIntVector signedLanes;
            signedLanes.m_quad = _mm_xor_si128(_mm_castps_si128(positiveOverflow), truncated);
            hkIntVector bias;
            bias.load<4>(hkPackedUnitVector_m_offset_2);
            hkIntVector biasedLanes;
            biasedLanes.setAddU32(bias, signedLanes);
            m_vec[0] = biasedLanes.getU16<1>();
            m_vec[1] = biasedLanes.getU16<3>();
            m_vec[2] = biasedLanes.getU16<5>();
            m_vec[3] = biasedLanes.getU16<7>();
        }
    };

    hkPackedVector3 m_centerOfMass;
    hkPackedVector3 m_inertia;
    PackedMajorAxis m_majorAxisSpace;
    hkFloat32 m_volume;
    hkFloat32 m_mass;
};

// src: PC_PDB_2019 0x14174e4a0
void hkCompressedMassProperties::pack(const hkMassProperties& massProperties)
{
    m_centerOfMass.pack(massProperties.m_centerOfMass);
    m_volume = massProperties.m_volume;
    m_mass = massProperties.m_mass;

    hkMatrix3f inertiaTensor = massProperties.m_inertiaTensor;
    hkRotationf majorAxisSpace;
    hkInertiaTensorComputer::convertInertiaTensorToPrincipleAxis(inertiaTensor, majorAxisSpace);

    hkVector4f diagonal;
    const hkVector4fComparison yMask = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_8_hkCompressedInertiaTensor);
    const hkVector4fComparison zMask = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_16_hkCompressedInertiaTensor);
    diagonal.setSelect(yMask, inertiaTensor.getColumn<1>(), inertiaTensor.getColumn<0>());
    diagonal.setSelect(zMask, inertiaTensor.getColumn<2>(), diagonal);
    m_inertia.pack(diagonal);

    hkQuaternionf majorAxis;
    majorAxis.set(majorAxisSpace);
    m_majorAxisSpace.pack(majorAxis);
}

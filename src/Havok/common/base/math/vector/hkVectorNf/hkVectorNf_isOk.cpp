#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkVectorNf
#include "hkPlanarPrelude.h"
// src: rebuilt from the listing and PDB layouts; logic per Havok 2014.1 hkVectorNf.h (isOk declaration) and hkVector4f::isOk/allEqual in the SDK math headers

extern const hkFloat32 real_3a83126f;   // 1e-5f
extern const hkUint32 hkVectorNf_s_zeroMask[4];   // hkVectorNf::s_zeroMask

hkBool hkVectorNf::isOk() const
{
    const int numVecs = getNumVectors();
    for (int i = 0; i < numVecs; i++)
    {
        if (!m_elements[i].isOk<4>())
        {
            return false;
        }
    }
    if (m_size & 3)
    {
        hkFloat32 epsilon = real_3a83126f;
        const hkVector4f& last = m_elements[numVecs - 1];
        hkVector4fComparison mask;
        mask.set((hkVector4ComparisonMask::Mask)hkVectorNf_s_zeroMask[m_size & 3]);
        hkVector4f masked;
        masked.setSelect(mask, last, hkVector4f::getZero());
        return masked.allEqual<4>(last, hkSimdFloat32::fromFloat(epsilon)) != 0;
    }
    return true;
}

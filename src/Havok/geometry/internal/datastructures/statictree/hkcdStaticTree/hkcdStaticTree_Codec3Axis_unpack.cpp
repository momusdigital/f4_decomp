#include "f4_common.h"
#include "hkPlanarPrelude.h"

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree
{
struct Codec3Axis
{
    hkUint8 m_xyz[3]; // One packed byte per spatial axis.
    static void unpack(const hkAabb& parent, const Codec3Axis& child, hkAabb& aabbOut);
};

// src: PC_PDB_2019 0x1418030c0
void Codec3Axis::unpack(const hkAabb& parent, const Codec3Axis& child, hkAabb& aabbOut)
{
    hkVector4f scale;
    scale.setSub(parent.m_max, parent.m_min);
    scale.mul(hkVector4f::getConstant<HK_QUADREAL_INV_226>());

    hkIntVector packed, zero;
    packed.load<1>(reinterpret_cast<const hkUint32*>(child.m_xyz));
    zero.setZero();
    packed.setMergeHead8(packed, zero);
    packed.setMergeHead16(packed, zero);

    hkIntVector minCode, maxCode;
    minCode.setShiftRight32<4>(packed);
    maxCode.setAnd(packed, hkcdStaticTree_Codec3Axis_v_mask);
    hkVector4f minWeight, maxWeight;
    minCode.convertS32ToF32(minWeight);
    maxCode.convertS32ToF32(maxWeight);
    minWeight.mul(minWeight);
    maxWeight.mul(maxWeight);
    aabbOut.m_min.setAddMul(parent.m_min, minWeight, scale);
    aabbOut.m_max.setSubMul(parent.m_max, maxWeight, scale);
}
}

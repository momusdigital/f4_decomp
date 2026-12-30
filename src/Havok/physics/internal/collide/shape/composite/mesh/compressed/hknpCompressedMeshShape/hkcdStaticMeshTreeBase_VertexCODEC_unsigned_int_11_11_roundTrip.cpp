#include "f4_common.h"
#include "hkPlanarPrelude.h"

struct hkcdStaticMeshTreeBase
{
    // Packs a vertex inside an AABB into one integer: BX bits for x, BY for y, the rest for z
    template <typename T, int BX, int BY>
    struct VertexCODEC
    {
        enum
        {
            BZ = sizeof(T) * 8 - BX - BY,
            MAX_X = (1 << BX) - 1,
            MAX_Y = (1 << BY) - 1,
            MAX_Z = (1 << BZ) - 1
        };

        static __forceinline T encode(const hkAabb& aabb, hkVector4fParameter vertex)
        {
            hkVector4f extents; extents.setSub(aabb.m_max, aabb.m_min);
            hkVector4f invExtents; invExtents.setMax(extents, hkVector4f::getConstant<HK_QUADREAL_0>());
            invExtents.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invExtents);
            hkVector4f local; local.setSub(vertex, aabb.m_min);
            local.mul(invExtents);
            local.setClampedZeroOne(local);
            const T x = T(local(0) * hkFloat32(MAX_X) + 0.5f);
            const T y = T(local(1) * hkFloat32(MAX_Y) + 0.5f);
            const T z = T(local(2) * hkFloat32(MAX_Z) + 0.5f);
            return (((z << BY) | y) << BX) | x;
        }

        static __forceinline void decode(const hkAabb& aabb, T code, hkVector4f& vertexOut)
        {
            const int x = int(code & MAX_X);
            const int y = int((code >> BX) & MAX_Y);
            const int z = int(code >> (BX + BY));
            hkVector4f local;
            local.set(hkFloat32(x) * (1.0f / MAX_X), hkFloat32(y) * (1.0f / MAX_Y), hkFloat32(z) * (1.0f / MAX_Z), 0.0f);
            hkVector4f extents; extents.setSub(aabb.m_max, aabb.m_min);
            vertexOut.setAddMul(aabb.m_min, local, extents);
        }

        static void roundTrip(const hkAabb& aabb, hkVector4fParameter vertexIn, hkVector4f& vertexOut);
    };
};

// src: PC_PDB_2019 0x1416017b0
template <>
void hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11>::roundTrip(const hkAabb& aabb, hkVector4fParameter vertexIn, hkVector4f& vertexOut)
{
    decode(aabb, encode(aabb, vertexIn), vertexOut);
}

#include "f4_common.h"
#include "hkPlanarPrelude.h"

struct hkcdStaticMeshTreeBase
{
    template <typename T, int X, int Y> struct VertexCODEC;
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11>
{
    static void encode(const hkAabb& aabb, hkVector4fParameter vertex, unsigned int& output);
};

// src: PC_PDB_2019 0x1415e3b10
void hkcdStaticMeshTreeBase::VertexCODEC<unsigned int, 11, 11>::encode(const hkAabb& aabb, hkVector4fParameter vertex, unsigned int& output)
{
    hkVector4f delta;
    delta.setSub(aabb.m_max, aabb.m_min);
    delta.setMax(delta, hkVector4f::getZero());
    hkVector4f invDelta;
    invDelta.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(delta);
    hkVector4f offset;
    offset.setSub(vertex, aabb.m_min);
    hkVector4f fractions;
    fractions.setMul(offset, invDelta);
    fractions.setClampedZeroOne(fractions);

    unsigned int x = (unsigned int)(fractions(0) * 2047.0f + 0.5f);
    unsigned int y = (unsigned int)(fractions(1) * 2047.0f + 0.5f);
    unsigned int z = (unsigned int)(fractions(2) * 1023.0f + 0.5f);
    output = (((z << 11) | y) << 11) | x;
}

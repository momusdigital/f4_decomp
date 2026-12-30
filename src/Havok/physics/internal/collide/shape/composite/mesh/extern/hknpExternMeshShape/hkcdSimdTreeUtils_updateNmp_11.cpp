#include "f4_common.h"

#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_16_hknpExternMeshShape;

// src: PC_PDB_2019 0x141689e80
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141689e80
template <>
void hkcdSimdTreeUtils::updateNmp<11>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_16_hknpExternMeshShape);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}


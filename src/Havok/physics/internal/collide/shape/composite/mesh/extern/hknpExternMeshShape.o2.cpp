// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416884d0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_1 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_56;

// src: PC_PDB_2019 0x1416884d0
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

// src: PC_PDB_2019 0x1416884d0
template <>
void hkcdSimdTreeUtils::updateNmp<1>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_56);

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
}   // namespace ns_hkcdSimdTreeUtils_updateNmp_1
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688760  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_2 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_52;

// src: PC_PDB_2019 0x141688760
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

// src: PC_PDB_2019 0x141688760
template <>
void hkcdSimdTreeUtils::updateNmp<2>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_52);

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

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_2
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416889f0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_3 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_48;

// src: PC_PDB_2019 0x1416889f0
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

// src: PC_PDB_2019 0x1416889f0
template <>
void hkcdSimdTreeUtils::updateNmp<3>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_48);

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

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_3
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688c80  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_4 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_44;

// src: PC_PDB_2019 0x141688c80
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

// src: PC_PDB_2019 0x141688c80
template <>
void hkcdSimdTreeUtils::updateNmp<4>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_44);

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

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_4
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688f10  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_5 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_40_hknpExternMeshShape;

// src: PC_PDB_2019 0x141688f10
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

// src: PC_PDB_2019 0x141688f10
template <>
void hkcdSimdTreeUtils::updateNmp<5>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_40_hknpExternMeshShape);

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

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_5
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416891a0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_6 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_36_hknpExternMeshShape;

// src: PC_PDB_2019 0x1416891a0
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

// src: PC_PDB_2019 0x1416891a0
template <>
void hkcdSimdTreeUtils::updateNmp<6>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_36_hknpExternMeshShape);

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

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_6
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689430  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_7 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_32_hknpExternMeshShape;

// src: PC_PDB_2019 0x141689430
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

// src: PC_PDB_2019 0x141689430
template <>
void hkcdSimdTreeUtils::updateNmp<7>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_32_hknpExternMeshShape);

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

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_7
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416896c0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_8 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_28_hknpExternMeshShape;

// src: PC_PDB_2019 0x1416896c0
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

// src: PC_PDB_2019 0x1416896c0
template <>
void hkcdSimdTreeUtils::updateNmp<8>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_28_hknpExternMeshShape);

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

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_8
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689950  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_9 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_24;

// src: PC_PDB_2019 0x141689950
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

// src: PC_PDB_2019 0x141689950
template <>
void hkcdSimdTreeUtils::updateNmp<9>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_24);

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

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_9
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689be0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_updateNmp_10 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

extern "C" const __m128 hkVector4fComparison_maskToComparison_20_hknpExternMeshShape;

// src: PC_PDB_2019 0x141689be0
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

// src: PC_PDB_2019 0x141689be0
template <>
void hkcdSimdTreeUtils::updateNmp<10>(const hkcdSimdTree::Node* node,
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

    const hkVector4fComparison c_m = hkVector4fComparison::convert(hkVector4fComparison_maskToComparison_20_hknpExternMeshShape);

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

}   // namespace ns_hkcdSimdTreeUtils_updateNmp_10
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14168f9a0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1067
namespace hkcdDynamicTree {
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
        explicit MetricData(const hkAabb &box) {
            m_center.setAdd(box.m_min, box.m_max);
            m_extent.setSub(box.m_max, box.m_min);
        }
    };
    template <class Codec>
    int metricSelect(const MetricData &leaf, const Codec *__restrict a,
                     const Codec *__restrict b) const {
        hkVector4f cx, cy, ex, ey;
        const hkAabb ax = a->m_aabb, ay = b->m_aabb;
        ax.getCenter2(cx);
        ax.getExtents(ex);
        ay.getCenter2(cy);
        ay.getExtents(ey);
        cx.sub(leaf.m_center);
        ex.add(leaf.m_extent);
        cy.sub(leaf.m_center);
        ey.add(leaf.m_extent);
        return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()) >
               (cy.lengthSquared<3>() * ey.horizontalAdd<3>());
    }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    NodeId m_firstFree;
    hkResult reserveNodes(int count);
    NodeId allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        NodeId result = m_firstFree;
        m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
        return result;
    }
    Codec &node(NodeId id) { return m_nodes.begin()[id]; }
    NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    NodeId m_root;

  protected:
    void internalInsert(NodeId, NodeId);
};
// src: PC_PDB_2019 0x14168f9a0
template <> void Tree<DynamicStorage32>::internalInsert(NodeId leafIndex, NodeId insertionPoint) {
    hkAabb bounds;
    bounds.m_min = node(leafIndex).m_aabb.m_min;
    bounds.m_max = node(leafIndex).m_aabb.m_max;
    NodeId root = insertionPoint;
    if (root) {
        NodeId branch = allocateNode();
        Node *sibling = &node(root);
        Node *parent = &node(branch);
        NodeId left;
        while ((left = sibling->m_children[0]) != 0) {
            Node *children[2] = {&node(left), &node(sibling->m_children[1])};
            sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
            AnisotropicMetric::MetricData metric(bounds);
            sibling = children[metricSelect(metric, children[0], children[1]) != 0];
        }
        NodeId parentId = id(parent);
        if (sibling->m_parent) {
            NodeId old = sibling->m_parent;
            node(old).m_children[node(old).m_children[1] == id(sibling)] = parentId;
        } else {
            m_root = parentId;
        }
        parent->m_parent = sibling->m_parent;
        parent->m_children[0] = id(sibling);
        parent->m_children[1] = leafIndex;
        sibling->m_parent = parentId;
        node(leafIndex).m_parent = parentId;
        const hkAabb siblingBounds = sibling->m_aabb;
        parent->m_aabb.setUnion(siblingBounds, bounds);
    } else {
        m_root = leafIndex;
        node(leafIndex).m_parent = 0;
    }
}
}

#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"
#include "shared/hkStridedVertices.h"

namespace __hkMatrix4UtilAlgo { hkResult setInverse(const hkMatrix4f&, hkMatrix4f&, const hkSimdFloat32&); }
struct hkgpTriangulatorBase {
    struct VertexBase;
    struct TriangleBase;
    template<typename Allocator> struct DefaultEdgeData;
    template<typename EdgeData, typename Allocator> struct SparseEdgeDataPolicy;
};

template<class Allocator, class Vertex, class Triangle, class Edge, class Policy, int A, int B, int C, int D>
class hkgpTriangulatorType {
    char m_topology[0xc70];
    int m_margin;
    hkMatrix4f m_localToWorld, m_worldToLocal;
public:
    void reset(bool);
    void setDomainFromPoints(const hkStridedVertices&, const hkMatrix4f&, bool, bool);
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<Alloc, Base::VertexBase, Base::TriangleBase, EdgeData, Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0> Triangulator;

// src: PC_PDB_2019 0x141977180
template<> void Triangulator::setDomainFromPoints(const hkStridedVertices& points, const hkMatrix4f& worldToXYPlane, bool margin, bool keepRatio) {
    hkVector4f lo = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f hi = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 0; i < points.m_numVertices; ++i) {
        hkVector4f v, projected;
        v.load<3,HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(points.m_vertices, i * points.m_striding));
        v.zeroComponent<3>();
        worldToXYPlane.transformPosition(v, projected);
        lo.setMin(lo, projected);
        hi.setMax(hi, projected);
    }
    hkSimdFloat32 tol = hkSimdFloat32::fromFloat(100.0f) * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    hkVector4f eps; eps.setAll(tol);
    hkVector4f size; size.setSub(hi, lo);
    hkVector4fComparison mask = size.less(eps);
    hkVector4f expandedMin;
    expandedMin.setSub(lo, tol);
    hkVector4f expandedMax;
    expandedMax.setAdd(hi, tol);
    lo.setSelect(mask, expandedMin, lo);
    hi.setSelect(mask, expandedMax, hi);
    size.setSub(hi, lo);
    if (keepRatio) {
        hkSimdFloat32 x = size.getComponent<0>(), y = size.getComponent<1>();
        if (x > y) {
            lo.setComponent<1>(lo.getComponent<1>() - (x-y)*hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            size.setAll(x);
        } else {
            lo.setComponent<0>(lo.getComponent<0>() - (y-x)*hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            size.setAll(y);
        }
    }
    m_margin = margin ? 1 : 0;
    hkVector4f scale;
    hkSimdFloat32 range; range.setFromInt32(32767-2*m_margin);
    hkVector4f width; width.setAll(range);
    scale.setDiv<HK_ACC_23_BIT,HK_DIV_SET_ZERO>(width,size);
    scale.setComponent<2>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    scale.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    hkMatrix4f mapping;
    mapping.setDiagonal(scale);
    hkSimdFloat32 border; border.setFromInt32(m_margin);
    hkVector4f offset; offset.setAll(border);
    offset.subMul(scale, lo);
    mapping.getColumn(3).setSelect<hkVector4ComparisonMask::MASK_XY>(offset, mapping.getColumn<3>());
    m_worldToLocal.setMul(mapping, worldToXYPlane);
    __hkMatrix4UtilAlgo::setInverse(m_worldToLocal, m_localToWorld, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    reset(true);
}

#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"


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
    void setDomain(const hkVector4f&, const hkVector4f&, float, bool);
};
typedef hkContainerHeapAllocator Alloc;
typedef hkgpTriangulatorBase Base;
typedef Base::DefaultEdgeData<Alloc> EdgeData;
typedef hkgpTriangulatorType<Alloc, Base::VertexBase, Base::TriangleBase, EdgeData, Base::SparseEdgeDataPolicy<EdgeData, Alloc>, -1, 4, 15, 0> Triangulator;

// src: PC_PDB_2019 0x141976ae0
template<> void Triangulator::setDomain(const hkVector4f& dmin, const hkVector4f& dmax, float angle, bool margin) {
    m_margin = margin ? 1 : 0;
    hkSimdFloat32 invExt;
    invExt.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(32767 - m_margin * 2));
    hkVector4f size;
    hkSimdFloat32 sine, cosine;
    hkVector4UtilImpl<float>::sinCos(hkSimdFloat32::fromFloat(angle), sine, cosine);
    size.setSub(dmax, dmin);
    size.mul(invExt);
    hkSimdFloat32 zero; zero.setZero();
    m_localToWorld.setIdentity();
    m_localToWorld.getColumn(0).set(cosine * size.getComponent<0>(), -sine * size.getComponent<0>(), zero, zero);
    m_localToWorld.getColumn(1).set(sine * size.getComponent<1>(), cosine * size.getComponent<1>(), zero, zero);
    m_localToWorld.getColumn(3).setSelect<hkVector4ComparisonMask::MASK_XY>(dmin, hkVector4f::getConstant<HK_QUADREAL_0001>());
    __hkMatrix4UtilAlgo::setInverse(m_localToWorld, m_worldToLocal, zero);
    reset(true);
}

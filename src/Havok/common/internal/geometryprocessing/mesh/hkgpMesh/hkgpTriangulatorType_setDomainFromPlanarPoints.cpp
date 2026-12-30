#define g_vectorfConstants g_vectorfConstants_2
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpMesh
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
extern "C" {
extern __declspec(align(16)) const int HK_MASKTOCMP_F[64];
}
#include "hkPlanarPrelude.h"
struct hkStridedVertices;
namespace hkgpTriangulatorBase {
struct VertexBase;
struct TriangleBase;
template <class Alloc> struct DefaultEdgeData;
template <class Data, class Alloc> struct SparseEdgeDataPolicy;
} // namespace hkgpTriangulatorBase
template <class Alloc, class Vertex, class Triangle, class Data, class Policy,
          int Plane, int Margin, int Accuracy, int Options>
class hkgpTriangulatorType {
public:
  void setDomainFromPoints(const hkStridedVertices &, const hkMatrix4f &, bool,
                           bool);
  void setDomainFromPlanarPoints(const hkStridedVertices &, const hkVector4f &,
                                 bool, bool, bool);
};
typedef hkContainerHeapAllocator Allocator;
typedef hkgpTriangulatorBase::DefaultEdgeData<Allocator> EdgeData;
typedef hkgpTriangulatorType<
    Allocator, hkgpTriangulatorBase::VertexBase,
    hkgpTriangulatorBase::TriangleBase, EdgeData,
    hkgpTriangulatorBase::SparseEdgeDataPolicy<EdgeData, Allocator>, -1, 4, 15,
    0>
    Triangulator;
// src: PC_PDB_2019 0x141976da0
template <>
void Triangulator::setDomainFromPlanarPoints(const hkStridedVertices &points,
                                             const hkVector4f &planeNormal,
                                             bool margin, bool keepRatio,
                                             bool useMainAxis) {
  hkMatrix4f mat;
  mat.setIdentity();
  if (useMainAxis) {
    int major = planeNormal.getIndexOfMaxAbsComponent<3>();
    hkVector4f prev = mat.getColumn<2>();
    mat.setColumn<2>(mat.getColumn(major));
    mat.setColumn(major, prev);
    if (major < 2 && planeNormal.getComponent(major).isGreaterZero()) {
      hkVector4f c0;
      c0.setNeg<4>(mat.getColumn<0>());
      hkVector4f c1;
      c1.setNeg<4>(mat.getColumn<1>());
      mat.setColumn<0>(c0);
      mat.setColumn<1>(c1);
    } else if (major == 2 && planeNormal.getComponent(major).isLessZero()) {
      hkVector4f c0;
      c0.setNeg<4>(mat.getColumn<0>());
      mat.setColumn<0>(c0);
    }
  } else {
    hkQuaternionf rot;
    hkQuaternionUtilImpl<float>::_computeShortestRotation(
        planeNormal, hkVector4f::getConstant<HK_QUADREAL_0010>(), rot);
    hkTransformf trs;
    trs.setRotation(rot);
    trs.setTranslation(hkVector4f::getZero());
    mat.set(trs);
  }
  setDomainFromPoints(points, mat, margin, keepRatio);
}

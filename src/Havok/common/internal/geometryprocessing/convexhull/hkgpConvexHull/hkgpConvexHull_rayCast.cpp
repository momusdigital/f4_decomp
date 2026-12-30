#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_intVectorConstants g_intVectorConstants_2
#include "hkPlanarPrelude.h"
// src: reasoned (only the fields this function reads, at the offsets it uses)
class hkgpConvexHullImpl {
public:
  char meshAndPendingVertices[104];
  hkArray<hkVector4f> m_planes;
  char supportAndMassProperties[368];
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
};
class hkgpConvexHull : public hkReferencedObject {
  hkgpConvexHullImpl *m_data;

public:
  int getDimensions() const;
  hkBool rayCast(const hkVector4f &, const hkVector4f &, float &, int *) const;
};
// src: PC_PDB_2019 0x14181aa70
hkBool hkgpConvexHull::rayCast(const hkVector4f &origin,
                               const hkVector4f &direction,
                               float &minFractionInOut, int *planeOut) const {
  if (getDimensions() == 3) {
    const hkgpConvexHullImpl *impl = m_data;
    if (!impl->m_hasIndexing) {
      char buf[512];
      hkErrStream stream(buf, sizeof(buf));
      stream << "No index available (" << impl->m_uid
             << ") hkgpConvexHull::buildIndices need to be called before this operation.";
      if (hkError::messageError(0x79f9d886, buf,
                                "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/"
                                "GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h",
                                358))
        __debugbreak();
    }
    const hkIntVector one = hkIntVector::getConstant<HK_QUADINT_1>();
    hkSimdFloat32 enter = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    hkSimdFloat32 leave = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkIntVector planeIndex, index;
    index.setZero();
    planeIndex.splatImmediate32<-1>();
    const hkVector4f *planes = m_data->m_planes.begin();
    const int count = m_data->m_planes.getSize();
    for (int i = 0; i < count; ++i) {
      const hkVector4f &plane = planes[i];
      hkSimdFloat32 distance = plane.dot4xyz1(origin),
                    slope = plane.dot<3>(direction);
      if (!(slope * slope)
               .isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        return false;
      hkSimdFloat32 t;
      t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(-distance, slope);
      if (distance.isGreaterZero()) {
        if (slope.isGreaterEqualZero())
          return false;
        hkVector4fComparison closer = enter.less(t);
        planeIndex.setSelect(closer, index, planeIndex);
        enter.setSelect(closer, t, enter);
      } else if (t.isGreaterZero()) {
        leave.setSelect(t.less(leave), t, leave);
      }
      index.setAddS32(index, one);
    }
    hkVector4fComparison hit = enter.lessEqual(leave);
    hit.setAnd(hit, planeIndex.greaterEqualS32(hkIntVector::getConstant<HK_QUADINT_0>()));
    hit.setAnd(hit, enter.greaterZero());
    hit.setAnd(hit, enter.less(hkSimdFloat32(minFractionInOut)));
    if (hit.anyIsSet()) {
      if (planeOut)
        planeIndex.store<1>(reinterpret_cast<hkUint32 *>(planeOut));
      minFractionInOut = enter.getReal();
      return true;
    }
  }
  return false;
}

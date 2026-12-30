#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClass.h"
#include "types/hkMeshShape.h"
#include "types/hkSkinnedMeshShape.h"
extern const hkClass hkSkinnedRefMeshShapeClass;
class hkSkinnedRefMeshShape : public hkMeshShape {
  hkSkinnedMeshShape *m_skinnedMeshShape;
  hkArray<short> m_bones;
  hkArray<hkVector4f> m_localFromRootTransforms;
  hkStringPtr m_name;

public:
  hkSkinnedRefMeshShape(hkSkinnedMeshShape *);
  static hkSkinnedRefMeshShape *create(const hkMeshShape *const *,
                                       const hkQTransformf *, int);
};
// src: PC_PDB_2019 0x141f636b0
hkSkinnedRefMeshShape *
hkSkinnedRefMeshShape::create(const hkMeshShape *const *shapes,
                              const hkQTransformf *transforms, int numShapes) {
  hkSkinnedMeshShape *mesh = 0;
  int numBones = 0;
  for (int i = 0; i < numShapes; ++i) {
    const hkSkinnedRefMeshShape *shape =
        static_cast<const hkSkinnedRefMeshShape *>(shapes[i]);
    if (!hkSkinnedRefMeshShapeClass.equals(shape->getClassType()) ||
        (mesh && mesh != shape->m_skinnedMeshShape))
      return 0;
    mesh = shape->m_skinnedMeshShape;
    numBones += shape->m_bones.getSize();
  }
  hkSkinnedRefMeshShape *result = new hkSkinnedRefMeshShape(mesh);
  result->m_bones.setSize(numBones);
  result->m_localFromRootTransforms.setSize(2 * numBones);
  hkQTransformf *out = reinterpret_cast<hkQTransformf *>(
      result->m_localFromRootTransforms.begin());
  int bone = 0;
  for (int i = 0; i < numShapes; ++i) {
    const hkSkinnedRefMeshShape *shape =
        static_cast<const hkSkinnedRefMeshShape *>(shapes[i]);
    const hkQTransformf *local = reinterpret_cast<const hkQTransformf *>(
        shape->m_localFromRootTransforms.begin());
    int count = shape->m_bones.getSize();
    for (int j = 0; j < count; ++j, ++bone) {
      result->m_bones[bone] = shape->m_bones[j];
      out[bone].setMul(transforms[i], local[j]);
    }
  }
  return result;
}

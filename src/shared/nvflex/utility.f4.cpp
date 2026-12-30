// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <new>
#include "hknpCollisionTypes.h"
#include "shared/hkStridedVertices.h"
#include "types/FlexCollisionSphere.h"
#include "types/FlexCollisionCapsule.h"
#include "types/FlexCollisionPlane.h"
#include "types/FlexCollisionTriangleMesh.h"
#include "types/FlexCollisionSDF.h"
#include "types/FlexCollisionGeometry.h"

// @f4 0x140279bd0  shared/nvflex/utility.cpp:554
namespace ns_NVFlex_convertConvex {
namespace NVFlex {
namespace timer {
class CPU;
}
template <class T> class Timer {
  const char *name;
  double enterTime;
  bool myTimerOff;

public:
  Timer(const char *);
  ~Timer();
};
struct CollisionObjectInfo {
  unsigned ng, ns, g0, s0, idx, bodyId;
  bool keepInCache, isStatic;
};
class PinnedArrayAllocator {
public:
  void *data;
  unsigned capacity;
};
} // namespace NVFlex
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
class FlexTriangleMesh;
class FlexSDF;
class hknpShape {
public:
  struct Methods {
    void *preceding[12];
    int (*getNumberOfFaces)(const hknpShape *);
    void (*getFaceInfo)(const hknpShape *, int, hkVector4f &, float &);
  } *methods;
  char shapeState[12];
  float m_convexRadius;
};
extern bool BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_SetSize(void *, unsigned);
class hkGeometryUtility {
public:
  static void expandPlanes(hkArray<hkVector4f> &, float);
};
namespace NVFlex {
// src: PC_PDB_2019 0x140279bd0
void convertConvex(
    const hknpShape &shape, float scale, bool bodyIsInCache,
    CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<int, PinnedArrayAllocator> &flags) {
  Timer<timer::CPU> t("NVFlex::convertConvex");
  unsigned gindex = objectInfo.g0 + objectInfo.ng,
           sindex = objectInfo.s0 + objectInfo.ns++;
  if (!bodyIsInCache) {
    int faces = shape.methods->getNumberOfFaces(&shape);
    objectInfo.ng += faces;
    BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_SetSize(&geometries, geometries.size + faces);
    {
      BSTArrayAllocatorFunctor<PinnedArrayAllocator> alloc(&flags);
      flags.AddUninitialized(alloc, flags.capacity, sizeof(int));
    }
    hkArray<hkVector4f> planeEquations(faces);
    for (int i = 0; i < faces; ++i) {
      float minAngle;
      shape.methods->getFaceInfo(&shape, i, planeEquations[i], minAngle);
    }
    hkGeometryUtility::expandPlanes(planeEquations, shape.m_convexRadius);
    for (int i = 0; i < faces; ++i) {
      FlexCollisionGeometry g;
      const hkVector4f &plane = planeEquations[i];
      for (int k = 0; k < 4; ++k) {
        if (k == 3)
          g.mPlane.mPlane[3] = scale * plane(3) * 69.99125f;
        else
          g.mPlane.mPlane[k] = plane(k);
      }
      geometries[gindex++] = g;
    }
    flags[sindex] = 2;
  }
}
} // namespace NVFlex
}   // namespace ns_NVFlex_convertConvex

// @f4 0x140279e10  shared/nvflex/utility.cpp:1372
namespace ns_NVFlex_convertVerticesConvex {
namespace NVFlex {
namespace timer {
class CPU;
}
template <class T> class Timer {
    const char *name;
    double enterTime;
    bool myTimerOff;

  public:
    Timer(const char *);
    ~Timer();
};
struct CollisionObjectInfo {
    unsigned ng, ns, g0, s0, idx, bodyId;
    bool keepInCache, isStatic;
};
class PinnedArrayAllocator {
  public:
    void *data;
    unsigned capacity;
};
} // namespace NVFlex
class FlexTriangleMesh;
class FlexSDF;
struct hkGeometry : hkReferencedObject {
    struct Triangle {
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
// SetSize receives the pinned geometry array as its object before the new count.
extern bool BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_SetSize(BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator> *geometries,
                          unsigned aiNewSize);
class hkGeometryUtility {
  public:
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &, hkArray<hkVector4f> &);
    static void expandPlanes(hkArray<hkVector4f> &, float);
};
namespace NVFlex {
// src: PC_PDB_2019 0x140279e10
void convertVerticesConvex(const hknpConvexShape &s, float scale, bool bodyIsInCache,
                           CollisionObjectInfo &objectInfo,
                           BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
                           BSTArray<int, PinnedArrayAllocator> &flags) {
    Timer<timer::CPU> t("NVFlex::convertVerticesConvex");
    unsigned sindex = objectInfo.s0 + objectInfo.ns++;
    unsigned gindex = objectInfo.g0 + objectInfo.ng;
    if (!bodyIsInCache) {
        hkStridedVertices vertData;
        vertData.m_vertices = reinterpret_cast<const float *>(s.m_vertices.begin());
        vertData.m_numVertices = s.m_vertices.m_size;
        hkArray<hkVector4f> planeEquations;
        vertData.m_striding = sizeof(hkVector4f);
        hkGeometry outGeom;
        hkGeometryUtility::createConvexGeometry(vertData, outGeom, planeEquations);
        hkGeometryUtility::expandPlanes(planeEquations, s.m_convexRadius);
        int faces = planeEquations.getSize();
        objectInfo.ng += faces;
        BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_SetSize(&geometries, geometries.size + faces);
        {
            BSTArrayAllocatorFunctor<PinnedArrayAllocator> alloc(&flags);
            flags.AddUninitialized(alloc, flags.capacity, sizeof(int));
        }
        for (int i = 0; i < faces; ++i) {
            FlexCollisionGeometry g;
            const hkVector4f *planes = planeEquations.begin();
            for (int j = 0; j < 4; ++j) {
                if (j != 3)
                    g.mPlane.mPlane[j] = planes[i](j);
                else
                    g.mPlane.mPlane[j] = scale * planes[i](j) * 69.99125f;
            }
            static_cast<FlexCollisionGeometry *>(geometries.data)[gindex++] = g;
        }
        static_cast<int *>(flags.data)[sindex] = 2;
    }
}
} // namespace NVFlex
}   // namespace ns_NVFlex_convertVerticesConvex

// @f4 0x14027c830  shared/nvflex/utility.cpp:418
namespace ns_NVFlex_getHullEdges2d {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned) throw();
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned) throw();
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HeapAllocation {
  const void *const *methods;
  BSTArrayHeapAllocator *allocator;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  T &operator[](unsigned i) const { return static_cast<T *>(this->data)[i]; }
  void Clear() {
    if (this->data)
      this->size = 0;
  }
  __forceinline void SetSize(unsigned n) {
    if (!n)
      Clear();
    else if (n != this->size && n > this->capacity) {
      bool ok;
      if (!this->capacity)
        ok = BSTArrayHeapAllocator_Allocate(this, n, sizeof(T));
      else
        ok = BSTArrayHeapAllocator_Reallocate(this, n, this->size, 0, 0, sizeof(T));
      if (!ok)
        return;
    }
    this->size = n;
  }
  __forceinline unsigned AppendSlot() {
    unsigned capacity = this->capacity;
    HeapAllocation functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned i = this->AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.methods = BSTArrayBase_IAllocatorFunctor_vftable;
    return i;
  }
  void Add(const T &v) {
    unsigned i = AppendSlot();
    if (i != ~0u)
      new (&(*this)[i]) T(v);
  }
  void Push(T v) {
    unsigned i = AppendSlot();
    new (&(*this)[i]) T(v);
  }
};
namespace NVFlex {
struct ArrayQuickSortFunctorNiPoint3 {
  bool operator()(const NiPoint3 &value, const NiPoint3 &pivot) const {
    float a, b;
    if (value.x == pivot.x) {
      a = value.y;
      b = pivot.y;
    } else {
      a = value.x;
      b = pivot.x;
    }
    return a > b;
  }
};
} // namespace NVFlex
template <class T, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<T, Allocator> &, const Order &,
                                 unsigned, unsigned) throw();
template <class T, class Order, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator> &, const Order &, unsigned,
                             unsigned) throw();
namespace NVFlex {
static inline void SortPoints(BSTArray<NiPoint3> &pts,
                              const ArrayQuickSortFunctorNiPoint3 &order) {
  if (pts.size > 1) {
    unsigned last = pts.size - 1;
    if (last > 0) {
      unsigned pivot = ArrayPartitionRecursive(pts, order, 0, last);
      if (pivot)
        ArrayQuickSortRecursive(pts, order, 0, pivot - 1);
      if (pivot < pts.size - 1)
        ArrayQuickSortRecursive(pts, order, pivot + 1, last);
    }
  }
}
static __forceinline void GrowHull(BSTArray<int> &growList,
                                   const BSTArray<NiPoint3> &pts, int index) {
  growList.Add(index);
  while (growList.size > 2) {
    unsigned n = growList.size;
    int last = growList[n - 1];
    const NiPoint3 &c = pts[last];
    const NiPoint3 &b = pts[growList[n - 2]];
    const NiPoint3 &a = pts[growList[n - 3]];
    // Keep clockwise turns in the sorted chain.
    if ((c.x - a.x) * (b.y - a.y) - (c.y - a.y) * (b.x - a.x) > 0)
      break;
    growList[n - 2] = last;
    --growList.size;
  }
}
// src: PC_PDB_2019 0x14027c830
void getHullEdges2d(BSTArray<NiPoint3> &pts, BSTArray<int> &edges) {
  SortPoints(pts, ArrayQuickSortFunctorNiPoint3());
  BSTArray<int> growList;
  growList.Push(0);
  growList.Push(1);
  int count = static_cast<int>(pts.size);
  for (int i = 2; i < count; ++i)
    GrowHull(growList, pts, i);
  edges.SetSize(growList.size);
  for (unsigned i = 0; i < growList.size; ++i)
    edges[i] = static_cast<int>(pts[growList[i]].z);
  // Walk back along the other side, omitting the shared endpoints.
  growList.Clear();
  growList.Push(count - 1);
  growList.Push(count - 2);
  for (int i = count - 3; i >= 0; --i)
    GrowHull(growList, pts, i);
  for (unsigned i = 1; i < growList.size - 1; ++i)
    edges.Push(static_cast<int>(pts[growList[i]].z));
}
} // namespace NVFlex
}   // namespace ns_NVFlex_getHullEdges2d

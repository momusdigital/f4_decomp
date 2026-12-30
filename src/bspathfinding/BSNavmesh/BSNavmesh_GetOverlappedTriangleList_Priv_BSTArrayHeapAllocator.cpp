#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshGrid.h"
#include "types/ScrapHeap.h"

typedef __declspec(align(16)) NiPoint3A AlignedPoint;

struct BSTObjectArenaScrapAlloc {
  ScrapHeap* arena;
  void *Allocate(unsigned auiSize) const;
};
// The base constructor receives the arena at the start of the tree.
extern void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAlloc *self);
// Destruction and insertion both receive the same tree policy address.
extern void BSTBTreePolicy_dtor_ushort_BSTScrapSet(void *self);
extern bool BSTBTreePolicy_SetAtImpl_ushort_BSTScrapSet(void *self, unsigned short const &arKey,
                          unsigned short const &arValue);
class BSNavmeshMath {
public:
  static bool IsPointInsideTriangle(const NiPoint3A &arTriPos0, const NiPoint3A &arTriPos1,
                                    const NiPoint3A &arTriPos2, const NiPoint3A &arPoint,
                                    float &arOUTZDiff, float aMaxDistAbove, float aMaxDistBelow);
  static bool Find2DIntersection(const NiPoint3A &arSegmentAStart, const NiPoint3A &arSegmentAEnd,
                                 const NiPoint3A &arSegmentBStart, const NiPoint3A &arSegmentBEnd,
                                 NiPoint3A &arOutIntersection);
};

// BSTScrapSet<unsigned short> backed by a B-tree of 10-key nodes.
struct UShortScrapSet : BSTObjectArenaScrapAlloc {
  struct Node {
    unsigned short keys[10];
    Node *children[11];
    unsigned size;
  };
  unsigned uiActiveEntry, uiAllocatedSize;
  Node *pRoot, *pAvailNodes;
  UShortScrapSet() {
    BSTObjectArenaScrapAllocBase_ctor(this);
    uiActiveEntry = 0;
    uiAllocatedSize = 10;
    pRoot = 0;
    pAvailNodes = 0;
    Node *n = static_cast<Node *>(Allocate(128));
    n->size = 0;
    n->children[0] = 0;
    pRoot = n;
  }
  ~UShortScrapSet() { BSTBTreePolicy_dtor_ushort_BSTScrapSet(this); }
  bool Contains(unsigned short key) const {
    if (!pRoot) return false;
    Node *n = pRoot;
    do {
      unsigned lo = 0, hi = n->size;
      if (hi) {
        do {
          unsigned mid = (lo + hi) >> 1;
          if (key <= n->keys[mid])
            hi = mid;
          else
            lo = mid + 1;
        } while (lo < hi);
        if (hi < n->size && n->keys[hi] == key)
          return true;
      }
      n = n->children[hi];
    } while (n);
    return false;
  }
  void Add(const unsigned short &key) { BSTBTreePolicy_SetAtImpl_ushort_BSTScrapSet(this, key, key); }
};



struct BSNavmeshObstacleData : NiRefObject {
  char obstacleState[0x10];
  NiPoint3A kPos; // 0x20
  char transformState[0x40];
  NiMatrix3 rotation;
  char boundsState[0x20];
  NiPoint3A kLocalMin;  // 0xc0
  NiPoint3A kLocalMax;  // 0xd0
  NiPoint3A kWorldMin;  // 0xe0
  NiPoint3A kWorldMax;  // 0xf0
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  char edgeAndPortalData[0x90];
  BSNavmeshGrid MeshGrid;

protected:
  template <class A>
  void GetOverlappedTriangleList_Priv(
      const NiPointer<BSNavmeshObstacleData> &apObstacle,
      const NiPoint3 &afFudge,
      BSTArray<unsigned short, A> &arRetTriangles);
};

static inline int ClampCell(float f, const BSNavmeshGrid &grid) {
  int i = (int)floorf(f);
  int last = (int)grid.iGridSize - 1;
  if (i > last)
    return last;
  return i < 0 ? 0 : i;
}

static const float kMaxAbove = 16.0f;
static const float kMaxBelow = 128.0f;

extern const __m128 DirectX_g_XMIdentityR3;
extern const __m128 xmm_3eaaaaab3eaaaaab3eaaaaab3eaaaaab;
extern AlignedPoint BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator_minPadSC;
extern unsigned BSNavmesh_GetOverlappedTriangleList_Priv_local_static_guard;
extern AlignedPoint BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator_maxPadSC;
extern __m128 BSNavmesh_GetOverlappedTriangleList_Priv_oneThirdSC;

static inline __m128 Rotate(__m128 point, __m128 x, __m128 y, __m128 z) {
  __m128 dx = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), x);
  __m128 sum = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), y), dx);
  return _mm_add_ps(sum, _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), z));
}

static inline bool AllLE(__m128 lhs, __m128 rhs) {
  unsigned mask = _mm_movemask_ps(_mm_cmple_ps(lhs, rhs)) & 7;
  return mask == 7;
}

static inline bool Overlap(__m128 lowA, __m128 highA, __m128 lowB, __m128 highB) {
  return AllLE(lowA, highB) && AllLE(lowB, highA);
}

static inline __m128 LocalPoint(const NiMatrix3& rotation, __m128 delta) {
  __m128 a = _mm_load_ps(rotation.m_pEntry[0].m_pt);
  __m128 b = _mm_load_ps(rotation.m_pEntry[1].m_pt);
  __m128 c = _mm_load_ps(rotation.m_pEntry[2].m_pt);
  // Transpose the rotation with the identity as its fourth row.
  struct Pairs { __m128 low, high, lowZ, highZ; } pairs;
  NiMatrix3 result;
  pairs.low = _mm_shuffle_ps(a, b, 0x44);
  pairs.high = _mm_shuffle_ps(a, b, 0xee);
  pairs.lowZ = _mm_shuffle_ps(c, DirectX_g_XMIdentityR3, 0x44);
  _mm_store_ps(result.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.low, pairs.lowZ, 0x88));
  _mm_store_ps(result.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.low, pairs.lowZ, 0xdd));
  pairs.highZ = _mm_shuffle_ps(c, DirectX_g_XMIdentityR3, 0xee);
  _mm_store_ps(result.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.high, pairs.highZ, 0x88));
  __m128 x = _mm_load_ps(result.m_pEntry[0].m_pt);
  __m128 y = _mm_load_ps(result.m_pEntry[1].m_pt);
  __m128 z = _mm_load_ps(result.m_pEntry[2].m_pt);
  __m128 dx = _mm_mul_ps(_mm_shuffle_ps(delta, delta, 0), x);
  __m128 sum = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(delta, delta, 0x55), y), dx);
  return _mm_add_ps(sum, _mm_mul_ps(_mm_shuffle_ps(delta, delta, 0xaa), z));
}

typedef BSTArray<unsigned short, BSTArrayHeapAllocator> TriangleCell;

struct CellIterator { unsigned short* current; };

static inline bool Empty(const TriangleCell& cell) { return cell.size == 0; }
static inline unsigned short* CellBegin(const TriangleCell& cell) {
  return Empty(cell) ? 0 : static_cast<unsigned short*>(cell.data);
}
static inline unsigned short* CellEnd(const TriangleCell& cell) {
  return Empty(cell) ? 0 : static_cast<unsigned short*>(cell.data) + cell.size;
}

static inline void SetCorner(NiPoint3A& corner, float x, float y, float z) {
  corner.x = x;
  corner.y = y;
  corner.z = z;
}

// src: PC_PDB_2019 0x1424bb8f0
template <>
void BSNavmesh::GetOverlappedTriangleList_Priv<BSTArrayHeapAllocator>(
    const NiPointer<BSNavmeshObstacleData> &apObstacle, const NiPoint3 &afFudge,
    BSTArray<unsigned short, BSTArrayHeapAllocator> &arRetTriangles) {
  if (!Triangles.size)
    return;
  UShortScrapSet testedTriangles;
  const BSNavmeshObstacleData &ob = *apObstacle;

  float minX = (ob.kWorldMin.x - MeshGrid.GridBoundsMin.x) / MeshGrid.fColumnSectionLen;
  float minY = (ob.kWorldMin.y - MeshGrid.GridBoundsMin.y) / MeshGrid.fRowSectionLen;
  int x0 = ClampCell(minX, MeshGrid);
  int y0 = ClampCell(minY, MeshGrid);
  float maxX = (ob.kWorldMax.x - MeshGrid.GridBoundsMin.x) / MeshGrid.fColumnSectionLen;
  float maxY = (ob.kWorldMax.y - MeshGrid.GridBoundsMin.y) / MeshGrid.fRowSectionLen;
  int x1 = ClampCell(maxX, MeshGrid);
  int y1 = ClampCell(maxY, MeshGrid);
  AlignedPoint cornersLocalSpace[4];
  SetCorner(cornersLocalSpace[0], ob.kLocalMin.x - afFudge.x, ob.kLocalMin.y - afFudge.y, ob.kLocalMin.z);
  SetCorner(cornersLocalSpace[1], ob.kLocalMin.x - afFudge.x, afFudge.y + ob.kLocalMax.y, ob.kLocalMin.z);
  SetCorner(cornersLocalSpace[2], afFudge.x + ob.kLocalMax.x, afFudge.y + ob.kLocalMax.y, ob.kLocalMin.z);
  SetCorner(cornersLocalSpace[3], afFudge.x + ob.kLocalMax.x, ob.kLocalMin.y - afFudge.y, ob.kLocalMin.z);
  AlignedPoint obstacleCenter;
  obstacleCenter = ob.kPos;
  AlignedPoint fudge;
  fudge = afFudge;
  __m128 fudgeMin = _mm_sub_ps(ob.kWorldMin, fudge);
  fudge = afFudge;
  __m128 fudgeMax = _mm_add_ps(ob.kWorldMax, fudge);

  // The two vertical margins and the centroid scale share a guard word.
  if (!(BSNavmesh_GetOverlappedTriangleList_Priv_local_static_guard & 1)) {
    BSNavmesh_GetOverlappedTriangleList_Priv_local_static_guard |= 1;
    BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator_minPadSC = NiPoint3(0, 0, kMaxAbove);
  }
  if (!(BSNavmesh_GetOverlappedTriangleList_Priv_local_static_guard & 2)) {
    BSNavmesh_GetOverlappedTriangleList_Priv_local_static_guard |= 2;
    BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator_maxPadSC = NiPoint3(0, 0, kMaxBelow);
  }
  if (!(BSNavmesh_GetOverlappedTriangleList_Priv_local_static_guard & 4)) {
    BSNavmesh_GetOverlappedTriangleList_Priv_local_static_guard |= 4;
    BSNavmesh_GetOverlappedTriangleList_Priv_oneThirdSC = xmm_3eaaaaab3eaaaaab3eaaaaab3eaaaaab;
  }
  for (unsigned cy = y0; cy <= (unsigned)y1; ++cy) {
    for (unsigned cx = x0; cx <= (unsigned)x1; ++cx) {
      TriangleCell *pCell =
          &MeshGrid.GridData[MeshGrid.iGridSize * cy + cx];
      if (!pCell)
        continue;
      CellIterator it = { CellBegin(*pCell) };
      unsigned short* end = CellEnd(*pCell);
      for (; it.current != end; ++it.current) {
        unsigned short triIndex = *it.current;
        if (testedTriangles.Contains(triIndex))
          continue;
        testedTriangles.Add(triIndex);
        // The triangle never aliases the vertex copies below: the game's index loads ignore their stores.
        const BSNavmeshTriangle *__restrict pTri =
            static_cast<BSNavmeshTriangle *>(Triangles.data) + triIndex;
        const BSNavmeshTriangle &tri = *pTri;
        if ((unsigned char)(tri.TriangleFlags >> 5) & 1)
          continue;
        const BSNavmeshVertex *vertices = static_cast<const BSNavmeshVertex*>(Vertices.data);
        AlignedPoint vertPos[3];
        // Read the next vertex index while copying the preceding position.
        unsigned v0 = tri.Vertices[0];
        const NiPoint3& src0 = vertices[v0].Location;
        unsigned v1 = tri.Vertices[1];
        vertPos[0] = src0;
        const NiPoint3& src1 = vertices[v1].Location;
        unsigned v2 = tri.Vertices[2];
        vertPos[1] = src1;
        const NiPoint3& src2 = vertices[v2].Location;
        vertPos[2] = src2;
        __m128 c = _mm_load_ps(&vertPos[2].x);
        __m128 b = vertPos[1];
        __m128 a = vertPos[0];
        AlignedPoint lower, upper;
        struct Extents { __m128 min, max; } extent;
        extent.min = _mm_min_ps(a, _mm_min_ps(b, c));
        extent.max = _mm_max_ps(a, _mm_max_ps(b, c));
        lower = _mm_sub_ps(extent.min, BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator_minPadSC);
        upper = _mm_add_ps(extent.max, BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator_maxPadSC);
        if (!Overlap(lower, upper, fudgeMin, fudgeMax))
          continue;
        bool hit = false;
        __m128 center = _mm_mul_ps(_mm_add_ps(_mm_add_ps(a, b), c), BSNavmesh_GetOverlappedTriangleList_Priv_oneThirdSC);
        __m128 local = LocalPoint(apObstacle->rotation, _mm_sub_ps(center, obstacleCenter));
        __m128 localMin = _mm_sub_ps(apObstacle->kLocalMin, BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator_maxPadSC);
        AlignedPoint localMax;
        localMax = _mm_add_ps(apObstacle->kLocalMax, BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator_minPadSC);
        if (Overlap(localMin, localMax, local, local))
          hit = true;
        else {
          float zDiff = FLT_MAX;
          if (BSNavmeshMath::IsPointInsideTriangle(vertPos[0], vertPos[1], vertPos[2], obstacleCenter,
                            zDiff, kMaxBelow, kMaxAbove))
            hit = true;
          else {
            for (unsigned e = 0; e < 3 && !hit;) {
              unsigned start = e;
              unsigned next = e + 1;
              unsigned finish = next % 3;
              ++e;
              AlignedPoint vert1 = LocalPoint(apObstacle->rotation, vertPos[start] - obstacleCenter);
              AlignedPoint vert2 = LocalPoint(apObstacle->rotation, vertPos[finish] - obstacleCenter);
              for (unsigned side = 0; side < 4 && !hit; ++side) {
                AlignedPoint intersectionPoint;
                if (BSNavmeshMath::Find2DIntersection(vert1, vert2, cornersLocalSpace[side],
                                   cornersLocalSpace[(side + 1) % 4], intersectionPoint)) {
                  const NiPoint4* rows = apObstacle->rotation.m_pEntry;
                  NiPoint3A world = _mm_add_ps(Rotate(intersectionPoint, _mm_load_ps(rows[0].m_pt),
                        _mm_load_ps(rows[1].m_pt), _mm_load_ps(rows[2].m_pt)), obstacleCenter);
                  hit = world.z >= apObstacle->kWorldMin.z - kMaxBelow - afFudge.z &&
                        world.z <= apObstacle->kWorldMax.z + kMaxAbove + afFudge.z;
                }
              }
            }
          }
        }
        if (hit) {
          unsigned idx = arRetTriangles.AddUninitialized(
              BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arRetTriangles), arRetTriangles.capacity, sizeof(triIndex));
          if (idx != 0xffffffffu) {
            unsigned short *p = static_cast<unsigned short*>(arRetTriangles.data) + idx;
            if (p)
              *p = triIndex;
          }
        }
      }
    }
  }
}

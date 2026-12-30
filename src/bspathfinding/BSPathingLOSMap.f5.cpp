// Functions of bspathfinding/BSPathingLOSMap in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "types/BSGeometryConstructor.h"

// @f4 0x14251ff30  bspathfinding/BSPathingLOSMap.cpp:171
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class NiColorA {
public:
  float r, g, b, a;
  NiColorA() {}
  NiColorA(float ar, float ag, float ab, float aa)
      : r(ar), g(ag), b(ab), a(aa) {}
};
struct NavTriangle {
  unsigned short vertex[3];
  char triangleData[0x10 - 6];
  unsigned flags;
  unsigned extraInfo;
  bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }
};
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  long references;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;

  BSTArray<NavTriangle, BSTArrayHeapAllocator> Triangles;
};
struct MeshPtr {
  BSNavmesh *ptr;
  MeshPtr() : ptr(0) {}
  MeshPtr &operator=(BSNavmesh *p) {
    if (ptr == p)
      return *this;
    if (p)
      _InterlockedIncrement(&p->references);
    BSNavmesh *old = ptr;
    ptr = p;
    if (old && !_InterlockedDecrement(&old->references))
      delete old;
    return *this;
  }
  ~MeshPtr() {
    BSNavmesh *mesh = ptr;
    if (mesh && !_InterlockedDecrement(&mesh->references))
      delete mesh;
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
struct OffsetTable {
  struct Entry {
    unsigned key, value;
    Entry *next;
  };
  void *policy;
  unsigned hashPolicy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(unsigned key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *node = entries + ((capacity - 1) & hash);
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Get(unsigned key, unsigned &value) const {
    Entry *found = Find(key);
    bool hit = found != 0;
    if (hit)
      value = found->value;
    return hit;
  }
};
class BSPathingLOSMap {
public:
  OffsetTable NavMeshToOffsetMap;
  char *pTriangleScores;
  BSTArray<MeshPtr, BSTArrayHeapAllocator> NavMeshes;
  unsigned iTotalTriangleCount, iTotalTrianglesSeen, iTotalTrianglesUnseen;
  char iMaxScore, iMinScore;
  NiPoint3 Center;
  float fRadius;
  unsigned iRefCount;
  __forceinline bool FindMesh(unsigned i, MeshPtr &spmesh,
                              unsigned short &index) const {
    bool valid = true;
    if (NavMeshes.size > 0) {
      unsigned offset = 0;
      unsigned j = 0;
      do {
        BSNavmesh *mesh = static_cast<MeshPtr *>(NavMeshes.data)[j].ptr;
        unsigned value;
        if (!NavMeshToOffsetMap.Get(mesh->QNavmeshID(), value)) {
          valid = false;
          break;
        }
        if (value > i)
          break;
        offset = value;
      } while (++j < NavMeshes.size);
      if (valid) {
        index = static_cast<unsigned short>(i - offset);
        spmesh = static_cast<MeshPtr *>(NavMeshes.data)[j - 1].ptr;
      }
    } else
      valid = false;
    return valid;
  }
  void CreateDebugGeometry(BSGeometryConstructor &arConstructor);
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
// src: PC_PDB_2019 0x14251ff30
void BSPathingLOSMap::CreateDebugGeometry(
    BSGeometryConstructor &arConstructor) {
  NiPoint3 verts[3];
  NiColorA colora;
  char iMax = -127;
  char iMin = 127;
  for (unsigned i = 0; i < iTotalTriangleCount; ++i) {
    char score = pTriangleScores[i];
    if (score != 127) {
      iMax = iMax > score ? iMax : score;
      iMin = iMin < score ? iMin : score;
    }
  }
  for (unsigned i = 0; i < iTotalTriangleCount;) {
    {
      MeshPtr spmesh;
      unsigned short index;
      if (!NavMeshes.size) {
        ++i;
        continue;
      }
      if (!FindMesh(i, spmesh, index))
        // A failed lookup resumes at the common triangle increment.
        goto nextTriangle;
      char score = pTriangleScores[i];
      if (score == 127)
        // An unseen triangle releases its mesh before advancing.
        goto nextTriangle;
      float red = score < 0 ? ((float)score / (float)iMin + 1.0f) * 0.5f : 0.0f;
      float green =
          score > 0 ? ((float)score / (float)iMax + 1.0f) * 0.5f : 0.0f;
      colora.r = red;
      colora.g = green;
      colora.b = 0.0f;
      colora.a = 0.5f;
      NavTriangle &triangle =
          static_cast<NavTriangle *>(spmesh.ptr->Triangles.data)[index];
      if (!triangle.IsDeleted()) {
        for (unsigned k = 0; k < 3; ++k) {
          const NiPoint3 &v = static_cast<NiPoint3 *>(
              spmesh.ptr->Vertices.data)[triangle.vertex[k]];
          verts[k] = v;
          verts[k].z += 16.0f;
        }
        arConstructor.AddTriangle(verts, colora);
      }
    }
  nextTriangle:
    ++i;
  }
  if (fRadius != 0.0f) {
    NiColorA color(1.0f, 1.0f, 0.0f, 0.5f);
    for (unsigned i = 0; i < 5; ++i) {
      NiPoint3 center(Center.x, Center.y, i * 25.0f + Center.z);
      arConstructor.AddCircle(fRadius, center, color, NiMatrix3_IDENTITY);
    }
    arConstructor.AddCylinder(16.0f, 400.0f, Center, color, NiMatrix3_IDENTITY);
  }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

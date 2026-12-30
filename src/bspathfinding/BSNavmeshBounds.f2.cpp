// Functions of bspathfinding/BSNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <stddef.h>
#include <math.h>

// @f4 0x1425106e0  bspathfinding/BSNavmeshBounds.cpp:96
extern bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3 &aTriVert1Loc, const NiPoint3 &aTriVert2Loc, const NiPoint3 &aTriVert3Loc,
                          const NiPoint3 &aLocation, float &afZDiff, float afMaxZdistAbove, float afMaxZdistBelow);

// src: PC_PDB_2019 BSNavmeshBounds
class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  bool IsPointInBounds(const NiPoint3 &aPoint) const;
};

// src: PC_PDB_2019 0x1425106e0
bool BSNavmeshBounds::IsPointInBounds(const NiPoint3 &aPoint) const {
  bool bResult = true;
  if (aPoint.x < BoundingBoxMin.x || aPoint.x > BoundingBoxMax.x || aPoint.y < BoundingBoxMin.y ||
      aPoint.y > BoundingBoxMax.y || aPoint.z < BoundingBoxMin.z - 64.0f ||
      aPoint.z > BoundingBoxMax.z + 180.0f) {
    bResult = false;
  } else if (pVertices) {
    float zdiff;
    bResult = false;
    for (unsigned int i = 0; i < uiNumTriangles && !bResult; ++i) {
      const NavMeshBoundsTriangle &tri = pTriangles[i];
      const NiPoint3 &v1 = pVertices[tri.indices[0]];
      const NiPoint3 &v2 = pVertices[tri.indices[1]];
      const NiPoint3 &v3 = pVertices[tri.indices[2]];
      bResult = BSNavmeshMath_IsPointInsideTriangle(v1, v2, v3, aPoint, zdiff, 180.0f, 64.0f);
    }
  }
  return bResult;
}

// @f4 0x142510820  bspathfinding/BSNavmeshBounds.cpp:127
namespace ns_BSNavmeshBounds_DistanceFromPointToBounds {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float squared() const { return x * x + y * y + z * z; }
};
extern const NiPoint3 NiPoint3_INFINITY_POINT3, NiPoint3_ZERO;
extern bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          const NiPoint3 &, float &, float, float);
extern void BSNavmeshMath_ProjectPointOntoSegment(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
struct NavMeshBoundsTriangle {
  unsigned short index[3];
};
struct BSNavmeshBounds {
  NiPoint3 low, high;
  const NavMeshBoundsTriangle *pTriangles;
  const NiPoint3 *pVertices;
  unsigned short uiNumTriangles;
  NiPoint3 BSNavmeshBounds_DistanceFromPointToBounds(const NiPoint3 &point) const;
};
NiPoint3 BSNavmeshBounds::BSNavmeshBounds_DistanceFromPointToBounds(const NiPoint3 &aPoint) const {
  if (pVertices) {
    NiPoint3 nearest;
    float distance = FLT_MAX;
    for (unsigned i = 0; i < uiNumTriangles; ++i) {
      const NavMeshBoundsTriangle &tri = pTriangles[i];
      NiPoint3 TriVerts[3] = {pVertices[tri.index[0]], pVertices[tri.index[1]],
                             pVertices[tri.index[2]]};
      float zdiff;
      float height = high.z - low.z;
      if (BSNavmeshMath_IsPointInsideTriangle(TriVerts[0], TriVerts[1], TriVerts[2], aPoint, zdiff, height,
                        height))
        return NiPoint3(0, 0, zdiff);
      for (int j = 0; j < 3; ++j) {
        NiPoint3 candidate = NiPoint3_INFINITY_POINT3;
        int next = j + 1;
        if (next == 3)
          next = 0;
        BSNavmeshMath_ProjectPointOntoSegment(aPoint, TriVerts[j], TriVerts[next], candidate);
        float d = (aPoint - candidate).squared();
        if (d < distance) {
          nearest = candidate;
          distance = d;
        }
      }
    }
    return nearest - aPoint;
  }
  if (aPoint.x >= low.x && aPoint.x <= high.x && aPoint.y >= low.y &&
      aPoint.y <= high.y && aPoint.z >= low.z && aPoint.z <= high.z)
    return NiPoint3_ZERO;
  NiPoint3 result;
  if (aPoint.x > high.x)
    result.x = aPoint.x - high.x;
  else if (aPoint.x < low.x)
    result.x = aPoint.x - low.x;
  else
    result.x = 0.f;
  if (aPoint.y > high.y)
    result.y = aPoint.y - high.y;
  else if (aPoint.y < low.y)
    result.y = aPoint.y - low.y;
  else
    result.y = 0.f;
  if (aPoint.z > high.z)
    result.z = aPoint.z - high.z;
  else if (aPoint.z < low.z)
    result.z = aPoint.z - low.z;
  else
    result.z = 0.f;
  return result;
}
}   // namespace ns_BSNavmeshBounds_DistanceFromPointToBounds

// @f4 0x142512dd0  bspathfinding/BSNavmeshBounds.cpp:963
struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float x, float y, float z) : x(x), y(y), z(z) {}
    Point3(const Point3& p) : x(p.x), y(p.y), z(p.z) {}

    Point3 operator-(const Point3& p) const { return Point3(x - p.x, y - p.y, z - p.z); }
    float dot(const Point3& p) const { return x*p.x + y*p.y + z*p.z; }
};

extern Point3 NiPoint3_UNIT_Z;
extern void BSNavmeshMath_ComputeTriangleNormalAndXYArea(const Point3&, const Point3&, const Point3&, Point3&, float&);
extern bool BSNavmeshMath_Find2DIntersection_NiPoint3(const Point3&, const Point3&, const Point3&, const Point3&, Point3&);

bool EditorNavMeshBounds_CheckEdgeAgainstTriangle(void*, const Point3& start, const Point3& end, const Point3* const* vertices) {
    Point3 from(start), to(end);
    Point3 offset = to - from;
    float squared = offset.dot(offset);
    if (squared > 1.0f) {
        float length = sqrtf(squared);
        if (length > 0.000001f) {
            float inv = 1.0f / length;
            offset.x *= inv;
            offset.y *= inv;
            offset.z *= inv;
        } else {
            offset = Point3(0, 0, 0);
        }
    }
    offset.x *= 0.1f;
    offset.y *= 0.1f;
    offset.z *= 0.1f;
    from.x += offset.x;
    from.y += offset.y;
    from.z += offset.z;
    to.x -= offset.x;
    to.y -= offset.y;
    to.z -= offset.z;
    Point3 normal;
    float area;
    BSNavmeshMath_ComputeTriangleNormalAndXYArea(*vertices[0], *vertices[1], *vertices[2], normal, area);
    bool clear = true;
    for (unsigned i = 0; i < 3 && clear; ++i) {
        Point3 first(*vertices[i]), second(*vertices[(i+1)%3]), hit;
        if (BSNavmeshMath_Find2DIntersection_NiPoint3(from, to, first, second, hit)) {
            float height = normal.dot(hit - *vertices[0]) / normal.dot(NiPoint3_UNIT_Z);
            clear = !(height < 180.0f && height > -64.0f);
        }
    }
    return clear;
}

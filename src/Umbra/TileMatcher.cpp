// Functions of Umbra/TileMatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x1428e5b60
struct Point3 {
  float v[3];
  Point3() {}
  Point3(float x, float y, float z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
  }
  Point3 &operator=(const Point3 &other) {
    v[0] = other.v[0];
    v[1] = other.v[1];
    v[2] = other.v[2];
    return *this;
  }
  Point3 operator-(const Point3 &other) const {
    return Point3(v[0] - other.v[0], v[1] - other.v[1], v[2] - other.v[2]);
  }
};
struct Point2 {
  float x, y;
  Point2() {}
};
struct Bounds2 {
  Point2 low, high;
  Bounds2() {}
};
struct Bounds3 {
  Point3 low, high;
  Bounds2 faceBounds(int side) const {
    int normal = side >> 1;
    Bounds2 result;
    int u = (normal + 1) % 3;
    result.low.x = low.v[u];
    int v = (normal + 2) % 3;
    result.low.y = low.v[v];
    result.high.x = high.v[u];
    result.high.y = high.v[v];
    return result;
  }
  Bounds3()
      : low(FLT_MAX, FLT_MAX, FLT_MAX), high(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
};
struct Int2 {
  int x, y;
  Int2(int a, int b) : x(a), y(b) {}
};
struct Rectangle {
  Int2 low, high;
  Rectangle(Int2 lo, Int2 hi) : low(lo), high(hi) {}
};
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  const char *leafBase;
  unsigned leafOffset;
  unsigned leafLayout[5];
  int bitWidth;
  Bounds3 bounds;
  const unsigned *leafData() const {
    if (!leafOffset)
      return 0;
    return reinterpret_cast<const unsigned *>(leafBase + leafOffset);
  }
};
struct Portal;
template <class T> struct Buffer;
struct PortalBuilder {
  Buffer<Portal> *portals;
  Buffer<int> *heads;
  int face;
  Bounds3 bounds;
  const SplitTree *first;
  const unsigned *firstBits;
  int firstWidth, firstMask;
  const SplitTree *second;
  const unsigned *secondBits;
  int secondWidth, index, secondMask;
  int plane;
  int projection[3];
  void Umbra_TileMatcher_matchTiles(int firstNode, const Rectangle &firstRect, int secondNode,
                     const Rectangle &secondRect);
  Rectangle project(const Bounds2 &screen, int u, int v) const {
    Point3 extent = bounds.high - bounds.low;
    Int2 high(int((screen.high.x - bounds.low.v[u]) / extent.v[u] * 65535.0f),
              int((screen.high.y - bounds.low.v[v]) / extent.v[v] * 65535.0f));
    Int2 low(int((screen.low.x - bounds.low.v[u]) / extent.v[u] * 65535.0f),
             int((screen.low.y - bounds.low.v[v]) / extent.v[v] * 65535.0f));
    return Rectangle(low, high);
  }
  PortalBuilder(Buffer<Portal> *output, Buffer<int> *links,
                const SplitTree &left, const SplitTree &right, int side,
                int base);
};
// src: Initializes the two portal split trees and starts their face-overlap
// traversal.
PortalBuilder::PortalBuilder(Buffer<Portal> *output, Buffer<int> *links,
                             const SplitTree &left, const SplitTree &right,
                             int side, int base)
    : portals(output), heads(links), face(side), first(&left), second(&right),
      index(base) {
  if (!left.count || !right.count)
    return;
  firstBits = left.leafData();
  secondBits = right.leafData();
  firstWidth = left.bitWidth;
  secondWidth = right.bitWidth;
  firstMask = (1u << firstWidth) - 1;
  secondMask = (1u << secondWidth) - 1;
  bounds = left.bounds;
  int normal = (face >> 1) & 3;
  int horizontal = (normal + 1) % 3;
  int vertical = (normal + 2) % 3;
  projection[normal] = -1;
  projection[horizontal] = 0;
  projection[vertical] = 1;
  Rectangle leftRect =
      project(left.bounds.faceBounds(face), horizontal, vertical);
  Rectangle rightRect =
      project(right.bounds.faceBounds(face), horizontal, vertical);
  if (firstWidth && secondWidth)
    Umbra_TileMatcher_matchTiles(0, leftRect, 0, rightRect);
}

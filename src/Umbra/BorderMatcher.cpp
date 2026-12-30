// Functions of Umbra/BorderMatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <math.h>
#include <stddef.h>

// @f4 0x1428e5280
namespace ns_Umbra_BorderMatcher_ctor {
struct Vec3 {
  float axis[3];
  Vec3 operator-(const Vec3 &p) const {
    Vec3 d = {{axis[0] - p.axis[0], axis[1] - p.axis[1], axis[2] - p.axis[2]}};
    return d;
  }
  Vec3 &operator=(const Vec3 &p) {
    axis[0] = p.axis[0];
    axis[1] = p.axis[1];
    axis[2] = p.axis[2];
    return *this;
  }
};
struct WorldRect {
  float xmin, ymin, xmax, ymax;
};
struct Bounds {
  Vec3 min, max;
  WorldRect project(int face) const {
    const int d = face >> 1;
    WorldRect result;
    result.xmin = min.axis[(d + 1) % 3];
    result.ymin = min.axis[(d + 2) % 3];
    result.xmax = max.axis[(d + 1) % 3];
    result.ymax = max.axis[(d + 2) % 3];
    return result;
  }
};
struct Int2 {
  int x, y;
  Int2(int x, int y) : x(x), y(y) {}
};
struct Rect {
  Int2 min, max;
  Rect(const Int2 &a, const Int2 &b) : min(a), max(b) {}
};

static inline float toRaster(float value, float origin, float extent) {
  return (value - origin) / extent * 65535.0f;
}
struct PortalBuffer;
struct HeadBuffer;
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  const char *leafBase;
  unsigned leafOffset;
  unsigned rankInfo[5];
  int bitWidth;
  Bounds bounds;
};
struct PortalBuilder {
  PortalBuffer *portals;
  HeadBuffer *heads;
  int face;
  Bounds bounds;
  const SplitTree *tree;
  const unsigned *leafBits;
  int bitWidth, empty, planeAxis, projection[3];
};
extern void Umbra_BorderMatcher_matchBorder(PortalBuilder *, int, const Rect &);
PortalBuilder *Umbra_BorderMatcher_ctor(PortalBuilder *builder, PortalBuffer *portals,
                             HeadBuffer *heads, const SplitTree *tree,
                             int face) {
  builder->portals = portals;
  builder->heads = heads;
  builder->face = face;
  builder->bounds.min.axis[0] = FLT_MAX;
  builder->bounds.min.axis[1] = FLT_MAX;
  builder->bounds.min.axis[2] = FLT_MAX;
  builder->bounds.max.axis[0] = -FLT_MAX;
  builder->bounds.max.axis[1] = -FLT_MAX;
  builder->bounds.max.axis[2] = -FLT_MAX;
  builder->tree = tree;
  if (tree->count) {
    builder->leafBits = !tree->leafOffset
                            ? 0
                            : reinterpret_cast<const unsigned *>(
                                  tree->leafBase + tree->leafOffset);
    builder->bitWidth = tree->bitWidth;
    builder->bounds = tree->bounds;
    builder->empty = (1 << builder->bitWidth) - 1;
    int normal = (builder->face >> 1) & 3;
    int u = (normal + 1) % 3, v = (normal + 2) % 3;
    builder->projection[normal] = -1;
    builder->projection[u] = 0;
    builder->projection[v] = 1;
    const WorldRect box = tree->bounds.project(builder->face);
    const Vec3 size = builder->bounds.max - builder->bounds.min;
    const int xmin = static_cast<int>(
        toRaster(box.xmin, builder->bounds.min.axis[u], size.axis[u]));
    const int ymin = static_cast<int>(
        toRaster(box.ymin, builder->bounds.min.axis[v], size.axis[v]));
    const int xmax = static_cast<int>(
        toRaster(box.xmax, builder->bounds.min.axis[u], size.axis[u]));
    const int ymax = static_cast<int>(
        toRaster(box.ymax, builder->bounds.min.axis[v], size.axis[v]));
    Rect rect(Int2(xmin, ymin), Int2(xmax, ymax));
    if (builder->bitWidth)
      Umbra_BorderMatcher_matchBorder(builder, 0, rect);
  }
  return builder;
}
}   // namespace ns_Umbra_BorderMatcher_ctor

namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428eeb10
namespace ns_Umbra_BorderMatcher_matchBorder {
static inline const float &lowerLimit(const float &v, const float &limit) {
  return limit >= v ? limit : v;
}
static inline const float &upperLimit(const float &v, const float &limit) {
  return v >= limit ? limit : v;
}
template <class T> static inline const T &lesser(const T &a, const T &b) {
  return a > b ? b : a;
}
template <class T> static inline const T &greater(const T &a, const T &b) {
  return a < b ? b : a;
}

struct Int2 {
  int coord[2];
  static Int2 minOf(const Int2 &a, const Int2 &b) {
    return Int2(lesser(a.coord[0], b.coord[0]), lesser(a.coord[1], b.coord[1]));
  }
  static Int2 maxOf(const Int2 &a, const Int2 &b) {
    return Int2(greater(a.coord[0], b.coord[0]),
                greater(a.coord[1], b.coord[1]));
  }
  Int2() {}
  Int2(const Int2 &other) {
    coord[0] = other.coord[0];
    coord[1] = other.coord[1];
  }
  Int2(int x, int y) {
    coord[0] = x;
    coord[1] = y;
  }
};
struct Rect {
  Int2 min, max;
  Rect &operator=(const Rect &other) {
    min = other.min;
    max = other.max;
    return *this;
  }
  void include(const Rect &other) {
    min = Int2::minOf(min, other.min);
    max = Int2::maxOf(max, other.max);
  }
};
struct Vec3 {
  float coord[3];
  Vec3 operator-(const Vec3 &other) const {
    Vec3 result = {{coord[0] - other.coord[0], coord[1] - other.coord[1],
                    coord[2] - other.coord[2]}};
    return result;
  }
};
struct Bounds {
  Vec3 min, max;
};
struct Portal {
  unsigned face, depth;
  Rect rect;
  int next;
};
template <class T> struct Buffer {
  void *allocator;
  T *entries;
  int capacity, size;
};
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  unsigned type(int index) const {
    return static_cast<unsigned>(
        (nodes[(static_cast<ptrdiff_t>(index * 2)) >> 5] >>
         ((index & 15) * 2)) &
        3);
  }
  float split(int index) const {
    return reinterpret_cast<const float *>(splitBase + splitOffset)[index];
  }
};
int Umbra_KDTree_rank(const SplitTree *, int);
bool Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack(Buffer<Portal> *, const Portal &);

struct PortalBuilder {
  Buffer<Portal> *portals;
  Buffer<int> *heads;
  int face;
  Bounds bounds;
  const SplitTree *tree;
  const unsigned *leafBits;
  int bitWidth, empty;
  int planeAxis;
  int projection[3];
  int leafIndex(int leaf) const {
    int offset = leaf * bitWidth;
    const unsigned *data = leafBits;
    unsigned word = static_cast<unsigned>(offset >> 5);
    int shift = offset & 31;
    // The variable shift uses the low five count bits on x64. At a word
    // boundary the field mask discards the entire high contribution.
    unsigned high = data[word + 1] << (32 - shift);
    high &= ~((1u << (31 - shift)) - 1);
    return ((data[word] >> shift) | high) & ((1u << bitWidth) - 1);
  }
};
void Umbra_BorderMatcher_matchBorder(PortalBuilder *builder, int index, const Rect &rect) {
  int type = builder->tree->type(index);

  Rect lower, upper;
  if (type == 3) {
    int leaf = builder->leafIndex(index - Umbra_KDTree_rank(builder->tree, index));
    if (leaf == builder->empty)
      return;
    Rect rectangle = rect;
    Vec3 extent = builder->bounds.max - builder->bounds.min;
    int axis = (builder->face >> 1) & 3;
    float value = (builder->face & 1)
                      ? builder->bounds.max.coord[builder->face >> 1]
                      : builder->bounds.min.coord[builder->face >> 1];
    float t = (value - builder->bounds.min.coord[axis]) / extent.coord[axis];
    unsigned depth =
        static_cast<int>(upperLimit(lowerLimit(t, 0.0f), 1.0f) * 65535.0f) |
        0xffff0000u;
    unsigned key = (static_cast<unsigned>(builder->face) << 29) | 0x13ffffffu;
    const int head = builder->heads->entries[leaf];
    int found = head;
    while (found) {
      Portal &p = builder->portals->entries[static_cast<ptrdiff_t>(found) - 1];
      if (p.depth == depth && p.face == key) {
        rectangle.include(builder->portals->entries[found - 1].rect);
        break;
      }
      found = p.next;
    }
    if (found) {
      builder->portals->entries[found - 1].rect = rectangle;
    } else {
      Portal proposal;
      proposal.face = key;
      proposal.depth = depth;
      proposal.rect = rectangle;
      proposal.next = head;
      Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack(builder->portals, proposal);
      builder->heads->entries[leaf] = builder->portals->size;
    }
  } else {
    const int right = 2 * Umbra_KDTree_rank(builder->tree, index);
    const int left = right - 1;
    int axis = builder->projection[type];
    int split;
    if (index < builder->tree->splitCount) {
      Vec3 extent = builder->bounds.max - builder->bounds.min;
      float fraction =
          (builder->tree->split(index) - builder->bounds.min.coord[type]) /
          extent.coord[type];
      split = static_cast<int>(fraction * 65535.0f);
    } else {
      split = (rect.min.coord[axis] + rect.max.coord[axis]) / 2;
    }
    lower = rect;
    lower.max.coord[axis] = split;
    upper = rect;
    upper.min.coord[axis] = split;
    Umbra_BorderMatcher_matchBorder(builder, left, lower);
    Umbra_BorderMatcher_matchBorder(builder, right, upper);
  }
}
}   // namespace ns_Umbra_BorderMatcher_matchBorder

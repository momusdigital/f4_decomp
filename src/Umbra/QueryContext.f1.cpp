// Functions of Umbra/QueryContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142902da0
namespace ns_Umbra_QueryContext_addQueryDebugAABB {
// Private stand-in (no shared Umbra header): 12-byte vec3, zero-initialized (the listing zeroes the corner array).
struct UmbraVec3 {
  float x, y, z;
  UmbraVec3() : x(0.0f), y(0.0f), z(0.0f) {}
  UmbraVec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
struct UmbraAABB {
  UmbraVec3 mn;
  UmbraVec3 mx;
};
extern void UmbraAABBGetFaceCorners(const UmbraAABB *aabb, int face, UmbraVec3 *corners);

class Vector4;
class DebugRenderer {
public:
  virtual ~DebugRenderer();
  virtual void addLine(const UmbraVec3 &, const UmbraVec3 &, const Vector4 &) = 0;
  virtual void method2();
  virtual void method3();
};
struct QueryState {
  char queryState[0x40];
  DebugRenderer *renderer; // 0x40
};
struct QueryContext {
  QueryState *state;
};

// Loop step and limit are file-scope constants in the image (hoisted into xmm10/xmm11 in the listing).
extern const float real_3dcccccd; // 0.01f step
extern const float real_3f800000; // 1.0f limit

static inline UmbraVec3 operator-(const UmbraVec3 &a, const UmbraVec3 &b) { return UmbraVec3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline UmbraVec3 operator*(const UmbraVec3 &a, float t) { return UmbraVec3(a.x * t, a.y * t, a.z * t); }
static inline UmbraVec3 operator+(const UmbraVec3 &a, const UmbraVec3 &b) { return UmbraVec3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline UmbraVec3 Lerp(const UmbraVec3 &a, const UmbraVec3 &b, float t) { return (b - a) * t + a; }

// No PDB entry: Umbra debug wireframe box. Signature from the listing: rcx=context (state->renderer at +0x40),
// rdx/r8 = min/max vec3, r9 = color passed through to addLine, stack bool = wireframe flag (else renderer slot 3).
void Umbra_QueryContext_addQueryDebugAABB(QueryContext *self, const UmbraVec3 &mn, const UmbraVec3 &mx, const Vector4 &color, bool wireframe) {
  DebugRenderer *renderer = self->state->renderer;
  if (renderer) {
    if (wireframe) {
      UmbraAABB box;
      box.mn = mn;
      box.mx = mx;
      UmbraVec3 c[4];
      // Step and limit are read once before the face loop (xmm10/xmm11 in the listing).
      const float step = real_3dcccccd;
      const float limit = real_3f800000;
      for (int face = 0; face < 6; ++face) {
        UmbraAABBGetFaceCorners(&box, face, c);
        renderer->addLine(c[0], c[1], color);
        renderer->addLine(c[1], c[2], color);
        renderer->addLine(c[2], c[3], color);
        renderer->addLine(c[3], c[0], color);
        // do-while: the listing enters the loop without testing t <= limit first.
        float t = 0.0f;
        do {
          UmbraVec3 from = Lerp(c[0], c[1], t);
          UmbraVec3 to = Lerp(c[0], c[3], t);
          renderer->addLine(from, to, color);
          t += step;
        } while (t <= limit);
        t = 0.0f;
        do {
          UmbraVec3 from = Lerp(c[1], c[2], t);
          UmbraVec3 to = Lerp(c[3], c[2], t);
          renderer->addLine(from, to, color);
          t += step;
        } while (t <= limit);
      }
    } else {
      renderer->method3();
    }
  }
}
}   // namespace ns_Umbra_QueryContext_addQueryDebugAABB

// @f4 0x142903500
namespace ns_Umbra_QueryContext_clusterColor {
namespace Umbra
{
class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Random
{
 public:
    Random()
    {
        Umbra_Random_ctor();
    }

    void Umbra_Random_ctor();
    void reset(unsigned int seed);
    float get();

 private:
    unsigned int m_state[14];
};

class QueryContext
{
 public:
    Vector4 clusterColor(int index);
};

// src: PDB 1.10.155 0x142903500 (Umbra::QueryContext::clusterColor); shape from the CK twin 0x142c4e7d0
Vector4 QueryContext::clusterColor(int index)
{
    Random random;
    random.reset(index * 444 + 555);
    return Vector4(random.get(), random.get(), random.get(), 1.0f);
}
}
}   // namespace ns_Umbra_QueryContext_clusterColor

// @f4 0x142903ac0
namespace ns_Umbra_QueryContext_findMultipleCells {
namespace Umbra {
class KDTree {
public:
  static int getLUTSize(int);
};
} // namespace Umbra

struct QueryPoint {
  float x, y, z;
  QueryPoint() {}
  QueryPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  QueryPoint(const QueryPoint &p) : x(p.x), y(p.y), z(p.z) {}
};
struct Bounds {
  QueryPoint minimum, maximum;
};
struct TreeNode {
  QueryPoint minimum;
  union {
    int index;
    float indexLane;
  };
  QueryPoint maximum;
  union {
    struct {
      unsigned char depth, axis, faceMask, flags;
    };
    float flagLane;
  };
  TreeNode() : index(-1) {}
  TreeNode(const QueryPoint &lo, int i, const QueryPoint &hi)
      : minimum(lo), index(i), maximum(hi) {}
  TreeNode &operator=(const TreeNode &n) {
    minimum.x = n.minimum.x;
    minimum.y = n.minimum.y;
    minimum.z = n.minimum.z;
    indexLane = n.indexLane;
    maximum.x = n.maximum.x;
    maximum.y = n.maximum.y;
    maximum.z = n.maximum.z;
    flagLane = n.flagLane;
    return *this;
  }
};
struct TraversalEntry {
  TreeNode node;
  unsigned state, mask;
  TraversalEntry() : node(QueryPoint(0, 0, 0), -1, QueryPoint(0, 0, 0)) {}
};
struct TileHeader {
  Bounds bounds;
  unsigned packedNodeCount;
  unsigned nodesOffset, tileFlags, splitCount, splitOffset;
};
struct TomeHeader {
  unsigned header[5];
  Bounds bounds;
  unsigned packedNodeCount;
  unsigned nodesOffset, treeInfo[2], splitOffset;
};
struct DataArray {
  const void *base;
  unsigned offset;
  int stride, count;
  DataArray(const void *p, unsigned off, int step, int size)
      : base(p), offset(off), stride(step), count(size) {}
  DataArray() {}
  const unsigned *words() const {
    const unsigned *data = 0;
    if (offset)
      data = reinterpret_cast<const unsigned *>(static_cast<const char *>(base) + offset);
    return data;
  }
};
struct TreeData {
  int count;
  const unsigned *nodes, *lookup;
  DataArray splits;
  TreeData() : count(0), nodes(0) {
    splits.base = 0;
    splits.offset = 0;
    splits.stride = 0;
    splits.count = 0;
  }
  TreeData(int n, const unsigned *words, const DataArray &planes)
      : count(n), nodes(words), lookup(words + unsigned((n * 2 + 31) >> 5)), splits(planes) {}
};
template <class T> const unsigned *getTreeWords(const T *header) {
  const int n = header->packedNodeCount >> 5;
  DataArray request(header, header->nodesOffset, 4,
                    ((n * 2 + 31) >> 5) + (Umbra::KDTree::getLUTSize(n) >> 2));
  return request.words();
}
struct PointSet {
  const QueryPoint *points;
  int count;
  unsigned mask;
};
struct Traverser {
  TreeData tree;
  int top;
  TraversalEntry entries[40];
};
struct PointQuery {
  PointSet points;
  Traverser traversal;
  bool initial;
  void start(const PointSet &set, const TreeData &data, const Bounds &bounds) {
    points = set;
    traversal.tree = data;
    traversal.top = -1;
    if (data.count) {
      TreeNode root;
      root.minimum = bounds.minimum;
      root.maximum = bounds.maximum;
      root.index = 0;
      root.depth = 0;
      root.axis = *data.nodes & 3;
      root.faceMask = 63;
      root.flags = 0;
      traversal.entries[++traversal.top].node = root;
    }
    initial = true;
  }
};
struct TileLocation {
  char cursor[48];
  const TileHeader *tile;
  const void *slot;
  int index, local;
};
struct SceneIndex {
  const TomeHeader *tome;
};
struct QueryCell {
  int tile, cell;
};
struct QueryContext {
  SceneIndex *scene;
  void findMultipleCells(const QueryPoint *, QueryCell *, int);
};
extern bool Umbra_KDTraversal_MultiPointTraverse_next(PointQuery *, TreeNode &, unsigned &);
extern void Umbra_QueryContext_mapTile_MappedTile(QueryContext *, TileLocation *, int);
extern int Umbra_KDTree_rank(const TreeData *, int);
extern int Umbra_ImpTile_getCellIndex(const TileHeader *, int, const QueryPoint *);

void QueryContext::findMultipleCells(const QueryPoint *points, QueryCell *locations, int count) {
  PointQuery outer, inner;
  const unsigned *words = getTreeWords(scene->tome);
  const TomeHeader *tome = scene->tome;
  DataArray splits(tome, tome->splitOffset, 4, static_cast<int>(tome->packedNodeCount >> 5));
  TreeData tree(scene->tome->packedNodeCount >> 5, words, splits);
  // A full batch uses every bit of the point mask.
  PointSet set = {points, count, ((1u << count) & ~((31 - count) >> 31)) - 1};
  Bounds bounds = tome->bounds;
  outer.start(set, tree, bounds);
  TreeNode slot;
  unsigned slotMask;
  while (Umbra_KDTraversal_MultiPointTraverse_next(&outer, slot, slotMask)) {
    TileLocation found;
    found.tile = 0;
    Umbra_QueryContext_mapTile_MappedTile(this, &found, slot.index);
    const TileHeader *tile = found.tile;
    DataArray tileSplits(tile, tile->splitOffset, 4, static_cast<int>(tile->splitCount));
    const unsigned *tileWords = getTreeWords(tile);
    TreeData tileTree(tile->packedNodeCount >> 5, tileWords, tileSplits);
    PointSet innerSet = {points, count, slotMask};
    Bounds tileBounds = tile->bounds;
    inner.start(innerSet, tileTree, tileBounds);
    TreeNode leaf;
    unsigned hits;
    while (Umbra_KDTraversal_MultiPointTraverse_next(&inner, leaf, hits)) {
      int point = 0;
      int leafIndex = leaf.index;
      leafIndex -= Umbra_KDTree_rank(&tileTree, leafIndex);
      unsigned remaining = hits;
      if (remaining) {
        while (remaining && point < 32) {
          unsigned long skip;
          _BitScanForward(&skip, remaining);
          point += skip;
          locations[point].tile = slot.index;
          locations[point].cell = Umbra_ImpTile_getCellIndex(tile, leafIndex, &points[point]);
          // The point limit also ends the scan when the final hit occupies bit 31.
          remaining >>= skip + 1;
          ++point;
        }
        hits = remaining;
      }
    }
  }
}
}   // namespace ns_Umbra_QueryContext_findMultipleCells

// @f4 0x142905950
extern "C" void CellVisualizer_ctor(void* buffer, void* source, void* arg, uint32_t value);
extern "C" void CellVisualizer_execute(void* buffer) throw();

struct Color
{
    float r;
    float g;
    float b;
    float a;
};

struct Arg
{
    uint8_t pad00[0x0c];
    float field0c;
};

struct SubObject
{
    uint8_t pad00[0x40];
    void* renderer;
};

struct SourceObject
{
    SubObject* sub;
};

struct RenderVtable
{
    uint8_t pad00[0x18];
    void (*render)(void* renderer, Arg* arg, float* field, Color* color);
};

struct InitCallFunctor
{
    SourceObject* source;
    Arg* arg;
    uint32_t value;
    InitCallFunctor(SourceObject* s, Arg* a, uint32_t v) : source(s), arg(a), value(v) {}
    void operator()(void* buffer) const { CellVisualizer_ctor(buffer, source, arg, value); }
};

void Umbra_QueryContext_visualizeCell(SourceObject* self, Arg* arg, uint32_t value)
{
    uint8_t buffer[0x698];
    Color color;

    InitCallFunctor initCall(self, arg, value);
    initCall(buffer);
    CellVisualizer_execute(buffer);

    SubObject* sub = self->sub;

    color.r = 1.0f;
    color.b = 0.0f;
    color.g = 1.0f;
    color.a = 1.0f;

    void* renderer = sub->renderer;
    float* __restrict field = &arg->field0c;

    if (nullptr != renderer) {
        RenderVtable* vtable = *(RenderVtable**)renderer;
        vtable->render(renderer, arg, field, &color);
    }
}

// @f4 0x142905a00
namespace ns_Umbra_QueryContext_visualizeFrustum {
namespace Umbra {
class Vector3 {
public:
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
};
class Vector4 {
public:
    float x, y, z, w;
};
class Transformer {
public:
    char transformState[0x560];
    bool hasFarPlane;
    Vector3 getFrustumCorner(int) const;
};
class DebugRenderer {
public:
    virtual ~DebugRenderer();
    virtual void addLine(const Vector3 &, const Vector3 &, const Vector4 &)=0;
};
class QueryContext {
    struct State {
        char queryState[0x40];
        DebugRenderer *renderer;
    } *state;
    void addLine(const Vector3 &a, const Vector3 &b, const Vector4 &color) {
        if (state->renderer)
            state->renderer->addLine(a,b,color);
    }
public:
    void visualizeFrustum(const Transformer &, Vector4);
};
// src: PC_PDB_2019 0x142905a00
void QueryContext::visualizeFrustum(const Transformer &transform, Vector4 color) {
    Vector3 corners[8];
    for (int i=0; i<4; ++i) {
        corners[i] = transform.getFrustumCorner(i);
    }
    addLine(corners[0],corners[1],color);
    addLine(corners[1],corners[3],color);
    addLine(corners[3],corners[2],color);
    addLine(corners[2],corners[0],color);
    if (transform.hasFarPlane) {
        for (int i=4; i<8; ++i) {
            corners[i] = transform.getFrustumCorner(i);
        }
        addLine(corners[4],corners[5],color);
        addLine(corners[5],corners[7],color);
        addLine(corners[7],corners[6],color);
        addLine(corners[6],corners[4],color);
        addLine(corners[0],corners[4],color);
        addLine(corners[1],corners[5],color);
        addLine(corners[2],corners[6],color);
        addLine(corners[3],corners[7],color);
    }
}
}
}   // namespace ns_Umbra_QueryContext_visualizeFrustum

// @f4 0x142905c60
namespace ns_Umbra_QueryContext_visualizeTiles {
namespace Umbra {
struct KDTree {
    static int getLUTSize(int);
};
} // namespace Umbra

struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float coord[3];
    };
    Vec3() {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
struct Bounds {
    Vec3 low, high;
};

struct DataArray {
    const char *base;
    unsigned offset;
    int stride;
    int count;
    DataArray(const void *ptr, unsigned off, int bytes, int size)
        : base(static_cast<const char *>(ptr)), offset(off), stride(bytes), count(size) {}
    const char *data() const {
        if (!offset)
            return 0;
        return base + offset;
    }
};

struct TreeIndex {
    TreeIndex() : nodeCount(0), nodes(0) {}
    TreeIndex(unsigned n, const unsigned *data)
        : nodeCount(n), nodes(data), ranks(data + unsigned((int(n) * 2 + 31) >> 5)) {}
    unsigned nodeCount;
    const unsigned *nodes;
    const unsigned *ranks;
};
struct SpatialTree : TreeIndex {
    DataArray splits;
    SpatialTree() : TreeIndex(), splits(0, 0, 0, 0) {}
    SpatialTree(unsigned n, const unsigned *data, const DataArray &planes)
        : TreeIndex(n, data), splits(planes) {}
};

struct NodeInfo {
    unsigned char level;
    unsigned char axis;
    unsigned char faceMask, flags;
};

// The fourth component of each corner carries the node index or packed split information.
struct NodeBounds {
    Vec3 low;
    union {
        int node;
        float nodeBits;
    };
    Vec3 high;
    union {
        NodeInfo info;
        float infoBits;
    };
    NodeBounds &operator=(const NodeBounds &src) {
        low.x = src.low.x;
        low.y = src.low.y;
        low.z = src.low.z;
        nodeBits = src.nodeBits;
        high.x = src.high.x;
        high.y = src.high.y;
        high.z = src.high.z;
        infoBits = src.infoBits;
        return *this;
    }
    NodeBounds() : low(0, 0, 0), node(-1), high(0, 0, 0) {}
};

struct EmptyPayload {};
struct StackEntry : NodeBounds {
    int branch;
    EmptyPayload payload;
};

struct TreeDesc {
    char pad0[0x14];
    Bounds bounds;
    unsigned nodesAndFlags;
    unsigned nodesOffset;
    char pad34[8];
    unsigned planeOffset;
};

struct Traverser {
    SpatialTree tree;
    int top;
    StackEntry stack[40];
};

struct DebugRenderer {
    virtual ~DebugRenderer();
    virtual void addLine();
    virtual void addPoint();
    virtual void drawBox(const Vec3 *low, const Vec3 *high, const Vec4 *color) = 0;
};

struct State {
    const TreeDesc *desc;
    char pad[0x38];
    DebugRenderer *renderer;
};

struct QueryContext {
    State *state;
};

struct TreeIterator {
    // The traversal passed to the child push starts eight bytes into the iterator.
    char pad00[8];
    Traverser traversal;
    bool first;
    bool next(NodeBounds &box);
};

extern void Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(Traverser &self, int branches, float split, unsigned char reverse,
                          EmptyPayload left, EmptyPayload right);

static inline float midpoint(const NodeBounds &bounds, unsigned axis) {
    return (bounds.high.coord[axis] + bounds.low.coord[axis]) * 0.5f;
}
__forceinline bool TreeIterator::next(NodeBounds &box) {
    Traverser &t = traversal;
    while (t.top != -1) {
        first = false;
        const StackEntry *entries = t.stack;
        const NodeBounds &leaf = entries[t.top];
        if (entries[t.top].info.axis != 3) {
            const NodeBounds &bounds = t.stack[t.top];
            float split;
            if (bounds.node < t.tree.splits.count) {
                split =
                    reinterpret_cast<const float *>(t.tree.splits.base + t.tree.splits.offset)[bounds.node];
            } else {
                split = midpoint(bounds, bounds.info.axis);
            }
            Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(t, 3, split, 1, t.stack[t.top].payload, t.stack[t.top].payload);
        } else {
            box = leaf;
            t.top--;
            return true;
        }
    }
    return false;
}

void Umbra_QueryContext_visualizeTiles(QueryContext *ctx) {
    const TreeDesc *source = ctx->state->desc;
    unsigned count = source->nodesAndFlags >> 5;
    DataArray req(source, source->nodesOffset, 4,
                  ((count * 2 + 31) >> 5) + (Umbra::KDTree::getLUTSize(count) >> 2));
    const unsigned *words = reinterpret_cast<const unsigned *>(req.data());
    const TreeDesc *desc = ctx->state->desc;
    DataArray planes(desc, desc->planeOffset, 4, desc->nodesAndFlags >> 5);
    SpatialTree spatial(ctx->state->desc->nodesAndFlags >> 5, words, planes);
    TreeIterator iterator;
    Traverser &t = iterator.traversal;

    Bounds world = ctx->state->desc->bounds;
    t.top = -1;
    t.tree = spatial;
    if (t.tree.nodeCount) {
        NodeBounds &entry = t.stack[0];
        NodeBounds root;
        root.low = world.low;
        root.high = world.high;
        root.node = 0;
        root.info.level = 0;
        root.info.axis = t.tree.nodes[0] & 3;
        root.info.faceMask = 0x3f;
        root.info.flags = 0;
        entry = root;
        ++t.top;
    }
    iterator.first = true;
    NodeBounds box;
    while (iterator.next(box)) {
        Vec4 color(1.0f, 1.0f, 0.0f, 1.0f);
        DebugRenderer *r = ctx->state->renderer;
        if (r)
            r->drawBox(&box.low, &box.high, &color);
    }
}
}   // namespace ns_Umbra_QueryContext_visualizeTiles

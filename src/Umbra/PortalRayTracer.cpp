// Functions of Umbra/PortalRayTracer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <emmintrin.h>
#include <string.h>
#include <intrin.h>
#include <float.h>

// @f4 0x142906250
namespace ns_Umbra_PortalRayTracer_ctor {
namespace Umbra {
class Vector3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float elements[3];
  };
  float &operator[](int i) { return elements[i]; }
  Vector3() : x(0), y(0), z(0) {}
  Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
  Vector3(const Vector3 &p) : x(p.x), y(p.y), z(p.z) {}
  Vector3 operator-(const Vector3 &p) const {
    return Vector3(x - p.x, y - p.y, z - p.z);
  }
  Vector3 operator*(float k) const { return Vector3(x * k, y * k, z * k); }
};
struct Bounds {
  Vector3 minimum, maximum;
  __forceinline Vector3 corner(int i) const {
    return Vector3(i & 1 ? maximum.x : minimum.x, i & 2 ? maximum.y : minimum.y,
                   i & 4 ? maximum.z : minimum.z);
  }
};
class StackAlloc {
public:
  char storage[40];
};
struct DataPtr {
  unsigned offset;
  const void *getAddr(const void *base) const {
    if (!offset)
      return 0;
    return static_cast<const char *>(base) + offset;
  }
};
class DataArray {
public:
  const void *base;
  DataPtr ptr;
  int stride, count;
  DataArray(const void *b, DataPtr o, int s, int n)
      : base(b), ptr(o), stride(s), count(n) {}
  const void *pointer() const { return ptr.getAddr(base); }
};

class Block {
public:
  char header[0x14];
  Bounds bounds;
  char metadata[0x14];
  int objectCount;
  DataPtr boundsOffset, distancesOffset;
  char arrays[0x3c];
  unsigned cellStarts;
  int portalCount, tileCount;
  DataArray objectBounds() const {
    return DataArray(this, boundsOffset, 24, objectCount);
  }
  DataArray objectDistances() const {
    return DataArray(this, distancesOffset, 32, objectCount);
  }
  int cellCount() const {
    if (!cellStarts)
      return 0;
    const int *starts = reinterpret_cast<const int *>(
        reinterpret_cast<const char *>(this) + cellStarts);
    return starts[tileCount];
  }
};
class QueryState {
public:
  Block *root;
};
struct TagManager {
  int first, next;
};
struct Tag {
  TagManager *manager;
  int id;
  Tag(TagManager *mgr) : manager(mgr) {
    int v = mgr->next;
    mgr->next = v + 1;
    id = v;
  }
  ~Tag() {
    if (manager)
      manager->next = id;
  }
};
class QueryContext {
public:
  QueryState *state;
  StackAlloc allocator;
  int flags, error;
  char queryState[24];
  TagManager tags;
};
class ArrayMapper;
extern void Umbra_ArrayMapper_init(ArrayMapper *, size_t, size_t);
class ArrayMapper {
public:
  StackAlloc *allocator;
  const void *data, *cache;
  Tag tag;
  char readerState[12];
  int count;
  __forceinline ArrayMapper(QueryContext *ctx, const DataArray &array,
                            size_t pageSize)
      : allocator(&ctx->allocator), tag(&ctx->tags) {
    Umbra_ArrayMapper_init(this, array.stride, pageSize);
    const int elementCount = array.count;
    const void *start = array.pointer();
    count = elementCount;
    data = start;
  }
};
extern void *Umbra_QueryContext_allocWorkMem(QueryContext *, size_t, bool);

struct Clip {
  float z, w;
  __forceinline Clip(float z, float w) : z(z), w(w) {}
};
class Matrix4x4;
extern void Umbra_Matrix4x4_ident(Matrix4x4 *);
extern Matrix4x4 &Umbra_Matrix4x4_invert(Matrix4x4 *, const Matrix4x4 &);
class Matrix4x4 {
public:
  float m[16];
  __forceinline Matrix4x4 &invert() { return Umbra_Matrix4x4_invert(this, *this); }
  Matrix4x4() { Umbra_Matrix4x4_ident(this); }
  __forceinline Matrix4x4 &operator=(const Matrix4x4 &other) {
    for (int i = 0; i < 16; ++i)
      m[i] = other.m[i];
    return *this;
  }
  __forceinline float dot(int i, const Vector3 &p) const {
    return m[4 * i + 0] * p.x + m[4 * i + 1] * p.y + m[4 * i + 2] * p.z +
           m[4 * i + 3];
  }
  __forceinline Vector3 project(const Vector3 &p) const {
    float w = dot(3, p);
    Vector3 v(dot(0, p), dot(1, p), dot(2, p));
    v.x /= w;
    v.y /= w;
    v.z /= w;
    return v;
  }
};
class Transformer {
public:
  Matrix4x4 worldToClip;
  char frustum[0x520];
  bool hasFarPlane;
};
class ImpObjectDistanceParams {
public:
  Vector3 reference;
  float distanceScale;
  bool useReference;
  float minContribution;
};
struct CacheEntry {
  int key;
  int index;
  const void *data;
};
struct RaySteps {
  Vector3 right, left;
};
struct RayData {

  Vector3 extent;
  float limit;
  RayData() : limit(0) {}
};
static __forceinline const float &larger(const float &a, const float &b) {
  return a >= b ? a : b;
}

class PortalRayTracer {
public:
  QueryContext *context;
  Vector3 position;
  Transformer *transformer;
  Matrix4x4 clipToWorld;
  unsigned *visited;
  __declspec(align(16)) RaySteps steps;
  struct __declspec(align(16)) Plane {
    float x, y, z, w;
    Plane() : x(0), y(0), z(0), w(0) {}
  } nearPlane, farPlane, leftPlane, rightPlane;
  RayData ray;
  RaySteps slope;
  __declspec(align(16)) float farDepth;
  __m128 distanceScaleSq;
  struct VisibilityCache {
    float minContribution;
    CacheEntry cache[256];
    __forceinline VisibilityCache() {
      int remaining = 255;
      CacheEntry *entry = cache;
      while (remaining >= 0) {
        entry++->key = -1;
        --remaining;
      }
    }
  } visibility;
  ArrayMapper objectBounds, objectDistances;
  PortalRayTracer(QueryContext *, const Vector3 &,
                  const ImpObjectDistanceParams *, Transformer *);
};
// src: PDB 1.10.155 0x142906250
PortalRayTracer::PortalRayTracer(QueryContext *ctx, const Vector3 &camera,
                                 const ImpObjectDistanceParams *params,
                                 Transformer *transform)
    : context(ctx), position(camera), transformer(transform), steps(),
      nearPlane(), farPlane(), leftPlane(), rightPlane(), ray(), slope(),
      objectBounds(ctx, ctx->state->root->objectBounds(), 512),
      objectDistances(ctx, ctx->state->root->objectDistances(), 512) {
  int cells = ctx->state->root->cellCount();
  visited = static_cast<unsigned *>(
      Umbra_QueryContext_allocWorkMem(context, sizeof(unsigned) * ((cells + 31) >> 5), false));
  float scale =
      (!params || params->distanceScale <= 0.f) ? 1.f : params->distanceScale;
  distanceScaleSq = _mm_set1_ps(scale * scale);
  visibility.minContribution = !params ? 0.f : params->minContribution;
  farDepth = 1.f;
  if (transformer) {
    clipToWorld = transformer->worldToClip;
    clipToWorld.invert();
    if (!transformer->hasFarPlane) {
      const Bounds bounds = ctx->state->root->bounds;
      farDepth = 0.f;
      for (int i = 0; i < 8; ++i) {
        Vector3 p = bounds.corner(i);
        Clip clip(transformer->worldToClip.dot(2, p),
                  transformer->worldToClip.dot(3, p));
        if (clip.z >= 0.f)
          farDepth = larger(farDepth, clip.z / clip.w);
      }
      if (farDepth == 0.f)
        farDepth = 0.99f;
    }
    Vector3 center = clipToWorld.project(Vector3(0.f, 0.f, farDepth));
    Vector3 right = clipToWorld.project(Vector3(1.f, 1.f, farDepth));
    Vector3 left = clipToWorld.project(Vector3(-1.f, 1.f, farDepth));
    const Vector3 rightDelta = right - center;
    const Vector3 leftDelta = left - center;
    steps.right = rightDelta * (1.f / 64.f);
    steps.left = leftDelta * (1.f / 64.f);
    for (int i = 0; i < 3; ++i)
      ray.extent[i] = larger(fabsf(steps.right[i]), fabsf(steps.left[i]));
  }
}
} // namespace Umbra
}   // namespace ns_Umbra_PortalRayTracer_ctor

// @f4 0x142906b90
namespace ns_Umbra_PortalRayTracer_dtor {
namespace Umbra
{
class StackAlloc
{
public:
    void deallocate(void* memory);

private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
public:
    ~ArrayMapper();

private:
    unsigned char m_data[0x38];
};

class QueryContext
{
public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

private:
    void* m_state;
    StackAlloc m_allocator;
};

class PortalRayTracer
{
public:
    ~PortalRayTracer();

private:
    QueryContext* m_query;
    unsigned char m_pad8[0x58];
    void* m_buffer;
    unsigned char m_pad68[0x1128 - 0x68];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
};

// src: PDB 1.10.155 0x142906b90 (Umbra::PortalRayTracer::~PortalRayTracer)
PortalRayTracer::~PortalRayTracer()
{
    m_query->getAllocator()->deallocate(m_buffer);
}
}
}   // namespace ns_Umbra_PortalRayTracer_dtor

// @f4 0x142907110
#pragma push_macro("UMBRA_ALIGNED")
#pragma push_macro("UMBRA_ASSERT")
#pragma push_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma push_macro("UMBRA_BITVECTOR_DWORDS")
#pragma push_macro("UMBRA_BITVECTOR_SIZE")
#pragma push_macro("UMBRA_COMPUTATION_STRING_LENGTH")
#pragma push_macro("UMBRA_FORCE_INLINE")
#pragma push_macro("UMBRA_INLINE")
#pragma push_macro("UMBRA_MAX_USER_CLIP_PLANES")
#pragma push_macro("UMBRA_PORTAL_RASTER_SIZE")
#pragma push_macro("UMBRA_PORTAL_REFERENCE_RASTER_SIZE")
namespace ns_Umbra_PortalRayTracer_execute {
namespace Umbra
{

typedef uint8_t   UINT8;
typedef uint16_t  UINT16;
typedef uint32_t  UINT32;
typedef int32_t   INT32;
typedef uintptr_t UINTPTR;

#define UMBRA_FORCE_INLINE __forceinline
#define UMBRA_INLINE __inline
#define UMBRA_ASSERT(x) ((void)0)
#define UMBRA_ALIGNED(X) __declspec(align(X))
#define UMBRA_ATTRIBUTE_ALIGNED16(T) UMBRA_ALIGNED(16) T

#define UMBRA_BITVECTOR_DWORDS(N) (((N) + 31) >> 5)
#define UMBRA_BITVECTOR_SIZE(N) (UMBRA_BITVECTOR_DWORDS(N) * sizeof(UINT32))

#define UMBRA_PORTAL_RASTER_SIZE 64
#define UMBRA_PORTAL_REFERENCE_RASTER_SIZE 64
#define UMBRA_MAX_USER_CLIP_PLANES 16
#define UMBRA_COMPUTATION_STRING_LENGTH 128

template <class T> static inline const T& min2(const T& a, const T& b) { return a <= b ? a : b; }
template <class T> static inline const T& max2(const T& a, const T& b) { return a >= b ? a : b; }

typedef __m128  SIMDRegister;
typedef __m128i SIMDRegister32;

class Vector3
{
public:
    enum Empty { NO_INIT };
    float x, y, z;

    UMBRA_FORCE_INLINE explicit Vector3(Empty) {}
    UMBRA_FORCE_INLINE Vector3(void) : x(0.0f), y(0.0f), z(0.0f) {}
    UMBRA_FORCE_INLINE Vector3(const Vector3& s) { x = s.x; y = s.y; z = s.z; }
    UMBRA_FORCE_INLINE Vector3(float cx, float cy, float cz) : x(cx), y(cy), z(cz) {}
    UMBRA_FORCE_INLINE const float& operator[](int i) const { return (&x)[i]; }
    UMBRA_FORCE_INLINE float& operator[](int i) { return (&x)[i]; }
};

UMBRA_FORCE_INLINE Vector3 operator+(const Vector3& v1, const Vector3& v2)
{
    return Vector3(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
}

UMBRA_FORCE_INLINE Vector3 operator-(const Vector3& v1, const Vector3& v2)
{
    return Vector3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

UMBRA_FORCE_INLINE Vector3 operator*(const Vector3& v, const float s)
{
    return Vector3(v.x * s, v.y * s, v.z * s);
}

UMBRA_FORCE_INLINE Vector3 operator*(const float s, const Vector3& v)
{
    return Vector3(v.x * s, v.y * s, v.z * s);
}

UMBRA_FORCE_INLINE float dot(const Vector3& v1, const Vector3& v2)
{
    return (v1.x * v2.x + v1.y * v2.y + v1.z * v2.z);
}

class Vector4
{
public:
    float x, y, z, w;

    enum Empty { NO_INIT };

    UMBRA_FORCE_INLINE explicit Vector4(Empty) {}
    UMBRA_FORCE_INLINE Vector4(void) : x(0), y(0), z(0), w(0) {}
    UMBRA_FORCE_INLINE Vector4(float cx, float cy, float cz, float cw) : x(cx), y(cy), z(cz), w(cw) {}
    UMBRA_FORCE_INLINE Vector4(const Vector3& s, float cw) : x(s.x), y(s.y), z(s.z), w(cw) {}
    UMBRA_FORCE_INLINE Vector4(const Vector4& s) : x(s.x), y(s.y), z(s.z), w(s.w) {}
    UMBRA_FORCE_INLINE Vector4& set(float cx, float cy, float cz, float cw)
    {
        x = cx, y = cy, z = cz, w = cw;
        return *this;
    }
};

class Vector4i
{
public:
    int32_t i, j, k, l;
    UMBRA_FORCE_INLINE Vector4i(void) : i(0), j(0), k(0), l(0) {}
};

class Matrix4x4
{
private:
    float m[4][4];
public:
    UMBRA_FORCE_INLINE Vector4 transform(const Vector4& s) const
    {
        return Vector4(
            s.x * m[0][0] + s.y * m[0][1] + s.z * m[0][2] + s.w * m[0][3],
            s.x * m[1][0] + s.y * m[1][1] + s.z * m[1][2] + s.w * m[1][3],
            s.x * m[2][0] + s.y * m[2][1] + s.z * m[2][2] + s.w * m[2][3],
            s.x * m[3][0] + s.y * m[3][1] + s.z * m[3][2] + s.w * m[3][3]);
    }
};

class DataPtr
{
public:
    DataPtr(void) : m_offset(0) {}
    DataPtr(UINT32 ofs) : m_offset(ofs) {}
    bool operator!(void) const { return m_offset == 0; }
    const void* getAddrNoCheck(const void* base) const { return (const UINT8*)base + m_offset; }
private:
    UINT32 m_offset;
};

class DataArray
{
public:
    DataArray(void) : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}

    bool operator!(void) const { return !m_ofs; }

    template <class T>
    void getElem(T& elem, int idx) const
    {
        const void* addr = m_ofs.getAddrNoCheck(m_base);
        elem = *((const T*)addr + idx);
    }

    const void* m_base;
    DataPtr     m_ofs;
    int         m_elemSize;
    int         m_count;
};

struct SerializedTreeData
{
    UINT32  m_nodeCount_mapWidth;
    DataPtr m_treeData;
    DataPtr m_map;
    UINT32  m_numSplitValues;
    DataPtr m_splitValues;
};

class Query
{
public:
    enum ErrorCode
    {
        ERROR_OK                    = 0,
        ERROR_OUTSIDE_SCENE         = 2,
        ERROR_INVALID_ARGUMENT      = 3,
        ERROR_UNSUPPORTED_OPERATION = 7
    };

    enum DebugFlags
    {
        DEBUGFLAG_VISIBILITY_LINES  = (1 << 6)
    };

    enum SpuUsage
    {
        SPU_USAGE_NONE = 0
    };
};

class Cell
{
public:
    bool valid(void) const { return (slotIdx != -1) && (index != -1); }
    int slotIdx;
    int index;
};

class ImpTile
{
public:
    DataArray getCellNodes(void) const;
    float getPortalExpand(void) const;
};

class MappedTile
{
public:
    MappedTile(void) : m_tile(0), m_extTile(0) {}
    const ImpTile* getTile(void) const { return m_tile; }
private:
    void* m_mappedTome[5];
    const ImpTile* m_tile;
    const void* m_extTile;
    int m_localSlot;
};

class ImpTome
{
public:
    void* getBase(void) const { return (void*)this; }
    DataArray getCellStarts(void) const { return DataArray(getBase(), m_cellStarts, sizeof(int), m_numTiles + 1); }
    int getCellStart(int slot) const { int i; getCellStarts().getElem(i, slot); return i; }
    int getNumCells(void) const
    {
        if (!getCellStarts())
            return 0;
        int i;
        getCellStarts().getElem(i, m_numTiles);
        return i;
    }

private:
    UINT32              m_versionMagic;
    UINT32              m_crc32;
    UINT32              m_size;
    float               m_lodBaseDistance;
    UINT32              m_flags;

    Vector3             m_treeMin;
    Vector3             m_treeMax;
    SerializedTreeData  m_tileTree;

    int                 m_numObjects;
    DataPtr             m_objBounds;
    DataPtr             m_objDistances;
    DataPtr             m_userIDStarts;
    DataPtr             m_userIDs;

    UINT32              m_listWidths;
    DataPtr             m_objectLists;
    int                 m_objectListSize;
    DataPtr             m_clusterLists;
    int                 m_clusterListSize;

    int                 m_numGates;
    DataPtr             m_gateIndexMap;
    DataPtr             m_gateVertices;
    int                 m_numGateVertices;
    DataPtr             m_gateIndices;

    int                 m_numClusters;
    DataPtr             m_clusters;
    DataPtr             m_clusterPortals;
    DataPtr             m_cellStarts;

    int                 m_numLeafTiles;
    int                 m_numTiles;
    int                 m_bitsPerSlotPath;
    DataPtr             m_slotPaths;
    DataPtr             m_tileLodLevels;
    DataPtr             m_tiles;
    DataPtr             m_tileMatchingData;
    DataPtr             m_matchingTrees;
    int                 m_numMatchingTrees;

    int                 m_numTomes;
    DataPtr             m_tomeClusterStarts;
    DataPtr             m_tomeClusterPortalStarts;

    char                m_computationString[UMBRA_COMPUTATION_STRING_LENGTH];

    DataPtr             m_objectDepthmaps;
    DataPtr             m_depthmapFaces;
    DataPtr             m_depthmapPalettes;
    int                 m_numFaces;

    int                 m_pad[1];
};

class DebugRenderer;
class ImpTomeCollection;
class ArrayMapper
{
public:
    void* m_opaque[8];
};

class StackAlloc
{
private:
    StackAlloc* m_parent;
    UINT8*      m_start;
    UINT8*      m_end;
    UINT8*      m_cur;
    size_t      m_min;
};

class TagManager
{
private:
    UINT32 m_head;
    UINT32 m_val;
};

class Tag
{
private:
    TagManager* m_mgr;
    UINT32      m_value;
};

class TomeContext;

class MappedTome
{
private:
    int                m_idx;
    const TomeContext* m_ctx;
    const ImpTome*     m_tome;
    const void*        m_base;
    int                m_clusterStart;
    int                m_clusterPortalStart;
    int                m_numClusterPortals;
};

class QueryState
{
public:
    const ImpTome* getRootTome(void) const { return m_tome; }
    DebugRenderer* getDebugRenderer(void) const { return m_debug; }

private:
    const ImpTome*           m_tome;
    const ImpTomeCollection* m_collection;
    ArrayMapper*             m_tiles;
    const UINT32*            m_portalStates;
    const float*             m_gateCosts;
    bool                     m_gateCostAdd;
    ArrayMapper*             m_tilePaths;
    int                      m_bitsPerTilePath;
    DebugRenderer*           m_debug;
    StackAlloc               m_queryStack;
    StackAlloc               m_workStack;
    StackAlloc*              m_curStack;
    TagManager               m_tags;
    Query::SpuUsage          m_spuUsage;
    MappedTome               m_mappedTome;
};

class QueryContext
{
public:
    Cell findCell(const Vector3& coord);
    void mapTile(MappedTile& accessor, int idx);
    void unmapTile(MappedTile& accessor);
    void clearDepth(void* buf);
    bool debugEnabled(UINT32 flag) const { return m_state->getDebugRenderer() && (m_debugFlags & flag); }
    const ImpTome* getTome(void) const { return m_state->getRootTome(); }
    void addQueryDebugLine(const Vector3& start, const Vector3& end, const Vector4& color);

private:
    struct TileCache;

    QueryState* m_state;
    StackAlloc  m_stack;
    UINT32      m_numMappedTiles;
    UINT32      m_error;
    UINT32      m_debugFlags;
    Tag         m_tagHead;
    TagManager  m_tags;
    UINT32      m_fpState;
    TileCache*  m_tileCache;
    int*        m_intStats;
};

enum
{
    NumFrustumPlanes   = 6,
    MaxTotalClipPlanes = NumFrustumPlanes + UMBRA_MAX_USER_CLIP_PLANES
};

class UMBRA_ATTRIBUTE_ALIGNED16(Transformer)
{
public:
    const Matrix4x4& getWorldToClip(void) const { return m_worldToClip; }
    bool             isOrtho(void) const { return m_isOrtho; }

private:
    Matrix4x4    UMBRA_ATTRIBUTE_ALIGNED16(m_worldToClip);
    Matrix4x4    UMBRA_ATTRIBUTE_ALIGNED16(m_worldToClipTranspose);
    Vector4      m_frustumPlanes[MaxTotalClipPlanes];
    SIMDRegister m_clipPlanesSIMD[MaxTotalClipPlanes];
    SIMDRegister m_clipPlaneClass[MaxTotalClipPlanes];
    Vector3      m_cameraPos;
    INT32        m_planeCount;
    UINT32       m_depthRange;
    bool         m_flipPortalWinding;
    SIMDRegister m_predictionSIMD;
    bool         m_hasPrediction;
    int          m_planeIndices[MaxTotalClipPlanes];
    SIMDRegister m_frustumBoundsMinSIMD;
    SIMDRegister m_frustumBoundsMaxSIMD;
    SIMDRegister m_zeroPlane;
    bool         m_hasFarPlane;
    bool         m_isOrtho;
    Vector4i     UMBRA_ATTRIBUTE_ALIGNED16(m_scissor);
    int          m_threadId;
    int          m_numThreads;
    int          m_xSplits;
};

class UMBRA_ATTRIBUTE_ALIGNED16(ImpOcclusionBuffer)
{
public:
    enum
    {
        BlockSizeLog2     = 2,
        BlockSize         = (1 << BlockSizeLog2),
        PixelsPerBlock    = (BlockSize * BlockSize),
        BlockBufferStride = (UMBRA_PORTAL_RASTER_SIZE / BlockSize) * (BlockSize * BlockSize)
    };

    static UMBRA_FORCE_INLINE float getMaxDepth()
    {
        return 1.f;
    }

    UMBRA_INLINE void writeDepth(float depth, int x, int y)
    {
        int ofs = getPixelOffset(x, y);
        reinterpret_cast<float*>(m_depthBuffer)[ofs] = depth;
    }

    static UMBRA_INLINE int getPixelOffset(int x, int y)
    {
        int ofs = (y >> BlockSizeLog2) * BlockBufferStride + (x >> BlockSizeLog2) * PixelsPerBlock;
        ofs += (y & 3) * BlockSize + (x & 3);
        return ofs;
    }

private:
    Transformer m_transformer;
    void*       m_depthBuffer;
    bool        m_isValid;
};

template <typename ELEM>
class UserList
{
private:
    ELEM* m_buf;
    int   m_capacity;
    int   m_size;
};

class VisibilityResult
{
public:
    QueryContext*       m_ctx;
    UserList<int>*      m_objects;
    UserList<int>*      m_clusters;
    UINT32*             m_processedObjectVector;
    UINT32*             m_visibleObjectVector;
    UINT32*             m_clusterVector;
    ImpOcclusionBuffer* m_occlusionBuffer;
    const void*         m_inputDepthBuffer;
    UserList<float>     m_objectDistances;
    UserList<float>     m_objectContributions;

private:
    UINTPTR             m_remoteOcclusionBuffer;
};

struct PortalNode
{
    PortalNode(int slot, int local, int global) : slot(slot), local(local), global(global) {}
    PortalNode(void) : slot(-1) {}

    int slot;
    int local;
    int global;
};

class PortalRayTracer
{
public:
    Query::ErrorCode execute(VisibilityResult& result);

private:
    enum
    {
        PRT_STACK_SIZE = 256
    };

    struct StackItem
    {
        float      t;
        PortalNode node;
    };

    Query::ErrorCode init(PortalNode& start);
    void             initTraverse(const PortalNode& start);
    void             trace(void);

    QueryContext*     m_query;
    Vector3           m_start;
    Transformer*      m_transformer;
    Matrix4x4         m_clipToWorld;
    UINT32*           m_visitedCells;
    VisibilityResult* m_result;
    Vector3           m_scaleVector0;
    Vector3           m_scaleVector1;
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(start4);
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(dir4);
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(oneDivDir4);
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(oneDivDotDirDir4);
    Vector4           UMBRA_ATTRIBUTE_ALIGNED16(scaleVector);
    Vector3           dir;
    Vector3           oneDivDir;
    float             oneDivDotDirDir;
    float             maxT;
    float             m_farClipZ;
    float             m_portalExpand;
    SIMDRegister      m_distanceScaleSqr;
    float             m_minContribution;
    StackItem         m_stack[PRT_STACK_SIZE];
    int               m_stackSize;
    ArrayMapper       m_objBounds;
    ArrayMapper       m_objDist;
};

inline Query::ErrorCode PortalRayTracer::init(PortalNode& startNode)
{
    Cell startCell = m_query->findCell(m_start);
    if (!startCell.valid())
        return Query::ERROR_OUTSIDE_SCENE;

    MappedTile mappedTile;
    m_query->mapTile(mappedTile, startCell.slotIdx);
    const ImpTile* tile = mappedTile.getTile();
    if (!tile->getCellNodes())
    {
        m_query->unmapTile(mappedTile);
        return Query::ERROR_INVALID_ARGUMENT;
    }

    m_portalExpand = tile->getPortalExpand();
    startNode.slot = startCell.slotIdx;
    startNode.local = startCell.index;
    startNode.global = startCell.index + m_query->getTome()->getCellStart(startNode.slot);
    m_query->unmapTile(mappedTile);

    if (m_result->m_occlusionBuffer)
        m_query->clearDepth(m_result->m_occlusionBuffer);

    return Query::ERROR_OK;
}

inline void PortalRayTracer::initTraverse(const PortalNode& start)
{
    m_stackSize = 1;
    m_stack[0].node = start;
    m_stack[0].t = 0.f;
    memset(m_visitedCells, 0, UMBRA_BITVECTOR_SIZE(m_query->getTome()->getNumCells()));
}

// src: reasoned from Umbra::PortalRayTracer layout and neighbor symbols
Query::ErrorCode PortalRayTracer::execute(VisibilityResult& result)
{
    if (m_transformer->isOrtho())
        return Query::ERROR_UNSUPPORTED_OPERATION;

    m_result = &result;
    PortalNode start;

    Query::ErrorCode err = init(start);
    if (err == Query::ERROR_OK)
    {
        for (int y = 0; y < UMBRA_PORTAL_REFERENCE_RASTER_SIZE; y++)
        for (int x = 0; x < UMBRA_PORTAL_REFERENCE_RASTER_SIZE; x++)
        {
            Vector4 pf((x + 0.5f) / UMBRA_PORTAL_REFERENCE_RASTER_SIZE * 2.f - 1.f,
                       (y + 0.5f) / UMBRA_PORTAL_REFERENCE_RASTER_SIZE * 2.f - 1.f,
                       m_farClipZ,
                       1.f);

            Vector4 pf2 = m_clipToWorld.transform(pf);
            pf2.x /= pf2.w;
            pf2.y /= pf2.w;
            pf2.z /= pf2.w;

            dir = Vector3(pf2.x, pf2.y, pf2.z) - m_start;
            oneDivDir = Vector3(1.f / dir.x, 1.f / dir.y, 1.f / dir.z);
            oneDivDotDirDir = 1.f / dot(dir, dir);
            maxT = 0.f;

            dir4.set(dir.x, dir.y, dir.z, 1.f);
            start4.set(m_start.x, m_start.y, m_start.z, 1.f);
            oneDivDir4.set(oneDivDir.x, oneDivDir.y, oneDivDir.z, 1.f);
            oneDivDotDirDir4.set(oneDivDotDirDir, oneDivDotDirDir, oneDivDotDirDir, 1.f);

            initTraverse(start);
            trace();

            if (m_result->m_occlusionBuffer)
            {
                float depth;
                if (maxT >= 1.f)
                    depth = ImpOcclusionBuffer::getMaxDepth();
                else
                {
                    Vector4 v = m_transformer->getWorldToClip().transform(Vector4(m_start + maxT * dir, 1.f));
                    depth = max2(0.f, v.z / v.w);
                }
                m_result->m_occlusionBuffer->writeDepth(depth, x, y);
            }

            if (m_query->debugEnabled(Query::DEBUGFLAG_VISIBILITY_LINES))
            {
                Vector3 end = m_start + dir * maxT;
                m_query->addQueryDebugLine(m_start, end, Vector4(1, 1, 1, 1));
                m_query->addQueryDebugLine(end + m_scaleVector0 * maxT, end + m_scaleVector1 * maxT, Vector4(0.5f, 1.f, 0.5f, 1.f));
                m_query->addQueryDebugLine(end - m_scaleVector0 * maxT, end - m_scaleVector1 * maxT, Vector4(0.5f, 1.f, 0.5f, 1.f));
                m_query->addQueryDebugLine(end + m_scaleVector0 * maxT, end - m_scaleVector1 * maxT, Vector4(0.5f, 1.f, 0.5f, 1.f));
                m_query->addQueryDebugLine(end - m_scaleVector0 * maxT, end + m_scaleVector1 * maxT, Vector4(0.5f, 1.f, 0.5f, 1.f));
            }
        }
    }

    return err;
}

} // namespace Umbra
}   // namespace ns_Umbra_PortalRayTracer_execute
#pragma pop_macro("UMBRA_ALIGNED")
#pragma pop_macro("UMBRA_ASSERT")
#pragma pop_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma pop_macro("UMBRA_BITVECTOR_DWORDS")
#pragma pop_macro("UMBRA_BITVECTOR_SIZE")
#pragma pop_macro("UMBRA_COMPUTATION_STRING_LENGTH")
#pragma pop_macro("UMBRA_FORCE_INLINE")
#pragma pop_macro("UMBRA_INLINE")
#pragma pop_macro("UMBRA_MAX_USER_CLIP_PLANES")
#pragma pop_macro("UMBRA_PORTAL_RASTER_SIZE")
#pragma pop_macro("UMBRA_PORTAL_REFERENCE_RASTER_SIZE")

// @f4 0x142908100
struct RayPoint {
    float x, y, z;

    RayPoint() {}
    RayPoint(float a, float b, float c) : x(a), y(b), z(c) {}
    RayPoint operator-(const RayPoint &p) const { return RayPoint(x - p.x, y - p.y, z - p.z); }
    RayPoint operator*(const RayPoint &p) const {
        RayPoint v(x, y, z);
        v.z *= p.z;
        v.y *= p.y;
        v.x *= p.x;
        return v;
    }
    RayPoint operator*(float f) const {
        RayPoint v;
        v.y = y * f;
        v.x = x * f;
        v.z = z * f;
        return v;
    }
    float dot(const RayPoint &p) const { return x * p.x + y * p.y + z * p.z; }
    void operator-=(const RayPoint &p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
    }
    void operator+=(const RayPoint &p) {
        x += p.x;
        y += p.y;
        z += p.z;
    }
};
struct RayView {
    unsigned char cameraState[0x4a0];
    RayPoint origin;
};
struct RayQuery {
    unsigned char queryState[0x18];
    const RayView *view;
    unsigned char traversalState[0xb0];
    RayPoint expansion;
    unsigned char projectionState[0x10];
    RayPoint inverseDirection;
    float expansionScale;
};
static const float &lesser(const float &a, const float &b) { return a <= b ? a : b; }
static const float &greater(const float &a, const float &b) { return a >= b ? a : b; }

bool Umbra_PortalRayTracer_intersectAABB(const RayQuery *query, RayPoint &lower, RayPoint &upper, float &entry,
                   float &exitDistance, const RayPoint &direction) {
    RayPoint corner;
    corner.x = direction.x < 0 ? lower.x : upper.x;
    corner.y = direction.y < 0 ? lower.y : upper.y;
    corner.z = direction.z < 0 ? lower.z : upper.z;
    RayPoint origin = query->view->origin;
    float distance = direction.dot(corner - origin) * query->expansionScale;
    RayPoint padding = query->expansion * greater(distance, 0.0f);
    lower -= padding;
    upper += padding;
    const RayPoint inv = query->inverseDirection;
    RayPoint t0 = lower - origin;
    t0.x *= inv.x;
    t0.y *= inv.y;
    t0.z *= inv.z;
    RayPoint t1 = (upper - origin) * inv;
    RayPoint nearBound(lesser(t0.x, t1.x), lesser(t0.y, t1.y), lesser(t0.z, t1.z));
    RayPoint farBound(greater(t0.x, t1.x), greater(t0.y, t1.y), greater(t0.z, t1.z));
    float first = entry;
    float last = FLT_MAX;
    first = greater(first, nearBound.x);
    last = lesser(last, farBound.x);
    first = greater(first, nearBound.y);
    last = lesser(last, farBound.y);
    first = greater(first, nearBound.z);
    last = lesser(last, farBound.z);
    entry = first;
    exitDistance = last;
    return first <= last;
}

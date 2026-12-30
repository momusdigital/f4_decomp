// Functions of Umbra/QueryContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include <algorithm>
#include <xmmintrin.h>
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428aa670
// Builds a bit set (with a leading word count) for the given number of bits and sets the bit of every index
// found in the source list.

class BitSetHolder
{
public:
    uint32_t* Umbra_QueryContext_bitVectorFromIndexList(int32_t bitCount, void* indices);

    char     unknown_00[8];
    char     allocator[1];          // 0x08
};

int32_t* Umbra_StackAlloc_allocate(void* allocator, size_t size, uint32_t flags);
int32_t Umbra_IndexList_getSize(void* list);
int32_t* Umbra_IndexList_getPtr(void* list);

uint32_t* BitSetHolder::Umbra_QueryContext_bitVectorFromIndexList(int32_t bitCount, void* indices)
{
    int32_t words = (bitCount + 31) >> 5;
    size_t count = words;
    int32_t* block = Umbra_StackAlloc_allocate(allocator, count * 4 + 16, 0);
    *block = words;
    uint32_t* bits = (uint32_t*)((uint8_t*)block + 16);
    if (!bits)
        return 0;
    memset(bits, 0, count * 4);
    int32_t i = 0;
    if (Umbra_IndexList_getSize(indices) > 0)
    {
        size_t off = 0;
        do
        {
            int64_t index = *(int32_t*)((uint8_t*)Umbra_IndexList_getPtr(indices) + off);
            ++i;
            off += 4;
            bits[index >> 5] |= 1u << ((int32_t)index & 31);
        } while (i < Umbra_IndexList_getSize(indices));
    }
    return bits;
}

// @f4 0x1428aed80
namespace ns_Umbra_QueryContext_getState {
struct UnkObject {
    void* unk00;
};

void* Umbra_QueryContext_getState(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_Umbra_QueryContext_getState

// @f4 0x1428aed90
namespace ns_Umbra_QueryContext_getTagManager {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
};

void* Umbra_QueryContext_getTagManager(UnkObject* self) {
    return &self->unk50;
}
}   // namespace ns_Umbra_QueryContext_getTagManager

// @f4 0x1428aee00
// Object whose first pointer-sized field is handed back.
struct Unk_Inner {
    void* unk00;
};

// Holder whose first field points at the inner object.
struct Unk_Holder {
    Unk_Inner* unk00;
};

// Returns the first pointer-sized field of the held object.
void* Umbra_QueryContext_getTome(Unk_Holder* holder) {
    return holder->unk00->unk00;
}

// @f4 0x142902930
namespace ns_Umbra_QueryContext_ctor {
// Umbra visibility query context. Layout matches the destructor at
// 0x142902c00; field names other than the callee are guesses.
namespace Umbra
{
// Bump allocator that takes its block from the top of a parent allocator.
struct StackAlloc
{
    StackAlloc(StackAlloc* pParent) :
        parent(pParent)
    {
        size_t size = (pParent->end - pParent->current - 16) & ~(size_t)15;
        start = (uint8_t*)pParent->allocate(size, NULL);
        current = start;
        end = start + size;
        capacity = end - start;
    }
    void* allocate(size_t size, const char* info)
    {
        size = (size + 15) & ~(size_t)15;
        if (current + size > end)
            return NULL;
        uint8_t* p = current;
        current += size;
        return p;
    }

    StackAlloc* parent;    // 00
    uint8_t* start;        // 08
    uint8_t* end;          // 10
    uint8_t* current;      // 18
    size_t capacity;       // 20
};

class TagManager
{
public:
    uint32_t uiUnknown00;  // meaning unknown
    int iTag;              // 04
};

struct QueryState
{
    TagManager getTagManager() const;

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    StackAlloc* allocator; // 98
};

// Saves the current tag and restores it on destruction.
struct ScopedTag
{
    ScopedTag() :
        pManager(NULL),
        iSavedTag(-1)
    {
    }

    TagManager* pManager;  // 00
    int iSavedTag;         // 08
};

// Holds the old SSE exception mask bits.
struct FPUStateScope
{
    uint32_t uiSavedState; // 00
};

class QueryContext
{
public:
    enum
    {
        kNumStats = 13
    };

    QueryContext(QueryState* pState, uint32_t uiFlags);

    QueryState* state;           // 00
    StackAlloc allocator;        // 08
    int iUnknown30;              // meaning unknown
    int error;                   // 34
    uint32_t flags;              // 38
    ScopedTag kSavedTag;         // 40
    TagManager kTagManager;      // 50
    FPUStateScope kFPUState;     // 58
    uint64_t uiUnknown60;        // meaning unknown
    int* stats;                  // 68
};
}

// src: reasoned name (constructor of the context torn down at 0x142902c00)
Umbra::QueryContext::QueryContext(QueryState* pState, uint32_t uiFlags) :
    state(pState),
    allocator(pState->allocator),
    iUnknown30(0),
    error(0),
    flags(uiFlags),
    kTagManager(pState->getTagManager()),
    uiUnknown60(0)
{
    // Mask all SSE exceptions for the query; keep the old mask bits.
    uint32_t uiState = _mm_getcsr() & 0x1f80;
    _mm_setcsr(_mm_getcsr() | 0x1f80);
    kFPUState.uiSavedState = uiState;
    // Counter block with a 16-byte header that holds the element count.
    int* pBlock = (int*)allocator.allocate(16 + kNumStats * sizeof(int), NULL);
    pBlock[0] = kNumStats;
    stats = pBlock + 4;
    for (int i = 0; i < kNumStats; i++)
        stats[i] = -1;
}
}   // namespace ns_Umbra_QueryContext_ctor

// @f4 0x142902c00
namespace ns_Umbra_QueryContext_dtor {
extern const char str_TILES_VISITED[];
extern const char str_PORTALS_PROCESSED[];
extern const char str_EXT_PORTALS_PROCESSED[];
extern const char str_CELLS_PROCESSED[];
extern const char str_CELL_REVISITS[];
extern const char str_CELL_SORT_FAILURES[];
extern const char str_OBJECTS_STATICALLY_CULLED[];

namespace Umbra
{

// Receiver of the per-query counters; the game's class has more slots before the reporting one.
class QueryStats
{
public:
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void unused20();
    virtual void report(const char* name, int value);
};

struct QueryState
{
    void* unused00;
    void* unused08;
    void* unused10;
    void* unused18;
    void* unused20;
    void* unused28;
    void* unused30;
    void* unused38;
    QueryStats* stats;
};

// A sub-allocator carved out of another StackAlloc: allocations bump m_current towards m_end,
// and releasing rewinds m_current to the block's start. Blocks that can be released while the
// context is alive carry a 16-byte header in front of the returned pointer (the element count).
struct StackAlloc
{
    StackAlloc* m_parent;
    void* m_base;
    void* m_end;
    void* m_current;
    size_t m_size;

    ~StackAlloc()
    {
        if (m_parent)
            m_parent->deallocate(m_base);
    }

    void deallocate(void* ptr)
    {
        if (ptr)
            m_current = ptr;
    }
};

// Destroys the elements of an array allocated with a header and releases the block it lives in.
template <typename T>
inline void deleteArray(StackAlloc& alloc, T* ptr)
{
    if (ptr)
    {
        int* header = (int*)((char*)ptr - 16);
        int count = *header;
        for (int i = 0; i < count; ++i)
            ptr[i].~T();
        alloc.deallocate(header);
    }
}

struct TagManager
{
    int m_baseTag;
    int m_currentTag;
};

struct TagScope
{
    TagManager* m_manager;
    int m_savedTag;

    ~TagScope()
    {
        if (m_manager)
            m_manager->m_currentTag = m_savedTag;
    }
};

class QueryContext
{
public:
    ~QueryContext();

    QueryState* m_state;           // 0x00
    StackAlloc m_allocator;        // 0x08 .. 0x30
    void* m_unk30;                 // 0x30
    unsigned int m_flags;          // 0x38
    unsigned int m_pad3c;          // 0x3c
    TagScope m_tagScope;           // 0x40 .. 0x50
    TagManager m_tagManager;       // 0x50 .. 0x58
    unsigned int m_mxcsr;          // 0x58
    unsigned int m_pad5c;          // 0x5c
    void* m_unk60;                 // 0x60
    int* m_stats;                  // 0x68: the query's counters, the block starts 16 bytes earlier
};

// src: PC_PDB_2019 0x142902c00, paired with ??0QueryContext@Umbra@@QEAA@PEAUQueryState@1@I@Z
QueryContext::~QueryContext()
{
    if (m_state->stats != NULL && (m_flags & 0x400) != 0)
    {
        if (m_stats[0] >= 0)
            m_state->stats->report(str_TILES_VISITED, m_stats[0]);
        if (m_stats[1] >= 0)
            m_state->stats->report(str_PORTALS_PROCESSED, m_stats[1]);
        if (m_stats[2] >= 0)
            m_state->stats->report(str_EXT_PORTALS_PROCESSED, m_stats[2]);
        if (m_stats[3] >= 0)
            m_state->stats->report(str_CELLS_PROCESSED, m_stats[3]);
        if (m_stats[6] >= 0)
            m_state->stats->report(str_CELL_REVISITS, m_stats[6]);
        if (m_stats[4] >= 0)
            m_state->stats->report(str_CELL_SORT_FAILURES, m_stats[4]);
        if (m_stats[11] >= 0)
            m_state->stats->report(str_OBJECTS_STATICALLY_CULLED, m_stats[11]);
    }

    deleteArray(m_allocator, m_stats);

    _mm_setcsr((_mm_getcsr() & 0xFFFFE07F) | m_mxcsr);
}

}
}   // namespace ns_Umbra_QueryContext_dtor

// @f4 0x142903100
struct Umbra_QueryContext_addQueryDebugLine_VirtualTable
{
    void* unk00;
    void* unk08;
};

struct Umbra_QueryContext_addQueryDebugLine_Object
{
    void* unk00;
};


extern "C" void Umbra_QueryContext_addQueryDebugLine(void* rcx)
{
    void* obj = *(void**)rcx;
    void* target = *(void**)((uint8_t*)obj + 0x40);

    if (target != nullptr)
    {
        Umbra_QueryContext_addQueryDebugLine_VirtualTable* vtable = (Umbra_QueryContext_addQueryDebugLine_VirtualTable*)*(void**)target;
        void* method_ptr = vtable->unk08;
        ((void (*)(void*))method_ptr)(target);
    }
}

// @f4 0x142903120
class Listener {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Notify();  // slot 2
};
struct Owner {
    char pad00[0x40];
    Listener* listener;  // 40
};

// Calls slot 2 of the owner's listener (+0x40), if any.
void Umbra_QueryContext_addQueryDebugPoint(Owner** holder)
{
    Listener* listener = (*holder)->listener;
    if (listener) {
        listener->Notify();
    }
}

// @f4 0x142903140
class Umbra_QueryContext_addQueryDebugQuad_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual void Handle(void* a, void* b, void* c, void* d); // 0x20
};

struct Umbra_QueryContext_addQueryDebugQuad_Data
{
    uint8_t                unk00[0x40];
    Umbra_QueryContext_addQueryDebugQuad_Target* target; // 0x40
};

// Reasoned: forwards to the target of the referenced data, if any.
struct Umbra_QueryContext_addQueryDebugQuad_Ref
{
    Umbra_QueryContext_addQueryDebugQuad_Data* data;
    void Umbra_QueryContext_addQueryDebugQuad(void* a, void* b, void* c, void* d);
};

void Umbra_QueryContext_addQueryDebugQuad_Ref::Umbra_QueryContext_addQueryDebugQuad(void* a, void* b, void* c, void* d)
{
    if (Umbra_QueryContext_addQueryDebugQuad_Target* t = data->target)
        t->Handle(a, b, c, d);
}

// @f4 0x142903160
struct SpherePoint {
  float x, y, z;
  SpherePoint(float x, float y, float z) : x(x), y(y), z(z) {}
  SpherePoint operator*(float scale) const {
    return SpherePoint(x * scale, y * scale, z * scale);
  }
  SpherePoint operator+(const SpherePoint &p) const {
    return SpherePoint(x + p.x, y + p.y, z + p.z);
  }
};
struct DebugColor;
struct LineRenderer {
  virtual ~LineRenderer();
  virtual void DrawLine(const SpherePoint &, const SpherePoint &,
                        const DebugColor &) = 0;
};
struct DebugScene {
  void *services[8];
  LineRenderer *renderer;
};
struct SphereDisplay {
  DebugScene *scene;
  void Edge(const SpherePoint &a, const SpherePoint &b,
            const DebugColor &color) {
    if (scene->renderer)
      scene->renderer->DrawLine(a, b, color);
  }
};

// src: sixteen latitude bands and thirty-two longitude segments
void Umbra_QueryContext_addQueryDebugSphere(SphereDisplay *display, const SpherePoint &center,
                   float radius, const DebugColor &color) {
  const float step = 3.14159265358979323846f / 16.0f;
  for (int i = 0; i < 32; ++i) {
    float lon = i * step;
    float nextLon = (i + 1) * step;

    for (int j = 0; j < 16; ++j) {
      float lat = j * step;
      float nextLat = (j + 1) * step;
      SpherePoint a =
          SpherePoint(cosf(lon) * sinf(lat), sinf(lon) * sinf(lat), cosf(lat)) *
              radius +
          center;
      SpherePoint b = SpherePoint(cosf(nextLon) * sinf(lat),
                                  sinf(nextLon) * sinf(lat), cosf(lat)) *
                          radius +
                      center;
      SpherePoint c =
          SpherePoint(cosf(nextLon) * sinf(nextLat),
                      sinf(nextLon) * sinf(nextLat), cosf(nextLat)) *
              radius +
          center;
      SpherePoint d = SpherePoint(cosf(lon) * sinf(nextLat),
                                  sinf(lon) * sinf(nextLat), cosf(nextLat)) *
                          radius +
                      center;
      display->Edge(a, b, color);
      display->Edge(b, c, color);
      display->Edge(c, d, color);
      display->Edge(d, a, color);
    }
  }
}

// @f4 0x142903470
uint64_t memset_2(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t Umbra_QueryContext_allocWorkMem(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t result;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(((arg2 + 0xf & 0xfffffffffffffff0ULL) + value61) <= value211)) {
        result = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = ((arg2 + 0xf & 0xfffffffffffffff0ULL) + value61);
        if (!(value61 == 0)) {
            if (!(static_cast<uint8_t>(arg3) == 0)) {
                memset_2(value61, 0, arg2, ((arg2 + 0xf & 0xfffffffffffffff0ULL) + value61));
            }
        }
        result = value61;
    }
    return result;
}

// @f4 0x142903990
namespace ns_Umbra_QueryContext_findCell {
namespace Umbra
{
class QueryContext;
class ImpTome;
class TagManager;
struct Vector3;
struct Cell;

// src: reasoned names for counts in the serialized tile.
struct TileCounts
{
    uint32_t cells : 16;
    uint32_t flags : 16;
};

// src: reasoned names from the tile lookup and the packed cell count.
struct ImpTile
{
    float boundsMinX;
    float boundsMinY;
    float boundsMinZ;
    float boundsMaxX;
    float boundsMaxY;
    float boundsMaxZ;
    uint32_t treeOffset;
    uint32_t treeSize;
    uint32_t splitOffset;
    uint32_t cellMapOffset;
    uint32_t cellOffset;
    uint32_t portalOffset;
    uint32_t clusterOffset;
    TileCounts counts;

    TileCounts getCounts() const { return counts; }
    int getCellIndex(int nodeIndex, const Vector3& position) const;
};

// src: reasoned name for the tile mapping record filled by the query.
struct TileMapping
{
    const ImpTome* tome;
    const void* tree;
    const void* splits;
    const Cell* cells;
    const void* portals;
    const TagManager* tags;
    const ImpTile* tile;
    const void* clusters;
    const void* objects;
    const void* cellMap;
};

// src: reasoned names for the two indices returned by the lookup.
struct CellLocation
{
    CellLocation(int tileIndex = -1, int cellIndex = -1) : tileIndex(tileIndex), cellIndex(cellIndex)
    {
    }

    int tileIndex;
    int cellIndex;
};

// src: QueryContext is named by its tile mapping member.
class QueryContext
{
public:
    CellLocation findCell(const Vector3& position);

private:
    int findSlot(const Vector3& position);
    void Umbra_QueryContext_mapTile_MappedTile(TileMapping& mapping, int tileIndex);
    int Umbra_QueryContext_findNodeInTile(const ImpTile& tile, const Vector3& position);
};

// src: reasoned as a lookup of the tile and cell containing a position.
CellLocation QueryContext::findCell(const Vector3& position)
{
    int tileIndex = findSlot(position);
    if (tileIndex == -1) {
        return CellLocation();
    }

    TileMapping mapping;
    mapping.tile = nullptr;
    Umbra_QueryContext_mapTile_MappedTile(mapping, tileIndex);
    if (!mapping.tile) {
        return CellLocation();
    }

    const ImpTile& tile = *mapping.tile;
    int nodeIndex = Umbra_QueryContext_findNodeInTile(tile, position);
    if (nodeIndex == -1) {
        return CellLocation();
    }

    int cellIndex = tile.getCellIndex(nodeIndex, position);
    TileCounts counts = tile.getCounts();
    if (cellIndex >= static_cast<int>(counts.cells)) {
        cellIndex = -1;
    }
    return CellLocation(tileIndex, cellIndex);
}
}
}   // namespace ns_Umbra_QueryContext_findCell

// @f4 0x142903a50
namespace ns_Umbra_QueryContext_findCluster {
struct Object;
struct Cell;
struct SearchResult;

struct Cell
{
    int m0; // +0x0
    int m4; // +0x4
};

struct SearchResult
{
    uint8_t data[0x30]; // +0x0
    void* node; // +0x30
    uint8_t tail[0x18]; // +0x38
};

void __declspec(noalias) Umbra_QueryContext_findCell(void*, Cell*, void*);
void __declspec(noalias) Umbra_QueryContext_mapTile_MappedTile(void*, SearchResult*, int);
extern "C" int __declspec(noalias) Umbra_ImpTile_getClusterIndex(void*, int);

__declspec(noalias) int Umbra_QueryContext_findCluster(Object* apArg1, void* apArg2)
{
    Cell cell;
    Umbra_QueryContext_findCell(apArg1, &cell, apArg2);
    if (cell.m0 != -1 && cell.m4 != -1)
    {
        SearchResult result;
        result.node = 0;
        Umbra_QueryContext_mapTile_MappedTile(apArg1, &result, cell.m0);
        if (result.node != 0)
        {
            return Umbra_ImpTile_getClusterIndex(result.node, cell.m4);
        }
    }
    return -1;
}
}   // namespace ns_Umbra_QueryContext_findCluster

// @f4 0x142903fa0
namespace ns_Umbra_QueryContext_findNodeInTile {
// Umbra runtime: finds the kd-tree leaf of one tile that holds a point.
// Class and field names follow the Umbra code around it; the ones nothing names are reasoned guesses.

namespace Umbra
{

class Vector3
{
public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

    float x;
    float y;
    float z;
};

class AABB
{
public:
    AABB(const Vector3& mn, const Vector3& mx) {
        m_min = mn; m_max = mx;
    }

    Vector3 m_min;
    Vector3 m_max;
};

class StackAlloc
{
public:
    void* allocate(size_t size, const char* info)
    {
        uint8_t* p = m_current;
        uint8_t* next = p + ((size + 15) & ~(size_t)15);
        if (next > m_end)
            return NULL;
        m_current = next;
        return p;
    }
    void deallocate(void* ptr)
    {
        if (ptr)
            m_current = (uint8_t*)ptr;
    }

    StackAlloc* m_parent;
    uint8_t* m_start;
    uint8_t* m_end;
    uint8_t* m_current;
};

class QueryState;

struct QueryContext
{
    QueryState* m_state;
    StackAlloc m_allocator;
};

// An array stored as an offset from a base pointer.
class DataArray
{
public:
    DataArray(const void* base, uint32_t offset, int elemSize, int count)
        : m_base(base), m_offset(offset), m_elemSize(elemSize), m_count(count) {}

    const void* getPtr() const { return m_offset == 0 ? NULL : (const uint8_t*)m_base + m_offset; }

    const void* m_base;
    uint32_t m_offset;
    int m_elemSize;
    int m_count;
};

class KDTree
{
public:
    KDTree(int numNodes, const uint32_t* treeData, const DataArray& splitValues)
        : m_numNodes(numNodes),
          m_nodeTypes(treeData),
          m_lut(m_nodeTypes + (uint32_t)getNodeTypeWords(numNodes)),
          m_splitValues(splitValues)
    {
    }

    static int getNodeTypeWords(int numNodes) { return (numNodes * 2 + 31) >> 5; }
    static int getLUTSize(int numNodes);

    int m_numNodes;
    const uint32_t* m_nodeTypes;   // two bits per node
    const uint32_t* m_lut;
    DataArray m_splitValues;
};

class ImpTile
{
public:
    int getNumTreeNodes() const { return m_treeNodes >> 5; }
    DataArray getTreeData() const
    {
        int numNodes = getNumTreeNodes();
        return DataArray(this, m_treeDataOffset, 4, KDTree::getNodeTypeWords(numNodes) + (KDTree::getLUTSize(numNodes) >> 2));
    }
    DataArray getSplitValues() const { return DataArray(this, m_splitValueOffset, 4, m_numSplitValues); }

    Vector3 m_treeMin;
    Vector3 m_treeMax;
    uint32_t m_treeNodes;          // node count in the high 27 bits
    uint32_t m_treeDataOffset;
    uint32_t uiUnknown20;          // meaning unknown
    int m_numSplitValues;
    uint32_t m_splitValueOffset;
};

// The node the search ends in: its bounds and index.
struct TraverseNode
{
    TraverseNode() : m_nodeIndex(-1) {}

    Vector3 m_mn;
    int m_nodeIndex;
    Vector3 m_mx;
    uint32_t uiUnknown1C;          // meaning unknown
};

class TreeTraversal;

}

using namespace Umbra;

TreeTraversal* Umbra_NodeLocator_ctor(void* memory);
bool Umbra_NodeLocator_findNode(TreeTraversal* traversal, const KDTree& tree, const AABB& bounds, const Vector3& point, TraverseNode& node);
int Umbra_KDTree_rank(const KDTree& tree, int nodeIndex);

// src: reasoned name (looks up the leaf of a tile's kd-tree that contains a point; leaf index = node index minus inner nodes before it)
int Umbra_QueryContext_findNodeInTile(QueryContext& context, const ImpTile* tile, const Vector3& point)
{
    if (!tile->getNumTreeNodes())
        return -1;

    KDTree tree(tile->getNumTreeNodes(), (const uint32_t*)tile->getTreeData().getPtr(), tile->getSplitValues());
    TraverseNode node;
    int leaf = -1;

    void* memory = context.m_allocator.allocate(0x690, NULL);
    TreeTraversal* traversal = memory ? Umbra_NodeLocator_ctor(memory) : NULL;
    if (traversal)
    {
        if (Umbra_NodeLocator_findNode(traversal, tree, AABB(tile->m_treeMin, tile->m_treeMax), point, node))
        {
            int nodeIndex = node.m_nodeIndex;
            leaf = nodeIndex - Umbra_KDTree_rank(tree, nodeIndex);
        }
        context.m_allocator.deallocate(traversal);
    }
    return leaf;
}
}   // namespace ns_Umbra_QueryContext_findNodeInTile

// @f4 0x142904120
namespace ns_Umbra_QueryContext_findSlot {
// src: reasoned layouts from the point locator constructor and traversal initializer.
namespace Umbra
{
class Vector3
{
public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3& operator=(const Vector3& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class AABB
{
public:
    AABB() {}

    Vector3 m_min;
    Vector3 m_max;
};

class KDTree
{
public:
    KDTree() : m_numNodes(0), m_treeData(0) {}
    // Q14: the bit-vector dword count is used unsigned (the game zero-extends the shifted count for the pointer)
    KDTree(int numNodes, const uint32_t* treeData)
        : m_numNodes(numNodes), m_treeData(treeData), m_lut(treeData + (uint32_t)((numNodes * 2 + 31) >> 5))
    {
    }

    static int getLUTSize(int numNodes) throw(); // Q14: the query does not unwind through the lookup-size calculation.

    int m_numNodes;
    const uint32_t* m_treeData;
    const uint32_t* m_lut;
};

class DataArray
{
public:
    DataArray() : m_base(0), m_layout(0, 0, 0) {}
    DataArray(const void* base, uint32_t offset, uint32_t elemSize, int count)
        : m_base(base), m_layout(offset, elemSize, count)
    {
    }

    const void* getPtr() const
    {
        const void* p = 0;
        if (m_layout.element.offset)
            p = (const uint8_t*)m_base + m_layout.element.offset;
        return p;
    }

    const void* m_base;
    struct Layout
    {
        Layout(uint32_t offset, uint32_t elemSize, int count)
            : element(offset, elemSize), count(count)
        {
        }

        // Q14: The offset and stride are initialized together.
        struct Element
        {
            Element(uint32_t offset, uint32_t elemSize) : offset(offset), elemSize(elemSize) {}
            uint32_t offset;
            uint32_t elemSize;
        } element;
        int count;
    } m_layout;
};

}

// A box on the traversal stack: bounds, node index, split side and axis, and a face mask.
struct TraversalBox
{
    TraversalBox() : nodeIndex(-1) {}

    Umbra::Vector3 minimum;
    int32_t nodeIndex;
    Umbra::Vector3 maximum;
    uint8_t side;
    uint8_t axis;
    uint8_t faceMask;
    uint8_t reserved;
};

struct TraversalEntry
{
    TraversalBox box;
    uint32_t childFlags;
    uint32_t pointMask;
};

// The tree a traversal walks: the node bits and the split-plane values.
struct TreeData
{
    Umbra::KDTree tree;
    Umbra::DataArray splits;
};

struct TraversalStack
{
    TreeData data;
    int32_t top;
    TraversalEntry entries[40];
};

// The point locator of the tome's tile tree (layout from its kept constructor 0x1429028d0 and find 0x1428e2450).
namespace Umbra
{
class ImpTome
{
public:
    int getNumNodes() const { return m_treeHeader >> 5; }
    AABB getAABB() const
    {
        AABB bounds;
        bounds.m_min = m_aabb.m_min;
        // Q14: Transfer the upper corner's scalar lanes.
        const Vector3& maximum = m_aabb.m_max;
        const __m128 x = _mm_load_ss(&maximum.x);
        _mm_store_ss(&bounds.m_max.x, x);
        const __m128 y = _mm_load_ss(&maximum.y);
        _mm_store_ss(&bounds.m_max.y, y);
        bounds.m_max.z = maximum.z;
        return bounds;
    }
    DataArray getTreeData() const
    {
        const int numNodes = getNumNodes();
        return DataArray(this, m_treeDataOffset, 4, ((numNodes * 2 + 31) >> 5) + (KDTree::getLUTSize(numNodes) >> 2));
    }
    DataArray getSplitValues() const { return DataArray(this, m_splitValueOffset, 4, getNumNodes()); }

    uint32_t headerMagic;
    uint32_t dataSize;
    uint32_t headerChecksum;
    uint32_t version;
    uint32_t tileCount;
    AABB m_aabb;
    uint32_t m_treeHeader;
    uint32_t m_treeDataOffset;
    uint32_t auxiliaryDataOffset;
    uint32_t auxiliaryDataCount;
    uint32_t m_splitValueOffset;
};

class StackAlloc
{
public:
    void* allocate(size_t size, const char* info)
    {
        uint8_t* p = m_cur;
        uint8_t* next = p + ((size + 15) & ~(size_t)15);
        if (next > m_end)
            return 0;
        m_cur = next;
        return p;
    }
    void deallocate(void* p)
    {
        if (p)
            m_cur = (uint8_t*)p;
    }

    void* m_allocationBase;
    void* m_allocationOwner;
    uint8_t* m_end;
    uint8_t* m_cur;
};

// src: reasoned name for the stack allocator's scoped rewind.
class ScopedStackRewind
{
public:
    ScopedStackRewind(StackAlloc& allocator, void* allocation)
        : m_allocator(allocator), m_allocation(allocation)
    {
    }
    ~ScopedStackRewind() { m_allocator.deallocate(m_allocation); }

private:
    StackAlloc& m_allocator;
    void* m_allocation;
};

class KDTreePointLocator
{
public:
    KDTreePointLocator();

    bool Umbra_NodeLocator_findNode(const TreeData& data, const AABB& bounds, const Vector3& point, TraversalBox& node) throw(); // Q14: the query does not unwind through traversal.

    Vector3 m_point;
    TraversalStack m_stack;
    bool m_first;
};

inline KDTreePointLocator::KDTreePointLocator()
{
}

struct QueryState
{
    const ImpTome* m_tome;
};

class QueryContext
{
public:
    int findSlot(const Vector3& point);

    QueryState* m_state;
    StackAlloc m_stackAlloc;
};

// src: reasoned name (unknown; finds the index of the tome tree leaf that holds a point, with a point locator taken
// from the query's stack allocator)
int QueryContext::findSlot(const Vector3& point)
{
    int result = -1;
    KDTreePointLocator* locator = new (m_stackAlloc.allocate(sizeof(KDTreePointLocator), 0)) KDTreePointLocator();
    if (!locator)
        return result;
    {
        const DataArray treeData = m_state->m_tome->getTreeData();
        const uint32_t* nodes = (const uint32_t*)treeData.getPtr();
        ScopedStackRewind rewind(m_stackAlloc, locator);
        if (!nodes)
            return result;
        const DataArray splits = m_state->m_tome->getSplitValues();
        TreeData data = {KDTree(m_state->m_tome->getNumNodes(), nodes), splits};
        TraversalBox node;
        if (locator->Umbra_NodeLocator_findNode(data, m_state->m_tome->getAABB(), point, node))
            result = node.nodeIndex;
    }
    return result;
}
}
}   // namespace ns_Umbra_QueryContext_findSlot

// @f4 0x1429045d0
namespace ns_Umbra_QueryContext_getGateCost_MappedTile {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[4];
        const float* gateCosts;

        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        float getGateCost(const MappedTile& mapped, const Portal& portal);
        float getGateCost(const Portal& portal);

    private:
        QueryState* m_state;
    };

    float QueryContext::getGateCost(const MappedTile& mapped, const Portal& portal)
    {
        if (m_state->gateCosts == 0)
            return 0.0f;
        float cost = 0.0f;
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = mapped.getGate(start + i);
            cost += m_state->gateCosts[gate];
        }
        return cost;
    }
}
}   // namespace ns_Umbra_QueryContext_getGateCost_MappedTile

// @f4 0x142904770
namespace ns_Umbra_QueryContext_getGateCost {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[4];
        const float* gateCosts;
        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        float getGateCost(const MappedTile& mapped, const Portal& portal);
        float getGateCost(const Portal& portal);

    private:
        QueryState* m_state;
    };

    float QueryContext::getGateCost(const Portal& portal)
    {
        if (m_state->gateCosts == 0)
            return 0.0f;
        float cost = 0.0f;
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = m_state->mappedTile.getGate(start + i);
            cost += m_state->gateCosts[gate];
        }
        return cost;
    }
}
}   // namespace ns_Umbra_QueryContext_getGateCost

// @f4 0x142904c60
namespace ns_Umbra_QueryContext_isGateOpen_MappedTile {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[3];
        const uint32_t* gateBits;
        const float* gateCosts;
        // src: reasoned (inline gate-bit test; the bool result is kept for the bytes)
        bool isGateOpen(int gate) const
        {
            bool open = true;
            if (gateBits && gate >= 0)
                open = (gateBits[gate >> 5] & (1u << (gate & 31))) != 0;
            return open;
        }
        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        bool isGateOpen(const MappedTile& mapped, const Portal& portal); // src: PDB 1.10.155

    private:
        QueryState* m_state;
    };

    bool QueryContext::isGateOpen(const MappedTile& mapped, const Portal& portal)
    {
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = mapped.getGate(start + i);
            if (!m_state->isGateOpen(gate))
                return false;
        }
        return true;
    }
}
}   // namespace ns_Umbra_QueryContext_isGateOpen_MappedTile

// @f4 0x142904d20
namespace ns_Umbra_QueryContext_isGateOpen {
// Class and method names: src: PDB 1.10.155. Members are private stand-ins by offset
// (layouts as in QueryState::mapTome 0x142905060 and getGateCost 0x1429045d0); src: reasoned.
namespace Umbra
{
	struct ImpTile
	{
		uint8_t unknown000[0x78];
		unsigned int gateIndexOffset;
	};

	struct TileEntry
	{
		uint8_t unknown000[0x10];
		unsigned int gateRemapOffset;
	};

	class MappedTile
	{
	public:
		int index;
		int unknown004;
		const TileEntry* entry;
		const ImpTile* tile;
		const char* base;
		int start;
		int nextStart;
		int length;
		int unknown02c;
	};

	class Portal
	{
	public:
		uint64_t unknown000;
		unsigned int gates;
	};

	struct QueryState
	{
		uint64_t unknown000[3];
		const uint32_t* gateBits;
		const float* gateCosts;
		// src: reasoned (inline gate-bit test; the bool result is kept for the bytes)
		bool isGateOpen(int gate) const
		{
			bool open = true;
			if (gateBits && gate >= 0)
				open = (gateBits[gate >> 5] & (1u << (gate & 31))) != 0;
			return open;
		}
		uint8_t unknown028[0x88];
		MappedTile mappedTile;
	};

	// src: reasoned (Umbra-style "base + byte offset, then index" accessor)
	template <class T> struct DataArray
	{
		const void* m_base;
		unsigned int m_ofs;
		DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
		const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
	};

	class QueryContext
	{
	public:
		bool isGateOpen(const MappedTile& mapped, const Portal& portal);
		bool isGateOpen(const Portal& portal); // src: PDB 1.10.155

	private:
		QueryState* m_state;
	};

	bool QueryContext::isGateOpen(const Portal& portal)
	{
		int count = portal.gates & 0xfff;
		for (int i = 0; i < count; i++)
		{
			int start = portal.gates >> 12;
			const QueryState* state = m_state;
			const MappedTile& mapped = state->mappedTile;
			int gate = DataArray<int>(mapped.tile, mapped.tile->gateIndexOffset)[start + i];
			if (mapped.entry != 0)
				gate = DataArray<int>(mapped.base, mapped.entry->gateRemapOffset)[gate];
			if (!m_state->isGateOpen(gate))
				return false;
		}
		return true;
	}
}
}   // namespace ns_Umbra_QueryContext_isGateOpen

// @f4 0x142904e50
namespace ns_Umbra_QueryContext_mapTile {
namespace Umbra
{
class ImpTome;
class ImpTile;

class DataPtr
{
 public:
    template <class T> const T* getPtr(const void* base) const
    {
        return !m_offset ? 0 : (const T*)((const char*)base + m_offset);
    }

    unsigned int m_offset;
};

class ArrayMapper
{
 public:
    template <class T> T get(int index) const
    {
        return *(const T*)((const char*)m_data + (size_t)index * m_elemSize);
    }

 private:
    void* m_allocator;
    void* m_data;
    unsigned char m_pad10[0x18];
    int m_elemSize;
};

class MappedTome
{
 public:
    unsigned char m_pad[0x30];
    bool m_mapped;
};

class QueryState
{
 public:
    const ImpTome* m_tome;
    const MappedTome* m_mappedTome;
    const ArrayMapper* m_tiles;
};

class QueryContext
{
 private:
    const ImpTile* mapTile(int index);

    QueryState* m_state;
};

// src: PDB 1.10.155 0x142904e50 (Umbra::QueryContext::mapTile(int))
const ImpTile* QueryContext::mapTile(int index)
{
    QueryState* state = m_state;
    return (state->m_mappedTome && state->m_mappedTome->m_mapped) ? state->m_tiles->get<const ImpTile*>(index) : state->m_tiles->get<DataPtr>(index).getPtr<ImpTile>(state->m_tome);
}
}
}   // namespace ns_Umbra_QueryContext_mapTile

// @f4 0x142904ea0
namespace ns_Umbra_QueryContext_mapTile_MappedTile {
namespace Umbra
{
    // Private stand-ins until the shared headers have the Umbra types; layouts as in the matched
    // QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTome
    {
        uint8_t unknown000[0xb4];
        unsigned int unknown0b4;
        unsigned int unknown0b8;
    };

    struct ImpTomeCollection
    {
        uint8_t unknown000[0x30];
        bool absoluteTiles;
        uint8_t unknown031[0xf];
        uint64_t base;
        unsigned int tileTomeOffset;
        unsigned int unknown04c;
    };

    struct TileTable
    {
        void* unknown000;
        char* data;
        uint8_t unknown010[0x18];
        int stride;
    };

    struct TileTomeEntry
    {
        int tomeIndex;
        int unknown004;
        uint64_t unknown008;
        int tileIndex;
    };

    class MappedTome
    {
    public:
        int index;
        int unknown004;
        void* entry;
        uint64_t entryValue;
        ImpTome* tome;
        int start;
        int nextStart;
        int length;
        int unknown02c;

        // src: reasoned
        MappedTome() : index(-1), entry(0), entryValue(0), tome(0) {}
        explicit MappedTome(ImpTome* t) : index(0), entry(0), entryValue((uint64_t)t), tome(t), start(0), nextStart(0), length(0) {}
    };

    class MappedTile
    {
    public:
        MappedTome mappedTome;
        const void* tile;
        const TileTomeEntry* tileTome;
        int tileIndex;
        int unknown044;

        // src: reasoned
        MappedTile() : tile(0), tileTome(0) {}
        MappedTile(const MappedTome& m, const void* t, const TileTomeEntry* tt, int i) : mappedTome(m), tile(t), tileTome(tt), tileIndex(tt ? tt->tileIndex : i) {}
    };

    struct QueryState
    {
        ImpTome* tome;
        ImpTomeCollection* collection;
        TileTable* tiles;
        uint8_t unknown018[0x98];
        MappedTome mappedTome;
    };

    // src: PDB 1.10.155 (Umbra::QueryState::mapTome, matched)
    void Umbra_QueryState_mapTome(QueryState* state, MappedTome& mappedTome, int index);

    // src: reasoned (32-bit offset entry of the tile table)
    struct TileOffset
    {
        unsigned int offset;
    };

    // src: reasoned
    inline const void* getTile(QueryState* state, int index)
    {
        const ImpTomeCollection* collection = state->collection;
        if (collection != 0 && collection->absoluteTiles)
            return *(void**)(state->tiles->data + (__int64)state->tiles->stride * index);
        TileOffset entry = *(const TileOffset*)(state->tiles->data + (__int64)state->tiles->stride * index);
        const void* tile;
        if (entry.offset == 0)
            tile = 0;
        else
            tile = (char*)state->tome + entry.offset;
        return tile;
    }

    // src: reasoned
    inline const TileTomeEntry* getTileTome(QueryState* state, int index)
    {
        ImpTomeCollection* &collection = state->collection;
        if (collection == 0)
            return 0;
        if (collection->tileTomeOffset == 0)
            return 0;
        return (const TileTomeEntry*)(collection->base + (collection->tileTomeOffset + index * 32));
    }

    class QueryContext
    {
    public:
        void mapTile(MappedTile& mappedTile, int index);

    private:
        QueryState* m_state;
    };

    // src: PDB 1.10.155 (class and method names)
    void QueryContext::mapTile(MappedTile& mappedTile, int index)
    {
        QueryState* state = m_state;
        const void* tile = getTile(state, index);
        if (tile != 0)
        {
            const TileTomeEntry* tileTome = getTileTome(state, index);
            MappedTome mappedTome;
            {
                MappedTome mapped;
                if (tileTome != 0)
                {
                    Umbra_QueryState_mapTome(state, mapped, tileTome->tomeIndex);
                    // Q14: word-wise copy of the mapped tome, shaped to the game's copy order
                    ((__int64*)&mappedTome)[5] = ((const __int64*)&mapped)[5];
                    ((__int64*)&mappedTome)[4] = ((const __int64*)&mapped)[4];
                    ((__int64*)&mappedTome)[3] = ((const __int64*)&mapped)[3];
                    ((__int64*)&mappedTome)[2] = ((const __int64*)&mapped)[2];
                    ((__int64*)&mappedTome)[1] = ((const __int64*)&mapped)[1];
                    ((__int64*)&mappedTome)[0] = ((const __int64*)&mapped)[0];
                    goto mapped_done;
                }
            }
            mappedTome = MappedTome(state->tome);
            state->mappedTome = mappedTome;
        mapped_done:
            mappedTile = MappedTile(mappedTome, tile, tileTome, index);
        }
        else
            mappedTile = MappedTile();
    }
}
}   // namespace ns_Umbra_QueryContext_mapTile_MappedTile

// @f4 0x1429058f0
// Does nothing (an empty override or callback).
void Umbra_QueryContext_unmapTile_ImpTile()
{
}

// @f4 0x142905900
// Does nothing (an empty override or callback).
void Umbra_QueryContext_unmapTile_MappedTile()
{
}

// @f4 0x1429154e0
namespace ns_Umbra_QueryContext_getPortalExpand {
struct Object {
    char pad00[0x30];
    float value;  // 30
};
Object* Umbra_QueryContext_mapTile();

// The float at +0x30 of the object Umbra_QueryContext_mapTile returns.
float Umbra_QueryContext_getPortalExpand()
{
    return Umbra_QueryContext_mapTile()->value;
}
}   // namespace ns_Umbra_QueryContext_getPortalExpand

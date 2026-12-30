// Functions of Umbra/RuntimeTomeGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include <cstdint>
#include <cstddef>
#include <emmintrin.h>
#include <stdint.h>
#include <limits.h>
#include <assert.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x1428e5840
namespace ns_Umbra_RuntimeTomeGenerator_ctor {
namespace Umbra {

class Allocator;
class Logger;
class ImpTome;

// src: reasoned from the three coordinates at each corner of the bounds.
struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
};

// src: reasoned from the input bounds and the initially empty bounds.
struct AABB {
    Vector3 min;
    Vector3 max;

    AABB() : min(FLT_MAX, FLT_MAX, FLT_MAX), max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    AABB(const AABB& other) : min(other.min), max(other.max) {}
};

}  // namespace Umbra

Umbra::Allocator* Umbra_getAllocator();
extern const uint32_t Umbra_RuntimeTomeGenerator_m_defaultTreeData;
extern const uint32_t Umbra_RuntimeTomeGenerator_ctor_data;

namespace Umbra {

// src: reasoned from the repeated allocator, data, size and capacity initialization.
template <class T, int kPart>
struct Array {
    Allocator* allocator;
    T* data;
    int size;
    int capacity;

    Array() : allocator(0) {
        allocator = Umbra_getAllocator();
        data = 0;
        size = 0;
        capacity = 0;
    }

    ~Array();
};

// src: reasoned from the optional split data and its extent.
struct DataArray {
    const float* data;
    unsigned offset;
    unsigned stride;
    int size;

    DataArray() : data(0), offset(0), stride(0), size(0) {}
};

// src: reasoned from the range of static tree data used by the default tree.
struct SplitTree {
    int nodeCount;
    const uint32_t* nodesBegin;
    const uint32_t* nodesEnd;
    DataArray splits;

    SplitTree() : nodeCount(0), nodesBegin(0) {}
    SplitTree(int nodeCount, const uint32_t* nodesBegin, const uint32_t* nodesEnd, const DataArray& splits)
        : nodeCount(nodeCount), nodesBegin(nodesBegin), nodesEnd(nodesEnd), splits(splits) {}
};

// src: reasoned from the bounds and arrays initialized by the tome builder.
class Umbra_RuntimeTomeGenerator_ctor {
public:
    Umbra_RuntimeTomeGenerator_ctor(Allocator* allocator, Logger* logger, int tomeCount,
        const ImpTome* const* tomes, int rootTile, const AABB& bounds);

private:
    Allocator* allocator;
    Logger* logger;
    void* debugRenderer;
    void* taskContext;
    int error;
    void* result;
    void* outputBuffer;
    void* tileData;
    void* portalData;
    int dataSize;
    int dataCapacity;
    int tomeCount;
    const ImpTome* const* tomes;
    int rootTile;
    Array<int, 0> tileIndices;
    AABB inputBounds;
    AABB generatedBounds;
    Array<int, 1> tileMap;
    Array<int, 2> portalIndices;
    Array<int, 3> cellIndices;
    Array<int, 4> objectIndices;
    int portalCount;
    bool hasExternalPortals;
    SplitTree splitTree;
    Array<int, 5> splitIndices;
    Array<int, 6> leafIndices;
    void* subdivisionRoot;
    Array<int, 7> externalPortals;
    Array<int, 8> emptyTiles;
    Vector3 tileOrigins[12];
    Array<int, 9> heapBlocks;
    void* packedData;
    void* packedTree;
    int packedSize;
};

Umbra_RuntimeTomeGenerator_ctor::Umbra_RuntimeTomeGenerator_ctor(Allocator* allocator, Logger* logger, int tomeCount,
    const ImpTome* const* tomes, int rootTile, const AABB& bounds)
    : allocator(allocator),
      logger(logger),
      error(0),
      result(0),
      tileData(0),
      portalData(0),
      dataSize(0),
      tomeCount(tomeCount),
      tomes(tomes),
      rootTile(rootTile),
      inputBounds(bounds),
      portalCount(0),
      hasExternalPortals(false),
      subdivisionRoot(0),
      packedData(0),
      packedTree(0),
      packedSize(0) {
    splitTree = SplitTree(1, &Umbra_RuntimeTomeGenerator_m_defaultTreeData, &Umbra_RuntimeTomeGenerator_ctor_data, DataArray());
}

}  // namespace Umbra
}   // namespace ns_Umbra_RuntimeTomeGenerator_ctor

// @f4 0x1428e63d0
namespace ns_Umbra_RuntimeTomeGenerator_dtor {
namespace Umbra {
class Allocator {
public:
  virtual ~Allocator();
  virtual void *allocate(size_t, const char *) = 0;
  virtual void deallocate(void *) = 0;
};

template <class T, int kPart> class Array {
public:
  Allocator *m_allocator;
  T *m_data;
  int m_capacity;
  int m_size;

  static void freeArray(Allocator *allocator, T *array) {
    char *base = reinterpret_cast<char *>(array) - 16;
    int count = *base;
    while (count)
      array[--count].~T();
    allocator->deallocate(base);
  }

  ~Array() {
    if (m_data)
      freeArray(m_allocator, m_data);
    m_data = 0;
    m_capacity = 0;
    m_size = 0;
  }
};
} // namespace Umbra
using namespace Umbra;

void Umbra_RuntimeStructBuilder_clean(void *self);

class GeneratorStorage {
public:
  char pad00[0x90];
  Array<int, 0> a90;

  ~GeneratorStorage() { Umbra_RuntimeStructBuilder_clean(this); }
};

namespace Umbra {
class RuntimeTomeGenerator {
public:
  char pad00[0x68];
  Array<int, 1> generatorTiles;
  char pad80[0x30];
  Array<int, 2> firstIndices;
  Array<int, 3> scratch;
  Array<int, 4> emptyTiles;
  Array<int, 5> af8;
  char pad110[0x38];
  Array<int, 6> a148;
  Array<int, 7> a160;
  char pad178[8];
  Array<int, 8> a180;
  Array<int, 9> a198;
  GeneratorStorage storage;

  ~RuntimeTomeGenerator();
};

// The outer destructor releases embedded members in reverse declaration order.
RuntimeTomeGenerator::~RuntimeTomeGenerator() {}
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_dtor

// @f4 0x1428e69c0
namespace ns_Umbra_RuntimeTomeGenerator_buildTome {
namespace Umbra {
class Allocator {
public:
    virtual ~Allocator();
    virtual void* allocate(unsigned __int64 size, const char* info);
    virtual void deallocate(void* block);
};
}
Umbra::Allocator* Umbra_getAllocator();
namespace Umbra {
class DataPtr {
public:
    void* getPtr(void* base) const
    {
        if (!offset)
            return 0;
        return (unsigned char*)base + offset;
    }
    unsigned int offset;
};
struct StackFrame {
    unsigned int start;
    unsigned int end;
};
struct HeapBlock {
    unsigned char* base;
    unsigned char* cur;
    unsigned __int64 end;
};
template<class T>
inline void deleteArray(T* p, Allocator* a)
{
    if (p) {
        unsigned char* block = (unsigned char*)p - 16;
        // The array's element count is stored at the start of its 16-byte header.
        // Q14: the loop is empty for the element types used here
        int count = *block;
        for (int i = 0; i < count; i++)
            p[i].~T();
        a->deallocate(block);
    }
}
template<class T>
class Array {
public:
    Array(Allocator* a)
    {
        setAllocator(a);
        m_array = 0;
        m_capacity = 0;
        m_size = 0;
    }
    ~Array()
    {
        deleteArray(m_array, m_allocator);
        m_array = 0;
        m_capacity = 0;
        m_size = 0;
    }
    void setAllocator(Allocator* a)
    {
        m_allocator = a;
        if (!m_allocator)
            m_allocator = Umbra_getAllocator();
    }
    bool reset(int size);
    T& operator[](int index)
    {
        return m_array[index];
    }
    int getSize() const
    {
        return m_size;
    }
    Allocator* m_allocator;
    T* m_array;
    int m_capacity;
    int m_size;
};
class Vector3 {
public:
    Vector3()
    {
    }
    Vector3(float ax, float ay, float az)
        : x(ax), y(ay), z(az)
    {
    }
    Vector3& operator=(const Vector3& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
class AABB {
public:
    void setMin(const Vector3& v)
    {
        m_min = v;
    }
    void setMax(const Vector3& v)
    {
        m_max = v;
    }
    const Vector3& getMin() const
    {
        return m_min;
    }
    const Vector3& getMax() const
    {
        return m_max;
    }
    Vector3 m_min;
    Vector3 m_max;
};
struct ImpTile {
    int getNumPortals() const
    {
        return m_numPortals;
    }
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned int unk28;
    unsigned char m_flags;
    unsigned char unk2d;
    unsigned short unk2e;
    unsigned int unk30;
    unsigned short m_numPortals;
};
struct TileSlot {
    ImpTile* m_tile;
    unsigned __int64 unk08;
    unsigned int unk10;
    int m_numPortals;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
};
struct ClusterRange {
    int m_start;
    int m_count;
};
struct ClusterPortalBlock {
    ClusterRange m_range;
    int unk08;
    int unk0c;
    int unk10;
};
struct ExtTile {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};
struct KDTree {
    unsigned __int64 unk00;
};
}
struct UmbraTomeHeader {
    unsigned __int64 unk00;
    int m_size;
    int unk0c;
    int unk10;
    Umbra::AABB m_aabb;
    unsigned char unk2c[0x74];
    Umbra::DataPtr m_tiles;
    unsigned int unka4;
    unsigned __int64 unka8;
    unsigned int unkb0;
    Umbra::DataPtr m_clusterStarts;
    Umbra::DataPtr m_clusterPortalStarts;
};
struct UmbraTreeNode {
    int getNumExtPortals() const
    {
        return m_numExtPortals;
    }
    unsigned char unk00[0x7c];
    int m_numPortals;
    unsigned int m_portalBlocks;
    unsigned int unk84;
    unsigned __int64 unk88;
    int m_numExtPortals;
    unsigned char unk94[0x1c];
    int m_lastChild;
    int m_hasChildren;
    unsigned int m_childStarts;
};
namespace Umbra {
class RuntimeStructBuilder;
}
bool Umbra_RuntimeStructBuilder_reserveOutput(Umbra::RuntimeStructBuilder* builder, Umbra::Allocator* a, unsigned __int64 size);
namespace Umbra {
class RuntimeStructBuilder {
public:
    void init(Allocator* a)
    {
        m_allocator = a;
        m_blocks.setAllocator(a);
        Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset(&m_blocks, 16);
        Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset(&m_blocks, 0);
        m_stack[0].start = 0;
        m_stack[0].end = 0;
        m_depth = 0;
        m_building = 0;
        m_flag8d = 0;
    }
    void abortStruct()
    {
        m_depth--;
    }
    int popBlock()
    {
        m_stack[m_depth - 1].end = m_stack[m_depth].end;
        int size = (int)(m_stack[m_depth].end - m_stack[m_depth].start);
        m_depth--;
        return size;
    }
    static void Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset(Array<HeapBlock>* a, int size);
    unsigned char* finish(Allocator* a);
    Allocator* m_allocator;
    StackFrame m_stack[16];
    int m_depth;
    unsigned char m_building;
    unsigned char m_flag8d;
    Array<HeapBlock> m_blocks;
    unsigned __int64 unka8;
};
namespace TomeCollection {
enum ErrorCode {
    SUCCESS = 0,
    ERROR_OUT_OF_MEMORY = 1,
    ERROR_INVALID_INPUT = 2,
    ERROR_ALREADY_EXISTS = 3
};
}
class RuntimeTomeGenerator {
public:
    struct ExternalPortal {
        int link;
    };
    struct ResultSize {
        int m_used;
        int m_numClusters;
    };
    struct Result {
        Allocator* m_allocator;
        unsigned char* m_tome;
        int m_capacity;
        ResultSize m_size;
    };
    TomeCollection::ErrorCode buildTome(Result& result, const Result* prev, unsigned __int64 heapSize);
    AABB& getAABBByIndex(AABB& out, int index);
    Allocator* m_allocator;
    Allocator* m_outputAllocator;
    int unk10;
    int m_workBitCount;
    int unk18;
    int m_finalBitCount;
    KDTree m_kdTree;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    UmbraTreeNode** m_trees;
    int m_numClusters;
    int unk64;
    Array<TileSlot> m_tiles;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    Array<int> m_clusterPortalStarts;
    Array<int> m_tileOrder;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    int unkf0;
    int m_numDataPtrs;
    Array<DataPtr> m_dataPtrs;
    int m_numTileOrder;
    bool m_partial;
    unsigned char unk115;
    unsigned short unk116;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    Array<int> m_prevTileMap;
    unsigned __int64 m_portalCursor;
    Array<RuntimeTomeGenerator::ExternalPortal> m_extPortals;
    Array<int> m_workBits;
    RuntimeStructBuilder m_builder;
    ExtTile* m_extTiles;
    TomeCollection::ErrorCode m_error;
};
}
using namespace Umbra;
bool Umbra_RuntimeStructBuilder_reserveOutput(RuntimeStructBuilder* builder, Allocator* a, unsigned __int64 size);
bool Umbra_RuntimeTomeGenerator_collectTiles(RuntimeTomeGenerator* gen);
bool Umbra_RuntimeStructBuilder_reserveHeap(RuntimeStructBuilder* builder, unsigned __int64 size, unsigned __int64 alignment);
// @f4-second-body 0x1428e4800
inline UmbraTomeHeader* Umbra_RuntimeStructBuilder_beginStruct_Umbra_ImpTome(RuntimeStructBuilder* builder, DataPtr* out)
{
    unsigned int start = builder->m_stack[builder->m_depth].end;
    HeapBlock& block = builder->m_blocks.m_array[builder->m_blocks.m_size - 1];
    unsigned char* p = block.cur;
    memset(p, 0, 0x150);
    block.cur += 0x150;
    out->offset = builder->m_stack[builder->m_depth].end - builder->m_stack[builder->m_depth].start;
    builder->m_stack[builder->m_depth].end += 0x150;
    unsigned int end = builder->m_stack[builder->m_depth].end;
    builder->m_depth++;
    builder->m_stack[builder->m_depth].start = start;
    builder->m_stack[builder->m_depth].end = end;
    return (UmbraTomeHeader*)p;
}
void* Umbra_RuntimeStructBuilder_allocOutput(RuntimeStructBuilder* builder, DataPtr* field, unsigned __int64 size);
bool Umbra_RuntimeTomeGenerator_generateHeader(RuntimeTomeGenerator* gen, UmbraTomeHeader* tome, RuntimeTomeGenerator::Result& out,
                   const RuntimeTomeGenerator::Result* prev);
bool Umbra_Array_unsigned_int_reset(Array<unsigned int>* a, int size);
void Umbra_RuntimeTomeGenerator_findNeighbors(RuntimeTomeGenerator* gen, Array<int>* neighbours, KDTree* tree, int depth, AABB* bounds,
                   int tile);
void Umbra_RuntimeTomeGenerator_generatePortals(RuntimeTomeGenerator* gen, int tile, Array<int>* neighbours,
                   const RuntimeTomeGenerator::Result* prev, int* numPortals);
void Umbra_RuntimeTomeGenerator_combineHierarchyPortals(RuntimeTomeGenerator* gen, int tile);
void Umbra_RuntimeTomeGenerator_makeNeighborBitvector(RuntimeTomeGenerator* gen, int tile, Array<int>* neighbours, bool external,
                   Array<unsigned int>* bits, const RuntimeTomeGenerator::Result* prev);
bool Umbra_RuntimeTomeGenerator_outputExternalPortals(RuntimeTomeGenerator* gen, ExtTile* ext, int numPortals, int tile,
                   const RuntimeTomeGenerator::Result* prev, Array<unsigned int>* bits, int portalCount);
void* Umbra_RuntimeTomeGenerator_generateEmptyTile(RuntimeTomeGenerator* gen, DataPtr* slot, AABB& bounds, int index);
void Umbra_RuntimeTomeGenerator_copyLeafPortals(RuntimeTomeGenerator* gen, int tile, int index, int depth, Array<unsigned int>* bits,
                   int* numPortals);
void Umbra_RuntimeTomeGenerator_combineClusterPortals(RuntimeTomeGenerator* gen, int cluster, int portal);
void Umbra_RuntimeTomeGenerator_outputClusterPortals(RuntimeTomeGenerator* gen, int cluster);
struct UmbraPrevTome {
    unsigned char unk00[0x2c];
    unsigned int m_numBits;
};
// Umbra::RuntimeTomeGenerator::buildTome  // src: PDB 1.10.155
TomeCollection::ErrorCode RuntimeTomeGenerator::buildTome(Result& result, const Result* prev,
                                                          unsigned __int64 heapSize)
{
    m_builder.init(m_allocator);
    // Q14: the reference and the flag are shaped for the bytes
    const unsigned __int64& size = heapSize;
    bool ok = true;
    if (size)
        ok = Umbra_RuntimeStructBuilder_reserveOutput(&m_builder, m_outputAllocator, size);
    if (!ok)
        return TomeCollection::ERROR_OUT_OF_MEMORY;
    result.m_size.m_used = 0;
    result.m_size.m_numClusters = 0;
    result.m_tome = 0;
    result.m_capacity = 0;
    result.m_allocator = 0;
    if (!Umbra_RuntimeTomeGenerator_collectTiles(this))
        return m_error;
    if (!Umbra_RuntimeStructBuilder_reserveHeap(&m_builder, 0x150, 0x10000)) {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return TomeCollection::ERROR_OUT_OF_MEMORY;
    }
    DataPtr tomePtr;
    UmbraTomeHeader* tome = Umbra_RuntimeStructBuilder_beginStruct_Umbra_ImpTome(&m_builder, &tomePtr);
    m_builder.m_building = 0;
    if (!Umbra_RuntimeTomeGenerator_generateHeader(this, tome, result, prev)) {
        m_builder.abortStruct();
        result.m_size.m_used = 0;
        result.m_size.m_numClusters = 0;
        result.m_tome = 0;
        result.m_capacity = 0;
        result.m_allocator = 0;
        return m_error;
    }
    m_workBits.setAllocator(m_allocator);
    m_extPortals.setAllocator(m_allocator);
    if (!m_workBits.reset(m_workBitCount) || !m_extPortals.reset(0x200)) {
        m_builder.abortStruct();
        result.m_size.m_used = 0;
        result.m_size.m_numClusters = 0;
        result.m_tome = 0;
        result.m_capacity = 0;
        result.m_allocator = 0;
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return TomeCollection::ERROR_OUT_OF_MEMORY;
    }
    m_extPortals.reset(0);
    if (!Umbra_RuntimeStructBuilder_reserveHeap(&m_builder, m_numTileOrder * sizeof(ImpTile*) + 16, 0x10000)) {
        m_builder.abortStruct();
        result.m_size.m_used = 0;
        result.m_size.m_numClusters = 0;
        result.m_tome = 0;
        result.m_capacity = 0;
        result.m_allocator = 0;
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return TomeCollection::ERROR_OUT_OF_MEMORY;
    }
    {
        ImpTile** tiles = (ImpTile**)Umbra_RuntimeStructBuilder_allocOutput(&m_builder, &tome->m_tiles, m_numTileOrder * sizeof(ImpTile*));
        m_builder.m_building = 0;
        m_portalCursor = 0;
        // Q14: named reference shaped for the bytes
        Array<DataPtr>& dataPtrs = m_dataPtrs;
        dataPtrs.setAllocator(m_allocator);
        Array<unsigned int> bits(m_allocator);
        Array<int> neighbours(m_allocator);
        if (!m_dataPtrs.reset(m_numDataPtrs) || !Umbra_Array_unsigned_int_reset(&bits, 4) || !neighbours.reset(16)) {
            m_builder.abortStruct();
            result.m_size.m_used = 0;
            result.m_size.m_numClusters = 0;
            result.m_tome = 0;
            result.m_capacity = 0;
            result.m_allocator = 0;
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return TomeCollection::ERROR_OUT_OF_MEMORY;
        }
        for (int i = 0; i < m_numTileOrder; i++) {
            int tile = m_tileOrder[i];
            ImpTile*& tileOut = tiles[i];
            tileOut = 0;
            if (tile < 0)
                continue;
            if (tile < m_tiles.getSize() && !(m_tiles[tile].m_tile->m_flags & 1))
                continue;
            memset(m_workBits.m_array, 0, m_workBits.m_size * sizeof(int));
            m_extPortals.reset(0);
            neighbours.reset(0);
            AABB bounds;
            if (tile >= m_tiles.getSize() || m_tiles[tile].m_numPortals != 0) {
                int portalCount = 0;
                bounds.setMin(tome->m_aabb.getMin());
                // Q14: named reference shaped for the bytes
                const AABB& box = tome->m_aabb;
                bounds.setMax(box.getMax());
                Umbra_RuntimeTomeGenerator_findNeighbors(this, &neighbours, &m_kdTree, 0, &bounds, tile);
                Umbra_RuntimeTomeGenerator_generatePortals(this, tile, &neighbours, prev, &portalCount);
                Umbra_RuntimeTomeGenerator_combineHierarchyPortals(this, tile);
                Umbra_RuntimeTomeGenerator_makeNeighborBitvector(this, tile, &neighbours, true, &bits, prev);
                int numPortals = tile >= m_tiles.getSize() ? 1 : m_tiles[tile].m_tile->getNumPortals();
                if (!Umbra_RuntimeTomeGenerator_outputExternalPortals(this, &m_extTiles[i], numPortals, tile, prev, &bits, portalCount)) {
                    m_builder.abortStruct();
                    result.m_size.m_used = 0;
                    result.m_size.m_numClusters = 0;
                    result.m_tome = 0;
                    result.m_capacity = 0;
                    result.m_allocator = 0;
                    return m_error;
                }
            }
            if (tile >= m_tiles.getSize()) {
                DataPtr* slot = &m_dataPtrs.m_array[tile - m_tiles.getSize()];
                tileOut = (ImpTile*)Umbra_RuntimeTomeGenerator_generateEmptyTile(this, slot, getAABBByIndex(bounds, tile), i);
            } else {
                tileOut = m_tiles[tile].m_tile;
            }
            if (!tileOut) {
                m_builder.abortStruct();
                result.m_size.m_used = 0;
                result.m_size.m_numClusters = 0;
                result.m_tome = 0;
                result.m_capacity = 0;
                result.m_allocator = 0;
                return m_error;
            }
        }
        neighbours.reset(0);
        for (int i = 0; i < m_numTileOrder; i++) {
            int tile = m_tileOrder[i];
            if (tile < 0 || tile >= m_tiles.getSize() || (m_tiles[tile].m_tile->m_flags & 1))
                continue;
            int portalCount = 0;
            memset(m_workBits.m_array, 0, m_workBits.m_size * sizeof(int));
            m_extPortals.reset(0);
            if (prev && m_prevTileMap.m_size != 0 && m_prevTileMap.m_array[i] != -1) {
                unsigned int numBits = ((const UmbraPrevTome*)prev->m_tome)->m_numBits;
                if (!Umbra_Array_unsigned_int_reset(&bits, ((int)(numBits >> 5) + 31) >> 5)) {
                    m_builder.abortStruct();
                    result.m_size.m_used = 0;
                    result.m_size.m_numClusters = 0;
                    result.m_tome = 0;
                    result.m_capacity = 0;
                    result.m_allocator = 0;
                    m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
                    return TomeCollection::ERROR_OUT_OF_MEMORY;
                }
                memset(bits.m_array, 0, bits.m_size * 4);
            } else {
                Umbra_Array_unsigned_int_reset(&bits, 0);
            }
            Umbra_RuntimeTomeGenerator_copyLeafPortals(this, tile, i, 0, &bits, &portalCount);
            if (!Umbra_RuntimeTomeGenerator_outputExternalPortals(this, &m_extTiles[i], m_tiles[tile].m_tile->getNumPortals(), tile, prev, &bits,
                portalCount)) {
                m_builder.abortStruct();
                result.m_size.m_used = 0;
                result.m_size.m_numClusters = 0;
                result.m_tome = 0;
                result.m_capacity = 0;
                result.m_allocator = 0;
                return m_error;
            }
            tiles[i] = m_tiles[tile].m_tile;
        }
        m_workBits.reset(m_finalBitCount);
        if (!Umbra_RuntimeStructBuilder_reserveHeap(&m_builder, (m_numClusters + 1) * sizeof(int) * 2 + 32, 0x10000)) {
            m_builder.abortStruct();
            result.m_size.m_used = 0;
            result.m_size.m_numClusters = 0;
            result.m_tome = 0;
            result.m_capacity = 0;
            result.m_allocator = 0;
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return TomeCollection::ERROR_OUT_OF_MEMORY;
        }
        int* clusterStarts = (int*)Umbra_RuntimeStructBuilder_allocOutput(&m_builder, &tome->m_clusterStarts, (m_numClusters + 1) * sizeof(int));
        int* portalStarts =
            (int*)Umbra_RuntimeStructBuilder_allocOutput(&m_builder, &tome->m_clusterPortalStarts, (m_numClusters + 1) * sizeof(int));
        m_builder.m_building = 0;
        int numPortals = 0;
        int numClusterPortals = 0;
        for (int c = 0; c < m_numClusters; c++) {
            memset(m_workBits.m_array, 0, m_workBits.m_size * sizeof(int));
            m_extPortals.reset(0);
            for (int p = m_clusterPortalStarts[c]; p < m_clusterPortalStarts[c] + m_trees[c]->getNumExtPortals(); p++)
                Umbra_RuntimeTomeGenerator_combineClusterPortals(this, c, p);
            Umbra_RuntimeTomeGenerator_outputClusterPortals(this, c);
            clusterStarts[c] = numPortals;
            portalStarts[c] = numClusterPortals;
            numPortals += m_trees[c]->m_numPortals;
            UmbraTreeNode* tree = m_trees[c];
            int treePortals;
            if (tree->m_hasChildren) {
                const int* childStarts = (const int*)((const unsigned char*)tree + tree->m_childStarts);
                treePortals = childStarts[tree->m_lastChild];
            } else {
                const ClusterPortalBlock* blocks =
                    (const ClusterPortalBlock*)((const unsigned char*)tree + tree->m_portalBlocks);
                ClusterPortalBlock last = blocks[tree->m_numPortals - 1];
                treePortals = last.m_range.m_start + last.m_range.m_count;
            }
            int extPortals = m_extPortals.m_size;
            numClusterPortals += extPortals + treePortals;
        }
        clusterStarts[m_numClusters] = numPortals;
        portalStarts[m_numClusters] = numClusterPortals;
        m_workBits.reset(0);
        m_extPortals.reset(0);
        tome->m_size = m_builder.popBlock();
        unsigned char* data = m_builder.finish(m_outputAllocator);
        if (!data) {
            result.m_size.m_used = 0;
            result.m_size.m_numClusters = 0;
            result.m_tome = 0;
            result.m_capacity = 0;
            result.m_allocator = 0;
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return TomeCollection::ERROR_OUT_OF_MEMORY;
        }
        void** outTiles = (void**)((UmbraTomeHeader*)data)->m_tiles.getPtr(data);
        for (int i = 0; i < m_numTileOrder; i++) {
            int tile = m_tileOrder[i];
            if (tile >= m_tiles.getSize()) {
                DataPtr ptr = m_dataPtrs.m_array[tile - m_tiles.getSize()];
                outTiles[i] = ptr.getPtr(data);
            }
        }
        result.m_allocator = m_outputAllocator;
        result.m_tome = data;
        result.m_size.m_numClusters = m_numClusters;
        if (m_partial)
            m_error = TomeCollection::ERROR_ALREADY_EXISTS;
        return m_error;
    }
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_buildTome

// @f4 0x1428e76d0
namespace ns_Umbra_RuntimeTomeGenerator_collectTiles {
namespace Umbra {

class Allocator
{
public:
    virtual ~Allocator() {}
    virtual void* allocate(size_t size, const char* info) = 0;
    virtual void deallocate(void* ptr) = 0;
};

class OutOfMemoryException
{
};

Allocator* getAllocator(); // Umbra::getAllocator (src: PDB 1.10.155)

template <typename T>
class Array
{
public:
    bool reset(int count);
    bool pushBack(const T& value);
    bool resize(int count) { return update(count, true, false, false); }
    int getSize() const { return size; }
    T& operator[](int index) { return data[index]; }
    void setAllocator(Allocator* newAllocator)
    {
        allocator = newAllocator;
        if (!allocator)
            allocator = getAllocator();
    }

    Allocator* allocator;
    T* data;
    int capacity;
    int size;

private:
    bool update(int count, bool keepData, bool zeroNew, bool shrink);
};

struct ImpTome
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038,
    unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078,
    unk080, unk088; // +0x00
    int entryCount;
    int unk094; // +0x94
    uint64_t unk098; // +0x98
    uint32_t entriesOffset;

    const char* dataAt(size_t offset) const {
        return reinterpret_cast<const char*>(this) + offset;
    }
};

class RuntimeTomeGenerator
{
public:
    struct TileLocation
    {
        int tome;
        int index;
        int minLevel;
        int maxLevel;
        int lodLevel;
    };

    struct GeneratorTile
    {
        const void* source;
        TileLocation location;
        uint64_t unknown020;
        uint64_t unknown028;
    };

    struct EmptyTile
    {
        uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    };

    struct Estimate
    {
        uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038,
        unk040;
    };

private:
    char collectTiles();

    Allocator* allocator;
    uint64_t unk008;
    Estimate estimate;
    ImpTome** impTomes;
    int impTomeCount;
    int unk064;
    Array<GeneratorTile> generatorTiles;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8;
    Array<int> tileIndexes;
    Array<int> tileStarts;
    Array<EmptyTile> emptyTiles;
    uint64_t unk0F8, unk100, unk108, unk110, unk118, unk120, unk128, unk130,
    unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170,
    unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0,
    unk1B8, unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0,
    unk1F8, unk200, unk208, unk210, unk218, unk220, unk228, unk230,
    unk238, unk240, unk248, unk250, unk258, unk260;
    // The failure codes distinguish a bad input from the special status returned as 2.
    enum Failure { ALLOCATION_FAILED = 1, INVALID_TOME = 2, TOME_STATUS_2 = 4 };
    int status;
};

int checkStatus(const ImpTome* tome, bool flag); // Umbra::checkStatus (src: PDB 1.10.155)
void Umbra_RuntimeTomeGenerator_estimateTome(ImpTome* const* tomes, int tomeCount, const Array<RuntimeTomeGenerator::GeneratorTile>& tiles, RuntimeTomeGenerator::Estimate& estimateOut); // RuntimeTomeGenerator::estimateTome (src: PDB 1.10.155)

// src: Reasoned name from the generator tile array, tome status checks and size estimate.
char RuntimeTomeGenerator::collectTiles()
{
    static_assert(sizeof(GeneratorTile) == 0x30, "tile stride");
    static_assert(offsetof(ImpTome, entryCount) == 0x90, "entry count");
    static_assert(offsetof(ImpTome, entriesOffset) == 0xa0, "relative offsets");
    static_assert(offsetof(RuntimeTomeGenerator, impTomes) == 0x58, "sources");
    static_assert(offsetof(RuntimeTomeGenerator, generatorTiles) == 0x68, "output tiles");
    static_assert(offsetof(RuntimeTomeGenerator, tileIndexes) == 0xb0, "first tile per tome");
    static_assert(offsetof(RuntimeTomeGenerator, tileStarts) == 0xc8, "tile starts");
    static_assert(offsetof(RuntimeTomeGenerator, emptyTiles) == 0xe0, "empty tiles");
    static_assert(offsetof(RuntimeTomeGenerator, status) == 0x268, "failure status");

    Array<GeneratorTile>& tiles = generatorTiles;
    ImpTome** const& sources = impTomes;
    tileIndexes.setAllocator(allocator);
    tileIndexes.reset(0);

    generatorTiles.setAllocator(allocator);
    if (!generatorTiles.reset(impTomeCount))
    {
        status = ALLOCATION_FAILED;
        return false;
    }
    generatorTiles.reset(0);

    for (int i = 0; i < impTomeCount; ++i)
    {
        Array<GeneratorTile>& tilesPush = generatorTiles;
        if (!sources[i])
        {
            status = INVALID_TOME;
            return false;
        }
        int result = checkStatus(sources[i], false);
        if (result == 2)
        {
            status = TOME_STATUS_2;
            return false;
        }
        if (result != 0)
        {
            status = INVALID_TOME;
            return false;
        }

        const ImpTome* source = sources[i];
        const int entryCount = source->entryCount;
        struct { uint32_t rz_v; } entriesOffset = { source->entriesOffset };
        if (!tileIndexes.pushBack(tilesPush.getSize()))
        {
            status = ALLOCATION_FAILED;
            return false;
        }
        int entryIndex = 0;
        if (entryCount > 0)
        {
        const uint32_t* entries = reinterpret_cast<const uint32_t*>(source->dataAt(entriesOffset.rz_v));
            while (entryCount > entryIndex)
            {
            struct { uint32_t rz_v; } offset = { *entries };
            GeneratorTile tile;
            // Q14: Test the stored 32-bit offset.rz_v before adding it to the current base.
            tile.source = static_cast<uint32_t>(offset.rz_v) == 0 ? nullptr : sources[i]->dataAt(offset.rz_v);
            tile.location.tome = 0;
            tile.location.minLevel = -1;
            tile.location.maxLevel = 63;
            tile.location.lodLevel = 63;
            tile.location.index = entryIndex;
            tile.unknown020 = 0;
            tile.unknown028 = 0;
            const int tileIndex = tiles.size;
            tiles.resize(tileIndex + 1);
            tiles.data[tileIndex] = tile;
            ++entries;
            ++entryIndex;
            }
        }
    }

    Umbra_RuntimeTomeGenerator_estimateTome(impTomes, impTomeCount, tiles, estimate);

    Array<int>& starts = tileStarts;
    starts.setAllocator(allocator);
    // Reserve for the collected tiles, then empty the array without discarding capacity.
    starts.reset(tiles.getSize());
    if (starts.capacity < 0)
    {
        int* block = static_cast<int*>(starts.allocator->allocate(16, 0));
        if (!block)
            throw OutOfMemoryException();
        block[0] = 0;
        starts.capacity = 0;
        int* data = block + 4;
        if (data)
        {
            if (starts.data)
                starts.allocator->deallocate(starts.data - 4);
            starts.data = data;
        }
    }
    starts.size = 0;

    emptyTiles.setAllocator(allocator);
    emptyTiles.reset(0);
    return true;
}

} // namespace Umbra
}   // namespace ns_Umbra_RuntimeTomeGenerator_collectTiles

// @f4 0x1428e79f0
#pragma push_macro("BUILD_PORTAL_LINK")
#pragma push_macro("SIMDCompareGT32")
#pragma push_macro("SIMDFloatToInt")
#pragma push_macro("SIMDIntToFloat")
#pragma push_macro("SIMDMax32")
#pragma push_macro("SIMDMin32")
#pragma push_macro("SIMDMultiply")
#pragma push_macro("SIMDMultiplyAdd")
#pragma push_macro("SIMDSelect32")
#pragma push_macro("SIMDStoreAligned32")
#pragma push_macro("SIMDSub")
#pragma push_macro("UMBRA_ALIGNED")
#pragma push_macro("UMBRA_ASSERT")
#pragma push_macro("UMBRA_ATTRIBUTE_ALIGNED")
#pragma push_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma push_macro("UMBRA_FORCE_INLINE")
#pragma push_macro("UMBRA_INLINE")
#pragma push_macro("getFaceAxis")
namespace ns_Umbra_RuntimeTomeGenerator_combineClusterPortals {
extern const __m128 Umbra_RuntimeTomeGenerator_copyLeafPortals_data;

namespace Umbra
{

typedef uint8_t  UINT8;
typedef uint16_t UINT16;
typedef uint32_t UINT32;
typedef int32_t  INT32;

#define UMBRA_FORCE_INLINE __forceinline
#define UMBRA_INLINE __inline
#define UMBRA_ASSERT(x) ((void)0)
#define UMBRA_ALIGNED(X) __declspec(align(X))
#define UMBRA_ATTRIBUTE_ALIGNED(X, T) UMBRA_ALIGNED(X) T
#define UMBRA_ATTRIBUTE_ALIGNED16(T) UMBRA_ALIGNED(16) T

template <class T> static inline const T& min2(const T& a, const T& b) { return a <= b ? a : b; }
template <class T> static inline const T& max2(const T& a, const T& b) { return a >= b ? a : b; }

enum Axis
{
    AXIS_X = 0,
    AXIS_Y = 1,
    AXIS_Z = 2
};

enum Face
{
    FACE_NEGATIVE_X = 0,
    FACE_POSITIVE_X = 1,
    FACE_NEGATIVE_Y = 2,
    FACE_POSITIVE_Y = 3,
    FACE_NEGATIVE_Z = 4,
    FACE_POSITIVE_Z = 5
};

#define BUILD_PORTAL_LINK(face, outside, user, hierarchy, slot) ((face) << 29 | (outside) << 28 | (user) << 27 | (hierarchy) << 26 | (slot))
#define getFaceAxis(face) ((Umbra::Axis)(((face) >> 1) & 3))

typedef __m128  SIMDRegister;
typedef __m128i SIMDRegister32;

#define SIMDSub(a, b) _mm_sub_ps(a, b)
#define SIMDMultiply(a, b) _mm_mul_ps(a, b)
#define SIMDMultiplyAdd(a, b, c) _mm_add_ps(_mm_mul_ps(a, b), c)
#define SIMDCompareGT32(a, b) _mm_cmpgt_epi32(a, b)
#define SIMDSelect32(a, b, c) _mm_or_si128(_mm_andnot_si128(c, a), _mm_and_si128(b, c))
#define SIMDMin32(a, b) SIMDSelect32(a, b, SIMDCompareGT32(a, b))
#define SIMDMax32(a, b) SIMDSelect32(b, a, SIMDCompareGT32(a, b))
#define SIMDStoreAligned32(a, dst) _mm_store_si128((__m128i*)(dst), (a))
#define SIMDIntToFloat(v) _mm_cvtepi32_ps(v)
#define SIMDFloatToInt(v) _mm_cvttps_epi32(v)

UMBRA_FORCE_INLINE SIMDRegister32 SIMDLoad32(int a, int b, int c, int d)
{
    return _mm_set_epi32(d, c, b, a);
}

UMBRA_FORCE_INLINE int SIMDCompareGTTestAny32(const SIMDRegister32& a, const SIMDRegister32& b)
{
    return _mm_movemask_epi8(SIMDCompareGT32(a, b));
}

class Allocator;
class TomeContext;

class Base
{
public:
    Base(Allocator* heap = 0) : m_heap(heap) {}
protected:
    Allocator* m_heap;
};

template <class T>
class Array : public Base
{
public:
    UMBRA_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    UMBRA_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    UMBRA_FORCE_INLINE int getSize(void) const { return m_size; }
    bool pushBack(const T& element);

private:
    T*  m_data;
    int m_allocated;
    int m_size;
};

class Vector2i
{
public:
    enum Empty { NO_INIT };
    int32_t i, j;

    UMBRA_FORCE_INLINE Vector2i(Empty) {}
    UMBRA_FORCE_INLINE Vector2i(void) : i(0), j(0) {}
    UMBRA_FORCE_INLINE Vector2i(const Vector2i& s) : i(s.i), j(s.j) {}
    UMBRA_FORCE_INLINE Vector2i(int ci, int cj) : i(ci), j(cj) {}
    UMBRA_FORCE_INLINE const int32_t& operator[](int n) const { return (&i)[n]; }
    UMBRA_FORCE_INLINE int32_t& operator[](int n) { return (&i)[n]; }
};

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

UMBRA_FORCE_INLINE Vector3 operator-(const Vector3& v1, const Vector3& v2)
{
    return Vector3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

class Vector4
{
public:
    float x, y, z, w;

    UMBRA_FORCE_INLINE Vector4(void) : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    UMBRA_FORCE_INLINE Vector4(float cx, float cy, float cz, float cw) : x(cx), y(cy), z(cz), w(cw) {}
    UMBRA_FORCE_INLINE Vector4(const Vector4& s) : x(s.x), y(s.y), z(s.z), w(s.w) {}
};

class Vector4i
{
public:
    int32_t i, j, k, l;

    UMBRA_FORCE_INLINE Vector4i(void) : i(0), j(0), k(0), l(0) {}
    UMBRA_FORCE_INLINE Vector4i(const Vector4i& s) : i(s.i), j(s.j), k(s.k), l(s.l) {}
    UMBRA_FORCE_INLINE Vector4i(int ci, int cj, int ck, int cl) : i(ci), j(cj), k(ck), l(cl) {}
};

template <typename VectorT, typename Elem>
class RectBase
{
private:
    VectorT m_min;
    VectorT m_max;

public:
    enum Empty { NO_INIT };

    UMBRA_FORCE_INLINE RectBase(Empty) : m_min(VectorT::NO_INIT), m_max(VectorT::NO_INIT) {}
    UMBRA_FORCE_INLINE RectBase(void) : m_min(INT_MAX, INT_MAX), m_max(-INT_MAX, -INT_MAX) {}
    UMBRA_FORCE_INLINE RectBase(const RectBase& s) : m_min(s.m_min), m_max(s.m_max) {}
    UMBRA_FORCE_INLINE RectBase(const VectorT& mn, const VectorT& mx) { set(mn, mx); }
    UMBRA_FORCE_INLINE void set(const VectorT& mn, const VectorT& mx) { m_min = mn; m_max = mx; }
    UMBRA_FORCE_INLINE void setMin(int i, Elem f) { m_min[i] = f; }
    UMBRA_FORCE_INLINE void setMax(int i, Elem f) { m_max[i] = f; }
    UMBRA_FORCE_INLINE const VectorT& getMin(void) const { return m_min; }
    UMBRA_FORCE_INLINE const VectorT& getMax(void) const { return m_max; }
};

typedef RectBase<Vector2i, int> Recti;

class AABB
{
private:
    Vector3 m_min;
    Vector3 m_max;

public:
    enum Empty { NO_INIT };

    UMBRA_FORCE_INLINE AABB(Empty) : m_min(Vector3::NO_INIT), m_max(Vector3::NO_INIT) {}
    UMBRA_FORCE_INLINE AABB(void) : m_min(FLT_MAX, FLT_MAX, FLT_MAX), m_max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    UMBRA_FORCE_INLINE AABB(const AABB& s) : m_min(s.m_min), m_max(s.m_max) {}
    UMBRA_FORCE_INLINE AABB(const Vector3& mn, const Vector3& mx) { set(mn, mx); }
    UMBRA_FORCE_INLINE void set(const Vector3& mn, const Vector3& mx) { m_min = mn; m_max = mx; }
    UMBRA_FORCE_INLINE const Vector3& getMin(void) const { return m_min; }
    UMBRA_FORCE_INLINE const Vector3& getMax(void) const { return m_max; }
    UMBRA_FORCE_INLINE Vector3 getDimensions(void) const { return m_max - m_min; }

    UMBRA_FORCE_INLINE Vector4 getFaceRect(int face) const
    {
        int axis = face >> 1;
        Vector4 r;
        r.x = m_min[(axis + 1) % 3];
        r.y = m_min[(axis + 2) % 3];
        r.z = m_max[(axis + 1) % 3];
        r.w = m_max[(axis + 2) % 3];
        return r;
    }
};

class DataPtr
{
public:
    DataPtr(void) : m_offset(0) {}
    DataPtr(UINT32 ofs) : m_offset(ofs) {}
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

struct PackedAABB
{
    UINT32 mnx_mny;
    UINT32 mnz_mxx;
    UINT32 mxy_mxz;
};

class CellNode
{
public:
    int getClusterIndex(void) const { return clusterIndex; }
    int getClusterCount(void) const { return clusterCount; }

private:
    UINT32     portalIdx;
    UINT32     portalCount;
    UINT32     objIdx;
    UINT32     objCount;
    UINT32     clusterIndex;
    UINT32     clusterCount;
    PackedAABB bounds;
};

class ExtCellNode
{
public:
    int getPortalIndex(void) const { return portalIdx; }
    int getPortalCount(void) const { return portalCount; }

private:
    UINT32 portalIdx;
    UINT32 portalCount;
};

class Portal
{
public:
    Face getFace(void) const { return (Face)(link >> 29); }
    bool isOutside(void) const { return ((link >> 28) & 0x1) ? true : false; }
    bool isHierarchy(void) const { return ((link >> 26) & 0x1) ? true : false; }
    int  getTargetTileIdx(void) const { return link & 0x3FFFFFF; }
    int  getTargetIndex(void) const { return idx_z >> 16; }

    UINT32 link;
    UINT32 idx_z;
    UINT32 xmn_xmx;
    UINT32 ymn_ymx;
};

class ExtTile
{
public:
    int     m_tomeIdx;
    UINT32  m_exitPortalMask;
    DataPtr m_extCells;
    DataPtr m_extPortals;
    int     m_localSlot;
    int     m_pad[3];
};

class ImpTome
{
public:
    AABB getAABB(void) const { return AABB(m_treeMin, m_treeMax); }

private:
    UINT32             m_versionMagic;
    UINT32             m_crc32;
    UINT32             m_size;
    float              m_lodBaseDistance;
    UINT32             m_flags;
    Vector3            m_treeMin;
    Vector3            m_treeMax;
    SerializedTreeData m_tileTree;
};

class ImpTile
{
public:
    enum Flags
    {
        TILEFLAG_ISLEAF  = (1 << 0),
        TILEFLAG_ISEMPTY = (1 << 1)
    };

    UINT32         getFlags(void) const { return ((UINT32)m_sizeAndFlags) & 0xFF; }
    bool           isLeaf(void) const { return (getFlags() & TILEFLAG_ISLEAF) != 0; }
    const Vector3& getTreeMin(void) const { return m_treeMin; }
    const Vector3& getTreeMax(void) const { return m_treeMax; }
    int            getNumCells(void) const { return ((UINT32)m_numCellsAndClusters) & 0xFFFF; }
    DataArray      getCellNodes(void) const { return DataArray(this, m_cells, sizeof(CellNode), getNumCells()); }

private:
    Vector3            m_treeMin;
    Vector3            m_treeMax;
    SerializedTreeData m_viewTree;
    int                m_sizeAndFlags;
    float              m_portalExpand;
    int                m_numCellsAndClusters;
    DataPtr            m_cells;
    DataPtr            m_portals;
    DataPtr            m_bsp;
    int                m_numBspNodes;
    DataPtr            m_planes;
    int                m_numPlanes;
};

class KDTree
{
private:
    UINT32        m_numNodes;
    const UINT32* m_data;
    const UINT32* m_lut;
    DataArray     m_splitValues;
};

class RuntimeStructBuilder
{
private:
    struct HeapBlock;
    struct MemEntry
    {
        UINT32 base;
        UINT32 cur;
    };

    Allocator*       m_allocator;
    MemEntry         m_stack[16];
    int              m_stackPos;
    bool             m_inHeap;
    bool             m_reservedOutput;
    Array<HeapBlock> m_blocks;
};

class RuntimeTomeGenerator
{
public:
    struct ExternalPortal
    {
        UINT32 link;
        UINT32 idx_z;
        Recti  rect;
        int    next;
    };

private:
    struct Estimate
    {
        int numTargets;
        int numMaxCells;
        int numGates;
        int numMaxClusters;
    };

    struct GeneratorTile
    {
        const ImpTile* m_tile;
        int            m_slot;
        int            m_local;
        int            m_parentTile;
        int            m_borderMask;
        int            m_exitPortalMask;
        ExtCellNode*   m_extCells;
        Portal*        m_extPortals;
    };

    struct EmptyTile;
    typedef Array<GeneratorTile> TileArray;

    void       combineClusterPortals(int input, int leafIndex);
    bool       isEmpty(int inputIndex) { return inputIndex >= m_tiles.getSize(); }
    inline int getCluster(int index, int cell);

    Allocator*            m_mainAllocator;
    Allocator*            m_resultAllocator;
    Estimate              m_estimate;
    KDTree                m_topLevelTree;
    UINT32                m_flags;
    const ImpTome**       m_tomes;
    int                   m_numTomes;
    TileArray             m_tiles;
    AABB                  m_minBounds;
    AABB                  m_bounds;
    Array<int>            m_leafStarts;
    Array<int>            m_slotToIndex;
    Array<EmptyTile>      m_emptyTiles;
    Array<DataPtr>        m_emptySlotOfs;
    int                   m_numSlots;
    bool                  m_missingMatchingData;
    KDTree                m_defaultTree;
    Array<int>            m_oldNewTileMap;
    Array<int>            m_newOldTileMap;
    int                   m_connectedFaces;
    int                   m_prematchedFaces;
    Array<ExternalPortal> m_extPortals;
    Array<int>            m_cellPortalHeads;
    RuntimeStructBuilder  m_builder;
    TomeContext*          m_tomeContexts;
    ExtTile*              m_extTiles;
    int                   m_errorCode;
};

static inline Recti fixedPoint(const Vector4& rect, const AABB& bounds, int axisX, int axisY)
{
    Vector3 dim = bounds.getDimensions();
    float xmn = (rect.x - bounds.getMin()[axisX]) / dim[axisX];
    float xmx = (rect.z - bounds.getMin()[axisX]) / dim[axisX];
    float ymn = (rect.y - bounds.getMin()[axisY]) / dim[axisY];
    float ymx = (rect.w - bounds.getMin()[axisY]) / dim[axisY];

    return Recti(Vector2i((int)(xmn * 65535.f), (int)(ymn * 65535.f)),
                 Vector2i((int)(xmx * 65535.f), (int)(ymx * 65535.f)));
}

static inline Recti fixedPoint(const Vector4& rect, const AABB& bounds, int face)
{
    int axis = getFaceAxis(face);
    int axisX = (axis + 1) % 3;
    int axisY = (axis + 2) % 3;

    return fixedPoint(rect, bounds, axisX, axisY);
}

inline static void loadSIMDRect(const Recti& rect, SIMDRegister32& mn, SIMDRegister32& mx)
{
    mn = SIMDLoad32(rect.getMin().i, rect.getMin().j, 0, 0);
    mx = SIMDLoad32(rect.getMax().i, rect.getMax().j, 0, 0);
}

inline static void storeSIMDRect(Recti& rect, const SIMDRegister32& mn, const SIMDRegister32& mx)
{
    Vector4i UMBRA_ATTRIBUTE_ALIGNED(16, mn4);
    Vector4i UMBRA_ATTRIBUTE_ALIGNED(16, mx4);
    SIMDStoreAligned32(mn, (int*)&mn4);
    SIMDStoreAligned32(mx, (int*)&mx4);
    rect.set(Vector2i(mn4.i, mn4.j), Vector2i(mx4.i, mx4.j));
}

inline static bool isSIMDRectValid(const SIMDRegister32& mn, const SIMDRegister32& mx)
{
    return !SIMDCompareGTTestAny32(mn, mx);
}

inline static bool testSIMDRectIntersection(const SIMDRegister32& mna, const SIMDRegister32& mxa, const SIMDRegister32& mnb, const SIMDRegister32& mxb)
{
    SIMDRegister32 mn = SIMDMax32(mna, mnb);
    SIMDRegister32 mx = SIMDMin32(mxa, mxb);
    return isSIMDRectValid(mn, mx);
}

static inline void unscaleRect(const Recti& subrect, const Recti& rect, SIMDRegister32& resultMn, SIMDRegister32& resultMx)
{
    SIMDRegister32 subrectMn32, subrectMx32;
    loadSIMDRect(rect, resultMn, resultMx);
    loadSIMDRect(subrect, subrectMn32, subrectMx32);

    SIMDRegister subrectMn = SIMDIntToFloat(subrectMn32);
    SIMDRegister scale = SIMDSub(SIMDIntToFloat(subrectMx32), subrectMn);
    scale = SIMDMultiply(scale, Umbra_RuntimeTomeGenerator_copyLeafPortals_data);
    resultMn = SIMDFloatToInt(SIMDMultiplyAdd(SIMDIntToFloat(resultMn), scale, subrectMn));
    resultMx = SIMDFloatToInt(SIMDMultiplyAdd(SIMDIntToFloat(resultMx), scale, subrectMn));
}

int RuntimeTomeGenerator::getCluster(int index, int cell)
{
    CellNode node;
    m_tiles[index].m_tile->getCellNodes().getElem(node, cell);
    UMBRA_ASSERT(node.getClusterCount() == 0);
    return node.getClusterIndex();
}

} // namespace Umbra

inline static void MergeLinkedRectangles(
    Umbra::Array<Umbra::RuntimeTomeGenerator::ExternalPortal>& portals,
    int& firstHead,
    int lastHead,
    Umbra::UINT32 plink,
    Umbra::UINT32 idx_z,
    Umbra::SIMDRegister32& rectMn,
    Umbra::SIMDRegister32& rectMx)
{
    using namespace Umbra;
    typedef RuntimeTomeGenerator::ExternalPortal ExternalPortal;

    int idx = firstHead;
    while (idx != lastHead)
    {
        if (portals[idx - 1].link == plink &&
            portals[idx - 1].idx_z == idx_z)
        {
            SIMDRegister32 rectMnB, rectMxB;
            loadSIMDRect(portals[idx - 1].rect, rectMnB, rectMxB);

            if (testSIMDRectIntersection(rectMn, rectMx, rectMnB, rectMxB))
            {
                rectMn = SIMDMin32(rectMn, rectMnB);
                rectMx = SIMDMax32(rectMx, rectMxB);
                break;
            }
        }
        idx = portals[idx - 1].next;
    }

    if (idx != lastHead)
    {
        storeSIMDRect(portals[idx - 1].rect, rectMn, rectMx);

        const int cur = idx;

        bool done;
        do
        {
            done = true;

            int* node = &firstHead;

            while (*node != lastHead)
            {
                int idx = *node;

                if (cur != idx &&
                    portals[idx - 1].link == plink &&
                    portals[idx - 1].idx_z == idx_z)
                {
                    SIMDRegister32 rectMnB, rectMxB;
                    loadSIMDRect(portals[idx - 1].rect, rectMnB, rectMxB);

                    if (testSIMDRectIntersection(rectMn, rectMx, rectMnB, rectMxB))
                    {
                        rectMn = SIMDMin32(rectMn, rectMnB);
                        rectMx = SIMDMax32(rectMx, rectMxB);

                        storeSIMDRect(portals[cur - 1].rect, rectMn, rectMx);

                        *node = portals[idx - 1].next;

                        done = false;
                        break;
                    }
                }

                node = &portals[idx - 1].next;
            }
        } while (!done);
    }
    else
    {
        ExternalPortal extPortal;
        extPortal.link  = plink;
        extPortal.idx_z = idx_z;
        storeSIMDRect(extPortal.rect, rectMn, rectMx);
        extPortal.next  = firstHead;
        portals.pushBack(extPortal);

        firstHead = portals.getSize();
    }
}

namespace Umbra
{

// src: reasoned from Umbra::RuntimeTomeGenerator symbol layout
void RuntimeTomeGenerator::combineClusterPortals(int input, int leafIndex)
{
    if (!m_tiles[leafIndex].m_tile || !m_tiles[leafIndex].m_tile->isLeaf() || !m_tiles[leafIndex].m_borderMask)
        return;

    const ImpTile* leafInput = m_tiles[leafIndex].m_tile;

    ExtCellNode* cells = m_tiles[leafIndex].m_extCells;
    if (!cells)
        return;

    Recti UMBRA_ATTRIBUTE_ALIGNED16(rect);
    AABB aabbA = m_tomes[input]->getAABB();
    AABB aabbB = AABB(leafInput->getTreeMin(), leafInput->getTreeMax());

    for (int c = 0; c < leafInput->getNumCells(); c++)
    {
        int currentCluster = getCluster(leafIndex, c);
        Portal* portals = m_tiles[leafIndex].m_extPortals + cells[c].getPortalIndex();

        for (int p = 0; p < cells[c].getPortalCount(); p++)
        {
            if (portals[p].isHierarchy() || portals[p].isOutside())
                continue;

            rect.setMin(0, portals[p].xmn_xmx >> 16);
            rect.setMin(1, portals[p].ymn_ymx >> 16);
            rect.setMax(0, portals[p].xmn_xmx & 0xffff);
            rect.setMax(1, portals[p].ymn_ymx & 0xffff);

            Vector4 rectB  = aabbB.getFaceRect(portals[p].getFace());
            Recti   common = fixedPoint(rectB, aabbA, portals[p].getFace());
            SIMDRegister32 rectMn, rectMx;
            unscaleRect(common, rect, rectMn, rectMx);

            int targetSlot  = portals[p].getTargetTileIdx();
            int targetIndex = m_slotToIndex[targetSlot];

            if (isEmpty(targetIndex))
                continue;

            int targetCluster = getCluster(targetIndex, portals[p].getTargetIndex());
            UINT32 link  = BUILD_PORTAL_LINK(portals[p].getFace(), 0, 0, 0, targetCluster);
            UINT32 idx_z = (m_extTiles[targetSlot].m_tomeIdx << 16) | (portals[p].idx_z & 0xffff);

            MergeLinkedRectangles(m_extPortals, m_cellPortalHeads[currentCluster], 0,
                          link, idx_z, rectMn, rectMx);
        }
    }
}

} // namespace Umbra
}   // namespace ns_Umbra_RuntimeTomeGenerator_combineClusterPortals
#pragma pop_macro("BUILD_PORTAL_LINK")
#pragma pop_macro("SIMDCompareGT32")
#pragma pop_macro("SIMDFloatToInt")
#pragma pop_macro("SIMDIntToFloat")
#pragma pop_macro("SIMDMax32")
#pragma pop_macro("SIMDMin32")
#pragma pop_macro("SIMDMultiply")
#pragma pop_macro("SIMDMultiplyAdd")
#pragma pop_macro("SIMDSelect32")
#pragma pop_macro("SIMDStoreAligned32")
#pragma pop_macro("SIMDSub")
#pragma pop_macro("UMBRA_ALIGNED")
#pragma pop_macro("UMBRA_ASSERT")
#pragma pop_macro("UMBRA_ATTRIBUTE_ALIGNED")
#pragma pop_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma pop_macro("UMBRA_FORCE_INLINE")
#pragma pop_macro("UMBRA_INLINE")
#pragma pop_macro("getFaceAxis")

// @f4 0x1428e8010
namespace ns_Umbra_RuntimeTomeGenerator_combineHierarchyPortals {
struct CellTable {
  char boundsAndOffsets[0x34];
  unsigned short cellCount;
};
struct TileRecord {
  const CellTable *tile;
  int target, cluster, next;
  int metadata[7];
};
struct OtherTile {
  int metadata[6], target, offsets[5];
};
struct Point2i {
  int x, y;
  __m128i vector() const { return _mm_setr_epi32(x, y, 0, 0); }
};
struct PortalTag {
  union {
    struct {
      unsigned target, layer;
    };
    uint64_t packed;
    unsigned short parts[4];
  };
  unsigned low, high;
  bool external() const { return ((target >> 28) & 1) != 0; }
  bool expanded() const { return ((target >> 26) & 1) != 0; }
  unsigned index() const { return static_cast<unsigned>(packed & 0x3ffffff); }
};
struct PortalLink {
  unsigned target, layer;
  Point2i low, high;
  int next;
};
struct RectList {
  void *allocator;
  PortalLink *entries;
  int capacity, count;
};
struct TileBuild {
  char configuration[0x70];
  TileRecord *tiles;
  int tileCapacity, tileCount;
  char cellData[0x50];
  int *targets;
  char targetData[0x10];
  OtherTile *other;
  char tileData[0x90];
  RectList links;
  void *headAllocator;
  int *heads;
  int target(int tile) const {
    if (tile >= tileCount)
      return other[tile - tileCount].target;
    return tiles[tile].target;
  }
};
extern int Umbra_RuntimeTomeGenerator_getParentCell(TileBuild *, int, int, int);
// The merger receives pointers to two writable vectors. The caller copies
// the lower corner into argument storage and binds the upper temporary directly.
extern void MergeLinkedRectangles(RectList *, int &, int, int, int,
                          __m128i, __m128i &&);

// src: child tile traversal and merging of projected portal rectangles
void Umbra_RuntimeTomeGenerator_combineHierarchyPortals(TileBuild *build, int tile) {
  int count = 1;
  if (tile < build->tileCount)
    count = build->tiles[tile].tile->cellCount;
  for (int cell = 0; cell < count; ++cell) {
    int first = build->heads[cell];
    int head = first;
    int link = first;
    while (link) {
      int offset = link - 1;
      PortalTag tag;
      tag.target = build->links.entries[offset].target;
      tag.layer = build->links.entries[offset].layer;
      tag.low = (static_cast<unsigned>(build->links.entries[offset].low.x) << 16) |
                static_cast<unsigned short>(build->links.entries[offset].low.y);
      tag.high = (static_cast<unsigned>(build->links.entries[offset].high.x) << 16) |
                 static_cast<unsigned short>(build->links.entries[offset].high.y);
      if (!tag.external()) {
        if (tag.expanded())
          break;
        int source = build->targets[tag.index()];
        if (source < build->tileCount) {
          const unsigned face = tag.target >> 29;
          int step = 0;
          for (int dest = build->tiles[source].next; dest != -1;
               dest = build->tiles[dest].next) {
            unsigned layer =
                Umbra_RuntimeTomeGenerator_getParentCell(build, source, tag.layer >> 16, step);
            unsigned target = (face << 29) | (1u << 26) | build->target(dest);

            MergeLinkedRectangles(&build->links, head, first, target,
                          (layer << 16) | tag.parts[2],
                          build->links.entries[offset].low.vector(),
                          build->links.entries[offset].high.vector());
            ++step;
          }
        }
      }
      link = build->links.entries[link - 1].next;
    }
    build->heads[cell] = head;
  }
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_combineHierarchyPortals

// @f4 0x1428e83e0
namespace ns_Umbra_RuntimeTomeGenerator_constructInputTree {
struct Vec3 {
    float v[3];
    Vec3() {}
    Vec3(float x, float y, float z) { v[0] = x; v[1] = y; v[2] = z; }
    Vec3(const Vec3& other) { v[0] = other.v[0]; v[1] = other.v[1]; v[2] = other.v[2]; }
    float& operator[](int32_t i) { return v[i]; }
    float operator[](int32_t i) const { return v[i]; }
};
struct AABB {
    Vec3 min; Vec3 max;
    AABB() {}
    AABB(const AABB& other) : min(other.min), max(other.max) {}
    Vec3 GetCenter() const {
        Vec3 c;
        c.v[0] = (min.v[0] + max.v[0]) * 0.5f;
        c.v[1] = (min.v[1] + max.v[1]) * 0.5f;
        c.v[2] = (min.v[2] + max.v[2]) * 0.5f;
        return c;
    }
};

struct SplitData {
    int32_t field00;
    int32_t pad04;
    uint32_t* axes;
    void* field10;
    uint8_t* planeBase;
    uint32_t planeOffset;
    uint32_t pad24;
    int32_t splitCount;

    uint32_t GetAxis(int32_t nodeIndex) const {
        int32_t bitIndex = nodeIndex * 2;
        return (axes[bitIndex >> 5] >> ((nodeIndex & 15) * 2)) & 3;
    }

    float GetSplitPlane(int32_t nodeIndex) const {
        return *reinterpret_cast<const float*>(planeBase + planeOffset + static_cast<int64_t>(nodeIndex) * 4);
    }
};

struct TreeNode {
    uint32_t header;
    int32_t cellId;
};

struct NodeArray {
    void* allocator;
    TreeNode* data;
    int32_t capacity;
    int32_t size;
};

struct TreeBuffer {
    void* field00;
    NodeArray nodes;
    void* field20;
    void* field28;
    int32_t field30;
    int32_t field34;
    int32_t maxIndex;
};

struct NodeWriter {
    TreeBuffer* buffer;
    NodeWriter* parent;
    int32_t index;

    NodeWriter() : buffer(0), parent(0), index(0) {}
};

struct CellInfo {
    uint64_t field00;
    uint64_t field08;
    int32_t parentCell;
    uint32_t faceMask;
    uint32_t maskedFaces;
    uint32_t field1c;
    uint64_t field20;
    uint64_t field28;
};

struct ClusterTree {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint32_t presentOffset;

    const int32_t* GetPresentFlags() const {
        return reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(this) + presentOffset);
    }
};

extern "C" {
int32_t Umbra_KDTree_rank(const SplitData* splitData, int32_t nodeIndex);
void Umbra_RuntimeSpatialSubdivision_Constructor_constructRight(NodeWriter* writer, NodeWriter* outChild);
void Umbra_RuntimeSpatialSubdivision_Constructor_finish(NodeWriter* writer);
bool Umbra_RuntimeSpatialSubdivision_Constructor_kdSplit(NodeWriter* writer, uint32_t axis, float splitPos);
bool Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize(NodeArray* nodes, int32_t newSize);
}

static inline const int32_t& MaxInt(const int32_t& a, const int32_t& b) {
    return (b >= a) ? b : a;
}

struct TreeBuilder {
    uint64_t NodeArray_pBuffer;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    ClusterTree** trees;
    uint64_t field60;
    uint64_t field68;
    CellInfo* cells;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fielda0;
    uint64_t fielda8;
    uint64_t fieldb0;
    int32_t* treeBaseIds;
    uint64_t fieldc0;
    uint64_t fieldc8;
    uint64_t fieldd0;
    uint64_t fieldd8;
    uint64_t fielde0;
    uint64_t fielde8;
    uint64_t fieldf0;
    uint64_t fieldf8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    uint64_t field170;
    uint64_t field178;
    uint64_t field180;
    uint64_t field188;
    uint64_t field190;
    uint64_t field198;
    uint64_t field1a0;
    uint64_t field1a8;
    uint64_t field1b0;
    uint64_t field1b8;
    uint64_t field1c0;
    uint64_t field1c8;
    uint64_t field1d0;
    uint64_t field1d8;
    uint64_t field1e0;
    uint64_t field1e8;
    uint64_t field1f0;
    uint64_t field1f8;
    uint64_t field200;
    uint64_t field208;
    uint64_t field210;
    uint64_t field218;
    uint64_t field220;
    uint64_t field228;
    uint64_t field230;
    uint64_t field238;
    uint64_t field240;
    uint64_t field248;
    uint64_t field250;
    uint64_t field258;
    uint64_t field260;
    int32_t errorFlag;

    bool Umbra_RuntimeTomeGenerator_constructInputTree(
        NodeWriter* writer,
        int32_t treeIndex,
        const SplitData* splitData,
        int32_t nodeIndex,
        const AABB* bounds,
        int32_t parentCellIndex,
        uint32_t faceMask,
        uint32_t filterMask);
};

bool TreeBuilder::Umbra_RuntimeTomeGenerator_constructInputTree(
    NodeWriter* writer,
    int32_t treeIndex,
    const SplitData* splitData,
    int32_t nodeIndex,
    const AABB* bounds,
    int32_t parentCellIndex,
    uint32_t faceMask,
    uint32_t filterMask)
{
    if (!writer->buffer) {
        errorFlag = 1;
        return false;
    }

    uint32_t axis = splitData->GetAxis(nodeIndex);
    if (axis == 3) {
        int32_t cellId = treeBaseIds[treeIndex] + nodeIndex;
        writer->buffer->nodes.data[writer->index].header = static_cast<uint32_t>(cellId * 4) | 2;
        writer->buffer->maxIndex = MaxInt(writer->buffer->maxIndex, writer->index);
        writer->buffer->nodes.data[writer->index].cellId = cellId;

        cells[cellId].parentCell = parentCellIndex;
        cells[cellId].faceMask = faceMask;
        cells[cellId].maskedFaces = faceMask & filterMask;

        Umbra_RuntimeSpatialSubdivision_Constructor_finish(writer);
        return true;
    }

    AABB leftBounds = *bounds;
    AABB rightBounds = *bounds;
    uint32_t leftFaceMask = faceMask & ~(1u << (axis * 2 + 1));
    uint32_t rightFaceMask = faceMask & ~(1u << (axis * 2));

    if (nodeIndex < splitData->splitCount) {
        float splitPos = splitData->GetSplitPlane(nodeIndex);
        leftBounds.max[axis] = splitPos;
        rightBounds.min[axis] = splitPos;
        if (!Umbra_RuntimeSpatialSubdivision_Constructor_kdSplit(writer, axis, splitPos)) {
            errorFlag = 1;
            return false;
        }
    } else {
        leftBounds.max[axis] = bounds->GetCenter()[axis];
        rightBounds.min[axis] = bounds->GetCenter()[axis];
        writer->buffer->nodes.data[writer->index].header = (axis * 4) | 1;
        writer->buffer->maxIndex = MaxInt(writer->buffer->maxIndex, writer->index);
    }

    int32_t nextParentId;
    if (trees[treeIndex]->GetPresentFlags()[nodeIndex] != 0) {
        int32_t cellId = treeBaseIds[treeIndex] + nodeIndex;
        writer->buffer->nodes.data[writer->index].cellId = cellId;
        nextParentId = cellId;
        cells[cellId].parentCell = parentCellIndex;
        cells[cellId].faceMask = faceMask;
        cells[cellId].maskedFaces = faceMask & filterMask;
    } else {
        writer->buffer->nodes.data[writer->index].cellId = -1;
        nextParentId = parentCellIndex;
    }

    NodeWriter childWriter;
    int32_t childIndex = writer->index + 1;
    TreeBuffer* buf = writer->buffer;
    int32_t neededSize = childIndex + 1;
    int32_t oldSize = buf->nodes.size;
    if (oldSize < neededSize) {
        if (!Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize(&buf->nodes, neededSize)) {
            buf = 0;
        } else {
            memset(&buf->nodes.data[oldSize], 0, static_cast<size_t>(buf->nodes.size - oldSize) * 4);
        }
    }
    childWriter.buffer = buf;
    childWriter.parent = writer;
    childWriter.index = childIndex;

    int32_t leftRank = Umbra_KDTree_rank(splitData, nodeIndex);
    if (!Umbra_RuntimeTomeGenerator_constructInputTree(&childWriter, treeIndex, splitData, leftRank * 2 - 1, &leftBounds, nextParentId, leftFaceMask, filterMask)) {
        return false;
    }

    Umbra_RuntimeSpatialSubdivision_Constructor_constructRight(writer, &childWriter);
    int32_t rightRank = Umbra_KDTree_rank(splitData, nodeIndex);
    if (Umbra_RuntimeTomeGenerator_constructInputTree(&childWriter, treeIndex, splitData, rightRank * 2, &rightBounds, nextParentId, rightFaceMask, filterMask)) {
        Umbra_RuntimeSpatialSubdivision_Constructor_finish(writer);
        return true;
    }

    return false;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_constructInputTree

// @f4 0x1428e8940
namespace ns_Umbra_RuntimeTomeGenerator_constructSubtrees {
namespace Umbra {

typedef unsigned int UINT32;

class Allocator;

template<class T> inline const T& maximum(const T& a, const T& b) { return a >= b ? a : b; }

template <class T>
class Array {
public:
    bool resize(int count);

    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }
    int getSize() const { return size; }
    T* getPtr() const { return data; }

    Allocator* allocator;
    T* data;
    int capacity;
    int size;
};

class Vector3 {
public:
    Vector3() {}
    Vector3(const Vector3& other) {
        xyz[0] = other.xyz[0];
        xyz[1] = other.xyz[1];
        xyz[2] = other.xyz[2];
    }
    float& operator[](int axis) { return xyz[axis]; }
    const float& operator[](int axis) const { return xyz[axis]; }
    float xyz[3];
};

struct AABB {
    Vector3 min;
    Vector3 max;
    void setMax(int axis, float value) { max[axis] = value; }
    void setMin(int axis, float value) { min[axis] = value; }
};

template<class Alloc>
class RuntimeSpatialSubdivision {
public:
    enum NodeType {
        KD_SPLIT = 0,
        MEDIAN_SPLIT = 1,
        LEAF = 2
    };

    struct KDSplit {
        UINT32 axis : 2;
        UINT32 leftSize : 30;
        float splitPos;
    };

    struct Node {
        UINT32 data;
        int value;
    };

    NodeType getType(int idx) const { return (NodeType)(nodes[idx].data & 3); }
    bool isKDSplit(int idx) const { return getType(idx) == KD_SPLIT; }
    bool isMedianSplit(int idx) const { return getType(idx) == MEDIAN_SPLIT; }
    int getKDSplitLeftSize(int idx) const { return (int)(splits[nodes[idx].data >> 2].leftSize); }
    int getMedianSplitLeftSize(int idx) const { return (int)(nodes[idx].data >> 4); }

    struct Constructor {
    private:
        Constructor(RuntimeSpatialSubdivision& s, Constructor* p, int i)
            : tree(&s), parent(p), index(i)
        {
            if (s.nodes.getSize() < i + 1) {
                int size = s.nodes.getSize();
                if (!s.nodes.resize(i + 1)) {
                    this->tree = 0;
                    return;
                }
                memset(s.nodes.getPtr() + size, 0, (s.nodes.getSize() - size) * sizeof(unsigned int));
            }
        }
        Constructor(const Constructor&);
        Constructor& operator=(const Constructor& other) {
            tree = other.tree;
            parent = other.parent;
            index = other.index;
            return *this;
        }
    public:
        Constructor() : tree(0), parent(0), index(0) {}
        ~Constructor() {}
        bool isOk() { return tree != NULL; }
        void medianSplit(int axis) {
            tree->nodes[index].data = MEDIAN_SPLIT | (axis << 2);
            tree->lastNode = maximum(index, tree->lastNode);
        }
        bool Umbra_RuntimeSpatialSubdivision_Constructor_kdSplit(int axis, float position);
        void Umbra_RuntimeSpatialSubdivision_Constructor_finish();
        void innerValue(int value) { tree->nodes[index].value = value; }
        void constructLeft(Constructor& c) {
            c = Constructor(*tree, this, index + 1);
        }
        void constructRight(Constructor& c) {
            if (tree->isMedianSplit(index))
                c = Constructor(*tree, this, index + 1 + tree->getMedianSplitLeftSize(index));
            else
                c = Constructor(*tree, this, index + 1 + tree->getKDSplitLeftSize(index));
        }

        RuntimeSpatialSubdivision* tree;
        Constructor* parent;
        int index;
        int parentAxis;
    };

    Alloc* allocator;
    Array<Node> nodes;
    Array<KDSplit> splits;
    int lastNode;
};

class ImpTome;

class DataArray {
public:
    const void* base;
    unsigned int offset;
    int elementSize;
    int count;
};

class KDTree {
public:
    int numNodes;
    const unsigned int* nodes;
    const unsigned int* lookup;
    DataArray splits;
};

class RuntimeTomeGenerator {
    typedef RuntimeSpatialSubdivision<Allocator>::Constructor Constructor;

public:
    bool constructSubtrees(int* inputNodes, int n, Constructor& c, const AABB& bounds,
                           int axis, float splitPos, bool isMedian, UINT32 exitPortalMask);

private:
    int splitPartition(int axis, float position, int* indices, int count);
    bool constructTopLevel(Constructor& node, const AABB& bounds, int* indices, int count, unsigned int faces);

    enum ErrorCode { OK = 0, OUT_OF_MEMORY = 1 };

    struct GeneratorTile;
    struct EmptyTile;
    struct ExternalPortal;

    Allocator* allocator;
    Allocator* temporaryAllocator;
    DataArray input;
    void* output;
    size_t outputSize;
    DataArray generatedData;
    unsigned int flags;
    const ImpTome** tomes;
    int tomeCount;
    Array<GeneratorTile> tiles;
    AABB requestedBounds;
    AABB totalBounds;
    Array<int> tileIndices;
    Array<int> tileMap;
    Array<EmptyTile> emptyTiles;
    Array<ExternalPortal> externalPortals;
    int numCells;
    bool hasEmptyTiles;
    KDTree emptyTree;
    unsigned char generationWorkspace[288];
    ErrorCode error;
};

// src: reasoned from Umbra 3 SDK RuntimeTomeGenerator::constructSubtrees
bool RuntimeTomeGenerator::constructSubtrees(int* inputNodes, int n, Constructor& c, const AABB& bounds,
                                             int axis, float splitPos, bool isMedian, UINT32 exitPortalMask)
{
    if (!c.isOk()) {
        error = OUT_OF_MEMORY;
        return false;
    }

    int nLeft = splitPartition(axis, splitPos, inputNodes, n);

    if (isMedian)
        c.medianSplit(axis);
    else
    if (!c.Umbra_RuntimeSpatialSubdivision_Constructor_kdSplit(axis, splitPos)) {
        error = OUT_OF_MEMORY;
        return false;
    }

    c.innerValue(-1);

    AABB boundsLeft(bounds);
    AABB boundsRight(bounds);
    boundsLeft.setMax(axis, splitPos);
    boundsRight.setMin(axis, splitPos);

    int leftMask = exitPortalMask & ~(1 << (axis * 2 + 1));
    int rightMask = exitPortalMask & ~(1 << (axis * 2));

    Constructor c2;
    c.constructLeft(c2);
    if (!constructTopLevel(c2, boundsLeft, inputNodes, nLeft, leftMask))
        return false;

    c.constructRight(c2);
    if (!constructTopLevel(c2, boundsRight, inputNodes + nLeft, n - nLeft, rightMask))
        return false;

    c.Umbra_RuntimeSpatialSubdivision_Constructor_finish();
    return true;
}

} // namespace Umbra
}   // namespace ns_Umbra_RuntimeTomeGenerator_constructSubtrees

// @f4 0x1428e8c40
namespace ns_Umbra_RuntimeTomeGenerator_constructTopLevel {
namespace Umbra
{
    class Allocator // src: PDB 1.10.155
    {
    public:
        virtual ~Allocator();
        virtual void* allocate(unsigned __int64 size, const char* name) = 0;
        virtual void deallocate(void* ptr) = 0;
    };

    struct Vector3
    {
        float x, y, z;
        Vector3 operator-(const Vector3& v) const
        {
            Vector3 r;
            r.x = x - v.x;
            r.y = y - v.y;
            r.z = z - v.z;
            return r;
        }
        float length2() const { return x * x + y * y + z * z; }
    };
    struct AABB // src: PDB 1.10.155
    {
        float minimum[3];
        float maximum[3];
        Vector3 extent() const
        {
            Vector3 r;
            r.x = maximum[0] - minimum[0];
            r.y = maximum[1] - minimum[1];
            r.z = maximum[2] - minimum[2];
            return r;
        }
    };

    struct ConstructorEntry // src: PDB 1.10.155
    {
        int first;
        int second;
    };

    struct ConstructorData // src: PDB 1.10.155
    {
        uint8_t unknown000[0x10];
        ConstructorEntry* entries;
        uint8_t unknown018[0x20];
        int highest;
    };

    template <class TAllocator>
    class RuntimeSpatialSubdivision // src: PDB 1.10.155
    {
    public:
        struct Constructor
        {
            ConstructorData* data;
            uint8_t unknown008[8];
            int index;
        };
    };

    class KDTree // src: PDB 1.10.155
    {
    };

    class GeneratorTree : public KDTree // src: PDB 1.10.155
    {
    public:
        uint8_t unknown000[0x54];
        float values[6];
        uint8_t unknown06c[0x4];
    };

    struct NodeRecord // src: PDB 1.10.155
    {
        uint8_t unknown000[0x14];
        AABB bounds;
    };
}

struct BoundsRecord // src: PDB 1.10.155
{
    Umbra::AABB bounds;
    int parent;
    unsigned int level;
    void* next;
    void* previous;
};

struct BoundsRecordArray // src: PDB 1.10.155
{
    void* allocator;
    BoundsRecord* data;
    int capacity;
    int size;

    bool pushBack(BoundsRecord& record);
};

template <class T>
inline const T& max2(const T& a, const T& b)
{
    return a >= b ? a : b;
}

namespace Umbra
{
    void Umbra_RuntimeSpatialSubdivision_Constructor_finish(RuntimeSpatialSubdivision<Allocator>::Constructor* constructor);

    class RuntimeTomeGenerator // src: PDB 1.10.155 0x1428e8c40
    {
    private:
        bool constructTopLevel(RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, const AABB& bounds, int* pIndex, int mode, unsigned int level);
        bool constructSubtrees(int* pIndex, int mode, RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, const AABB& bounds, int axis, float split, bool useSplit, unsigned int level);
        GeneratorTree getInputTree(int index);
        bool Umbra_RuntimeTomeGenerator_constructInputTree(RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, int index, KDTree& tree, int zero, const AABB& bounds, int minusOne, unsigned int sixtyThree, unsigned int level);
    public:
        bool selectSplit(const int* pIndex, int mode, const AABB& bounds, int axis, float& split, bool& useSplit);

    public:
        uint8_t unknown000[0x58];
        NodeRecord** records;
        uint8_t unknown060[0x1c];
        int seed;
        uint8_t unknown080[0x60];
        BoundsRecordArray boundsRecords;
        uint8_t unknown0f8[0x170];
        int failed;
    };
}

bool Umbra::RuntimeTomeGenerator::constructTopLevel(RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, const AABB& bounds, int* pIndex, int mode, unsigned int level)
{
    if (constructor.data == 0)
    {
        failed = 1;
        return false;
    }

    if (mode == 0)
    {
        BoundsRecord record;
        record.bounds.minimum[0] = bounds.minimum[0];
        record.bounds.minimum[1] = bounds.minimum[1];
        record.bounds.minimum[2] = bounds.minimum[2];
        record.parent = -1;
        record.level = level;
        record.next = 0;
        record.previous = 0;
        record.bounds.maximum[0] = bounds.maximum[0];
        record.bounds.maximum[1] = bounds.maximum[1];
        record.bounds.maximum[2] = bounds.maximum[2];
        boundsRecords.pushBack(record);

        int value = seed + boundsRecords.size - 1;
        constructor.data->entries[constructor.index].first = value * 4 | 2;
        constructor.data->highest = max2(constructor.index, constructor.data->highest);
        constructor.data->entries[constructor.index].second = value;
        Umbra_RuntimeSpatialSubdivision_Constructor_finish(&constructor);
        return true;
    }

    if (mode == 1)
    {
        const NodeRecord* node = records[*pIndex];
        AABB other = node->bounds;
        Vector3 gap = bounds.extent() - other.extent();
        float gapX = gap.x, gapY = gap.y, gapZ = gap.z;
        if (gap.length2() > 0.0f)
        {
            int axis;
            if (gapX >= gapY)
                axis = gapX >= gapZ ? 0 : 2;
            else
                axis = gapY >= gapZ ? 1 : 2;
            float split = bounds.maximum[axis] > other.maximum[axis] ? other.maximum[axis] : other.minimum[axis];
            return constructSubtrees(pIndex, 1, constructor, bounds, axis, split, false, level) ? true : false;
        }

        GeneratorTree tree = getInputTree(*pIndex);
        return Umbra_RuntimeTomeGenerator_constructInputTree(constructor, *pIndex, tree, 0, bounds, -1, 63, level) ? true : false;
    }

    int attempt = 0;
    int axis = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (bounds.maximum[i] - bounds.minimum[i] >= bounds.maximum[axis] - bounds.minimum[axis])
            axis = i;
    }

    for (; attempt < 3; ++attempt)
    {
        int candidateAxis = (axis + attempt) % 3;
        bool useSplit = true;
        float split = 0.0f;
        if (selectSplit(pIndex, mode, bounds, candidateAxis, split, useSplit) &&
            constructSubtrees(pIndex, mode, constructor, bounds, candidateAxis, split, useSplit, level))
            return true;
    }
    return false;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_constructTopLevel

// @f4 0x1428e9a80
namespace ns_Umbra_RuntimeTomeGenerator_estimateTome {
template <class T> static const T &lesser(const T &a, const T &b) { return a <= b ? a : b; }
template <class T> static const T &greater(const T &a, const T &b) { return a >= b ? a : b; }
struct Point3 {
    float v[3];
    float &operator[](int i) { return v[i]; }
    const float &operator[](int i) const { return v[i]; }
    Point3(float a, float b, float c) {
        v[0] = a;
        v[1] = b;
        v[2] = c;
    }
};
struct Bounds3 {
    Point3 low, high;
    void grow(const Bounds3 &box) {
        low = Point3(lesser(low[0], box.low[0]), lesser(low[1], box.low[1]),
                     lesser(low[2], box.low[2]));
        high = Point3(greater(high[0], box.high[0]), greater(high[1], box.high[1]),
                      greater(high[2], box.high[2]));
    }
};
struct VisibilityTile {
    Bounds3 bounds;
    unsigned directory[7];
    unsigned short cells;
};
struct TileEntry {
    VisibilityTile *tile;
    unsigned properties[10];
};
struct TileArray {
    void *allocator;
    TileEntry *entries;
    int capacity, count;
};
struct VisibilityTome {
    unsigned header[16];
    int objects;
    unsigned offsets[9];
    int clusters;
    unsigned layout[4];
    int hierarchySize;
    int peak() const { return hierarchySize; }
};
struct CollectionStats {
    int objects, maxCells, clusters, maxHierarchy;
};

void Umbra_RuntimeTomeGenerator_estimateTome(const VisibilityTome *const *tomes, int count, const TileArray &tiles,
                   CollectionStats &stats) {
    stats.objects = 0;
    stats.maxCells = 1;
    stats.clusters = 0;
    stats.maxHierarchy = 1;
    Bounds3 bounds = {Point3(FLT_MAX, FLT_MAX, FLT_MAX), Point3(-FLT_MAX, -FLT_MAX, -FLT_MAX)};

    for (int i = 0; i < tiles.count; ++i) {
        const VisibilityTile *tile = tiles.entries[i].tile;
        if (tile) {
            Bounds3 box = tile->bounds;
            bounds.grow(box);
            stats.maxCells = greater(stats.maxCells, int(tile->cells));
        }
    }
    for (int i = 0; i < count; ++i) {
        stats.maxHierarchy = greater(stats.maxHierarchy, tomes[i]->peak());
        stats.objects += tomes[i]->objects;
        stats.clusters += tomes[i]->clusters;
    }
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_estimateTome

// @f4 0x1428e9f20
namespace ns_Umbra_RuntimeTomeGenerator_findNeighbors {
struct Vec3 {
  float c[3];
  Vec3() {}
  Vec3(float x, float y, float z) {
    c[0] = x;
    c[1] = y;
    c[2] = z;
  }
  Vec3(const Vec3 &p) {
    c[0] = p.c[0];
    c[1] = p.c[1];
    c[2] = p.c[2];
  }
};
struct Bounds {
  Vec3 low, high;
  Vec3 center() const {
    return Vec3((high.c[0] + low.c[0]) * 0.5f, (high.c[1] + low.c[1]) * 0.5f,
                (high.c[2] + low.c[2]) * 0.5f);
  }
};
template <typename T> struct PackedArray {
  const char *base;
  unsigned offset;
  int capacity, count;
  const T &operator[](int i) const {
    return reinterpret_cast<const T *>(base + offset)[i];
  }
};
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  PackedArray<float> planes;
  unsigned axis(int index) const {
    return (nodes[static_cast<__int64>(index * 2) >> 5] >> ((index & 15) * 2)) &
           3;
  }
  float split(int index) const { return planes[index]; }
};
struct Tile {
  const Bounds *bounds;
  int node;
  char detail[36];
};
struct Cell {
  int owner;
  char detail[28];
};
struct SpatialIndex {
  char state[0x70];
  Tile *tiles;
  int capacity, count;
  char lookupState[0x50];
  int *nodeToTile;
  char cellState[0x188];
  Cell *cells;
  Bounds Umbra_RuntimeTomeGenerator_getAABBByIndex(int tileIndex) const;
};
struct NodeList;
extern void Umbra_Array_int_pushBack(NodeList *, const int &);
extern int Umbra_KDTree_rank(const SplitTree *, int);

void Umbra_RuntimeTomeGenerator_findNeighbors(const SpatialIndex *index, NodeList *result,
                   const SplitTree *tree, int node, const Bounds &region,
                   int tile) {
  {
    Bounds target = index->Umbra_RuntimeTomeGenerator_getAABBByIndex(tile);
    int inclusive = 0, strict = 0;
    for (int axis = 0; axis < 3; ++axis) {
      if (target.high.c[axis] >= region.low.c[axis] &&
          region.high.c[axis] >= target.low.c[axis])
        ++inclusive;
      if (target.high.c[axis] > region.low.c[axis] &&
          region.high.c[axis] > target.low.c[axis])
        ++strict;
    }
    if (inclusive != 3 || strict < 2)
      return;
  }
  int owner = index->nodeToTile[node];
  if (owner >= 0 && owner < index->count && tile < index->count &&
      index->cells[node].owner == index->cells[index->tiles[tile].node].owner)
    return;
  int axis = tree->axis(node);
  if (axis == 3) {
    int leaf = node;
    if (owner != tile && (tile >= index->count || owner >= index->count ||
                          index->cells[node].owner !=
                              index->cells[index->tiles[tile].node].owner))
      Umbra_Array_int_pushBack(result, leaf);
    return;
  }
  int right = 2 * Umbra_KDTree_rank(tree, node);
  int left = right - 1;
  float plane =
      node < tree->planes.count ? tree->split(node) : region.center().c[axis];
  Bounds low = region, high = region;
  low.high.c[axis] = plane;
  high.low.c[axis] = plane;
  Umbra_RuntimeTomeGenerator_findNeighbors(index, result, tree, left, low, tile);
  Umbra_RuntimeTomeGenerator_findNeighbors(index, result, tree, right, high, tile);
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_findNeighbors

// @f4 0x1428ea4c0
namespace ns_Umbra_RuntimeTomeGenerator_generateEmptyTile {
// Runtime tome generation. Layouts are read from the offsets this
// function touches.
namespace Umbra
{
	class DataPtr
	{
	public:
		int offset; // +0x00
	};

	class AABB
	{
	public:
		float min[3]; // +0x00
		float max[3]; // +0x0c
	};

	class ImpTile
	{
	public:
		AABB bounds;	// +0x00
		int unknown18;	// +0x18
		int treeOffset; // +0x1c
		int cellOffset; // +0x20
		int unknown24;	// +0x24
		int unknown28;	// +0x28
		int packed2c;	// +0x2c
		int unknown30;	// +0x30
		int unknown34;	// +0x34
		int nodeOffset; // +0x38
	};

	class MemEntry
	{
	public:
		void* object;		   // +0x00
		unsigned char* cursor; // +0x08
		void* unknown10;	   // +0x10
	};

	class Section
	{
	public:
		int start;  // +0x00
		int cursor; // +0x04
	};

	class NestedBufferWriter
	{
	public:
		void* allocator0;	 // +0x00
		Section sections[16]; // +0x08
		int sectionIndex;	 // +0x88
		bool flag8c;		 // +0x8c
		bool ownsData;		 // +0x8d
		void* allocator;	 // +0x90
		MemEntry* entries;	 // +0x98
		int capacity;		 // +0xa0
		int count;			 // +0xa4
	};

	class RuntimeStructBuilder : public NestedBufferWriter
	{
	};

	class RuntimeTomeGenerator
	{
	public:
		unsigned char unknown000[0x120];
		const unsigned char* lut; // +0x120
		unsigned char unknown128[0x1b0 - 0x128];
		RuntimeStructBuilder builder; // +0x1b0
		unsigned char unknown258[0x268 - 0x258];
		int error; // +0x268

		ImpTile* generateEmptyTile(DataPtr& tileOffset, AABB& bounds, int unused);
	};
}

int Umbra_KDTree_getLUTSize(int nodeCount);
Umbra::ImpTile* Umbra_RuntimeStructBuilder_beginStruct_Umbra_ImpTile(Umbra::RuntimeStructBuilder* builder, Umbra::DataPtr& tileOffset);
bool Umbra_RuntimeStructBuilder_reserveHeap(Umbra::RuntimeStructBuilder* builder, unsigned __int64 size, unsigned __int64 blockSize);

// src: PDB 1.10.155
Umbra::ImpTile* Umbra::RuntimeTomeGenerator::generateEmptyTile(DataPtr& tileOffset, AABB& bounds, int unused)
{
	unsigned int lutSize = 4 * (Umbra_KDTree_getLUTSize(1) >> 2) + 4;
	unsigned __int64 lutByteCount = lutSize;
	RuntimeStructBuilder& builder = this->builder;
	if (!Umbra_RuntimeStructBuilder_reserveHeap(&builder, lutByteCount + 188, 0x10000))
	{
		error = 1;
		return 0;
	}
	ImpTile* tile = Umbra_RuntimeStructBuilder_beginStruct_Umbra_ImpTile(&builder, tileOffset);
	tile->bounds.min[0] = bounds.min[0];
	tile->bounds.min[1] = bounds.min[1];
	tile->bounds.min[2] = bounds.min[2];
	lutSize = (lutSize + 15) & 0xfffffff0;
	memcpy(tile->bounds.max, bounds.max, sizeof(bounds.max));
	tile->unknown34 = 1;
	tile->unknown30 = 0;
	tile->unknown18 = 33;
	MemEntry* entry = &builder.entries[builder.count - 1];
	unsigned char* writePtr = entry->cursor;
	memset(writePtr, 0, lutSize);
	entry->cursor += lutSize;
	tile->treeOffset = builder.sections[builder.sectionIndex].cursor - builder.sections[builder.sectionIndex].start;
	builder.sections[builder.sectionIndex].cursor += lutSize;
	memcpy(writePtr, lut, lutByteCount);

	entry = &builder.entries[builder.count - 1];
	writePtr = entry->cursor;
	memset(writePtr, 0, 16);
	entry->cursor += 16;
	tile->cellOffset = builder.sections[builder.sectionIndex].cursor - builder.sections[builder.sectionIndex].start;
	builder.sections[builder.sectionIndex].cursor += 16;
	*(unsigned int*)writePtr = 0;

	entry = &builder.entries[builder.count - 1];
	writePtr = entry->cursor;
	memset(writePtr, 0, 48);
	entry->cursor += 48;
	tile->nodeOffset = builder.sections[builder.sectionIndex].cursor - builder.sections[builder.sectionIndex].start;
	builder.sections[builder.sectionIndex].cursor += 48;
	*(unsigned __int64*)(writePtr + 8) = 0;
	*(unsigned __int64*)(writePtr + 16) = 0;
	*(unsigned __int64*)writePtr = 0;
	*(unsigned int*)(writePtr + 24) = 0;
	*(unsigned int*)(writePtr + 28) = 0xffff;
	*(unsigned int*)(writePtr + 32) = 0xffffffff;
	builder.sections[builder.sectionIndex - 1].cursor = builder.sections[builder.sectionIndex].cursor;
	unsigned int span = builder.sections[builder.sectionIndex].cursor - builder.sections[builder.sectionIndex].start;
	builder.sectionIndex = builder.sectionIndex - 1;
	tile->packed2c = (span << 8) | 3;
	this->builder.flag8c = false;
	return tile;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_generateEmptyTile

// @f4 0x1428ea720
namespace ns_Umbra_RuntimeTomeGenerator_generateHeader {
namespace Umbra {

typedef unsigned int Uint32;
typedef unsigned char Uint8;
typedef unsigned __int64 Uint64;

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* block);
};

}

Umbra::Allocator* Umbra_getAllocator(); // Q14: library default allocator accessor

namespace Umbra {

class OutOfMemoryException
{
};

template<class T>
inline const T& min2(const T& a, const T& b)
{
    return b <= a ? b : a;
}

template<class T>
inline const T& max2(const T& a, const T& b)
{
    return a >= b ? a : b;
}

// Q14: element copy used when an array grows
template<class T>
inline void copyArray(T* dst, const T* src, int count)
{
    for (int i = 0; i < count; i++)
        dst[i] = src[i];
}

// Q14: header that the array allocation keeps in front of the elements
struct ArrayHeader
{
    int count;
    int unk04;
    Uint32 unk08;
    Uint32 unk0c;
};

// Q14: stand-ins for the library's array delete; destroy the elements counted in the header, then free the block
template<class T>
inline void destroyArray(T* begin, T* end)
{
    for (T* it = begin; it != end; ++it)
        it->~T();
}

template<class T>
inline void deleteArray(T* arr, Allocator* a)
{
    if (!arr)
        return;
    ArrayHeader* header = (ArrayHeader*)arr - 1;
    destroyArray(arr, arr + header->count);
    a->deallocate(header);
}

class DataPtr
{
public:
    template<class T>
    T* getPtr(const void* base) const
    {
        if (!m_offset)
            return 0;
        return (T*)((const Uint8*)base + m_offset);
    }

    Uint32 m_offset;
};

// Q14: stand-in base that holds the allocator
class Base
{
public:
    Base(Allocator* a = 0) { setAllocator(a); }
    void setAllocator(Allocator* a)
    {
        m_allocator = a;
        if (!m_allocator)
            m_allocator = Umbra_getAllocator();
    }

    Allocator* m_allocator;
};

template<class T>
class Array : public Base
{
public:
    Array(Allocator* a = 0) : Base(a)
    {
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
    }
    ~Array()
    {
        clear();
    }
    void clear()
    {
        deleteArray(m_arr, m_allocator);
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
    }
    T* allocArray(int count)
    {
        ArrayHeader* header = (ArrayHeader*)m_allocator->allocate(count * sizeof(T) + sizeof(ArrayHeader), 0);
        if (!header)
            throw OutOfMemoryException();
        header->count = count;
        T* arr = (T*)(header + 1);
        for (T* p = arr; p < arr + count; p++)
            new (p) T;
        return arr;
    }
    // Q14: reallocation step; resize writes the same steps out itself, the old elements are only kept on request
    bool setCapacity(int capacity, int size, bool keep)
    {
        T* newArr = allocArray(capacity);
        m_capacity = capacity;
        if (!newArr)
            return false;
        if (m_arr)
        {
            if (keep && m_size)
                copyArray(newArr, m_arr, min2(size, m_size));
            if (m_arr)
                deleteArray(m_arr, m_allocator);
        }
        m_arr = newArr;
        return true;
    }
    bool reset(int size)
    {
        bool ok = size <= m_capacity || setCapacity(size, size, false);
        m_size = size;
        return ok;
    }
    bool resize(int size);
    bool pushBack(const T& value);

    int getSize() const { return m_size; }
    T* getPtr() { return m_arr; }
    const T* getPtr() const { return m_arr; }
    T& operator[](int i) { return m_arr[i]; }
    const T& operator[](int i) const { return m_arr[i]; }

    T* m_arr;
    int m_capacity;
    int m_size;
};

template<class K>
inline Uint32 getHashValue(const K& key)
{
    Uint32 h = (Uint32)key;
    Uint32 v = h >> 20;
    v += h + (h >> 10);
    v += h >> 5;
    return v;
}

template<class K, class V>
class Hash
{
public:
    struct Entry
    {
        int next;
        K key;
        V value;
    };

    struct Iterator
    {
        int bucket;
        int entry;
    };

    Hash(Allocator* a = 0)
    {
        m_allocator = a;
        if (!m_allocator)
            m_allocator = Umbra_getAllocator();
        m_hash = 0;
        m_entries = 0;
        m_freeList = -1;
        m_hashSize = 0;
        m_numKeys = 0;
    }
    ~Hash()
    {
        clear();
    }
    template<class T>
    void freeArray(T* arr)
    {
        deleteArray(arr, m_allocator);
    }
    void clear()
    {
        deleteArray(m_hash, m_allocator);
        deleteArray(m_entries, m_allocator);
        m_hash = 0;
        m_entries = 0;
        m_freeList = -1;
        m_hashSize = 0;
        m_numKeys = 0;
    }
    int getNumKeys() const { return m_numKeys; }

    int* getBucket(const K& key) const
    {
        if (!m_hashSize)
            return 0;
        return &m_hash[getHashValue(key) & (m_hashSize - 1)];
    }
    V* get(const K& key) const
    {
        int* bucket = getBucket(key);
        if (!bucket)
            return 0;
        int index = *bucket;
        while (index != -1)
        {
            if (m_entries[index].key == key)
                return &m_entries[index].value;
            index = m_entries[index].next;
        }
        return 0;
    }
    V* insert(const K& key, const V& value)
    {
        if (m_freeList == -1 && !rehash(0))
            return 0;
        int index = m_freeList;
        m_freeList = m_entries[index].next;
        Uint32 bucket = getHashValue(key) & (m_hashSize - 1);
        m_entries[index].key = key;
        m_entries[index].value = value;
        m_entries[index].next = m_hash[bucket];
        m_hash[bucket] = index;
        m_numKeys++;
        return &m_entries[index].value;
    }

    Iterator iterate() const
    {
        Iterator it;
        it.bucket = 0;
        it.entry = -1;
        if (m_hashSize)
        {
            it.entry = m_hash[0];
            if (it.entry == -1)
                advance(it);
        }
        return it;
    }
    void advance(Iterator& it) const
    {
        while (it.entry == -1 && it.bucket < m_hashSize)
        {
            it.bucket++;
            it.entry = it.bucket < m_hashSize ? m_hash[it.bucket] : -1;
        }
    }
    void next(Iterator& it) const
    {
        it.entry = m_entries[it.entry].next;
        advance(it);
    }
    bool isValid(const Iterator& it) const { return it.bucket < m_hashSize && it.entry != -1; }
    const K& getKey(const Iterator& it) const { return m_entries[it.entry].key; }
    const V& getValue(const Iterator& it) const { return m_entries[it.entry].value; }

private:
    bool rehash(size_t size);

    Allocator* m_allocator;
    int* m_hash;
    Entry* m_entries;
    int m_freeList;
    int m_hashSize;
    int m_numKeys;
};

// Q14: body of the library's array resize; same steps as its own copy, six stack-slot rows differ there
template<class T>
bool Array<T>::resize(int size)
{
    int newSize = size; // Q14: the size compared and copied is kept apart from the stored one
    if (newSize > m_capacity)
    {
        int capacity = max2(16, newSize * 2);
        T* newArr = allocArray(capacity);
        m_capacity = capacity;
        if (newArr)
        {
            if (m_arr)
            {
                if (m_size)
                    copyArray(newArr, m_arr, min2(newSize, m_size));
                if (m_arr)
                    deleteArray(m_arr, m_allocator);
            }
            m_arr = newArr;
        }
    }
    m_size = size;
    return true;
}

// Q14: stand-in body of the library's hash rehash (not verified at its own address)
template<class K, class V>
bool Hash<K, V>::rehash(size_t size)
{
    int newSize = (int)size;
    if (!newSize)
        newSize = m_hashSize ? m_hashSize * 2 : 16;
    ArrayHeader* hashHeader = (ArrayHeader*)m_allocator->allocate(newSize * sizeof(int) + sizeof(ArrayHeader), 0);
    if (!hashHeader)
        return false;
    ArrayHeader* entryHeader = (ArrayHeader*)m_allocator->allocate(newSize * sizeof(Entry) + sizeof(ArrayHeader), 0);
    if (!entryHeader)
    {
        m_allocator->deallocate(hashHeader);
        return false;
    }
    int* newHash = (int*)(hashHeader + 1);
    Entry* newEntries = (Entry*)(entryHeader + 1);
    for (int i = 0; i < newSize; i++)
        newHash[i] = -1;
    int count = 0;
    for (int b = 0; b < m_hashSize; b++)
    {
        for (int e = m_hash[b]; e != -1; e = m_entries[e].next)
        {
            int bucket = getHashValue(m_entries[e].key) & (newSize - 1);
            newEntries[count].key = m_entries[e].key;
            newEntries[count].value = m_entries[e].value;
            newEntries[count].next = newHash[bucket];
            newHash[bucket] = count;
            count++;
        }
    }
    m_freeList = -1;
    for (int i = newSize - 1; i >= count; i--)
    {
        newEntries[i].next = m_freeList;
        m_freeList = i;
    }
    if (m_hash)
        freeArray(m_hash);
    if (m_entries)
        freeArray(m_entries);
    m_hash = newHash;
    m_entries = newEntries;
    m_hashSize = newSize;
    return true;
}

class Vector3
{
public:
    Vector3() {}
    Vector3(const Vector3& p) : x(p.x), y(p.y), z(p.z) {}

    float x;
    float y;
    float z;
};

class AABB
{
public:
    AABB() {}
    AABB(const Vector3& mn, const Vector3& mx) : m_min(mn) { m_max = mx; } // Q14: maximum assigned in the body
    bool contains(const AABB& o) const
    {
        Vector3 mn = o.m_min;
        Vector3 mx = m_max;
        return mn.x >= m_min.x && mx.x >= o.m_max.x &&
               mn.y >= m_min.y && mx.y >= o.m_max.y &&
               mn.z >= m_min.z && mx.z >= o.m_max.z;
    }

    Vector3 m_min;
    Vector3 m_max;
};

class DataArray
{
public:
    DataArray() {}
    DataArray(const void* base, DataPtr offset, int elementSize, int count)
        : m_base(base), m_offset(offset), m_elementSize(elementSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_offset;
    int m_elementSize;
    int m_count;
};

class KDTree
{
public:
    // Q14: stand-in constructor; the lookup-table size argument is not kept
    template<class TomeType>
    KDTree(const TomeType* tome, int lutSize, const DataArray& splitValues)
    {
        const Uint32* nodes = tome->getTreeNodes();
        int numNodes = tome->getNumNodes();
        m_numNodes = numNodes;
        m_nodes = nodes;
        m_lut = nodes + (Uint32)((numNodes * 2 + 31) >> 5);
        m_splitValues = splitValues;
    }

    static int getLUTSize(int numNodes);

    int m_numNodes;
    const Uint32* m_nodes;
    const Uint32* m_lut;
    DataArray m_splitValues;
};

class Tome
{
public:
    int getObjectUserIDs(int objectIndex, Uint32* userIDs, int count) const; // Q14: placeholder member
};

struct ImpTile
{
    AABB getAABB() const { return AABB(m_treeMin, m_treeMax); }

    Vector3 m_treeMin;
    Vector3 m_treeMax;
    Uint32 unk18;
    Uint32 unk1c;
    Uint32 unk20;
    Uint32 unk24;
    Uint32 unk28;
    Uint32 unk2c;
    Uint32 unk30;
    unsigned short m_numPortals;
};

class ImpTome : public Tome
{
public:
    float getUnk0c() const { return m_unk0c; }
    int getNumNodes() const { return (int)(m_unk2c >> 5); }
    const Uint32* getTreeNodes() const { return m_treeNodes.getPtr<const Uint32>(this); }
    const Uint32* getKeys() const { return m_unk6c.getPtr<const Uint32>(this); }
    const float* getScales() const { return m_unk9c.getPtr<const float>(this); }
    void setAABB(const AABB& aabb)
    {
        m_aabb = aabb;
    }
    AABB getAABB() const { return AABB(m_aabb.m_min, m_aabb.m_max); }

    Uint32 m_versionMagic;
    Uint32 unk04;
    int m_size;
    float m_unk0c;
    Uint32 unk10;
    AABB m_aabb;
    Uint32 m_unk2c;
    DataPtr m_treeNodes;
    Uint32 unk34;
    Uint32 unk38;
    DataPtr m_treeSplits;
    int m_numObjects;
    Uint32 unk44;
    Uint32 unk48;
    Uint32 unk4c;
    Uint32 unk50;
    Uint32 unk54;
    Uint32 unk58;
    Uint32 unk5c;
    Uint32 unk60;
    Uint32 unk64;
    int m_numUnk68;
    DataPtr m_unk6c;
    Uint32 unk70;
    Uint32 unk74;
    Uint32 unk78;
    int m_unk7c;
    Uint32 unk80;
    Uint32 unk84;
    DataPtr m_unk88;
    Uint32 unk8c;
    int m_unk90;
    Uint32 unk94;
    Uint32 unk98;
    DataPtr m_unk9c;
    DataPtr m_tiles;
    Uint32 unka4;
    Uint32 unka8;
    Uint32 unkac;
    int m_unkb0;
};

template<class A>
class RuntimeSpatialSubdivision
{
public:
    struct Node
    {
        Uint32 code;
        int child;
    };

    RuntimeSpatialSubdivision(A* a)
        : m_allocator(a), m_highestNode(-1)
    {
    }

    A* m_allocator;
    Array<Node> m_nodes;
    Array<Node> m_unk20;
    int m_highestNode;
};

struct Segment
{
    Uint32 start;
    Uint32 end;
};

struct Heap
{
    Uint32 getRemaining() const { return m_size - (Uint32)(m_ptr - m_base); }

    Uint8* m_base;
    Uint8* m_ptr;
    Uint32 m_size;
};

class RuntimeStructBuilder
{
public:
    bool Umbra_RuntimeStructBuilder_reserveHeap(size_t size, size_t blockSize); // Q14: placeholder member
    Uint8* allocOutput(DataPtr& ptr, size_t size);   // Q14: placeholder member

    Uint32 getCurrentOffset() const { return m_segments[m_current].end - m_segments[m_current].start; }
    void advance(Uint32 size) { m_segments[m_current].end += size; }

    // Q14: typed output allocation
    template<class T>
    T* allocOutput(DataPtr& ptr, int count)
    {
        return (T*)allocOutput(ptr, count * sizeof(T));
    }

    Allocator* m_allocator;
    Segment m_segments[16];
    int m_current;
    Uint8 m_building;
    Uint8 m_fixed;
    unsigned short unk8e;
    Array<Heap> m_heaps;
};

// Q14: block aligned to 16 bytes, the distance to its start is kept in front of it
inline void* allocateAligned(Allocator* a, size_t size)
{
    Uint8* block = (Uint8*)a->allocate(size + 20, 0);
    if (!block)
        return 0;
    Uint8* aligned = (Uint8*)(((size_t)block + 19) & ~(size_t)15);
    (aligned)[-1] = (Uint32)(aligned - block);
    return aligned;
}

// Q14: body of the same-unit reserve step; compiles to the same code as the library's own copy
bool RuntimeStructBuilder::Umbra_RuntimeStructBuilder_reserveHeap(size_t size, size_t blockSize)
{
    if (!m_heaps.getSize() || m_heaps[m_heaps.getSize() - 1].getRemaining() < size)
    {
        if (m_fixed)
            return false;
        if (size <= blockSize)
            size += blockSize;
        Heap heap;
        heap.m_base = (Uint8*)allocateAligned(m_allocator, size);
        if (!heap.m_base)
            return false;
        heap.m_ptr = heap.m_base;
        heap.m_size = (Uint32)size;
        if (!m_heaps.pushBack(heap))
            return false;
    }
    m_building = 1;
    return true;
}

// Q14: body of the same-unit output allocation; compiles to the same code as the library's own copy
Uint8* RuntimeStructBuilder::allocOutput(DataPtr& ptr, size_t size)
{
    Uint32 alignedSize = ((Uint32)size + 15) & ~15;
    Heap& heap = m_heaps[m_heaps.getSize() - 1];
    Uint8* p = heap.m_ptr;
    memset(p, 0, alignedSize);
    heap.m_ptr += alignedSize;
    ptr.m_offset = getCurrentOffset();
    advance(alignedSize);
    return p;
}

struct TileInfo
{
    ImpTile* m_tile;
    int m_index;
    int m_unk0c;
    Uint64 unk10;
    int m_unk18;
    int unk1c;
    Uint64 unk20;
    Uint64 unk28;
};

struct ExtTile
{
    AABB getAABB() const { return m_aabb; }

    AABB m_aabb;
    int m_index;
    int m_unk1c;
    Uint64 unk20;
    Uint64 unk28;
};

struct TomeOutput
{
    const ImpTome* m_tome;
    DataPtr m_unk08;
    DataPtr m_unk0c;
    DataPtr m_unk10;
    Uint32 unk14;
    Uint64 unk18;
};

struct TileOutput
{
    int m_tome;
    int m_unk04;
    Uint32 m_unk08;
    Uint32 m_unk0c;
    int m_unk10;
    Uint32 unk14;
    Uint64 unk18;
};

namespace TomeCollection {
enum ErrorCode
{
    SUCCESS = 0,
    ERROR_OUT_OF_MEMORY = 1
};
}

class RuntimeTomeGenerator
{
public:
    struct Result
    {
        Allocator* m_allocator;
        Uint8* m_tome;
        DataPtr m_unk10;
        DataPtr m_unk14;
    };

private:
    bool makeTopLevel(RuntimeSpatialSubdivision<Allocator>& subdivision);
    bool serializeTopLevel(RuntimeSpatialSubdivision<Allocator>& subdivision, ImpTome& tome); // Q14: placeholder member
    bool outputObjects(ImpTome& tome, Hash<Uint32, int>& objectMap); // Q14: placeholder, the real name (outputObjects) is not in the symbol map
    void makeOldNewMap(const ImpTome* prev, KDTree& tree, int depth, int* indices, int count, const AABB& bounds); // Q14: placeholder member
    bool generateHeader(ImpTome& tome, Result& result, const Result* prev);

    int getTileIndex(int i) const
    {
        if (i >= m_tiles.getSize())
            return m_extTiles[i - m_tiles.getSize()].m_index;
        return m_tiles[i].m_index;
    }

    Allocator* m_allocator;
    Allocator* m_outputAllocator;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    Uint64 unk20;
    Uint64 unk28;
    Uint64 unk30;
    Uint64 unk38;
    Uint64 unk40;
    Uint64 unk48;
    Uint64 unk50;
    const ImpTome** m_tomes;
    int m_numTomes;
    int unk64;
    Array<TileInfo> m_tiles;
    Uint64 unk80;
    Uint64 unk88;
    Uint64 unk90;
    AABB m_aabb;
    Array<int> m_tomeTileStarts;
    Array<int> m_tileOrder;
    Array<ExtTile> m_extTiles;
    Array<DataPtr> m_dataPtrs;
    int m_numTileOrder;
    int unk114;
    Uint64 unk118;
    Uint64 unk120;
    Uint64 unk128;
    Uint64 unk130;
    Uint64 unk138;
    Uint64 unk140;
    Array<int> m_prevNodeMap;
    Array<int> m_prevTileMap;
    Uint64 unk178;
    Array<int> m_unk180;
    Array<int> m_unk198;
    RuntimeStructBuilder m_builder;
    TomeOutput* m_tomeOutputs;
    TileOutput* m_tileOutputs;
    TomeCollection::ErrorCode m_error;
};

// Q14: stand-in body of the object-map builder (not verified at its own address)
bool RuntimeTomeGenerator::outputObjects(ImpTome& tome, Hash<Uint32, int>& objectMap)
{
    try
    {
        int numObjects = 0;
        for (int i = 0; i < m_numTomes; i++)
        {
            for (int j = 0; j < m_tomes[i]->m_numObjects; j++)
            {
                Uint32 userID = 0;
                if (m_tomes[i]->getObjectUserIDs(j, &userID, 1) && !objectMap.get(userID))
                    objectMap.insert(userID, numObjects++);
            }
        }
        tome.m_numObjects = numObjects;
    }
    catch (OutOfMemoryException&)
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }
    return true;
}

// src: PDB 1.10.155 0x1428ea720
bool RuntimeTomeGenerator::generateHeader(ImpTome& tome, Result& result, const Result* prev)
{
    {
        RuntimeSpatialSubdivision<Allocator> subdivision(m_allocator);
        if (!makeTopLevel(subdivision) || !serializeTopLevel(subdivision, tome))
            return false;
    }

    tome.m_versionMagic = 0xd6000012;
    tome.setAABB(m_aabb);
    tome.m_unk90 = m_numTileOrder;
    tome.m_unk0c = FLT_MAX;
    tome.m_unk7c = 0;
    tome.m_unkb0 = m_numTomes;

    if (!m_builder.Umbra_RuntimeStructBuilder_reserveHeap(m_numTomes * sizeof(TomeOutput) + m_numTileOrder * sizeof(TileOutput), 0x10000))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }
    if (m_numTomes)
        m_tomeOutputs = (TomeOutput*)m_builder.allocOutput(result.m_unk14, m_numTomes * sizeof(TomeOutput));
    m_tileOutputs = (TileOutput*)m_builder.allocOutput(result.m_unk10, m_numTileOrder * sizeof(TileOutput));
    memset(m_tileOutputs, 0, m_numTileOrder * sizeof(TileOutput));
    m_builder.m_building = 0;

    Hash<Uint32, int> objectMap(m_allocator);
    if (!outputObjects(tome, objectMap))
        return false;

    Uint32 size = 0;
    for (int i = 0; i < m_numTomes; i++)
    {
        const ImpTome* t = m_tomes[i];
        // Q14: counts declared with a default, then read once per tome; node count kept as the packed field
        int numUnk68 = 0;
        int numObjects = 0;
        numObjects = t->m_numObjects;
        numUnk68 = t->m_numUnk68;
        Uint32 bits = t->m_unk2c;
        size += (((bits >> 5) + 3 & ~3) + (numObjects + 3 & ~3) + (numUnk68 + 3 & ~3)) * 4;
    }
    if (!m_builder.Umbra_RuntimeStructBuilder_reserveHeap(size, 0x10000))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }

    Array<int*> tileBuffers(m_allocator);
    if (!tileBuffers.resize(m_numTomes))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }

    Hash<Uint32, int> keyMap(m_allocator);
    for (int i = 0; i < m_numTomes; i++)
    {
        const ImpTome* t = m_tomes[i]; // Q14: read before the output array pointer
        m_tomeOutputs[i].m_tome = t;
        int* objects = m_builder.allocOutput<int>(m_tomeOutputs[i].m_unk08, m_tomes[i]->m_numObjects);
        int* tiles = m_builder.allocOutput<int>(m_tomeOutputs[i].m_unk0c, m_tomes[i]->getNumNodes());
        int* keys = m_builder.allocOutput<int>(m_tomeOutputs[i].m_unk10, m_tomes[i]->m_numUnk68);

        for (int j = 0; j < m_tomes[i]->m_numObjects; j++)
        {
            Uint32 userID = 0;
            if (m_tomes[i]->getObjectUserIDs(j, &userID, 1))
                objects[j] = *objectMap.get(userID);
        }

        for (int j = 0; j < m_tomes[i]->m_numUnk68; j++)
        {
            Uint32 key = m_tomes[i]->getKeys()[j];
            int* index = keyMap.get(key);
            if (!index)
                index = keyMap.insert(key, keyMap.getNumKeys());
            keys[j] = *index;
        }

        tileBuffers[i] = tiles;
        tome.m_unk7c += m_tomes[i]->m_unk7c;
        tome.m_unk0c = min2(m_tomes[i]->getUnk0c(), tome.m_unk0c);
    }
    m_builder.m_building = 0;
    objectMap.clear();

    tome.m_numUnk68 = keyMap.getNumKeys();
    if (!m_builder.Umbra_RuntimeStructBuilder_reserveHeap((m_numTileOrder + 1) * sizeof(int) + tome.m_numUnk68 * sizeof(Uint32) + m_numTileOrder * sizeof(float) + 3 * 16, 0x10000))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }
    Uint32* keys = (Uint32*)m_builder.allocOutput(tome.m_unk6c, tome.m_numUnk68 * sizeof(Uint32));
    float* scales = (float*)m_builder.allocOutput(tome.m_unk9c, m_numTileOrder * sizeof(float));
    int* starts = (int*)m_builder.allocOutput(tome.m_unk88, (m_numTileOrder + 1) * sizeof(int));
    m_builder.m_building = 0;

    int numPortals = 0;
    for (int i = 0; i < m_numTileOrder; i++)
    {
        if (m_tileOrder[i] < 0)
            continue;
        starts[i] = numPortals;
        int tile = m_tileOrder[i];
        if (tile < m_tiles.getSize())
            numPortals += m_tiles[tile].m_tile->m_numPortals;
        else
            numPortals++;
    }
    starts[m_numTileOrder] = numPortals;

    for (Hash<Uint32, int>::Iterator it = keyMap.iterate(); keyMap.isValid(it); keyMap.next(it))
        keys[keyMap.getValue(it)] = keyMap.getKey(it);
    keyMap.clear();

    for (int i = 0; i < m_numTileOrder; i++)
    {
        scales[i] = 1.0f;
        m_tileOutputs[i].m_tome = -1;
        m_tileOutputs[i].m_unk04 = 0;
        m_tileOutputs[i].m_unk10 = -1;
    }

    if (m_numTomes)
    {
        // Q14: walking pointer to the first tile of the next tome
        const int* nextStart = m_tomeTileStarts.getPtr();
        int tomeIndex = -1;
        const float* tomeScales = 0;
        float scale = 0.0f;
        int local = 0;
        for (int i = 0; i < m_tiles.getSize(); i++)
        {
            if (tomeIndex < m_numTomes - 1 && i >= *nextStart)
            {
                tomeIndex++;
                nextStart++;
                local = 0;
                tomeScales = m_tomes[tomeIndex]->getScales();
                scale = m_tomes[tomeIndex]->m_unk0c / tome.m_unk0c;
            }
            int index = getTileIndex(i);
            if (index < 0)
            {
                tileBuffers[tomeIndex][local] = 0;
            }
            else
            {
                tileBuffers[tomeIndex][local] = index;
                scales[index] = scale * tomeScales[local];
                m_tileOutputs[index].m_tome = tomeIndex;
                m_tileOutputs[index].m_unk08 = 0;
                m_tileOutputs[index].m_unk0c = 0;
                m_tileOutputs[index].m_unk04 = m_tiles[i].m_unk18;
                m_tileOutputs[index].m_unk10 = m_tiles[i].m_unk0c;
            }
            local++;
        }
    }

    for (int i = 0; i < m_extTiles.getSize(); i++)
        m_tileOutputs[m_extTiles[i].m_index].m_unk04 = m_extTiles[i].m_unk1c;

    if (prev && prev->m_tome)
    {
        const ImpTome* prevTome = (const ImpTome*)prev->m_tome;
        KDTree tree(prevTome, KDTree::getLUTSize(prevTome->getNumNodes()),
                    DataArray(prevTome, prevTome->m_treeSplits, 4, prevTome->getNumNodes()));
        m_prevNodeMap.setAllocator(m_allocator);
        m_prevTileMap.setAllocator(m_allocator);
        m_prevNodeMap.reset(prevTome->getNumNodes());
        m_prevTileMap.reset(m_numTileOrder);
        for (int i = 0; i < m_prevNodeMap.getSize(); i++)
            m_prevNodeMap[i] = -1;
        for (int i = 0; i < m_prevTileMap.getSize(); i++)
            m_prevTileMap[i] = -1;

        Array<int> candidates(m_allocator);
        if (!candidates.resize(m_tiles.getSize() + m_extTiles.getSize()))
        {
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return false;
        }
        int numCandidates = 0;
        for (int i = 0; i < candidates.getSize(); i++)
        {
            if (i < m_tiles.getSize() && !m_tiles[i].m_tile)
                continue;
            if (prevTome->m_aabb.contains(i >= m_tiles.getSize() ? m_extTiles[i - m_tiles.getSize()].getAABB() : m_tiles[i].m_tile->getAABB()))
                candidates[numCandidates++] = i;
        }
        if (!candidates.resize(numCandidates))
        {
            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
            return false;
        }
        makeOldNewMap(prevTome, tree, 0, candidates.getPtr(), candidates.getSize(), prevTome->getAABB());
    }
    return true;
}

}
}   // namespace ns_Umbra_RuntimeTomeGenerator_generateHeader

// @f4 0x1428ec220
namespace ns_Umbra_RuntimeTomeGenerator_getAABBByIndex {
namespace Umbra
{

typedef NiPoint3 Vector3;

// The bounds a tome stores for one tile.
struct StoredBox
{
    Vector3 Min;  // 0x00
    Vector3 Max;  // 0x0C
};

class AABB
{
public:
    AABB() {}
    AABB(const StoredBox& arBox)
    {
        m_min.x = arBox.Min.x;
        m_min.y = arBox.Min.y;
        m_min.z = arBox.Min.z;
        m_max.x = arBox.Max.x;
        m_max.y = arBox.Max.y;
        m_max.z = arBox.Max.z;
    }

    AABB(const StoredBox& b, int)
    {
        m_min=b.Min;
        m_max.y=b.Max.y;
        m_max=b.Max;
    }

    Vector3 m_min;
    Vector3 m_max;
};

struct OriginalBounds
{
    const StoredBox* pBounds;  // 0x00
    unsigned char unk08[0x28];
};

struct AddedBounds
{
    StoredBox Bounds;  // 0x00
    unsigned char unk18[0x18];
};

class RuntimeTomeGenerator
{
public:
    AABB& getAABBByIndex(AABB& arResult, int aiIndex);  // src: PDB 1.10.155 0x1428ec220

    unsigned char unk000[0x70];
    OriginalBounds* m_originalBounds;  // 0x70
    int m_unk078;                      // 0x78
    int m_numOriginalBounds;           // 0x7C
    unsigned char unk080[0x68];
    AddedBounds* m_addedBounds;  // 0xE8
};

AABB& RuntimeTomeGenerator::getAABBByIndex(AABB& arResult, int aiIndex)
{
    const AABB& rBox = aiIndex >= m_numOriginalBounds
                           ? AABB(m_addedBounds[aiIndex - m_numOriginalBounds].Bounds)
                           : AABB(*m_originalBounds[aiIndex].pBounds, 0);
    arResult = rBox;
    return arResult;
}

}  // namespace Umbra
}   // namespace ns_Umbra_RuntimeTomeGenerator_getAABBByIndex

// @f4 0x1428ec4f0
namespace ns_Umbra_RuntimeTomeGenerator_getCluster {
struct Record
{
    int values[9];
};

struct Table
{
    uint8_t pad00[0x38];
    volatile uint32_t recordOffset;
};

struct Slot
{
    Table* table;
    char pad08[0x28];
};

struct Owner
{
    char pad00[0x70];
    Slot* slots;
};
static __forceinline void Help_1(Table*& table, Owner*& owner, int& slotIndex)
{
    table = owner->slots[slotIndex].table;
}

int Umbra_RuntimeTomeGenerator_getCluster(Owner* owner, int slotIndex, int recordIndex)
{
    Table* table = owner->slots[slotIndex].table;
    Record* records = (Record*)((uint8_t*)table + table->recordOffset);
    Record record = records[recordIndex];
    return record.values[4];
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_getCluster

// @f4 0x1428ecc40
namespace ns_Umbra_RuntimeTomeGenerator_getMatchingTree {
namespace Umbra {
struct Vector3 {
  float x, y, z;
  Vector3() {}
  Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
  Vector3(const Vector3 &other) : x(other.x), y(other.y), z(other.z) {}
};
class AABB {
public:
  Vector3 min, max;
  AABB() : min(FLT_MAX, FLT_MAX, FLT_MAX), max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
  AABB &operator=(const AABB &b) {
    min = b.min;
    max = b.max;
    return *this;
  }
};
struct DataArray {
  const char *base;
  unsigned offset;
  int stride, count;
  DataArray() : base(0), offset(0), stride(0), count(0) {}
  DataArray(const void *base, unsigned offset, int stride, int count)
      : base(static_cast<const char *>(base)), offset(offset), stride(stride),
        count(count) {}
  const unsigned *words() const {
    const unsigned *result = 0;
    if (offset)
      result = reinterpret_cast<const unsigned *>(base + offset);
    return result;
  }
  static DataArray words(const unsigned *words, int count) {
    return DataArray(reinterpret_cast<const void *>(
                         reinterpret_cast<size_t>(words) - sizeof(unsigned)),
                     sizeof(unsigned), sizeof(unsigned), count);
  }
};
struct KDTree {
  int nodeCount;
  const unsigned *nodes;
  const unsigned *ranks;
  DataArray splits;
  static int getLUTSize(int);
  KDTree() : nodeCount(0), nodes(0) {}
  KDTree(int count, const unsigned *data, const DataArray &splits)
      : nodeCount(count), nodes(data),
        ranks(data + static_cast<unsigned>((count * 2 + 31) >> 5)),
        splits(splits) {}
};
struct MappedData {
  DataArray data;
  int first, limit;
  MappedData() : first(0) {}
  MappedData(const DataArray &array) : data(array), first(0), limit(-1) {}
};
struct GeneratorTree {
  KDTree tree;
  MappedData mapping;
  int leafBits;
  AABB bounds;
  GeneratorTree() {
  } // An empty tree initializes only its searchable fields and bounds.
};
struct LeafMap {
  int firstTreeAndFlags;
  unsigned dataOffset;
  int bitWidth, rowStride;
};
struct SerializedTreeData {
  unsigned nodesAndFlags, nodesOffset, mapOffset;
  int planeCount;
  unsigned planeOffset;
  int size() const { return nodesAndFlags >> 5; }
  const unsigned *planes(const void *base) const {
    return !planeOffset ? 0
                        : reinterpret_cast<const unsigned *>(
                              static_cast<const char *>(base) + planeOffset);
  }
  DataArray nodes(const void *base) const {
    int count = size();
    int lutBytes = KDTree::getLUTSize(count);
    return DataArray(base, nodesOffset, sizeof(unsigned),
                     ((2 * count + 31) >> 5) + lutBytes / 4);
  }
};
struct Tome {
  char header[0x2c];
  SerializedTreeData tree;
  char portalData[0x64];
  unsigned leafMapOffset, faceTreeOffset;
  template <class T> const T *data(unsigned offset) const {
    const T *result = 0;
    if (offset)
      result = reinterpret_cast<const T *>(
          reinterpret_cast<const char *>(this) + offset);
    return result;
  }
};
struct Tile {
  const AABB *bounds;
  int node, leaf, flags;
  unsigned faceMask;
  char tileData[24];
};
struct Cell {
  int owner;
  char cellData[28];
};
extern const unsigned Umbra_RuntimeTomeGenerator_m_defaultMap[];
class RuntimeTomeGenerator {
public:
  // The caller passes uninitialized result storage before the tile index.
  AABB getAABBByIndex(int);
  GeneratorTree getMatchingTree(int tile, int face);
  char state[0x58];
  const Tome **tomes;
  char tomeData[0x10];
  Tile *tiles;
  int capacity, numTiles;
  char tileState[0x94];
  bool missingTree;
  KDTree externalTree;
  char treeState[0x118];
  Cell *cells;
};
} // namespace Umbra
extern int Umbra_KDTree_rank(const Umbra::KDTree *, int);

static inline unsigned popCount(unsigned bits) {
  bits -= (bits >> 1) & 0x55555555;
  bits = (bits & 0x33333333) + ((bits >> 2) & 0x33333333);
  bits = (bits + (bits >> 4)) & 0x0f0f0f0f;
  bits += bits >> 8;
  return (bits + (bits >> 16)) & 63;
}

Umbra::GeneratorTree Umbra::RuntimeTomeGenerator::getMatchingTree(int tile,
                                                                int face) {
  if (tile >= numTiles) {
    GeneratorTree result;
    result.tree = externalTree;
    result.mapping = MappedData(DataArray::words(Umbra_RuntimeTomeGenerator_m_defaultMap, -1));
    result.leafBits = 1;
    result.bounds = getAABBByIndex(tile);
    return result;
  }
  const Tome *tome = tomes[cells[tiles[tile].node].owner];
  const LeafMap *maps = tome->data<LeafMap>(tome->leafMapOffset);
  const SerializedTreeData *faceTrees =
      tome->data<SerializedTreeData>(tome->faceTreeOffset);
  if (maps && tiles[tile].faceMask) {
    const SerializedTreeData &root = tome->tree;
    DataArray planes(tome, root.planeOffset, sizeof(unsigned), root.size());
    KDTree tree(root.size(), root.nodes(tome).words(), planes);
    int leaf = tiles[tile].leaf;
    leaf -= Umbra_KDTree_rank(&tree, leaf);
    unsigned skipped =
        popCount(((1u << (face + 1)) - 1) & ~tiles[tile].faceMask);
    const SerializedTreeData &desc =
        faceTrees[(maps[leaf].firstTreeAndFlags >> 3) - int(skipped) + face];
    DataArray splits = DataArray::words(desc.planes(tome), desc.planeCount);
    KDTree subtree(desc.size(), desc.nodes(tome).words(), splits);
    GeneratorTree result;
    result.tree = subtree;
    result.mapping =
        MappedData(DataArray(tome, desc.mapOffset, sizeof(unsigned), -1));
    result.leafBits = desc.nodesAndFlags & 31;
    result.bounds = *tiles[tile].bounds;
    return result;
  }
  missingTree = true;
  return GeneratorTree();
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_getMatchingTree

// @f4 0x1428ed140
namespace ns_Umbra_RuntimeTomeGenerator_getParentCell {
namespace Umbra
{

struct RelativeOffset
{
    uint32_t m_offset;

    const void* resolve(const void* base) const
    {
        return (m_offset == 0) ? 0 : (reinterpret_cast<const uint8_t*>(base) + m_offset);
    }
};

struct CellBitTable
{
    uint32_t m_unk00;
    RelativeOffset m_dataOffset;
    uint32_t m_bitWidth;
    uint32_t m_stride;
};

class ImpTome
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint32_t m_unk28;
    uint32_t m_treeNodeCount;
    RelativeOffset m_treeDataOffset;
    uint32_t m_unk34;
    uint32_t m_unk38;
    uint32_t m_nodeDataOffset;
    uint32_t m_unk40;
    uint32_t m_unk44;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint32_t m_unkA0;
    RelativeOffset m_cellTableOffset;
};

struct DataArray
{
    struct OffsetStride
    {
        uint32_t m_offset;
        uint32_t m_elemSize;
    };

    struct CountPad
    {
        uint32_t m_count;
        uint32_t m_pad;
    };

    const void* m_base;
    OffsetStride m_desc;
    CountPad m_size;
};

class KDTree
{
public:
    static int getLUTSize(int count);
    int rank(int nodeIndex);

    uint32_t m_numNodes;
    uint32_t m_pad;
    const uint32_t* m_nodes;
    const uint32_t* m_lut;
    DataArray m_nodeData;
};

struct CellRecord
{
    uint64_t m_unk00;
    int32_t m_tileId;
    int32_t m_nodeIndex;
    uint64_t m_unk10;
    int32_t m_externalTileId;
    uint32_t m_unk1C;
    uint64_t m_unk20;
    uint64_t m_unk28;
};

struct GeneratorTile
{
    int32_t m_tomeIndex;
    uint32_t m_unk04;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

class RuntimeTomeGenerator
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    const ImpTome** m_tomes;
    uint64_t m_unk60;
    uint64_t m_recordsAlloc;
    CellRecord* m_records;
    int32_t m_recordsCapacity;
    int32_t m_recordsCount;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    uint64_t m_unkC0;
    uint64_t m_unkC8;
    uint64_t m_unkD0;
    uint64_t m_unkD8;
    uint64_t m_externalRecordsAlloc;
    CellRecord* m_externalRecords;
    uint64_t m_unkF0;
    uint64_t m_unkF8;
    uint64_t m_unk100;
    uint64_t m_unk108;
    uint64_t m_unk110;
    uint64_t m_unk118;
    uint64_t m_unk120;
    uint64_t m_unk128;
    uint64_t m_unk130;
    uint64_t m_unk138;
    uint64_t m_unk140;
    uint64_t m_unk148;
    uint64_t m_unk150;
    uint64_t m_unk158;
    uint64_t m_unk160;
    uint64_t m_unk168;
    uint64_t m_unk170;
    uint64_t m_unk178;
    uint64_t m_unk180;
    uint64_t m_unk188;
    uint64_t m_unk190;
    uint64_t m_unk198;
    uint64_t m_unk1A0;
    uint64_t m_unk1A8;
    uint64_t m_unk1B0;
    uint64_t m_unk1B8;
    uint64_t m_unk1C0;
    uint64_t m_unk1C8;
    uint64_t m_unk1D0;
    uint64_t m_unk1D8;
    uint64_t m_unk1E0;
    uint64_t m_unk1E8;
    uint64_t m_unk1F0;
    uint64_t m_unk1F8;
    uint64_t m_unk200;
    uint64_t m_unk208;
    uint64_t m_unk210;
    uint64_t m_unk218;
    uint64_t m_unk220;
    uint64_t m_unk228;
    uint64_t m_unk230;
    uint64_t m_unk238;
    uint64_t m_unk240;
    uint64_t m_unk248;
    uint64_t m_unk250;
    uint64_t m_unk258;
    GeneratorTile* m_generatorTiles;

    int getCellBitEntry(int index, int scale, int bias); // src: reasoned (Umbra::RuntimeTomeGenerator member; sibling of getAABBByIndex 0x1428ec220 sharing +0x70/+0x7c/+0xe8 arrays; called by 0x1428e8010 and 0x1428e9380)
};

static inline uint32_t readBits32(const uint32_t* bits, int32_t packed)
{
    uint32_t bitPos = static_cast<uint32_t>(packed) << 5;
    uint32_t wordIndex = static_cast<uint32_t>(static_cast<int32_t>(bitPos) >> 5);
    uint32_t bitOffset = bitPos & 31;
    uint32_t highShift = 32 - bitOffset;
    uint32_t lowData = bits[wordIndex];
    uint32_t keepHigh = ~((1u << highShift) - 1);
    uint32_t highData = bits[wordIndex + 1] << highShift;
    uint32_t useHigh = static_cast<uint32_t>((-static_cast<int32_t>(bitOffset)) >> 31);
    return (highData & keepHigh & useHigh) | (lowData >> bitOffset);
}

static inline uint32_t readBitsN(const uint32_t* bits, int32_t packed, uint32_t width)
{
    uint32_t bitPos = static_cast<uint32_t>(packed * static_cast<int32_t>(width));
    uint32_t wordIndex = static_cast<uint32_t>(static_cast<int32_t>(bitPos) >> 5);
    uint32_t bitOffset = bitPos & 31;
    uint32_t highShift = 32 - bitOffset;
    uint32_t lowData = bits[wordIndex];
    uint32_t highData = bits[wordIndex + 1] << highShift;
    uint32_t keepHigh = ~((1u << (31 - bitOffset)) - 1);
    uint32_t widthMask = (1u << width) - 1;
    return ((highData & keepHigh) | (lowData >> bitOffset)) & widthMask;
}

int RuntimeTomeGenerator::getCellBitEntry(int index, int scale, int bias)
{
    int64_t idx = index;
    int64_t count = m_recordsCount;
    int32_t tileId;
    if (index >= m_recordsCount)
        tileId = m_externalRecords[idx - count].m_externalTileId;
    else
        tileId = m_records[idx].m_tileId;

    DataArray nodeData;
    nodeData.m_desc.m_elemSize = 4;
    const ImpTome* tome = m_tomes[m_generatorTiles[tileId].m_tomeIndex];
    nodeData.m_desc.m_offset = tome->m_nodeDataOffset;
    nodeData.m_size.m_count = tome->m_treeNodeCount >> 5;
    KDTree::getLUTSize(static_cast<int>(nodeData.m_size.m_count));

    RelativeOffset treeOff = tome->m_treeDataOffset;
    const uint32_t* treeNodes = reinterpret_cast<const uint32_t*>(treeOff.resolve(tome));
    uint32_t numNodes = tome->m_treeNodeCount >> 5;

    KDTree tree;
    tree.m_nodes = treeNodes;
    tree.m_nodeData.m_base = tome;
    tree.m_numNodes = numNodes;
    tree.m_lut = treeNodes + static_cast<uint32_t>((static_cast<int32_t>(numNodes) * 2 + 31) >> 5);
    tree.m_nodeData.m_desc = nodeData.m_desc; // Q14: copy 8-byte {offset, elemSize} and {count, pad} halves as qwords
    tree.m_nodeData.m_size = nodeData.m_size;

    int32_t nodeIndex = m_records[idx].m_nodeIndex;
    int32_t cellIndex = nodeIndex - tree.rank(nodeIndex);

    RelativeOffset cellTableOff = tome->m_cellTableOffset;
    const CellBitTable* table = reinterpret_cast<const CellBitTable*>(cellTableOff.resolve(tome));
    const CellBitTable* entry = &table[cellIndex];
    uint32_t width = entry->m_bitWidth;
    uint32_t stride = entry->m_stride;
    if (width == 0)
        return 0;

    RelativeOffset dataOff = entry->m_dataOffset;
    const uint32_t* bits = reinterpret_cast<const uint32_t*>(dataOff.resolve(tome));
    int32_t packed = static_cast<int32_t>(stride) * scale + bias;

    if (width == 32)
        return static_cast<int>(readBits32(bits, packed));
    return static_cast<int>(readBitsN(bits, packed, width));
}

}
}   // namespace ns_Umbra_RuntimeTomeGenerator_getParentCell

// @f4 0x1428edd00
// One classified element: the per-component lower and upper bounds.  src: reasoned name
struct FloatElement
{
    uint8_t m_unknown00[0x14];
    float m_fMin[3];    // +0x14
    float m_fMax[3];    // +0x20
};

// The object that owns the element table.  src: reasoned name
struct FloatTable
{
    uint8_t m_unknown00[0x58];
    FloatElement** m_ppElements;    // +0x58
};

// Checks how one value compares against the bounds of the listed elements: every
// element must be either wholly below or wholly above the value, and both kinds
// must occur.  src: reasoned name
bool Umbra_RuntimeTomeGenerator_isGoodSplit(FloatTable* self, int component, float value,
                   const int* indices, int count, int* below)
{
    int above = 0;
    *below = 0;

    const int* p = indices;
    for (int i = 0; i < count; ++i, ++p)
    {
        FloatElement* element = self->m_ppElements[*p];
        if (value >= element->m_fMax[component])
        {
            ++*below;
        }
        else
        {
            float fMin = element->m_fMin[component];
            if (!(fMin >= value))
                return false;
            ++above;
        }
    }

    if (*below == 0 || above == 0)
        return false;
    return true;
}

// @f4 0x1428eff80
namespace ns_Umbra_RuntimeTomeGenerator_outputClusterPortals {
struct CellPortalRange {
    int first, count;
};
struct PackedPortal {
    unsigned target, flags, low, high;
};
struct PortalLink {
    unsigned target, flags, lowX, highX, lowY, highY;
    int next;
};
struct PortalTile {
    char header[0x7c];
    int cellCount;
};
struct TileOffsets {
    unsigned header[5], cellPortals, packedPortals, end;
};
struct WriteBlock {
    unsigned char *start, *cursor, *end;
};
struct SectionOffsets {
    int start, cursor;
};
struct PortalWriter {
    void *allocator;
    SectionOffsets sections[16];
    int section;
    bool pending;
    char state[11];
    WriteBlock *blocks;
    int capacity, blockCount;

    void *allocate(size_t bytes, unsigned &offset) {
        unsigned size = (static_cast<unsigned>(bytes) + 15) & ~15u;
        WriteBlock &block = blocks[blockCount - 1];
        void *result = block.cursor;
        memset(result, 0, size);
        block.cursor += size;
        offset = sections[section].cursor - sections[section].start;
        sections[section].cursor += size;
        return result;
    }
};
struct PortalBuild {
    char header[0x58];
    PortalTile **tiles;
    char tileInfo[0x128];
    PortalLink *links;
    int capacity, linkCount;
    char linkInfo[8];
    int *heads;
    char headInfo[8];
    PortalWriter writer;
    TileOffsets *offsets;
    char outputInfo[8];
    int error;
};
extern bool Umbra_RuntimeStructBuilder_reserveHeap(PortalWriter *, size_t, unsigned);

bool Umbra_RuntimeTomeGenerator_outputClusterPortals(PortalBuild *build, int tile) {
    if (!build->linkCount)
        return true;
    size_t cellBytes = sizeof(CellPortalRange) * build->tiles[tile]->cellCount;
    size_t portalBytes = sizeof(PackedPortal) * build->linkCount;
    if (!Umbra_RuntimeStructBuilder_reserveHeap(&build->writer, cellBytes + portalBytes + 32, 65536)) {
        build->error = 1;
        return false;
    }
    CellPortalRange *ranges = static_cast<CellPortalRange *>(
        build->writer.allocate(cellBytes, build->offsets[tile].cellPortals));
    PackedPortal *portals = static_cast<PackedPortal *>(
        build->writer.allocate(portalBytes, build->offsets[tile].packedPortals));
    build->writer.pending = false;
    int count = 0;
    for (int i = 0; i < build->tiles[tile]->cellCount; ++i) {
        int start = count;
        int index = build->heads[i];
        while (index) {
            --index;
            const PortalLink &link = build->links[index];
            PackedPortal record;
            record.high = (link.highX << 16) | link.highY;
            record.target = link.target;
            record.low = (link.lowX << 16) | link.lowY;
            record.flags = link.flags;
            portals[count] = record;
            index = build->links[index].next;
            ++count;
        }
        ranges[i].first = start;
        ranges[i].count = count - start;
    }
    return true;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_outputClusterPortals

// @f4 0x1428f01f0
namespace ns_Umbra_RuntimeTomeGenerator_outputExternalPortals {
// src: PDB 1.10.155 (Umbra::RuntimeTomeGenerator::outputExternalPortals)
namespace Umbra
{

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* ptr);
};

Allocator* Umbra_getAllocator(); // default allocator

struct ArrayHeader
{
    int count;
    uint32_t pad04;
    uint64_t pad08;
};

template <class T>
void deleteArray(Allocator* a, T* arr)
{
    if (!arr)
        return;
    ArrayHeader* hdr = (ArrayHeader*)arr - 1;
    int n = hdr->count;
    for (int i = 0; i < n; i++)
        arr[i].~T();
    a->deallocate(hdr);
}

template <class T>
class Array
{
public:
    Array(int size, Allocator* a) : m_allocator(a)
    {
        if (!m_allocator)
            m_allocator = Umbra_getAllocator();
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
        reset(size);
    }

    ~Array()
    {
        deleteArray(m_allocator, m_arr);
    }

    bool reset(int size);
    bool resize(int size);
    bool pushBack(const T& t);

private:
    bool update(int size, bool copy, bool shrink, bool exact);

public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_arr[i]; }
    const T& operator[](int i) const { return m_arr[i]; }
    T* getPtr() { return m_arr; }
    const T* getPtr() const { return m_arr; }

    Allocator* m_allocator;
    T* m_arr;
    int m_capacity;
    int m_size;
};

class OutOfMemoryException
{
};

template <class T>
bool Array<T>::update(int size, bool copy, bool shrink, bool exact)
{
    if (size == 0 && shrink)
    {
        if (m_arr)
            deleteArray(m_allocator, m_arr);
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (size > m_capacity || (shrink && size < m_capacity))
    {
        int dbl = size * 2;
        int minCap = 16;
        int newCap = exact ? size : ((dbl > minCap) ? dbl : minCap);
        void* raw = m_allocator->allocate((size_t)(newCap + 1) * sizeof(T), 0);
        if (!raw)
            throw OutOfMemoryException();
        ArrayHeader* hdr = (ArrayHeader*)raw;
        hdr->count = newCap;
        T* newArr = (T*)(hdr + 1);
        for (int i = 0; i < newCap; i++)
            new (newArr + i) T;
        m_capacity = newCap;
        if (newArr)
        {
            if (m_arr)
            {
                if (copy && m_size)
                {
                    int n = (m_size < size) ? m_size : size;
                    for (int i = 0; i < n; i++)
                        newArr[i] = m_arr[i];
                }
                deleteArray(m_allocator, m_arr);
            }
            m_arr = newArr;
        }
    }
    m_size = size;
    return true;
}

template <class T>
bool Array<T>::reset(int size)
{
    return update(size, false, false, true);
}

template <class T>
bool Array<T>::resize(int size)
{
    return update(size, true, false, false);
}

template <class T>
bool Array<T>::pushBack(const T& t)
{
    int idx = m_size;
    if (!update(idx + 1, true, false, false))
        return false;
    m_arr[idx] = t;
    return true;
}

class Portal
{
public:
    Portal() : m_data(0), m_target(0), m_xy(0), m_zw(0) {}

    bool isInternal() const { return !((m_data >> 28) & 1); }

    uint32_t m_data;
    uint32_t m_target;
    uint32_t m_xy;
    uint32_t m_zw;
};

struct ExternalPortal
{
    uint32_t data;
    uint32_t target;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;
    int32_t next;
};

struct TileInfo
{
    void* data;
    int32_t index;
    uint32_t unk0c;
    uint64_t unk10;
    int32_t extIndex;
    uint32_t unk1c;
    void* counts;
    void* portals;
};

class ExtTile
{
public:
    uint32_t unk00;
    uint32_t m_portalMask;
    uint32_t m_countsOfs;
    uint32_t m_portalsOfs;
};

struct PortalRange
{
    uint32_t first;
    uint32_t count;
};

struct PortalRecord
{
    uint32_t unk00;
    uint32_t mask;
    uint32_t countsOfs;
    uint32_t portalsOfs;
    uint64_t unk10;
    uint64_t unk18;
};

struct Heap
{
    uint64_t unk00;
    uint8_t* ptr;
    uint64_t unk10;
};

// Q14: wrapper preserves start-before-end load order in Segment::size()
struct SegEnd
{
    uint32_t v;
};

struct Segment
{
    uint32_t start;
    uint32_t end;

    uint32_t size() const
    {
        uint32_t s = start;
        SegEnd e = { end };
        return e.v - s;
    }
};

class RuntimeStructBuilder
{
public:
    bool reserveHeap(size_t size, size_t blockSize);

    void* alloc(uint32_t bytes, uint32_t& offset)
    {
        uint32_t aligned = (bytes + 15) & ~15;
        Heap& heap = m_heaps[m_heaps.getSize() - 1];
        void* ptr = heap.ptr;
        memset(ptr, 0, aligned);
        heap.ptr += aligned;
        offset = m_segments[m_current].size();
        m_segments[m_current].end += aligned;
        return ptr;
    }

    uint64_t unk00;
    Segment m_segments[16];
    int32_t m_current;
    uint8_t m_flag;
    Array<Heap> m_heaps;
};

struct CellBounds
{
    uint32_t v[6];
    uint32_t lo;
    uint32_t mid;
    uint32_t hi;
};

struct CellData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t cellsOfs;
};

// Same-unit cell boundary face test; defined earlier so the caller sees its register usage
static int Umbra_RuntimeTomeGenerator_outputExternalPortals_helper(const CellData* data, int cell)
{
    CellBounds b = ((const CellBounds*)(data + data->cellsOfs))[cell];
    uint32_t lo = b.lo;
    uint32_t mid = b.mid;
    uint32_t hi = b.hi;
    int flags = (((int)(0xfffe - (hi >> 16)) >> 31) & 8) |
                (((int)((lo >> 16) - 1) >> 31) & 1) |
                (((int)((mid >> 16) - 1) >> 31) & 16) |
                (((int)(0xfffe - (mid & 0xffff)) >> 31) & 2) |
                (((int)(0xfffe - (hi & 0xffff)) >> 31) & 32) |
                (((int)((lo & 0xffff) - 1) >> 31) & 4);
    return flags;
}

class RuntimeTomeGenerator
{
public:
    struct Result
    {
        uint64_t unk00;
        uint8_t* m_data;
        uint32_t m_recordsOfs;
    };

private:
    bool outputExternalPortals(ExtTile& tile, int numTiles, int tileIdx, const Result* result,
                               const Array<unsigned int>& visible, int faceMask);

    Allocator* getAllocator() const { return m_allocator; }

    Allocator* m_allocator;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    Array<TileInfo> m_tiles;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    Array<TileInfo> m_extTiles;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    Array<uint32_t> m_portalRemap;
    Array<int32_t> m_recordIndex;
    uint64_t unk178;
    Array<ExternalPortal> m_externalPortals;
    Array<int32_t> m_externalHeads;
    RuntimeStructBuilder m_builder;
    uint64_t unk258;
    uint64_t unk260;
    int32_t m_error;
};

bool RuntimeTomeGenerator::outputExternalPortals(ExtTile& tile, int numTiles, int tileIdx, const Result* result,
                                                 const Array<unsigned int>& visible, int faceMask)
{
    int cellIdx;
    if (tileIdx >= m_tiles.getSize())
        cellIdx = m_extTiles[tileIdx - m_tiles.getSize()].extIndex;
    else
        cellIdx = m_tiles[tileIdx].index;

    Array<Portal> tmp(32, m_allocator);

    int recordIdx = -1;
    uint8_t* base = 0;
    const PortalRecord* records = 0;
    const PortalRange* srcCounts = 0;
    uint32_t mask = 0;

    if (visible.getSize())
    {
        recordIdx = m_recordIndex[cellIdx];
        base = result->m_data;
        records = !result->m_recordsOfs ? 0 : (const PortalRecord*)(base + result->m_recordsOfs);
        srcCounts = !records[recordIdx].countsOfs ? 0 : (const PortalRange*)(base + records[recordIdx].countsOfs);
        if (tileIdx >= m_tiles.getSize())
            mask = records[recordIdx].mask & tile.m_portalMask;
    }

    if (!m_externalPortals.getSize() && !visible.getSize())
        return true;

    if (!m_builder.reserveHeap(numTiles * sizeof(PortalRange) + 16, 0x10000))
    {
        m_error = 1;
        return false;
    }

    PortalRange* outCounts = (PortalRange*)m_builder.alloc(numTiles * (uint32_t)sizeof(PortalRange), tile.m_countsOfs);

    Array<Portal> portals(m_externalPortals.getSize(), getAllocator());
    portals.reset(0);

    for (int i = 0; i < numTiles; i++)
    {
        int start = portals.getSize();
        bool include = srcCounts != 0;
        if (include && tileIdx < m_tiles.getSize() && faceMask)
            include = (faceMask & Umbra_RuntimeTomeGenerator_outputExternalPortals_helper((const CellData*)m_tiles[tileIdx].data, i)) != 0;

        if (include)
        {
            uint32_t recOfs = records[recordIdx].portalsOfs;
            // Q14: wrapper preserves shift-then-add offset calculation
            struct { uint32_t v; } mul = { srcCounts[i].first * (uint32_t)sizeof(Portal) };
            uint32_t ofs = recOfs + mul.v;
            const Portal* src = !ofs ? 0 : (const Portal*)(base + ofs);
            int numPortals = portals.getSize();

            if (!portals.resize(numPortals + srcCounts[i].count))
            {
                m_error = 1;
                return false;
            }

            Portal* dst = &portals[numPortals];
            for (int j = 0; j < (int)srcCounts[i].count; j++)
            {
                if (!src->isInternal())
                {
                    if (mask & (1u << (src->m_data >> 29)))
                    {
                        *dst = *src;
                        dst++;
                        numPortals++;
                        src++;
                    }
                }
                else
                {
                    int idx = src->m_data & 0x3ffffff;
                    if (visible.getPtr()[idx >> 5] & (1u << (idx & 31)))
                    {
                        *dst = *src;
                        uint32_t remapped = m_portalRemap.getPtr()[idx];
                        dst->m_data = (dst->m_data & 0xfc000000) | remapped;
                        dst++;
                        numPortals++;
                    }
                    src++;
                }
            }

            portals.resize(numPortals);
        }

        int ext = m_externalHeads[i];
        while (ext)
        {
            int idx = ext - 1;
            const ExternalPortal& ep = m_externalPortals[idx];
            Portal p;
            p.m_data = ep.data;
            int x = ep.x;
            int y = ep.y;
            int z = ep.z;
            int w = ep.w;
            p.m_target = ep.target;
            p.m_xy = (x << 16) | z;
            p.m_zw = (y << 16) | w;
            portals.pushBack(p);
            ext = m_externalPortals[idx].next;
        }

        outCounts[i].first = start;
        outCounts[i].count = portals.getSize() - start;
    }

    m_builder.m_flag = 0;
    if (!m_builder.reserveHeap((size_t)portals.getSize() * sizeof(Portal) + 16, 0x10000))
    {
        m_error = 1;
        return false;
    }

    int portalsBytes = portals.getSize() * (int)sizeof(Portal);
    Portal* out = (Portal*)m_builder.alloc((uint32_t)portalsBytes, tile.m_portalsOfs);
    memcpy(out, portals.getPtr(), portalsBytes);
    m_builder.m_flag = 0;

    if (tileIdx < m_tiles.getSize())
    {
        m_tiles[tileIdx].counts = outCounts;
        m_tiles[tileIdx].portals = out;
    }
    else
    {
        m_extTiles[tileIdx - m_tiles.getSize()].counts = outCounts;
        m_extTiles[tileIdx - m_tiles.getSize()].portals = out;
    }

    return true;
}

} // namespace Umbra
}   // namespace ns_Umbra_RuntimeTomeGenerator_outputExternalPortals

// @f4 0x1428f07d0
namespace ns_Umbra_RuntimeTomeGenerator_outputObjects {
// Only the target signature is confirmed by the symbol record. The other names,
// including fields, parameters and locals, describe the inferred layout and behavior.
namespace Umbra
{

typedef unsigned int Uint32;
typedef unsigned char Uint8;

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* block);
};

} // namespace Umbra

Umbra::Allocator* Umbra_getAllocator(); // Q14: default allocator accessor by address.
namespace Umbra
{

class OutOfMemoryException
{
};

// Q14: return the selected input by reference, including the first input on ties.
template <class T> inline const T& min2(const T& a, const T& b)
{
    return (a <= b) ? a : b;
}
template <class T> inline const T& max2(const T& a, const T& b)
{
    return (a >= b) ? a : b;
}

// Q14: use a 16-byte allocation header and preserve the count type until the header write.
struct ArrayHeader
{
    int count;
    int unk04;
    Uint32 unk08;
    Uint32 unk0c;
};

template <class T, class Count> inline T* allocateArray(Allocator* allocator, Count count)
{
    ArrayHeader* header =
        static_cast<ArrayHeader*>(allocator->allocate(sizeof(ArrayHeader) + count * sizeof(T), 0));
    if (!header)
        throw OutOfMemoryException();
    header->count = static_cast<int>(count);
    return reinterpret_cast<T*>(header + 1);
}

// Q14: pass the owner separately and destroy elements in reverse order before releasing the header.
template <class T> inline void destroyArray(Allocator* owner, T* arr)
{
    ArrayHeader* block = reinterpret_cast<ArrayHeader*>(arr) - 1;
    for (int i = block->count; i > 0; --i)
        arr[i - 1].~T();
    owner->deallocate(block);
}

class DataPtr
{
public:
    template <class T> T* getPtr(const void* base) const
    {
        if (!m_offset)
            return 0;
        return (T*)((const Uint8*)base + m_offset);
    }

    Uint32 m_offset;
};

class Base
{
public:
    Base(Allocator* a = 0) { setAllocator(a); }
    void setAllocator(Allocator* a)
    {
        m_allocator = a;
        if (!m_allocator)
            m_allocator = Umbra_getAllocator();
    }
    Allocator* getAllocator() const { return m_allocator; }

    Allocator* m_allocator;
};

template <class T> class Array : public Base
{
public:
    Array(Allocator* a = 0) : Base(a)
    {
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
    }
    Array(int size, Allocator* a) : Base(a)
    {
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
        reset(size);
    }
    ~Array() { clear(); }
    void clear()
    {
        if (m_arr)
            destroyArray(getAllocator(), m_arr);
        m_arr = 0;
        m_capacity = 0;
        m_size = 0;
    }

private:
    // Q14: grow releases the old array and reports a replacement. Only reset installs it.
    bool grow(int size, T*& newArr)
    {
        if (size > m_capacity)
        {
            newArr = allocateArray<T>(getAllocator(), size);
            m_capacity = size;
            if (newArr)
            {
                if (m_arr)
                    destroyArray(getAllocator(), m_arr);
                return true;
            }
        }
        return false;
    }

public:
    void reset(int size)
    {
        T* newArr;
        if (grow(size, newArr))
            m_arr = newArr;
        m_size = size;
    }
    bool pushBack(const T& value);

    int getSize() const { return m_size; }
    T* getPtr() { return m_arr; }
    T& operator[](int i) { return m_arr[i]; }

    T* m_arr;
    int m_capacity;
    int m_size;
};

// Q14: expose integer append through a specialization so the two arguments can share a slot.
// @f4-second-body 0x1428f1d80
bool Umbra_Array_int_pushBack(Array<int>* cells, const int& value)
{
    int old = cells->m_size;
    int size = cells->m_size + 1;
    if (size > cells->m_capacity)
    {
        int capacity = max2(16, 2 * size);
        int* data = allocateArray<int>(cells->getAllocator(), capacity);
        cells->m_capacity = capacity;
        if (data)
        {
            if (cells->m_arr)
            {
                if (cells->m_size)
                {
                    const int* src = cells->m_arr;
                    int n = min2(cells->m_size, size);
                    for (int i = 0; i < n; ++i)
                        data[i] = src[i];
                }
                // Q14: check the old pointer again after copying, before handing it to the allocator.
                if (cells->m_arr)
                    destroyArray(cells->getAllocator(), cells->m_arr);
            }
            cells->m_arr = data;
        }
    }
    cells->m_size = size;
    cells->m_arr[old] = value;
    return true;
}

template <> inline bool Array<int>::pushBack(const int& v)
{
    return Umbra_Array_int_pushBack(this, v);
}

template <class K> inline Uint32 getHashValue(const K& key)
{
    Uint32 h = (Uint32)key;
    // Q14: accumulate the shifted terms in this order for both key types.
    Uint32 r = h >> 20;
    r += h + (h >> 10);
    r += h >> 5;
    return r;
}

template <class K, class V> class Hash : public Base
{
public:
    struct Entry
    {
        int next;
        K key;
        V value;
    };

    struct Iterator
    {
        int bucket;
        int entry;
    };

    Hash(Allocator* a = 0) : Base(a)
    {
        m_hash = 0;
        m_entries = 0;
        m_freeList = -1;
        m_hashSize = 0;
        m_numKeys = 0;
    }
    ~Hash() { clear(); }
    void clear()
    {
        if (m_hash)
            destroyArray(getAllocator(), m_hash);
        if (m_entries)
            destroyArray(getAllocator(), m_entries);
        m_hash = 0;
        m_entries = 0;
        m_freeList = -1;
        m_hashSize = 0;
        m_numKeys = 0;
    }
    int getNumKeys() const { return m_numKeys; }

    int* getBucket(const K& key) const
    {
        if (!m_hashSize)
            return 0;
        return &m_hash[getHashValue(key) & (m_hashSize - 1)];
    }
    V* get(const K& key) const
    {
        int* bucket = getBucket(key);
        if (!bucket)
            return 0;
        int index = *bucket;
        while (index != -1)
        {
            if (m_entries[index].key == key)
                return &m_entries[index].value;
            index = m_entries[index].next;
        }
        return 0;
    }
    V* insert(const K& key, const V& value)
    {
        if (m_freeList == -1 && !rehash(0))
            return 0;
        // Q14: pop through the head field, then write the key, value and chain link through the saved index.
        int index = m_freeList;
        m_freeList = m_entries[m_freeList].next;
        Uint32 bucket = getHashValue(key) & (m_hashSize - 1);
        m_entries[index].key = key;
        m_entries[index].value = value;
        m_entries[index].next = m_hash[bucket];
        m_hash[bucket] = index;
        m_numKeys++;
        return &m_entries[index].value;
    }

    Iterator iterate() const
    {
        Iterator it;
        it.bucket = 0;
        it.entry = -1;
        if (m_hashSize)
        {
            it.entry = m_hash[0];
            if (it.entry == -1)
                advance(it);
        }
        return it;
    }
    void advance(Iterator& it) const
    {
        while (it.entry == -1 && it.bucket < m_hashSize)
        {
            it.bucket++;
            it.entry = it.bucket < m_hashSize ? m_hash[it.bucket] : -1;
        }
    }
    void next(Iterator& it) const
    {
        it.entry = m_entries[it.entry].next;
        advance(it);
    }
    bool isValid(const Iterator& it) const { return it.bucket < m_hashSize && it.entry != -1; }
    const K& getKey(const Iterator& it) const { return m_entries[it.entry].key; }
    const V& getValue(const Iterator& it) const { return m_entries[it.entry].value; }

private:
    bool rehash(size_t size);
    friend bool Umbra_Hash_int_int_rehash(Hash<int, int>*, size_t);

    int* m_hash;
    Entry* m_entries;
    int m_freeList;
    int m_hashSize;
    int m_numKeys;
};

// Q14: expose the signed rehash through a specialization so the caller can track table updates.
// @f4-second-body 0x1428f25e0
bool Umbra_Hash_int_int_rehash(Hash<int, int>* self, size_t newSize)
{
    typedef Hash<int, int>::Entry Entry;
    if (!newSize)
    {
        newSize = 2 * self->m_hashSize;
        if (newSize < 4)
            newSize = 4;
    }
    Entry* table = 0;
    int* hash = 0;
    try
    {
        table = allocateArray<Entry>(self->m_allocator, newSize);
        hash = allocateArray<int>(self->m_allocator, newSize);
    }
    catch (OutOfMemoryException)
    {
        if (hash)
            destroyArray(self->m_allocator, hash);
        if (table)
            destroyArray(self->m_allocator, table);
        throw;
    }
    memset(table, 0, sizeof(Entry) * newSize);
    memset(hash, 0, sizeof(int) * newSize);
    for (int i = 0; i < static_cast<int>(newSize); ++i)
    {
        table[i].next = -1;
        hash[i] = -1;
    }
    int count = 0;
    if (self->m_hashSize)
    {
        for (int i = 0; i < self->m_hashSize; ++i)
        {
            for (int old = self->m_hash[i]; old != -1; old = self->m_entries[old].next)
            {
                unsigned bucket = getHashValue(self->m_entries[old].key) & (static_cast<unsigned>(newSize) - 1);
                table[count].key = self->m_entries[old].key;
                table[count].value = self->m_entries[old].value;
                table[count].next = hash[bucket];
                hash[bucket] = count++;
            }
        }
        if (self->m_hash)
            destroyArray(self->m_allocator, self->m_hash);
        if (self->m_entries)
            destroyArray(self->m_allocator, self->m_entries);
    }
    for (int i = count; i < static_cast<int>(newSize); ++i)
        table[i].next = i + 1;
    table[newSize - 1].next = -1;
    self->m_freeList = count;
    self->m_hash = hash;
    self->m_entries = table;
    self->m_hashSize = static_cast<int>(newSize);
    return true;
}
template <> inline bool Hash<int, int>::rehash(size_t newSize)
{
    return Umbra_Hash_int_int_rehash(this, newSize);
}

template <class K> class UnionFind : public Base
{
public:
    UnionFind(Allocator* a = 0) : Base(a), m_hash(a), m_parent(a), m_rank(a) {}
    void clear()
    {
        m_hash.clear();
        m_parent.reset(0);
        m_rank.reset(0);
    }
    void unionSets(const K& a, const K& b);

    int getIndex(const K& key)
    {
        int* found = m_hash.get(key);
        if (found)
            return *found;
        // Q14: pass the new index by reference before appending the unit rank.
        int index = m_parent.getSize();
        m_hash.insert(key, index);
        m_parent.pushBack(index);
        m_rank.pushBack(1);
        return index;
    }
    int findRoot(int index)
    {
        int root = index;
        while (m_parent[root] != root && m_parent[root] != -1)
            root = m_parent[root];
        while (index != root)
        {
            int next = m_parent[index];
            m_parent[index] = root;
            index = next;
        }
        return root;
    }
    int findSet(const K& key) { return findRoot(getIndex(key)); }

    Hash<K, int> m_hash;
    Array<int> m_parent;
    Array<int> m_rank;
};

class Vector2
{
public:
    Vector2(float ax, float ay) : x(ax), y(ay) {}

    float x;
    float y;
};

class Vector3
{
public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

    float x;
    float y;
    float z;
};

inline Vector3 min(const Vector3& a, const Vector3& b)
{
    return Vector3(min2(a.x, b.x), min2(a.y, b.y), min2(a.z, b.z));
}
inline Vector3 max(const Vector3& a, const Vector3& b)
{
    return Vector3(max2(a.x, b.x), max2(a.y, b.y), max2(a.z, b.z));
}

class AABB
{
public:
    AABB() : m_min(FLT_MAX, FLT_MAX, FLT_MAX), m_max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}

    bool isOK() const { return m_min.x <= m_max.x && m_min.y <= m_max.y && m_min.z <= m_max.z; }
    void grow(const AABB& o)
    {
        m_min = min(m_min, o.m_min);
        m_max = max(m_max, o.m_max);
    }

    Vector3 m_min;
    Vector3 m_max;
};

// Per-object distance bounds: the box used for distance tests and the near and far draw distances.
struct ObjectDistance
{
    void getBounds(AABB& bounds) const
    {
        bounds.m_min = m_boundMin;
        bounds.m_max = m_boundMax;
    }
    void setBounds(const AABB& bounds)
    {
        m_boundMin = bounds.m_min;
        m_boundMax = bounds.m_max;
    }

    Vector3 m_boundMin;
    float m_nearDistance;
    Vector3 m_boundMax;
    float m_farDistance;
};

class Tome
{
public:
    int getObjectUserIDs(int objectIndex, Uint32* userIDs, int count) const; // Q14: object ID reader by address.
};

class ImpTome : public Tome
{
public:
    Uint32 m_versionMagic;
    Uint32 m_crc32;
    Uint32 m_size;
    float m_lodBaseDistance;
    Uint32 m_flags;
    AABB m_bounds;
    Uint32 m_treeNodes;
    DataPtr m_treeData;
    Uint32 m_treeInfo;
    int m_treeSplitCount;
    DataPtr m_treeSplits;
    int m_numObjects;
    DataPtr m_objBounds;
    DataPtr m_objDistances;
    DataPtr m_objGroupStarts;
    DataPtr m_objUserIDs;
};

struct Segment
{
    Uint32 start;
    Uint32 end;
};

struct Heap
{
    Uint8* m_start;
    Uint8* m_ptr;
    Uint8* m_end;
};

class RuntimeStructBuilder
{
public:
    bool reserveHeap(size_t size, size_t blockSize); // Q14: heap reservation by address.

    // Q14: take a full-width byte count and keep the aligned 32-bit length across the clear.
    Uint8* allocOutputInline(DataPtr& ptr, size_t bytes)
    {
        Uint32 size = (static_cast<Uint32>(bytes) + 15) & ~15u;
        Heap& heap = m_heaps[m_heaps.getSize() - 1];
        Uint8* p = heap.m_ptr;
        memset(p, 0, size);
        heap.m_ptr += size;
        ptr.m_offset = getCurrentOffset();
        advance(size);
        return p;
    }
    Uint32 getCurrentOffset() const { return m_segments[m_current].end - m_segments[m_current].start; }
    void advance(Uint32 size) { m_segments[m_current].end += size; }

    Allocator* m_allocator;
    Segment m_segments[16];
    int m_current;
    Uint8 m_building;
    Array<Heap> m_heaps;
};

namespace TomeCollection
{
enum ErrorCode
{
    SUCCESS = 0,
    ERROR_OUT_OF_MEMORY = 1
};
}

class RuntimeTomeGenerator
{
private:
    bool outputObjects(ImpTome& tome, Hash<Uint32, int>& objectMap);

    Allocator* m_allocator;
    Allocator* m_outputAllocator;
    int unk10, unk14, unk18, unk1c;
    unsigned __int64 unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    const ImpTome** m_tomes;
    int m_numTomes;
    struct InputTile;
    struct GeneratedTile;
    struct Portal;
    Array<InputTile> m_tiles;
    AABB m_bounds;
    AABB m_generatedBounds;
    Array<int> m_tomeStarts;
    Array<int> m_nodeToTile;
    Array<GeneratedTile> m_generated;
    Array<int> m_externalPortals;
    int m_numSlots;
    int unk114;
    unsigned __int64 unk118, unk120, unk128, unk130, unk138, unk140;
    Array<int> m_nodeMap;
    Array<int> m_slotMap;
    int m_builtFaces;
    int m_copiedFaces;
    Array<Portal> m_portals;
    Array<int> m_heads;
    RuntimeStructBuilder m_builder;
    void* m_tomeOutputs;
    void* m_tileOutputs;
    TomeCollection::ErrorCode m_error;
};

// src: PDB 1.10.155 0x1428f07d0
bool RuntimeTomeGenerator::outputObjects(ImpTome& tome, Hash<Uint32, int>& objectMap)
{
    Array<Uint32> userIDs(16, m_allocator);

    bool hasDistances = false;
    bool hasGroups = false;
    for (int i = 0; i < m_numTomes; i++)
    {
        const ImpTome* t = m_tomes[i];
        if (t->m_objGroupStarts.getPtr<const int>(t))
            hasGroups = true;
        if (t->m_objDistances.m_offset)
            hasDistances = true;
        if (hasGroups && hasDistances)
            break;
    }

    UnionFind<Uint32> unionFind(m_allocator);
    if (hasGroups)
    {
        for (int i = 0; i < m_numTomes; i++)
        {
            const ImpTome* t = m_tomes[i];
            for (int j = 0; j < t->m_numObjects; j++)
            {
                int count = t->getObjectUserIDs(j, 0, 0);
                userIDs.reset(count);
                t->getObjectUserIDs(j, userIDs.getPtr(), count);
                for (int k = 0; k < userIDs.getSize(); k++)
                {
                    // Q14: copy each ID before the first-element test so the union call takes its address.
                    Uint32 userID = userIDs[k];
                    if (k > 0)
                        unionFind.unionSets(userIDs[0], userID);
                }
            }
        }
    }

    int numObjects = 0;
    {
        Hash<int, int> groupMap(m_allocator);
        for (int i = 0; i < m_numTomes; i++)
        {
            const ImpTome* t = m_tomes[i];
            for (int j = 0; j < t->m_numObjects; j++)
            {
                int count = t->getObjectUserIDs(j, 0, 0);
                userIDs.reset(count);
                t->getObjectUserIDs(j, userIDs.getPtr(), count);
                for (int k = 0; k < userIDs.getSize(); k++)
                {
                    Uint32 userID = userIDs[k];
                    if (objectMap.get(userID))
                        continue;
                    if (hasGroups)
                    {
                        int root = unionFind.findSet(userID);
                        int* index = groupMap.get(root);
                        if (!index)
                            index = groupMap.insert(root, numObjects);
                        if (*index == numObjects)
                            numObjects++;
                        if (!objectMap.insert(userID, *index))
                        {
                            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
                            return false;
                        }
                    }
                    else
                    {
                        if (!objectMap.insert(userID, numObjects++))
                        {
                            m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
                            return false;
                        }
                    }
                }
            }
        }
    }
    unionFind.clear();

    tome.m_numObjects = numObjects;
    size_t boundsSize = numObjects * sizeof(AABB);
    size_t distanceSize = hasDistances ? numObjects * sizeof(ObjectDistance) : 0;
    size_t userIDSize = objectMap.getNumKeys() * sizeof(Uint32);
    size_t groupSize = hasGroups ? (numObjects + 1) * sizeof(int) : 0;
    if (!m_builder.reserveHeap(boundsSize + distanceSize + userIDSize + groupSize + 4 * 16, 0x10000))
    {
        m_error = TomeCollection::ERROR_OUT_OF_MEMORY;
        return false;
    }

    AABB* bounds = (AABB*)m_builder.allocOutputInline(tome.m_objBounds, boundsSize);
    for (int i = 0; i < tome.m_numObjects; i++)
        bounds[i] = AABB();
    ObjectDistance* distances = 0;
    if (hasDistances)
        distances = (ObjectDistance*)m_builder.allocOutputInline(tome.m_objDistances, distanceSize);
    Uint32* outUserIDs = (Uint32*)m_builder.allocOutputInline(tome.m_objUserIDs, userIDSize);
    int* groupStarts = 0;
    if (hasGroups)
        groupStarts = (int*)m_builder.allocOutputInline(tome.m_objGroupStarts, groupSize);
    m_builder.m_building = 0;

    for (Hash<Uint32, int>::Iterator it = objectMap.iterate(); objectMap.isValid(it); objectMap.next(it))
    {
        Uint32 userID = objectMap.getKey(it);
        int index = objectMap.getValue(it);
        if (groupStarts)
            groupStarts[index + 1]++;
        outUserIDs[index] = userID;
    }

    if (hasGroups)
    {
        for (int i = 0; i < tome.m_numObjects; i++)
            groupStarts[i + 1] += groupStarts[i];
        for (int i = tome.m_numObjects - 1; i >= 0; i--)
        {
            int start = groupStarts[i];
            int end = groupStarts[i + 1];
            for (int k = start; k < end; k++)
                outUserIDs[k] = outUserIDs[i];
        }
        for (Hash<Uint32, int>::Iterator it = objectMap.iterate(); objectMap.isValid(it); objectMap.next(it))
        {
            Uint32 userID = objectMap.getKey(it);
            int index = objectMap.getValue(it);
            int slot = groupStarts[index];
            Uint32 first = outUserIDs[slot++];
            if (userID != first)
            {
                while (outUserIDs[slot] != first)
                    slot++;
                outUserIDs[slot] = userID;
            }
        }
    }

    for (int i = 0; i < m_numTomes; i++)
    {
        const ImpTome* t = m_tomes[i];
        // Q14: read both offsets before resolving either source address.
        DataPtr boundsPtr = t->m_objBounds;
        DataPtr distancesPtr = t->m_objDistances;
        const AABB* srcBounds = boundsPtr.getPtr<const AABB>(t);
        const ObjectDistance* srcDistances = distancesPtr.getPtr<const ObjectDistance>(t);
        for (int j = 0; j < t->m_numObjects; j++)
        {
            int count = t->getObjectUserIDs(j, 0, 0);
            userIDs.reset(count);
            t->getObjectUserIDs(j, userIDs.getPtr(), count);

            // Q14: assign the source box after construction, then copy it as the default distance box.
            AABB aabb;
            aabb = srcBounds[j];
            AABB distanceBounds = aabb;
            Vector2 distanceRange(0.f, FLT_MAX);
            if (srcDistances)
            {
                srcDistances[j].getBounds(distanceBounds);
                distanceRange = Vector2(srcDistances[j].m_nearDistance, srcDistances[j].m_farDistance);
            }

            for (int k = 0; k < userIDs.getSize(); k++)
            {
                Uint32 userID = userIDs[k];
                int index = *objectMap.get(userID);
                // Q14: index the destination at each use instead of retaining a box reference across both branches.
                if (bounds[index].isOK())
                {
                    bounds[index].grow(aabb);
                    if (hasDistances)
                    {
                        ObjectDistance& dist = distances[index];
                        // Q14: fill a local box by reference before merging the distance bounds.
                        AABB grown;
                        dist.getBounds(grown);
                        grown.grow(distanceBounds);
                        dist.setBounds(grown);
                        dist.m_nearDistance = min2(dist.m_nearDistance, distanceRange.x);
                        dist.m_farDistance = max2(dist.m_farDistance, distanceRange.y);
                    }
                }
                else
                {
                    // Q14: copy the lower vector as a unit and write the upper coordinates through one reference.
                    bounds[index].m_min = aabb.m_min;
                    Vector3& high = bounds[index].m_max;
                    high.x = aabb.m_max.x;
                    high.y = aabb.m_max.y;
                    high.z = aabb.m_max.z;
                    if (hasDistances)
                    {
                        ObjectDistance& dist = distances[index];
                        dist.setBounds(distanceBounds);
                        dist.m_nearDistance = distanceRange.x;
                        dist.m_farDistance = distanceRange.y;
                    }
                }
            }
        }
    }
    return true;
}

} // namespace Umbra
}   // namespace ns_Umbra_RuntimeTomeGenerator_outputObjects

// @f4 0x1428f3b10
namespace ns_Umbra_RuntimeTomeGenerator_selectSplit {
namespace Umbra
{

struct AABB
{
    float minCoord[3];
    float maxCoord[3];
};

struct SplitTileEntry
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    AABB bounds;
};

struct RuntimeTomeGenerator
{
    // src: reasoned name (Umbra::RuntimeTomeGenerator split-plane selection on an axis, ordered between resize and store)
    bool selectSplit(const int* indices, int count, const AABB& bounds, int axis, float& bestSplit, bool& separated);

private:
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
    uint64_t unk50;
    SplitTileEntry** items;
};

}

// src: reasoned name (Umbra::RuntimeTomeGenerator split-plane selection on an axis, ordered between resize and store)
bool Umbra::RuntimeTomeGenerator::selectSplit(const int* indices, int count, const AABB& bounds, int axis, float& bestSplit, bool& separated)
{
    separated = true;

    float center[3];
    center[0] = (bounds.maxCoord[0] + bounds.minCoord[0]) * 0.5f;
    center[1] = (bounds.maxCoord[1] + bounds.minCoord[1]) * 0.5f;
    center[2] = (bounds.maxCoord[2] + bounds.minCoord[2]) * 0.5f;

    float split = center[axis];
    bestSplit = split;

    // Test whether the bounds center cleanly separates all items along this axis.
    bool ok = false;
    {
        int left = 0;
        int right = 0;
        int i = 0; // Q14: explicit pre-branch init + pointer walk matches 32-bit loop counter and avoids widening
        bool straddles = false;
        if (count > 0)
        {
            SplitTileEntry** localItems = items; // Q14: caching items inside the guard loads from rcx rather than rsi
            const int* p = indices;
            do
            {
                SplitTileEntry* item = localItems[*p];
                if (item->bounds.maxCoord[axis] <= split)
                    ++left;
                else if (item->bounds.minCoord[axis] >= split)
                    ++right;
                else
                {
                    straddles = true;
                    break;
                }
                ++i;
                ++p;
            } while (i < count);
        }
        if (!straddles && left != 0 && right != 0)
            ok = true;
    }

    if (!ok)
    {
        separated = false;
        bool found = false;
        int bestDiff = 0x7fffffff;

        // Fall back to trying each item's max coordinate as a clean split plane, picking the most balanced one.
        for (int i = 0; i < count; ++i)
        {
            float candidateSplit = items[indices[i]]->bounds.maxCoord[axis];
            int left = 0;
            int right = 0;
            int j = 0; // Q14: explicit pre-branch init + pointer walk preserves the inner count guard and r8d/rcx regalloc
            bool straddles = false;
            if (count > 0)
            {
                const int* p = indices;
                do
                {
                    SplitTileEntry* item = items[*p];
                    if (item->bounds.maxCoord[axis] <= candidateSplit)
                        ++left;
                    else if (item->bounds.minCoord[axis] >= candidateSplit)
                        ++right;
                    else
                    {
                        straddles = true;
                        break;
                    }
                    ++j;
                    ++p;
                } while (j < count);
            }
            if (!straddles && left != 0 && right != 0)
            {
                int diff = 2 * left - count;
                if (diff < 0)
                    diff = -diff;
                if (left > 0 && left < count && diff < bestDiff)
                {
                    bestSplit = candidateSplit;
                    found = true;
                    bestDiff = diff;
                }
            }
        }

        if (!found)
            return false;
    }

    return true;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_selectSplit

// @f4 0x1428f46b0
namespace ns_Umbra_RuntimeTomeGenerator_serializeTopLevel {
struct WriteBlock {
    unsigned char *start, *cursor, *end;
};
struct SectionOffsets {
    int start, cursor;
};
struct PortalWriter {
    void *allocator;
    SectionOffsets sections[16];
    int section;
    bool pending;
    char state[11];
    WriteBlock *blocks;
    int capacity, blockCount;

    void *allocate(size_t bytes, unsigned &offset) {
        unsigned size = (static_cast<unsigned>(bytes) + 15) & ~15u;
        WriteBlock &block = blocks[blockCount - 1];
        void *result = block.cursor;
        memset(result, 0, size);
        block.cursor += size;
        offset = sections[section].cursor - sections[section].start;
        sections[section].cursor += size;
        return result;
    }
};

struct Vec3 {
    float c[3];
    void set(const Vec3 &p) {
        c[0] = p.c[0];
        c[1] = p.c[1];
        c[2] = p.c[2];
    }
};
struct Bounds {
    Vec3 low, high;
};
struct CellRecord {
    unsigned metadata[2];
    int selectedIndex;
    unsigned fields[9];
};
struct ExtendedCell {
    unsigned metadata[6];
    int selectedIndex;
    unsigned fields[5];
};
struct NodeData {
    const unsigned *nodes, *prefix;
    NodeData() {}
    NodeData(int n, const unsigned *bits) : nodes(bits), prefix(bits + unsigned((2 * n + 31) >> 5)) {}
};
struct TreeView {
    int nodeCount;
    NodeData data;
    struct PlaneArray {
        const unsigned *base;
        int offset, elementSize, count;
    } planes;
    TreeView(int n, const unsigned *bits, const PlaneArray &array) {
        nodeCount = n;
        data = NodeData(n, bits);
        planes = array;
    }
};
struct CellList {
    void *allocator;
    int *data;
    int capacity, count;
};
struct TreeHeader {
    unsigned flags : 5;
    unsigned nodeCount : 27;
    unsigned nodeOffset, treeInfo;
    int planeCount;
    unsigned planeOffset;
};
struct TileOutput {
    char header[0x2c];
    TreeHeader treeHeader;
    char sections[0x94 - 0x40];
    int depth;
    unsigned visibilityOffset;
};
struct TileBuilder {
    char context[0x20];
    TreeView tree;
    char tables[0x70 - 0x50];
    CellRecord *cells;
    int capacity, count;
    char construction[0x98 - 0x80];
    Bounds bounds;
    char buildArgs[0xc8 - 0xb0];
    CellList selected;
    void *extraAllocator;
    ExtendedCell *extra;
    char extraState[0x110 - 0xf0];
    int selectedCount;
    char work[0x1b0 - 0x114];
    PortalWriter writer;
    char outputState[0x268 - 0x258];
    int error;
};
struct TreeSource;
extern bool Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize_RuntimeStructBuilder(TreeSource *, PortalWriter *, TreeHeader *, CellList *, unsigned **, unsigned **,
                          const Bounds &);
extern int Umbra_KDTree_getMaxDepth(TreeView *);
extern void Umbra_KDTree_getPaths(TreeView *, void *, int);
extern bool Umbra_RuntimeStructBuilder_reserveHeap(PortalWriter *, size_t, unsigned);
bool Umbra_RuntimeTomeGenerator_serializeTopLevel(TileBuilder *builder, TreeSource *source, TileOutput *out) {
    {
        Bounds bounds;
        bounds.low.set(builder->bounds.low);
        unsigned *nodes = 0, *planeData = 0;
        bounds.high.set(builder->bounds.high);
        if (!Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize_RuntimeStructBuilder(source, &builder->writer, &out->treeHeader, &builder->selected, &nodes, &planeData,
                           bounds)) {
            builder->error = 1;
            return false;
        }
        builder->selectedCount = builder->selected.count;
        for (int i = 0; i < builder->count; ++i)
            builder->cells[i].selectedIndex = -1;
        for (int i = 0; i < builder->selectedCount; ++i) {
            int index = builder->selected.data[i];
            if (index >= 0) {
                if (index >= builder->count)
                    builder->extra[index - builder->count].selectedIndex = i;
                else
                    builder->cells[index].selectedIndex = i;
            }
        }
        TreeView::PlaneArray planes;
        planes.base = planeData - 1;
        planes.offset = 4;
        planes.elementSize = 4;
        planes.count = out->treeHeader.planeCount;
        int count = out->treeHeader.nodeCount;
        builder->tree = TreeView(count, nodes, planes);
    }
    int depth = Umbra_KDTree_getMaxDepth(&builder->tree);
    int bytes = ((builder->selectedCount * depth + 31) >> 5) * 4;
    if (!Umbra_RuntimeStructBuilder_reserveHeap(&builder->writer, bytes + 16, 65536)) {
        builder->error = 1;
        return false;
    }
    void *data = builder->writer.allocate(bytes, out->visibilityOffset);
    memset(data, 0, ((builder->selectedCount * depth + 31) >> 5) * sizeof(unsigned));
    Umbra_KDTree_getPaths(&builder->tree, data, depth);
    builder->writer.pending = false;
    out->depth = depth;
    return true;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_serializeTopLevel

// @f4 0x1428f4b80
namespace ns_Umbra_RuntimeTomeGenerator_splitPartition {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    float values[1];
};

struct Table
{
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
    uint64_t unk50;
    Item** items;
};

int Umbra_RuntimeTomeGenerator_splitPartition(Table* table, int valueIndex, float threshold, int* order, int count)
{
    const int64_t total = count;
    int kept = 0;
    int64_t readIndex = 0;
    int64_t writeIndex = 0;

    for (; readIndex < total; ++readIndex)
    {
        Item* item = table->items[order[readIndex]];
        const int id = order[readIndex];
        if (threshold >= item->values[valueIndex])
        {
            if (readIndex != writeIndex)
            {
                const int other = order[writeIndex];
                order[readIndex] = other;
                order[writeIndex] = id;
            }
            ++kept;
            ++writeIndex;
        }
    }

    return kept;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_splitPartition

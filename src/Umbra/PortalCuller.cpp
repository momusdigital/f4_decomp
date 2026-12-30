// Functions of Umbra/PortalCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <algorithm>
#include <math.h>

// @f4 0x142911770
#pragma push_macro("UMBRA_ASSERT")
namespace ns_Umbra_PortalCuller_dtor {
namespace Umbra { class StackAlloc; }
void Umbra_unmapArray(Umbra::StackAlloc* alloc, const void* ptr);

void UmbraAssertFailed(const char* apExpression);
#define UMBRA_ASSERT(e) do { if (!(e)) UmbraAssertFailed(#e); } while (0)

// src: PDB 1.10.155 Umbra::PortalCuller::~PortalCuller (0x142911770)
namespace Umbra
{
    class StackAlloc
    {
    public:
        void* allocate(size_t size, const char* name);
        void deallocate(void* ptr);

        uint8_t unknown000[0x20];
    };

    struct AllocOwner
    {
        uint8_t unknown000[8];
        StackAlloc unknown008;
    };

    class ArrayMapper
    {
    public:
        ~ArrayMapper();

        void* unknown000;
        uint8_t unknown008[0x10];
        void* unknown018;
        int unknown020;
        uint8_t unknown024[4];
        unsigned int unknown028;
        uint8_t unknown02c[0xc];
    };

    namespace Umbra_DepthBuffer_CachedBlockRow_dtor
    {
        struct Element
        {
            ~Element();
            uint8_t unknown000[0x18];
        };
    }

    struct ElementPair
    {
        ~ElementPair()
        {
            UMBRA_ASSERT(GetCount() <= Capacity);
        }

        enum { Capacity = 2 };
        int GetCount() const { return Capacity; }

        uint8_t unknown000[0x18];
        Umbra_DepthBuffer_CachedBlockRow_dtor::Element elements[2];
    };

    struct MappedGroup
    {
        ~MappedGroup();

        AllocOwner* unknown000;
        uint8_t unknown008[0x10];
        char* unknown018;
        uint8_t unknown020[8];
        char* unknown028;
        uint8_t unknown030[0x20];
        char* unknown050;
    };

    inline MappedGroup::~MappedGroup()
    {
        unknown000->unknown008.deallocate(unknown050);
        if (unknown018)
        {
            unknown000->unknown008.deallocate(unknown018 - 0x10);
        }
        Umbra_unmapArray(&unknown000->unknown008, unknown028);
    }

    class PortalCuller
    {
    public:
        ~PortalCuller();

        AllocOwner* unknown000;
        uint8_t unknown008[0x138];
        char* unknown140;
        uint8_t unknown148[0x40];
        char* unknown188;
        ElementPair unknown190;
        ElementPair unknown1d8;
        MappedGroup unknown220;
        uint8_t unknown278[0x730];
        char* unknown9a8;
        uint8_t unknown9b0[0x230];
        ArrayMapper unknownbe0;
        ArrayMapper unknownc18;
    };

    PortalCuller::~PortalCuller()
    {
        if (unknown140)
        {
            unknown000->unknown008.deallocate(unknown140);
        }
        unknown000->unknown008.deallocate(unknown188);
        if (unknown9a8)
        {
            unknown000->unknown008.deallocate(unknown9a8 - 0x10);
        }
    }
}
}   // namespace ns_Umbra_PortalCuller_dtor
#pragma pop_macro("UMBRA_ASSERT")

// @f4 0x142911900
namespace ns_Umbra_PortalCuller_CellData_scalar_deleting_dtor {
// Reference: saved FNV empty deleting-destructor structure; target free helper independently verified. Pointer-only interface, storage extent unknown.
void FreeDefaultAlignedAllocation(void*);struct Object {Object* Umbra_PortalCuller_CellData_scalar_deleting_dtor(unsigned);};
Object* Object::Umbra_PortalCuller_CellData_scalar_deleting_dtor(unsigned flags){if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_Umbra_PortalCuller_CellData_scalar_deleting_dtor

// @f4 0x142911a10
namespace ns_Umbra_PortalCuller_addStartCell {
namespace Umbra
{
	class BlockRasterBuffer
	{
	public:
		uint32_t bounds;
		void* pixels;
	};

	template <class T, class Index>
	class SinglyLinkedList
	{
	public:
		T* items;
		Index& head;

		SinglyLinkedList(T* items_, Index& head_) : items(items_), head(head_) {}

		void push(Index idx)
		{
			items[idx].next = head;
			head = idx;
		}
	};

	class PortalCuller
	{
	public:
		class CellData
		{
		public:
			uint16_t next;
			uint16_t prev;
			uint16_t handle;
			uint16_t flags;
			BlockRasterBuffer buffer;
		};

		// src: reasoned (Umbra::PortalCuller from 0x142914b90 freeCellBuffer, CellData from 0x142915f70;
		// seeds a starting cell with the root raster buffer and pushes it onto the bucket list)
		void addStartCell(const int& bucket, int cellHandle);

		uint16_t getFreeCell(int cellHandle);

		uint8_t unk000[0x180];
		BlockRasterBuffer m_rootBuffer;
		uint8_t unk190[0xE0];
		uint16_t* m_bucketHeads;
		uint8_t unk278[0x730];
		CellData* m_cells;
		uint8_t unk9B0[0x2D0];
		uint16_t m_cellMap[0x7FF];
	};

	// src: reasoned (Umbra::PortalCuller::addStartCell)
	void PortalCuller::addStartCell(const int& bucket, int cellHandle)
	{
		if (m_cellMap[cellHandle] & 0xC000)
			return;

		uint16_t index = getFreeCell(cellHandle);
		if (index == 0)
			return;

		m_cells[index].buffer = m_rootBuffer;
		SinglyLinkedList<CellData, uint16_t>(m_cells, m_bucketHeads[bucket]).push(index);
		m_cellMap[m_cells[index].handle] = index | 0x8000;
	}
}
}   // namespace ns_Umbra_PortalCuller_addStartCell

// @f4 0x142911ef0
namespace ns_Umbra_PortalCuller_enterTile {
extern const __m128 xmm_37800080378000803780008037800080; // Quantization scale

namespace Umbra
{

class Vector3 {
public:
    float x, y, z;
};

class AABB {
public:
    Vector3 min, max;
};

// Offsets are relative to their owning tile or tome. Zero denotes an absent array.
class Offset {
public:
    Offset(unsigned int value = 0) : offset(value) {}
    operator unsigned int() const { return offset; }
    unsigned int offset;
};

class DataArray {
public:
    DataArray() : base(0), offset(0), elementSize(0), count(0) {}
    DataArray(const void* address, Offset byteOffset, int stride, int length)
        : base(address), offset(byteOffset), elementSize(stride), count(length) {}

    const unsigned char* getPtr() const
    {
        if (!offset)
            return 0;
        return static_cast<const unsigned char*>(base) + offset;
    }

    const void* base;
    Offset offset;
    int elementSize;
    int count;
};

class ArrayMapper {
public:
    void setData(const DataArray& array)
    {
        // Q14: Resolve the offset before updating the mapper.
        const unsigned char* start = array.getPtr();
        count = array.count;
        data = start;
    }

    void* allocator;
    const unsigned char* data;
    void* buffer;
    void* tagManager;
    int tag;
    int currentBlock;
    int elementSize;
    int elementsPerBlock;
    int firstIndex;
    int count;
};

class ImpTile {
public:
    DataArray getCells() const
    {
        return DataArray(this, cellOffset, 36, cellCount);
    }

    AABB bounds;
    unsigned int nodeCountAndBits;
    unsigned int treeOffset;
    unsigned int cellMapOffset;
    int splitCount;
    unsigned int splitOffset;
    unsigned int flags;
    float portalExpansion;
    unsigned short cellCount;
    unsigned short portalCount;
    Offset cellOffset;
    Offset portalOffset;
};

class ExternalTile {
public:
    int tomeIndex;
    int tileIndex;
    Offset cellOffset;
    Offset portalOffset;
};

class ImpTome {
public:
    uint8_t pad_0000[16];
    unsigned char flags;
};
class MappedTome {
public:
    int index;
    const void* context;
    const ImpTome* tome;
    const void* collectionBase;
    const void* objectMap;
    int objectOffset;
};

class MappedTile : public MappedTome {
public:
    const ImpTile* tile;
    const ExternalTile* external;
    int localIndex;

    DataArray getExternalCells() const
    {
        if (external && external->cellOffset)
            return DataArray(collectionBase, external->cellOffset, 8, tile->cellCount);
        return DataArray();
    }
};

class QueryContext
{
public:
    uint8_t pad_0000[0x68];
    int* generation;
    void mapTile(MappedTile& mappedTile, int mapIndex);
};

struct Transformer
{
    uint8_t pad_0000[0x4A0];
    Vector3 camera;
    uint8_t pad_04ac[0x14];
    __m128 expansion;
};

struct ActivePlaneSet
{
    uint8_t pad_0000[8];
};

struct Plane;

struct Tile
{
    int headIndex;
    int mapIndex;
};

struct FloatVector
{
    Vector3 position;
    float w;
};

struct CellData
{
    uint16_t next;
    uint16_t previous;
    uint16_t cellIndex;
    uint8_t pad_0006[18];
};

class PortalCuller
{
private:
    static uint16_t Pop(uint16_t& head, CellData* nodes)
    {
        uint16_t node = head;
        if (node) head = nodes[node].next;
        return node;
    }
    void enterTile(const Tile& tile);

    QueryContext* context;
    Transformer* transformer;
    uint8_t pad_0010[0x260];
    uint16_t* heads;
    uint8_t pad_0278[0x730];
    CellData* cellNodes;
    uint8_t pad_09b0[0x10];
    __m128 tileMinimum;
    __m128 cellScale;
    __m128 tileExpansion;
    uint8_t pad_09f0[0x120];
    int cameraGridPosition[4];
    int gridExpansion[4];
    uint8_t pad_0b30[8];
    MappedTile mappedTile;
    ActivePlaneSet activePlaneSet;
    uint8_t pad_0b88[0x58];
    ArrayMapper cells;
    ArrayMapper externalCells;
    uint8_t pad_0c50[0x30];
    uint16_t activeFlags[2048];
    int activeCount;
    uint8_t pad_1c84[4];
    uint8_t useObjectFlags;
    uint8_t objectFlagsEnabled;
    uint8_t pad_1c8a[6];
    int cellBudget;
};

static_assert(sizeof(MappedTile) == 0x48, "Mapped tile size");
static_assert(sizeof(ArrayMapper) == 0x38, "Mapper size");

} // namespace Umbra

bool Umbra_Transformer_computeActivePlaneSet_2(Umbra::Transformer* transformer, Umbra::ActivePlaneSet& activePlaneSet, const Umbra::Plane* planes, __m128& vec1, __m128& vec2);

// Loads an aligned point and sets its W component to 1.
// Q14: each loader spells its masks separately so they stay separate loads.
static __forceinline __m128 LoadW1(const float* p)
{
#ifdef __clang__
    static const __declspec(align(16)) __m128i wMask = _mm_set_epi32(-1, 0, 0, 0);
#else
    static const __m128i wMask = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1 };
#endif
    return _mm_or_ps(_mm_andnot_ps(_mm_castsi128_ps(_mm_set_epi32(-1, 0, 0, 0)), _mm_load_ps(p)), _mm_and_ps(_mm_set1_ps(1.0f), _mm_castsi128_ps(wMask)));
}

static __forceinline __m128 Select(__m128 mask, __m128 a, __m128 b)
{
    return _mm_or_ps(_mm_and_ps(mask, a), _mm_andnot_ps(mask, b));
}

// Fast reciprocal with one Newton-Raphson step; zero lanes use 1.
static __forceinline __m128 FastReciprocal(__m128 value)
{
    __m128 zeroLanes = _mm_cmpeq_ps(value, _mm_setzero_ps());
    __m128 estimate = _mm_rcp_ps(Select(zeroLanes, _mm_set1_ps(1.0f), value));
    return _mm_sub_ps(_mm_add_ps(estimate, estimate), _mm_mul_ps(_mm_mul_ps(value, estimate), estimate));
}
static __forceinline __m128 ReciprocalEstimate(__m128 value)
{
    __m128 zeroLanes = _mm_cmpeq_ps(value, _mm_setzero_ps());
    __m128 inverse = _mm_andnot_ps(zeroLanes, value);
    __m128 oneMasked = _mm_and_ps(_mm_set1_ps(1.0f), zeroLanes);
    return _mm_rcp_ps(_mm_or_ps(inverse, oneMasked));
}


// Loads an unaligned point and sets its W component to 1.
static __forceinline __m128 LoadW1Unaligned(const float* p)
{
#ifdef __clang__
    static const __declspec(align(16)) __m128i wMask = _mm_set_epi32(-1, 0, 0, 0);
#else
    static const __m128i wMask = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1 };
#endif
    return _mm_or_ps(_mm_andnot_ps(_mm_castsi128_ps(_mm_setr_epi32(0, 0, 0, -1)), _mm_loadu_ps(p)), _mm_and_ps(_mm_set1_ps(1.0f), _mm_castsi128_ps(wMask)));
}

// src: reasoned from QueryContext::mapTile, cell activation and tile bounds
void Umbra::PortalCuller::enterTile(const Tile& tile)
{
    int zeroGeneration = 0;
    int* generation = context->generation;
    int* baseGeneration = (*generation >= 0) ? generation : &zeroGeneration;
    *generation = *baseGeneration + 1;

    context->mapTile(mappedTile, tile.mapIndex);

    const ImpTile* currentTile = mappedTile.tile;
    const unsigned short flag = 0x8000;
    objectFlagsEnabled = (useObjectFlags != 0 && (mappedTile.tome->flags & 1) != 0) ? 1 : 0;

    cells.setData(currentTile->getCells());
    externalCells.setData(mappedTile.getExternalCells());

    // Convert the two box corners to homogeneous points.
    __m128 boxMin = LoadW1((const float*)currentTile);
    __m128 boxMax = LoadW1Unaligned((const float*)currentTile + 3);
    tileMinimum = boxMin;
    cellScale = _mm_mul_ps(_mm_sub_ps(boxMax, boxMin), _mm_load_ps((const float*)&xmm_37800080378000803780008037800080));

    __m128 expansion = _mm_add_ps(_mm_set_ps(0.0f, currentTile->portalExpansion, currentTile->portalExpansion, currentTile->portalExpansion), transformer->expansion);
    // Q14: the refined reciprocal outlives the camera point's scope.
    __m128 refined;
    {
        __declspec(align(16)) FloatVector camera;
        camera.w = 0.0f;
        camera.position.x = transformer->camera.x;
        camera.position.y = transformer->camera.y;
        camera.position.z = transformer->camera.z;
        // Reciprocal of the cell scale with one Newton step; zero axes use 1.
        __m128 reciprocal = ReciprocalEstimate(cellScale);
        refined = _mm_sub_ps(_mm_add_ps(reciprocal, reciprocal), _mm_mul_ps(_mm_mul_ps(cellScale, reciprocal), reciprocal));
        _mm_store_si128((__m128i*)&cameraGridPosition, _mm_cvttps_epi32(_mm_mul_ps(_mm_sub_ps(_mm_load_ps((const float*)&camera), boxMin), refined)));
        _mm_store_si128((__m128i*)&gridExpansion, _mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(refined, expansion), _mm_set1_ps(1.0f))));
        tileExpansion = expansion;
#ifdef __clang__
        {
            __m128 lower = _mm_sub_ps(boxMin, expansion), upper = _mm_add_ps(expansion, boxMax);
            Umbra_Transformer_computeActivePlaneSet_2(transformer, activePlaneSet, nullptr, lower, upper);
        }
#else
        Umbra_Transformer_computeActivePlaneSet_2(transformer, activePlaneSet, nullptr, _mm_sub_ps(boxMin, expansion), _mm_add_ps(expansion, boxMax));
#endif
    }

    // Transfer the tile queue to the active cell list.
    long long headIndex = tile.headIndex;
    CellData* nodes = cellNodes;
    uint16_t* tileHeads = heads;
    activeCount = 0;
    for (;;)
    {
        uint16_t node = Pop(tileHeads[headIndex], nodes);
        if (!node)
            break;
        uint16_t oldHead = nodes[0].previous;
        nodes[node].next = 0;
        nodes[node].previous = oldHead;
        nodes[nodes[0].previous].next = node;
        nodes[0].previous = node;
        activeFlags[cellNodes[node].cellIndex] = node | flag;
        ++activeCount;
    }

    cellBudget = currentTile->cellCount * 2;
}
}   // namespace ns_Umbra_PortalCuller_enterTile

// @f4 0x1429121e0
namespace ns_Umbra_PortalCuller_execute {
extern "C" bool Umbra_PortalCuller_init(void* culler, bool second, bool first, void* extra, int32_t value);
extern "C" void Umbra_PortalCuller_traverse(void* culler);

namespace Umbra
{

struct QueryContext
{
    uint8_t unk00[0x34];
    uint32_t result;
};

struct ImpOcclusionBuffer
{
    uint8_t unk000[0x590];
    uint8_t* buffer;
};

struct QueryOutput
{
    uint8_t unk00[0x30];
    ImpOcclusionBuffer* occlusionBuffer;
    uint8_t* secondaryBuffer;
    float secondaryDepth;
};

struct DepthBufferState
{
    QueryContext* context;
    uint8_t* buffer;
    float maxDepth;
    bool readOnly;
    uint8_t unk18[0x30];

    inline void clear()
    {
        uint8_t* end = buffer + 0x4000;
        for (uint8_t* p = buffer; p < end; p += 0x400)
            memset(p, 0, 0x400);
        maxDepth = 0.0f;
    }

    inline void setBuffer(uint8_t* ptr, bool isReadOnly)
    {
        readOnly = isReadOnly;
        buffer = ptr;
    }

    inline void setMaxDepth(float depth)
    {
        maxDepth = depth;
    }
};

class PortalCuller
{
public:
    uint32_t execute(QueryOutput* output, bool first, bool second, void* extra, int32_t value);

    QueryContext* m_context;
    void* m_stackAlloc;
    QueryOutput* m_output;
    uint8_t m_unk18[0x178];
    DepthBufferState m_writeBuffer;
    DepthBufferState m_readBuffer;
};

// src: reasoned (Umbra::PortalCuller entry point invoked at 0x1428b56eb after constructing PortalCuller; sibling of Umbra::PortalCuller::freeCellBuffer at 0x142914b90)
uint32_t PortalCuller::execute(QueryOutput* output, bool first, bool second, void* extra, int32_t value)
{
    m_output = output;
    if (output->occlusionBuffer)
    {
        uint8_t* buffer = output->occlusionBuffer->buffer;
        m_writeBuffer.readOnly = false;
        m_writeBuffer.buffer = buffer;
        m_writeBuffer.clear();
    }

    m_readBuffer.setBuffer(m_output->secondaryBuffer, true);
    m_readBuffer.setMaxDepth(m_output->secondaryDepth);

    if (Umbra_PortalCuller_init(this, second, first, extra, value))
        Umbra_PortalCuller_traverse(this);

    return m_context->result;
}

}
}   // namespace ns_Umbra_PortalCuller_execute

// @f4 0x142914050
namespace ns_Umbra_PortalCuller_findRemoteCell {
struct Object
{
    uint16_t usNext;
    uint16_t pad02;
    uint16_t usKey;
    uint8_t pad06[0x18 - 0x06];
};

struct Slot
{
    int32_t iBucket;
    uint32_t uiHash;
};

struct Map
{
    uint8_t pad000[0x220];
    uint8_t Index[0x50];
    uint16_t* pBuckets;
    uint8_t pad278[0x9a8 - 0x278];
    Object* pEntries;
};

int32_t Umbra_TileTraverseTree_getTraversableTile(void* apIndex, uint32_t auiHash);
uint16_t Umbra_PortalCuller_getFreeCell(Map* apMap, uint32_t auiKey);

uint16_t Umbra_PortalCuller_findRemoteCell(Map* apMap, Slot* apSlot, uint32_t auiHash, uint32_t auiKey, int32_t* apResult)
{
    int32_t iBucket = Umbra_TileTraverseTree_getTraversableTile(apMap->Index, auiHash);
    apSlot->iBucket = iBucket;
    apSlot->uiHash = auiHash;
    Object* pEntries = apMap->pEntries;
    uint16_t usEntry = apMap->pBuckets[iBucket];
    while (usEntry && pEntries[usEntry].usKey != auiKey)
        usEntry = pEntries[usEntry].usNext;
    if (usEntry)
    {
        *apResult = 2;
        return usEntry;
    }
    *apResult = 0;
    return Umbra_PortalCuller_getFreeCell(apMap, auiKey);
}
}   // namespace ns_Umbra_PortalCuller_findRemoteCell

// @f4 0x142914b90
namespace ns_Umbra_PortalCuller_freeCellBuffer {
namespace Umbra
{
class BlockRect
{
 public:
    BlockRect() : x0(0), y0(0), x1(0), y1(0)
    {
    }

    unsigned char x0;
    unsigned char y0;
    unsigned char x1;
    unsigned char y1;
};

class BlockRasterBuffer
{
 public:
    BlockRasterBuffer() : m_data(0)
    {
    }

    void clear()
    {
        m_rect = BlockRect();
        m_data = 0;
    }

    BlockRect m_rect;
    void* m_data;
};

class BufferAllocator
{
 public:
    void Umbra_BufferAllocator_releaseBuffer(BlockRasterBuffer& buffer);
};

class PortalCuller
{
 public:
    class CellData
    {
     public:
        unsigned short m_next;
        unsigned short m_prev;
        unsigned short m_tile;
        unsigned short m_pad;
        BlockRasterBuffer m_buffer;
    };

 private:
    void freeCellBuffer(unsigned short index);

    unsigned char m_header[0x140];
    BufferAllocator* m_bufferAllocator;
    unsigned char m_pad148[0x9a8 - 0x148];
    CellData* m_cells;
};

// src: PDB 1.10.155 0x142914b90 (Umbra::PortalCuller::freeCellBuffer)
void PortalCuller::freeCellBuffer(unsigned short index)
{
    CellData& cell = m_cells[index];
    m_bufferAllocator->Umbra_BufferAllocator_releaseBuffer(cell.m_buffer);
    cell.m_buffer.clear();
}
}
}   // namespace ns_Umbra_PortalCuller_freeCellBuffer

// @f4 0x142914be0
namespace ns_Umbra_PortalCuller_freeOneCell {
namespace Umbra
{
	struct BlockRect
	{
		uint8_t minX;
		uint8_t minY;
		uint8_t maxX;
		uint8_t maxY;

		BlockRect() : minX(0), minY(0), maxX(0), maxY(0) {}
	};

	class BlockRasterBuffer
	{
	public:
		BlockRect bounds;
		void* pixels;

		void reset()
		{
			bounds = BlockRect();
			pixels = 0;
		}
	};

	class RasterBufferAllocator
	{
	public:
		void Umbra_BufferAllocator_releaseBuffer(BlockRasterBuffer& buffer);
	};

	template <class T, class Index>
	class SinglyLinkedList
	{
	public:
		T* items;
		Index& head;

		SinglyLinkedList(T* items_, Index& head_) : items(items_), head(head_) {}

		Index pop()
		{
			Index idx = head;
			if (idx != 0)
				head = items[idx].next;
			return idx;
		}
	};

	class PortalCuller
	{
	public:
		class CellData
		{
		public:
			uint16_t next;
			uint16_t prev;
			uint16_t handle;
			uint16_t flags;
			BlockRasterBuffer buffer;
		};

		// src: reasoned (Umbra::PortalCuller from 0x142914b90 freeCellBuffer, CellData from 0x142915f70;
		// pops a ready cell, finalizes it, releases its raster buffer, and reclaims its slot)
		uint16_t reclaimReadyCell();

		void finalizeCell(uint16_t index);

		uint8_t unk000[0x140];
		RasterBufferAllocator* m_bufferAllocator;
		uint8_t unk148[0x860];
		CellData* m_cells;
		uint16_t m_freeList;
		uint16_t m_readyList;
		uint8_t unk9B4[0x2CC];
		uint16_t m_cellMap[0x7FF];
		uint16_t m_rootCell;
		int32_t m_pendingCount;
		uint8_t unk1C84[0x0C];
		int32_t m_readyCount;
	};

	// src: reasoned (Umbra::PortalCuller::reclaimReadyCell)
	uint16_t PortalCuller::reclaimReadyCell()
	{
		uint16_t index = SinglyLinkedList<CellData, uint16_t>(m_cells, m_readyList).pop();
		if (index != 0)
		{
			--m_readyCount;
			finalizeCell(index);
			CellData& cell = m_cells[index];
			m_bufferAllocator->Umbra_BufferAllocator_releaseBuffer(cell.buffer);
			cell.buffer.reset();
			m_cellMap[m_cells[index].handle] = index;
		}
		return index;
	}
}
}   // namespace ns_Umbra_PortalCuller_freeOneCell

// @f4 0x1429153b0
namespace ns_Umbra_PortalCuller_getFreeCell {
typedef int64_t code_t(...);

uint16_t Umbra_PortalCuller_freeOneCell(void* self);

struct Cell
{
    uint16_t next; // +0x0
    uint8_t pad0[2]; // +0x2
    uint16_t value; // +0x4
    uint8_t pad1[0x12]; // +0x6
};

struct PortalCuller
{
    uint8_t padding[0x9a8]; // +0x0
    Cell* volatile table; // +0x9a8
    uint16_t freeCell; // +0x9b0
};

uint16_t Umbra_PortalCuller_getFreeCell(PortalCuller* self, int index)
{
    Cell* cells = self->table;
    uint16_t cell = self->freeCell;
    if (cell != 0)
    {
        self->freeCell = cells[cell].next;
    }
    else
    {
        cell = Umbra_PortalCuller_freeOneCell(self);
        if (cell == 0)
        {
            return 0;
        }
    }
    self->table[cell].value = (uint16_t)index;
    return cell;
}
}   // namespace ns_Umbra_PortalCuller_getFreeCell

// @f4 0x142916410
namespace ns_Umbra_PortalCuller_nextCellToProcess {
// src: PDB 1.10.155 (function name, class names)
// The layouts below are the smallest stand-ins this function touches; they are not proven against the full types.
namespace Umbra
{
	template <class T>
	T& field(void* base, size_t offset);

	template <class T, class Index>
	class DoublyLinkedList
	{
	public:
		T* m_links;
		Index* m_first;

		T& at(Index index) { return field<T>(m_links, size_t(T::stride) * index); }

		void remove(Index item)
		{
			T& node = at(item);
			at(node.prev).next = node.next;
			at(node.next).prev = node.prev;
		}

		Index removeFirst()
		{
			Index item = *m_first;
			if (item)
				remove(item);
			return item;
		}


	};

	// Only a prefix of each record is known. Strides are in bytes.
	template <class T>
	T& field(void* base, size_t offset)
	{
		return *reinterpret_cast<T*>(static_cast<unsigned char*>(base) + offset);
	}

	struct RelativeOffset
	{
		unsigned int m_offset;
		bool isNull() const { return m_offset == 0; }
		RelativeOffset operator+(unsigned int bytes) const { RelativeOffset result = { m_offset + bytes }; return result; }
	};

	struct Range
	{
		unsigned int start;
		unsigned int count;
	};

	typedef int PlaneValues[4];

	// Cell bounds packed relative to the tile's bounds (unpacked by PackedAABB::unpack).
	struct PackedAABB
	{
		unsigned short mn[3];
		unsigned short mx[3];
	};

	class PortalCuller
	{
	public:
		class CellData
		{
		public:
			enum { stride = 24 };
			unsigned short prev;
			unsigned short next;
			unsigned short portal;
		};

		// One cell of the tile's cell table: 36 bytes, copied whole (as in ImpTile::getPortalDataSize and CellGraphTraversal::cellBounds).
		// portals, bitIndex and bounds are read elsewhere in the game; objects and flags are named stand-ins (never read in this build).
		struct CellNode
		{
			Range portals;
			Range objects;
			unsigned int bitIndex;
			unsigned int flags;
			PackedAABB bounds;
			Range getPortals() const
			{
				return portals;
			}
		};

		struct PortalEntry
		{
			enum { stride = 16 };
			unsigned int flags;
			unsigned short distance;
			unsigned short target;
		};

	private:
		// src: PDB 1.10.155 (function name)
		unsigned short nextCellToProcess(DoublyLinkedList<CellData, unsigned short>& list);

		CellData* cells() { return field<CellData*>(this, 0x9a8); }
		unsigned short* states() { return reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0xc80); }
		char* entryBlock() { return field<char*>(this, 0xb68); }
		int& budget() { return field<int>(this, 0x1c80); }
		void* m_context;
		void* m_settings;
	};

	unsigned short PortalCuller::nextCellToProcess(DoublyLinkedList<CellData, unsigned short>& list)
	{
		unsigned short cell = list.removeFirst();
		if (!cell)
			return 0;

		--budget();
		int currentCell = field<int>(this, 0xb78);
		if (budget())
		{
			int remaining = budget();
			for (;;)
			{
				const size_t cellOffset = size_t(CellData::stride) * cell;
				int index = field<CellData>(cells(), cellOffset).portal;
				CellNode info = *(const CellNode*)(field<const char*>(this, 0xbe8) + static_cast<ptrdiff_t>(index) * field<int>(this, 0xc08));
				Range r = info.getPortals();
				RelativeOffset offset = field<RelativeOffset>(entryBlock(), 0x3c) + r.start * PortalEntry::stride;
				int count = r.count;
				const PortalEntry* portal = offset.isNull() ? 0 : (const PortalEntry*)(entryBlock() + offset.m_offset);
				if (!portal)
					count = 0;
				_mm_prefetch((const char*)portal, _MM_HINT_T0);

				bool found = false;
				while (count)
				{
					count--;
					const PortalEntry* current = portal;
					portal = reinterpret_cast<const PortalEntry*>(reinterpret_cast<const char*>(portal) + PortalEntry::stride);
					_mm_prefetch((const char*)portal, _MM_HINT_T0);
					unsigned int flags = current->flags;
					bool enabled = !((flags >> 28) & 1);
					if (!enabled)
						break;
					if ((int)(flags & 0x3FFFFFF) != currentCell)
						break;

					int bits = flags >> 29;
					int plane = (bits >> 1) & 3;
					int side = bits & 1;
					bool changed;
					if (!field<unsigned char>(m_settings, 0x561))
					{
						side--;
						changed = ((field<PlaneValues>(this, 0xb10)[plane] - current->distance) ^ side) - side > field<PlaneValues>(this, 0xb20)[plane];
					}
					else
						changed = side != field<PlaneValues>(this, 0x14c)[static_cast<unsigned int>(plane)];

					bool forced = (flags >> 27) & 1;
					if (!changed && !forced)
						continue;
					int target = current->target;
					if ((states()[target] & 0xC000) != 0x8000)
						continue;

					CellData& head = list.at(0);
					CellData& queued = list.at(cell);
					queued.prev = head.prev;
					queued.next = 0;
					list.at(head.prev).next = cell;
					head.prev = cell;
					CellData& currentNode = field<CellData>(cells(), cellOffset);
					states()[currentNode.portal] = cell | 0xC000;
					cell = states()[target] & 0x3FFF;
					list.remove(cell);
					int& visited = field<int>(field<void*>(m_context, 0x68), 0x10);
					visited = std::max(visited, 0) + 1;
					found = true;
					break;
				}
				if (!found || !--remaining)
					break;
			}
		}

		for (unsigned short index = *list.m_first; index; index = list.at(index).prev)
		{
			unsigned short& state = states()[field<CellData>(cells(), size_t(CellData::stride) * index).portal];
			if ((state & 0xC000) == 0x8000)
				break;
			state = index | 0x8000;
		}
		return cell;
	}
}
}   // namespace ns_Umbra_PortalCuller_nextCellToProcess

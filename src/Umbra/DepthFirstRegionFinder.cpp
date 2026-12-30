// Functions of Umbra/DepthFirstRegionFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>
#include <float.h>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x1428a70c0
namespace ns_Umbra_DepthFirstRegionFinder_ctor {
// src: PDB 1.10.155
namespace Umbra
{

void Umbra_ArrayMapper_init(void* mapper, unsigned __int64 elementSize, unsigned __int64 capacity); // ArrayMapper::init

// Scratch area the query lends to the mappers.
struct StackAlloc
{
    unsigned __int64 m_reserved00;  // 0x00
    unsigned __int64 m_limit;       // 0x08
    unsigned __int64 m_next;        // 0x10
    unsigned __int64 m_top;         // 0x18

    void* allocate(unsigned __int64 size, const char* name);
};

// Running index handed out to each mapper the query builds.
struct MapperLimits
{
    unsigned int m_reserved;   // 0x00
    unsigned int m_nextIndex;  // 0x04
};

// Region storage of the query; only the region total is read here.
struct RegionStore
{
    unsigned int m_reserved[31];  // 0x00
    int m_regionCount;            // 0x7c
};

struct RegionSet
{
    RegionStore* m_regions;  // 0x00
};

struct QueryContext
{
    RegionSet* m_regionSet;       // 0x00
    StackAlloc m_stackAlloc;      // 0x08
    unsigned int m_pad28;         // 0x28
    unsigned int m_pad2C;         // 0x2c
    unsigned int m_pad30;         // 0x30
    unsigned int m_errorState;    // 0x34
    unsigned __int64 m_pad38;     // 0x38
    unsigned __int64 m_pad40;     // 0x40
    unsigned __int64 m_pad48;     // 0x48
    MapperLimits m_mapperLimits;  // 0x50
};

// A block the mapper borrows from the query's scratch area.
struct MappedBlock
{
    void* m_data;  // 0x00
    void* m_end;   // 0x08

};

// The number a mapper takes from the running counter, given back when the mapper goes.
struct MapperIndex
{
    MapperIndex(MapperLimits* counter) : m_limits(counter)
    {
        unsigned int index = m_limits->m_nextIndex++;
        m_index = index;
    }
    ~MapperIndex();

    MapperLimits* m_limits;
    unsigned int m_index;
};

// Maps a dense index onto an element of a mapped array block.
class ArrayMapper
{
public:
    ArrayMapper(StackAlloc* alloc, MapperLimits* limits, unsigned int elementSize)
        : m_alloc(alloc), m_index(limits)
    {
        Umbra_ArrayMapper_init(this, elementSize, 512);
    }
    ~ArrayMapper();

    StackAlloc* m_alloc;         // 0x00
    MappedBlock m_block;         // 0x08
    MapperIndex m_index;         // 0x18
    unsigned int m_elementSize;  // 0x28
    unsigned int m_pad2C;        // 0x2c
    unsigned __int64 m_pad30;    // 0x30
};

// Walks the region tree in depth first order; the two mappers hold the
// region order and the region indices of the current query.
class DepthFirstRegionFinder
{
public:
    DepthFirstRegionFinder(QueryContext* context, unsigned int regionCount);
    ~DepthFirstRegionFinder();

    QueryContext* m_context;                // 0x00
    unsigned int m_count;                   // 0x08
    unsigned int m_pad0C;                   // 0x0c
    ArrayMapper m_regionMap;                // 0x10
    ArrayMapper m_indexMap;                 // 0x48
    unsigned __int64 m_pad80;               // 0x80
    unsigned __int64 m_pad88;               // 0x88
    unsigned __int64 m_pad90;               // 0x90
    void* m_regionBase;                     // 0x98
    void* m_regionEnd;                      // 0xa0
    unsigned int m_regionCapacity;          // 0xa8
    unsigned char m_regionStack[0x1388c];   // 0xac
    unsigned int* m_visitedWords;           // 0x13938
};

DepthFirstRegionFinder::DepthFirstRegionFinder(QueryContext* context, unsigned int regionCount)
    : m_context(context)
    , m_count(regionCount)
    , m_regionMap(&context->m_stackAlloc, &context->m_mapperLimits, 20)
    , m_indexMap(&context->m_stackAlloc, &context->m_mapperLimits, 8)
{
    m_regionBase = NULL;
    m_regionEnd = NULL;
    m_regionCapacity = 0;
    m_visitedWords = NULL;

    RegionStore* regions = m_context->m_regionSet->m_regions;
    RegionSet* regionSet = m_context->m_regionSet;
    int bitsViaRegions = regions->m_regionCount;
    int bitsViaRegionSet = regionSet->m_regions->m_regionCount;
    StackAlloc* allocPtr = &m_context->m_stackAlloc;
    unsigned int* header = (unsigned int*)allocPtr->allocate(((bitsViaRegionSet + 31) >> 5) * sizeof(unsigned int) + 16, NULL);
    *header = (bitsViaRegions + 31) >> 5;
    m_visitedWords = header + 4;
    if (!m_visitedWords)
        m_context->m_errorState = 2;
}

}  // namespace Umbra
}   // namespace ns_Umbra_DepthFirstRegionFinder_ctor

// @f4 0x1428a89c0
namespace ns_Umbra_DepthFirstRegionFinder_dtor {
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

class DepthFirstRegionFinder
{
 public:
    ~DepthFirstRegionFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[8];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad80[0x13938 - 0x80];
    int* m_stack;
};

// src: PDB 1.10.155 0x1428a89c0 (Umbra::DepthFirstRegionFinder::~DepthFirstRegionFinder)
DepthFirstRegionFinder::~DepthFirstRegionFinder()
{
    if (m_stack)
        m_query->getAllocator()->deallocate((char*)m_stack - 16);
}
}
}   // namespace ns_Umbra_DepthFirstRegionFinder_dtor

// @f4 0x14290bde0
namespace ns_Umbra_DepthFirstRegionFinder_execute {
// src: PDB 1.10.155 (Umbra::DepthFirstRegionFinder::execute)

namespace Umbra
{
    class Vector3
    {
    public:
        float x;
        float y;
        float z;
    };

    class Portal
    {
    public:
        uint32_t targetCell : 26;
        uint32_t flag26 : 1;
        uint32_t gateFlag : 1;
        uint32_t disabledFlag : 1;
        uint32_t unused29 : 3;
        uint16_t unk04;
        uint16_t sourceTome;
        uint32_t unk08;
        uint32_t unk0c;

        bool isDisabled() const { return disabledFlag != 0; }
        bool isGate() const { return gateFlag != 0; }
    };

    struct DataPtr
    {
        uint32_t offset;

        DataPtr() : offset(0) {}

        DataPtr operator+(uint32_t bytes) const
        {
            DataPtr result;
            result.offset = offset + bytes;
            return result;
        }

        const void* at(const void* base) const
        {
            return (const uint8_t*)base + offset;
        }

        const void* resolve(const void* base) const
        {
            return (offset == 0) ? 0 : (const uint8_t*)base + offset;
        }
    };

    struct PortalRecord
    {
        uint32_t firstPortal;
        int32_t numPortals;
        int32_t unk08;
        int32_t unk0c;
        int32_t unk10;
    };

    struct ExternalPortalRange
    {
        uint32_t firstPortal;
        int32_t numPortals;
    };

    struct TomeGrid
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0c;
        uint32_t unk10;
        DataPtr externalCells;
        DataPtr externalPortals;
    };

    struct TomeData
    {
        uint64_t unk00, unk08, unk10, unk18;
        uint64_t unk20, unk28, unk30, unk38;
        uint64_t unk40, unk48, unk50, unk58;
        uint64_t unk60, unk68, unk70;
        uint32_t unk78;
        int32_t cellCount;
        DataPtr cells;
        DataPtr portals;
    };

    struct TomeArrayRef
    {
        const uint8_t* base;
        DataPtr offset;
        int32_t count;

        TomeArrayRef(const uint8_t* b, DataPtr o, int32_t c) : base(b), offset(o), count(c) {}
    };

    class MappedTome
    {
    public:
        int32_t tomeId;
        int32_t unk04;
        const TomeGrid* grid;
        const TomeData* data;
        const uint8_t* base;
        int32_t indexBase;
        int32_t unk24;
        const void* unk28;

        TomeArrayRef getCells() const
        {
            return TomeArrayRef((const uint8_t*)data, data->cells, data->cellCount);
        }

        TomeArrayRef getExternalCells() const
        {
            if (grid && grid->externalCells.offset)
                return TomeArrayRef(base, grid->externalCells, data->cellCount);
            return TomeArrayRef(0, DataPtr(), 0);
        }
    };

    struct TomeBase
    {
        uint64_t unk00, unk08, unk10, unk18;
        uint64_t unk20, unk28, unk30, unk38;
        uint64_t unk40, unk48, unk50, unk58;
        uint64_t unk60, unk68, unk70;
        uint32_t unk78;
        int32_t totalCells;
        uint64_t unk80, unk88, unk90, unk98;
        uint64_t unka0, unka8;
        uint32_t unkb0;
        DataPtr tomeCellBases;
    };

    struct TomeField8
    {
        uint64_t unk00, unk08, unk10, unk18;
        uint64_t unk20, unk28, unk30, unk38;
        uint64_t unk40, unk48;
        int32_t hasOffsets;
    };

    class QueryState
    {
    public:
        const TomeBase* tomeBase;
        const TomeField8* tomeField8;
        uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
        uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
        uint64_t unk90, unk98, unka0, unka8;
        MappedTome tome;

        void mapTome(MappedTome& tome, int tomeId);

        int getGlobalCellIndex(int tomeIdx, int cell) const
        {
            if (tomeField8 != 0 && tomeField8->hasOffsets != 0)
                return ((const int32_t*)tomeBase->tomeCellBases.at(tomeBase))[tomeIdx] + cell;
            return cell;
        }
    };

    class QueryContext
    {
    public:
        QueryState* queryState;
        uint64_t unk08, unk10, unk18, unk20, unk28;
        int32_t unk30;
        int32_t errorCode;
        uint8_t flags;

        bool isGateOpen(const Portal& portal);

        bool isPortalOpen(const Portal& portal)
        {
            if (portal.isDisabled())
                return false;
            if (portal.isGate())
                return isGateOpen(portal);
            return true;
        }
    };

    template <class T>
    class UserList
    {
    public:
        T* items;
        int32_t capacity;
        int32_t count;

        bool append(const T& val)
        {
            bool fits = count < capacity;
            if (fits)
                items[count] = val;
            count++;
            return fits;
        }
    };

    struct PortalStream
    {
        const uint8_t* base;
        DataPtr offset;
        int32_t stride;
        int32_t count;

        PortalStream() : base(0), offset(), stride(0), count(0) {}
        PortalStream(const uint8_t* b, DataPtr o, int32_t s, int32_t c) : base(b), offset(o), stride(s), count(c) {}

        const Portal* getPtr() const
        {
            return (const Portal*)offset.resolve(base);
        }
    };

    struct TomeCache
    {
        void* alloc;
        const uint8_t* data;
        uint64_t unk10;
        void* tracker;
        int32_t trackerId;
        int32_t unk24;
        int32_t stride;
        int32_t unk2c;
        int32_t unk30;
        int32_t count;

        void set(const TomeArrayRef& ref)
        {
            const uint8_t* ptr = (const uint8_t*)ref.offset.resolve(ref.base);
            count = ref.count;
            data = ptr;
        }
    };

    inline bool getBit(const uint32_t* bits, int32_t idx)
    {
        return (bits[idx >> 5] & (1u << (idx & 31))) != 0;
    }

    inline void setBit(uint32_t* bits, int32_t idx)
    {
        bits[idx >> 5] |= (1u << (idx & 31));
    }

    template <class T>
    inline const T& minRef(const T& a, const T& b)
    {
        return (a <= b) ? a : b;
    }

    class DepthFirstRegionFinder
    {
    public:
        bool execute(UserList<int>* userList, const uint32_t* excludedBits, int startIndex, const Vector3& position, float maxDistance, float* closestDistance);

    private:
        struct StackEntry
        {
            int32_t tomeId;
            int32_t cellIndex;
        };

        void bindTome(const MappedTome& tome)
        {
            m_cells.set(tome.getCells());
            m_externalCells.set(tome.getExternalCells());
        }

        QueryContext* m_queryContext;
        uint32_t m_flags;
        uint32_t m_pad0c;
        TomeCache m_cells;
        TomeCache m_externalCells;
        uint64_t m_unk80;
        const Portal* m_portalCursor;
        int32_t m_portalCount;
        int32_t m_pad94;
        PortalStream m_secondaryStream;
        bool m_usingSecondary;
        uint32_t m_padb4;
        StackEntry m_stack[10000];
        uint32_t* m_visitedBits;
    };
}

inline static bool Umbra_DepthFirstRegionFinder_execute_helper(
    const Umbra::MappedTome* tome,
    const Umbra::Portal* portal,
    const Umbra::Vector3& position,
    float maxDistance,
    float* firstBest,
    float* secondBest)
{
    float distSq = maxDistance * maxDistance;
    const Umbra::Vector3* baseVec = (const Umbra::Vector3*)tome->data;
    if (portal->isGate())
    {
        int offset = (int)(portal->unk0c >> 12);
        int cnt = (int)(portal->unk0c & 0xfff);
        const Umbra::Vector3& c = baseVec[offset];
        float dx = c.x - position.x;
        float dy = c.y - position.y;
        float dz = c.z - position.z;
        float d = dx * dx + dy * dy + dz * dz;
        if (distSq < d)
        {
            if (secondBest)
                *secondBest = Umbra::minRef(*secondBest, sqrtf(d) - maxDistance);
            return false;
        }
        float minD = FLT_MAX;
        for (int i = 0; i < cnt - 5; ++i)
        {
            const Umbra::Vector3& v = baseVec[offset + 3 + i];
            float vx = v.x - position.x;
            float vy = v.y - position.y;
            float vz = v.z - position.z;
            float td = vx * vx + vy * vy + vz * vz;
            minD = Umbra::minRef(minD, td);
            if (!firstBest && minD <= distSq)
                break;
        }
        bool hit = (minD <= distSq);
        if (hit && firstBest)
            *firstBest = Umbra::minRef(*firstBest, maxDistance - sqrtf(minD));
        if (!hit && secondBest)
            *secondBest = Umbra::minRef(*secondBest, sqrtf(minD) - maxDistance);
        return hit;
    }
    float dx = baseVec[0].x - position.x;
    float dy = baseVec[0].y - position.y;
    float dz = baseVec[0].z - position.z;
    float d = dx * dx + dy * dy + dz * dz;
    bool hit = (d <= distSq);
    if (hit && firstBest)
        *firstBest = Umbra::minRef(*firstBest, maxDistance - sqrtf(d));
    if (!hit && secondBest)
        *secondBest = Umbra::minRef(*secondBest, sqrtf(d) - maxDistance);
    return hit;
}

namespace Umbra
{
    bool DepthFirstRegionFinder::execute(UserList<int>* userList, const uint32_t* excludedBits, int startIndex, const Vector3& position, float maxDistance, float* closestDistance)
    {
        MappedTome tome = m_queryContext->queryState->tome;
        int32_t startBit = startIndex;
        if (tome.grid != 0 && startIndex != -1)
            startBit = tome.indexBase + startIndex;

        if (excludedBits != 0 && getBit(excludedBits, startBit))
            return true;

        if (userList != 0)
        {
            if (!userList->append(startBit))
            {
                m_queryContext->errorCode = 2;
                return true;
            }
        }

        int32_t totalCells = m_queryContext->queryState->tomeBase->totalCells;
        memset(m_visitedBits, 0, ((totalCells + 31) >> 5) * sizeof(uint32_t));
        setBit(m_visitedBits, startBit);

        bindTome(tome);

        m_stack[0].cellIndex = startIndex;
        float firstBestValue = FLT_MAX;
        float secondBestValue = FLT_MAX;
        m_stack[0].tomeId = tome.tomeId;

        float* firstBest = 0;
        float* secondBest = 0;
        if (closestDistance != 0)
        {
            uint32_t mode = m_flags & 4;
            if (mode == 4)
            {
                firstBest = &firstBestValue;
            }
            else if (mode == 8)
            {
                secondBest = &secondBestValue;
            }
            else
            {
                firstBest = &firstBestValue;
                secondBest = &secondBestValue;
            }
        }

        int32_t top = 0;
        while (top >= 0)
        {
            int32_t tomeId = m_stack[top].tomeId;
            int32_t cellIndex = m_stack[top].cellIndex;
            ExternalPortalRange extRange = { 0, 0 };
            --top;

            if (tomeId != tome.tomeId)
            {
                m_queryContext->queryState->mapTome(tome, tomeId);
                bindTome(tome);
            }

            PortalRecord record = *(const PortalRecord*)(m_cells.data + (intptr_t)cellIndex * (intptr_t)m_cells.stride);
            if (m_externalCells.count != 0)
            {
                extRange = *(const ExternalPortalRange*)(m_externalCells.data + (intptr_t)cellIndex * (intptr_t)m_externalCells.stride);
            }

            if (record.numPortals + extRange.numPortals <= 0)
                continue;

            m_secondaryStream.count = 0;
            m_usingSecondary = false;
            if (tome.grid != 0 && tome.grid->externalCells.offset != 0)
            {
                m_secondaryStream = PortalStream(tome.base, tome.grid->externalPortals + (extRange.firstPortal << 4), 0x10, extRange.numPortals);
            }

            DataPtr portalPtr = tome.data->portals + (record.firstPortal << 4);
            const Portal* cursor = (const Portal*)portalPtr.resolve(tome.data);
            m_portalCursor = cursor;
            m_portalCount = (cursor != 0) ? record.numPortals : 0;
            _mm_prefetch((const char*)cursor, _MM_HINT_T0);

            while (m_portalCount + m_secondaryStream.count != 0)
            {
                if (m_portalCount == 0)
                {
                    m_usingSecondary = true;
                    const Portal* secCursor = m_secondaryStream.getPtr();
                    m_portalCount = 0;
                    m_portalCount = (secCursor != 0) ? m_secondaryStream.count : 0;
                    m_portalCursor = secCursor;
                    _mm_prefetch((const char*)secCursor, _MM_HINT_T0);
                    m_secondaryStream = PortalStream();
                }

                const Portal* portal = m_portalCursor;
                m_portalCount--;
                m_portalCursor = portal + 1;
                _mm_prefetch((const char*)m_portalCursor, _MM_HINT_T0);

                if (!m_queryContext->isPortalOpen(*portal))
                    continue;

                int32_t source = m_usingSecondary ? portal->sourceTome : tome.tomeId;
                int32_t targetCell = portal->targetCell;
                int32_t neighbour = m_queryContext->queryState->getGlobalCellIndex(source, targetCell);

                if (getBit(m_visitedBits, neighbour))
                    continue;

                if (!(maxDistance <= 0.0f) && !Umbra_DepthFirstRegionFinder_execute_helper(&tome, portal, position, maxDistance, firstBest, secondBest))
                    continue;

                if (excludedBits != 0 && getBit(excludedBits, neighbour))
                    return true;

                if (userList != 0)
                {
                    if (!userList->append(neighbour))
                    {
                        m_queryContext->errorCode = 2;
                        return true;
                    }
                }

                if (top >= 0x7ff)
                {
                    m_queryContext->errorCode = 2;
                    return true;
                }

                setBit(m_visitedBits, neighbour);
                ++top;
                m_stack[top].cellIndex = targetCell;
                m_stack[top].tomeId = source;
            }
        }

        if (closestDistance != 0)
        {
            *closestDistance = FLT_MAX;
            if (firstBest != 0)
                *closestDistance = minRef(*closestDistance, *firstBest);
            if (secondBest != 0)
                *closestDistance = minRef(*closestDistance, *secondBest);
        }

        return false;
    }
}
}   // namespace ns_Umbra_DepthFirstRegionFinder_execute

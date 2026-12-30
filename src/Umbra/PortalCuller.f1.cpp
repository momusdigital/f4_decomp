// Functions of Umbra/PortalCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>
#include <math.h>
#include <string.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142910bf0
namespace ns_Umbra_PortalCuller_ctor {
// The unnamed element constructor at 0x1428fe4b0 and destructor at 0x1428fea10 are
// represented by placeholder namespaces so compiler-generated array cleanup binds to them.

namespace Umbra
{
    template <class T>
    inline const T& umbraMin(const T& a, const T& b)
    {
        return (a <= b) ? a : b;
    }

    template <class T>
    inline const T& umbraMax(const T& a, const T& b)
    {
        return (a >= b) ? a : b;
    }
}

// src: PDB 1.10.155 (function, class and callee names); member layouts are stand-ins built from the uses here.

namespace Umbra
{
    class StackAlloc
    {
    public:
        void* allocate(size_t size, const char* name);
        void deallocate(void* ptr);

        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28, unknown30, unknown38, unknown40;
    };

    class KDTree
    {
    public:
        static int getLUTSize(int count);
    };

    struct MapperIdPool
    {
        int32_t unknown00;
        int32_t nextId;

        int allocateId() { return nextId++; }
    };

    struct ImpTome
    {
        uint64_t unknown00;
        uint32_t unknown08;
        float lodBaseDistance;
        uint32_t unknown10, unknown14, unknown18, unknown1c, unknown20, unknown24, unknown28;
        uint32_t numCells;
        uint32_t unknown30, unknown34, unknown38, unknown3c, unknown40;
        uint32_t tileTreeOffset;
        uint32_t extraOffset;
    };

    struct QueryState
    {
        const ImpTome* tome;
    };

    struct QueryContext
    {
        QueryState* state;
        StackAlloc allocator;
        MapperIdPool mapperIds;

        const ImpTome* getTome() const { return state->tome; }
    };

    struct Vector3
    {
        Vector3() {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

        bool operator==(const Vector3& o) const { return x == o.x && y == o.y && z == o.z; }
        bool operator!=(const Vector3& o) const { return !(*this == o); }

        float x;
        float y;
        float z;
    };

    inline Vector3 cross(const Vector3& a, const Vector3& b)
    {
        return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
    }

    struct Vector4
    {
        Vector4() {}
        Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}

        float x;
        float y;
        float z;
        float w;
    };

    struct __declspec(align(16)) SimdVector4
    {
        SimdVector4() {}
        SimdVector4(const Vector3& v, float aw) { x = v.x; y = v.y; z = v.z; w = aw; }
        __m128 vec() const { return _mm_load_ps(&x); }
        float x;
        float y;
        float z;
        float w;
    };

    class Transformer
    {
    public:
        uint64_t unknown000, unknown008, unknown010, unknown018, unknown020, unknown028, unknown030, unknown038;
        float worldToClip[4][4];
        float direction[3];
        uint32_t unknown08c;
        uint64_t unknown090, unknown098;
        uint64_t unknown0a0, unknown0a8, unknown0b0, unknown0b8, unknown0c0, unknown0c8, unknown0d0, unknown0d8;
        uint64_t unknown0e0, unknown0e8, unknown0f0, unknown0f8, unknown100, unknown108, unknown110, unknown118;
        uint64_t unknown120, unknown128, unknown130, unknown138, unknown140, unknown148, unknown150, unknown158;
        uint64_t unknown160, unknown168, unknown170, unknown178, unknown180, unknown188, unknown190, unknown198;
        uint64_t unknown1a0, unknown1a8, unknown1b0, unknown1b8, unknown1c0, unknown1c8, unknown1d0, unknown1d8;
        uint64_t unknown1e0, unknown1e8, unknown1f0, unknown1f8, unknown200, unknown208, unknown210, unknown218;
        uint64_t unknown220, unknown228, unknown230, unknown238, unknown240, unknown248, unknown250, unknown258;
        uint64_t unknown260, unknown268, unknown270, unknown278, unknown280, unknown288, unknown290, unknown298;
        uint64_t unknown2a0, unknown2a8, unknown2b0, unknown2b8, unknown2c0, unknown2c8, unknown2d0, unknown2d8;
        uint64_t unknown2e0, unknown2e8, unknown2f0, unknown2f8, unknown300, unknown308, unknown310, unknown318;
        uint64_t unknown320, unknown328, unknown330, unknown338, unknown340, unknown348, unknown350, unknown358;
        uint64_t unknown360, unknown368, unknown370, unknown378, unknown380, unknown388, unknown390, unknown398;
        uint64_t unknown3a0, unknown3a8, unknown3b0, unknown3b8, unknown3c0, unknown3c8, unknown3d0, unknown3d8;
        uint64_t unknown3e0, unknown3e8, unknown3f0, unknown3f8, unknown400, unknown408, unknown410, unknown418;
        uint64_t unknown420, unknown428, unknown430, unknown438, unknown440, unknown448, unknown450, unknown458;
        uint64_t unknown460, unknown468, unknown470, unknown478, unknown480, unknown488, unknown490, unknown498;
        Vector3 cameraPos;
        uint32_t unknown4ac, unknown4b0;
        bool rightHanded;
        uint8_t unknown4b5, unknown4b6, unknown4b7;
        uint64_t unknown4b8;
        uint64_t unknown4c0, unknown4c8, unknown4d0, unknown4d8, unknown4e0, unknown4e8, unknown4f0, unknown4f8;
        uint64_t unknown500, unknown508, unknown510, unknown518, unknown520, unknown528, unknown530, unknown538;
        uint64_t unknown540, unknown548, unknown550, unknown558, unknown560, unknown568;
        int32_t scissorMinX;
        int32_t scissorMinY;
        int32_t scissorMaxX;
        int32_t scissorMaxY;
    };

    class ImpObjectDistanceParams
    {
    public:
        Vector3 reference;
        float scale;
        bool hasReference;
        float bias;
    };

    struct TileTreeData;

    struct TilePtr
    {
        TilePtr() : ptr(0) {}
        TilePtr(const ImpTome* base, uint32_t offset);
        void set(const ImpTome* base, uint32_t offset);

        const TileTreeData* ptr;
        uint64_t extra;
    };

    inline const TileTreeData* offsetPtr(const ImpTome* base, uint32_t offset)
    {
        if (!offset)
            return 0;
        return (const TileTreeData*)((const uint8_t*)base + offset);
    }

    inline TilePtr::TilePtr(const ImpTome* base, uint32_t offset) : ptr(offsetPtr(base, offset)), extra(0) {}
    inline void TilePtr::set(const ImpTome* base, uint32_t offset) { extra = 0; ptr = offsetPtr(base, offset); }

    struct BlockRect
    {
        BlockRect() : minX(0), minY(0), maxX(0), maxY(0) {}
        BlockRect(int x0, int y0, int x1, int y1) : packed((uint32_t)x0)
        {
            minX = (uint8_t)x0;
            minY = (uint8_t)y0;
            maxX = (uint8_t)x1;
            maxY = (uint8_t)y1;
        }

        union
        {
            uint32_t packed;
            struct
            {
                uint8_t minX;
                uint8_t minY;
                uint8_t maxX;
                uint8_t maxY;
            };
        };
    };

    class BlockBuffer
    {
    public:
        BlockBuffer() : buffer(0) {}
        BlockBuffer(int x0, int y0, int x1, int y1, void* b) : rect(x0, y0, x1, y1), buffer(b) {}

        void Umbra_RasterOps_fillOnes();

        BlockRect rect;
        void* buffer;
    };

    namespace _Umbra_DepthBuffer_CachedBlockRow_ctor
    {
        struct CellSlotBase
        {
            CellSlotBase();
            void* first;
            void* second;
            int32_t third;
        };
    }

    namespace _Umbra_DepthBuffer_CachedBlockRow_dtor
    {
        struct CellSlot : public _Umbra_DepthBuffer_CachedBlockRow_ctor::CellSlotBase
        {
            using _Umbra_DepthBuffer_CachedBlockRow_ctor::CellSlotBase::CellSlotBase;
            ~CellSlot();
        };
    }

    using _Umbra_DepthBuffer_CachedBlockRow_dtor::CellSlot;

    class CellBufferPool
    {
    public:
        CellBufferPool(QueryContext* q, size_t initialSize = 0) : query(q), used(0), growth(1.0f)
        {
            slots[0].first = 0;
            if (initialSize > 0)
                reserve(initialSize);
        }
        ~CellBufferPool();
        void reserve(size_t size);

        QueryContext* query;
        uint64_t used;
        float growth;
        CellSlot slots[2];
    };

    struct TileNodeEntry
    {
        uint32_t lo0, hi0;
        int32_t f08;
        int32_t f0c;
        uint32_t lo1, hi1;
        int32_t f18;
        uint32_t pad1c, pad20, pad24;
    };

    struct TileTreeAllocDesc
    {
        const ImpTome* tome;
        uint32_t offset;
        int32_t elemSize;
        int32_t count;
        int32_t reserved;
    };

    class TileTraverseTree
    {
    public:
        TileTraverseTree(QueryContext* q, int mode);
        ~TileTraverseTree();

        QueryContext* query;
        void* unknown008;
        int32_t unknown010;
        uint32_t pad014;
        void* visitedMask;
        int32_t unknown020;
        uint32_t pad024;
        void* unknown028;
        void* unknown030;
        const ImpTome* tomePtr;
        uint64_t unknown040;
        int32_t unknown048;
        uint32_t pad04c;
        uint16_t* nodeStack;
        int32_t maxNodes;
        uint32_t pad05c;
        int32_t unknown060;
        uint32_t pad064;
        void* unknown068;
        uint64_t unknown070;
        void* unknown078;
        uint64_t unknown080;
        int32_t unknown088;
        uint32_t pad08c;
        uint32_t pad090;
        TileNodeEntry entries[40];
        uint32_t tail[43];
    };

    struct PortalState
    {
        uint64_t unknown00;
        BlockBuffer buffer;
    };

    struct PortalStateArrayHeader
    {
        int32_t count;
        uint32_t pad04;
        uint64_t pad08;
    };

    struct MapperId
    {
        MapperId(MapperIdPool* p) : pool(p), id(p->allocateId()) {}
        ~MapperId();

        MapperIdPool* pool;
        int32_t id;
        int32_t unknown0c;
    };

    class ArrayMapper
    {
    public:
        ArrayMapper(QueryContext* q, int elemSize) : allocator(&q->allocator), mapperId(&q->mapperIds)
        {
            init(elemSize, 512);
        }
        ~ArrayMapper();

        void init(int elemSize, int pageSize);

        StackAlloc* allocator;
        uint64_t unknown08, unknown10;
        MapperId mapperId;
        int32_t elemSize;
        int32_t unknown2c;
        uint64_t unknown30;
    };

    class PortalCuller
    {
    public:
        PortalCuller(QueryContext* query, Transformer* transformer, float accurateDistance, const ImpObjectDistanceParams* distanceParams, int numPortalStates, int mode);

        QueryContext* m_query;
        Transformer* m_transformer;
        uint64_t m_unknown010;
        TilePtr m_tileTree;
        TilePtr m_extra;
        uint64_t m_unknown038, m_unknown040, m_unknown048, m_unknown050, m_unknown058, m_unknown060, m_unknown068, m_unknown070;
        uint64_t m_unknown078, m_unknown080, m_unknown088, m_unknown090, m_unknown098, m_unknown0a0, m_unknown0a8, m_unknown0b0;
        uint64_t m_unknown0b8, m_unknown0c0, m_unknown0c8, m_unknown0d0, m_unknown0d8, m_unknown0e0, m_unknown0e8, m_unknown0f0;
        uint64_t m_unknown0f8, m_unknown100, m_unknown108, m_unknown110, m_unknown118, m_unknown120, m_unknown128, m_unknown130;
        int32_t m_unknown138;
        uint32_t m_unknown13c;
        void* m_unknown140;
        float m_accurateDistance;
        int32_t m_dirSign[3];
        uint64_t m_unknown158;
        __m128 m_distanceScaleSqr;
        __m128 m_reference;
        BlockBuffer m_blockBuffer;
        CellBufferPool m_cellPoolA;
        CellBufferPool m_cellPoolB;
        TileTraverseTree m_tileTraverse;
        int32_t m_numPortalStates;
        uint32_t m_unknown9a4;
        PortalState* m_portalStates;
        uint64_t m_unknown9b0, m_unknown9b8, m_unknown9c0, m_unknown9c8, m_unknown9d0, m_unknown9d8;
        union
        {
            struct
            {
                uint64_t m_zero9e0, m_zero9e8, m_zero9f0, m_zero9f8, m_zeroa00, m_zeroa08, m_zeroa10, m_zeroa18;
                uint64_t m_zeroa20, m_zeroa28, m_zeroa30, m_zeroa38, m_zeroa40, m_zeroa48, m_zeroa50, m_zeroa58;
                uint64_t m_zeroa60, m_zeroa68, m_zeroa70, m_zeroa78, m_zeroa80, m_zeroa88, m_zeroa90, m_zeroa98;
                uint64_t m_zeroaa0, m_zeroaa8, m_zeroab0, m_zeroab8, m_zeroac0, m_zeroac8, m_zeroad0, m_zeroad8;
                uint64_t m_zeroae0, m_zeroae8, m_zeroaf0, m_zeroaf8, m_zerob00, m_zerob08, m_zerob10, m_zerob18;
                uint64_t m_zerob20, m_zerob28;
            };
            struct
            {
                uint64_t m_unknown9e0, m_unknown9e8;
                Vector4 m_planes[6][3];
                uint64_t m_unknownb10, m_unknownb18, m_unknownb20, m_unknownb28;
            };
        };
        int32_t m_dirAxis;
        uint32_t m_unknownb34;
        int32_t m_unknownb38;
        uint32_t m_unknownb3c;
        uint64_t m_unknownb40, m_unknownb48, m_unknownb50, m_unknownb58, m_unknownb60, m_unknownb68, m_unknownb70;
        uint64_t m_unknownb78, m_unknownb80, m_unknownb88, m_unknownb90, m_unknownb98, m_unknownba0, m_unknownba8, m_unknownbb0;
        uint64_t m_unknownbb8, m_unknownbc0, m_unknownbc8, m_unknownbd0, m_unknownbd8;
        ArrayMapper m_mapperA;
        ArrayMapper m_mapperB;
        uint64_t m_unknownc50;
        uint64_t m_unknownc58, m_unknownc60, m_unknownc68, m_unknownc70;
        int32_t m_unknownc78;
        int32_t m_cellStack[0x402];
        int32_t m_unknown1c84;
        uint32_t m_unknown1c88;
        float m_distanceBias;
    };

    // src: PDB 1.10.155 ??0PortalCuller@Umbra@@QEAA@PEAVQueryContext@1@PEAVTransformer@1@MPEBVImpObjectDistanceParams@1@HH@Z
    PortalCuller::PortalCuller(QueryContext* query, Transformer* transformer, float accurateDistance, const ImpObjectDistanceParams* distanceParams, int numPortalStates, int mode)
        : m_query(query),
          m_transformer(transformer),
          m_unknown140(0),
          m_accurateDistance(accurateDistance),
          m_cellPoolA(query),
          m_cellPoolB(query),
          m_tileTraverse(query, mode),
          m_numPortalStates(numPortalStates),
          m_zero9e0(0),
          m_zero9e8(0),
          m_zero9f0(0),
          m_zero9f8(0),
          m_zeroa00(0),
          m_zeroa08(0),
          m_zeroa10(0),
          m_zeroa18(0),
          m_zeroa20(0),
          m_zeroa28(0),
          m_zeroa30(0),
          m_zeroa38(0),
          m_zeroa40(0),
          m_zeroa48(0),
          m_zeroa50(0),
          m_zeroa58(0),
          m_zeroa60(0),
          m_zeroa68(0),
          m_zeroa70(0),
          m_zeroa78(0),
          m_zeroa80(0),
          m_zeroa88(0),
          m_zeroa90(0),
          m_zeroa98(0),
          m_zeroaa0(0),
          m_zeroaa8(0),
          m_zeroab0(0),
          m_zeroab8(0),
          m_zeroac0(0),
          m_zeroac8(0),
          m_zeroad0(0),
          m_zeroad8(0),
          m_zeroae0(0),
          m_zeroae8(0),
          m_zeroaf0(0),
          m_zeroaf8(0),
          m_zerob00(0),
          m_zerob08(0),
          m_zerob10(0),
          m_zerob18(0),
          m_zerob20(0),
          m_zerob28(0),
          m_unknownb38(-1),
          m_unknownb40(0),
          m_unknownb48(0),
          m_unknownb50(0),
          m_unknownb68(0),
          m_unknownb70(0),
          m_mapperA(query, 36),
          m_mapperB(query, 8),
          m_unknownc58(0),
          m_unknownc60(0),
          m_unknownc68(0),
          m_unknownc70(0),
          m_unknownc78(0),
          m_unknown1c84(0)
    {
        float& accRef = m_accurateDistance;
        size_t stateBytes = m_numPortalStates * sizeof(PortalState) + sizeof(PortalStateArrayHeader);
        PortalStateArrayHeader* stateHdr = (PortalStateArrayHeader*)query->allocator.allocate(stateBytes, 0);
        int numStates = m_numPortalStates;
        stateHdr->count = numStates;
        PortalState* states = (PortalState*)(stateHdr + 1);
        for (int i = 0; i < numStates; i++)
            new (&states[i]) PortalState();
        m_portalStates = states;

        float maxDir = 0.0f;
        for (int axis = 0; axis < 3; axis++)
        {
            float dir = m_transformer->direction[axis];
            m_dirSign[axis] = dir >= 0.0f;
            float d = (float)fabs((double)dir);
            if (d > maxDir)
            {
                m_dirAxis = (axis << 1) | (m_dirSign[axis] & 1);
                maxDir = d;
            }
        }

        m_tileTree.set(query->getTome(), query->getTome()->tileTreeOffset);
        m_extra.set(query->getTome(), query->getTome()->extraOffset);
        m_unknown138 = 0;

        float scale = (!distanceParams || distanceParams->scale <= 0.0f) ? 1.0f : distanceParams->scale;
        m_distanceScaleSqr = _mm_set1_ps(scale * scale);
        const float one = 1.0f;
        float lodDist = query->getTome()->lodBaseDistance;
        accRef = umbraMax(accRef, lodDist / umbraMin(scale, one));
        m_distanceBias = distanceParams ? distanceParams->bias : 0.0f;

        const Transformer* t = m_transformer;
        Vector3 reference;
        if (distanceParams && distanceParams->hasReference)
            reference = distanceParams->reference;
        else
            reference = t->cameraPos;
        if (query->getTome()->extraOffset && reference != m_transformer->cameraPos)
            accRef = -1.0f;
        m_reference = SimdVector4(reference, 1.0f).vec();

        Vector3 a;
        const float* r0 = t->worldToClip[0];
        a.x = r0[0];
        a.y = r0[1];
        a.z = r0[3];
        const float* r1 = t->worldToClip[1];
        Vector3 b;
        b.x = r1[0];
        b.y = r1[1];
        b.z = r1[3];
        const float* r2 = t->worldToClip[2];
        Vector3 c;
        c.x = r2[0];
        c.y = r2[1];
        c.z = r2[3];
        Vector3 n[3];
        n[0] = cross(b, c);
        n[1] = cross(c, a);
        n[2] = cross(a, b);

        for (int k = 0; k < 3; k++)
        {
            int i = (1 << k) & 3;
            int j = (1 << i) & 3;
            const Vector3& ni = n[i];
            const Vector3& nj = n[j];
            int rowA = k * 2;
            int rowB = k * 2 + 1;
            if (!m_transformer->rightHanded)
            {
                rowA = k * 2 + 1;
                rowB = k * 2;
            }
            m_planes[rowA][0] = Vector4(ni.x, -nj.x, -ni.x, nj.x);
            m_planes[rowA][1] = Vector4(ni.y, -nj.y, -ni.y, nj.y);
            float njz = nj.z, niz = ni.z;
            float mniz = -ni.z, mnjz = -nj.z;
            m_planes[rowA][2] = Vector4(niz, mnjz, mniz, njz);
            m_planes[rowB][0] = Vector4(-nj.x, ni.x, nj.x, -ni.x);
            m_planes[rowB][1] = Vector4(-nj.y, ni.y, nj.y, -ni.y);
            m_planes[rowB][2] = Vector4(mnjz, niz, njz, mniz);
        }

        void* blockMem = query->allocator.allocate(512, 0);
        m_blockBuffer = BlockBuffer(m_transformer->scissorMinX >> 3, m_transformer->scissorMinY >> 2, (m_transformer->scissorMaxX + 7) >> 3, (m_transformer->scissorMaxY + 3) >> 2, blockMem);
        if (m_blockBuffer.buffer)
            m_blockBuffer.Umbra_RasterOps_fillOnes();
    }

    extern void* Umbra_mapArray(StackAlloc* alloc, TileTreeAllocDesc* desc, int flags, int extra);

    // @f4-second-body 0x142911560
    TileTraverseTree::TileTraverseTree(QueryContext* q, int mode)
        : query(q),
          unknown008(0),
          unknown010(0),
          unknown020(0),
          unknown028(0),
          tomePtr(0),
          unknown040(0),
          unknown048(0),
          maxNodes(mode),
          unknown060(0),
          unknown068(0),
          unknown078(0),
          unknown080(0),
          unknown088(0)
    {
        for (int i = 0; i < 40; i++)
        {
            entries[i].lo0 = 0;
            entries[i].hi0 = 0;
            entries[i].f08 = 0;
            entries[i].f0c = -1;
            entries[i].lo1 = 0;
            entries[i].hi1 = 0;
            entries[i].f18 = 0;
        }
        const ImpTome* tome = q->getTome();
        int cellGroups = (int)(tome->numCells >> 5);
        int lutWords = KDTree::getLUTSize(cellGroups) >> 2;
        int bitWords = (cellGroups * 2 + 31) >> 5;
        TileTreeAllocDesc desc;
        desc.tome = tome;
        desc.offset = tome->unknown30;
        desc.elemSize = 4;
        desc.count = bitWords + lutWords;
        void* lutBuf = Umbra_mapArray(&q->allocator, &desc, 0, -1);
        const ImpTome* t2 = q->getTome();
        int n2 = (int)(t2->numCells >> 5);
        int b2 = (n2 * 2 + 31) >> 5;
        unknown020 = n2;
        unknown028 = lutBuf;
        unknown030 = (uint32_t*)lutBuf + b2;
        tomePtr = t2;
        unknown040 = (uint64_t)t2->unknown3c;
        unknown048 = n2;
        int maskWords = ((int)(q->getTome()->numCells >> 5) + 31) >> 5;
        PortalStateArrayHeader* maskHdr = (PortalStateArrayHeader*)q->allocator.allocate((size_t)maskWords * 4 + sizeof(PortalStateArrayHeader), 0);
        maskHdr->count = maskWords;
        visitedMask = maskHdr + 1;
        if (visitedMask)
        {
            int clearWords = ((int)(q->getTome()->numCells >> 5) + 31) >> 5;
            memset(visitedMask, 0, (size_t)clearWords * 4);
        }
        nodeStack = (uint16_t*)q->allocator.allocate((size_t)maxNodes * 2, 0);
        nodeStack[0] = 0;
    }
}
}   // namespace ns_Umbra_PortalCuller_ctor

// @f4 0x1429123c0
#pragma push_macro("SIMDAdd")
#pragma push_macro("SIMDBitwiseAnd")
#pragma push_macro("SIMDBitwiseAnd32")
#pragma push_macro("SIMDBitwiseAndNot")
#pragma push_macro("SIMDBitwiseAndNot32")
#pragma push_macro("SIMDBitwiseOr")
#pragma push_macro("SIMDBitwiseOr32")
#pragma push_macro("SIMDBitwiseXor")
#pragma push_macro("SIMDCompareEQ")
#pragma push_macro("SIMDCompareGE")
#pragma push_macro("SIMDCompareGT")
#pragma push_macro("SIMDCompareGT32")
#pragma push_macro("SIMDCompareLT")
#pragma push_macro("SIMDFloatBitsToInt")
#pragma push_macro("SIMDFloatToInt32")
#pragma push_macro("SIMDIntToFloatBits")
#pragma push_macro("SIMDMax")
#pragma push_macro("SIMDMergeHigh")
#pragma push_macro("SIMDMergeLow")
#pragma push_macro("SIMDMin")
#pragma push_macro("SIMDMinusOne")
#pragma push_macro("SIMDMoveHighLow")
#pragma push_macro("SIMDMoveLowHigh")
#pragma push_macro("SIMDMultiply")
#pragma push_macro("SIMDOne")
#pragma push_macro("SIMDReciprocal")
#pragma push_macro("SIMDReplicateW")
#pragma push_macro("SIMDReplicateX")
#pragma push_macro("SIMDReplicateY")
#pragma push_macro("SIMDReplicateZ")
#pragma push_macro("SIMDSelect")
#pragma push_macro("SIMDSub")
#pragma push_macro("SIMDZero")
namespace ns_Umbra_PortalCuller_finalizeCell {
// src: class Umbra::PortalCuller from its constructor 0x142910bf0, enterTile 0x142911ef0, execute 0x1429121e0 and
// nextCellToProcess 0x142916410 in the symbol map; the function itself has no known name
// Umbra occlusion runtime: the portal culler finishes one cell. The cell's objects are decoded from the tome's
// run-length index stream in batches of 32; each untested object is distance-, frustum- and visibility-tested,
// projected to a screen rectangle and tested against the cell's raster buffer; visible ones are written to the
// query output. The cell's buffer and its farthest depth then update the depth buffer, and its clusters are written to
// the output.
// Names that are not in the symbol map are our own, from what the code does; layouts are stand-ins from the uses in this
// function and in the functions around it.
// Q14: __forceinline marks the larger helpers that are inlined in this function in the game.

namespace Umbra
{
    template <class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }
    template <class T> inline const T& min2(const T& a, const T& b) { return (a <= b) ? a : b; }

    // Q14: vector operations that the game keeps no separate copy of are macros here; the helpers it keeps copies of are
    // functions. A select is a macro, so it evaluates its mask twice.
    #define SIMDAdd(a, b) _mm_add_ps((a), (b))
    #define SIMDSub(a, b) _mm_sub_ps((a), (b))
    #define SIMDMultiply(a, b) _mm_mul_ps((a), (b))
    #define SIMDBitwiseAnd(a, b) _mm_and_ps((a), (b))
    #define SIMDBitwiseOr(a, b) _mm_or_ps((a), (b))
    #define SIMDBitwiseAndNot(a, b) _mm_andnot_ps((a), (b))
    #define SIMDBitwiseXor(a, b) _mm_xor_ps((a), (b))
    #define SIMDMax(a, b) _mm_max_ps((a), (b))
    #define SIMDMin(a, b) _mm_min_ps((a), (b))
    #define SIMDMergeLow(a, b) _mm_unpacklo_ps((a), (b))
    #define SIMDMergeHigh(a, b) _mm_unpackhi_ps((a), (b))
    #define SIMDMoveLowHigh(a, b) _mm_movelh_ps((a), (b))
    #define SIMDMoveHighLow(a, b) _mm_movehl_ps((a), (b))
    #define SIMDCompareEQ(a, b) _mm_cmpeq_ps((a), (b))
    #define SIMDCompareGE(a, b) _mm_cmpge_ps((a), (b))
    #define SIMDCompareGT(a, b) _mm_cmpgt_ps((a), (b))
    #define SIMDCompareLT(a, b) _mm_cmplt_ps((a), (b))
    #define SIMDBitwiseAnd32(a, b) _mm_and_si128((a), (b))
    #define SIMDBitwiseOr32(a, b) _mm_or_si128((a), (b))
    #define SIMDBitwiseAndNot32(a, b) _mm_andnot_si128((a), (b))
    #define SIMDCompareGT32(a, b) _mm_cmpgt_epi32((a), (b))
    #define SIMDReciprocal(a) _mm_rcp_ps((a))
    static inline int SIMDMoveMask(__m128 a) { return _mm_movemask_ps(a); }
    #define SIMDFloatToInt32(a) _mm_cvttps_epi32((a))
    #define SIMDIntToFloatBits(a) _mm_castsi128_ps((a))
    #define SIMDFloatBitsToInt(a) _mm_castps_si128((a))
    #define SIMDZero() _mm_setzero_ps()
    static inline __m128 SIMDLoadConst(float v) { return _mm_set1_ps(v); }
    #define SIMDOne() SIMDLoadConst(1.0f)
    #define SIMDMinusOne() SIMDLoadConst(-1.0f)
    #define SIMDReplicateX(a) _mm_shuffle_ps((a), (a), 0x00)
    #define SIMDReplicateY(a) _mm_shuffle_ps((a), (a), 0x55)
    #define SIMDReplicateZ(a) _mm_shuffle_ps((a), (a), 0xaa)
    #define SIMDReplicateW(a) _mm_shuffle_ps((a), (a), 0xff)
    static inline __m128 SIMDLoadAligned(const float* source) { return _mm_load_ps(source); }
    static inline __m128 SIMDLoad(const float* source) { return _mm_loadu_ps(source); }
    static inline __m128i SIMDLoadAligned32(const int* source) { return _mm_load_si128((const __m128i*)source); }
    // Q14: the four integers go through an array that is read back as a vector.
    static inline __m128 SIMDSet(int i, int j, int k, int l) { __declspec(align(16)) int v[4]; v[0] = i; v[1] = j; v[2] = k; v[3] = l; return *(const __m128*)v; }
    static inline __m128 SIMDSet(float i, float j, float k, float l) { return _mm_setr_ps(i, j, k, l); }
    static inline __m128i SIMDReplicate(int v) { return _mm_set1_epi32(v); }
    inline __m128 SIMDNegate(const __m128& a) { return SIMDBitwiseXor(SIMDIntToFloatBits(SIMDReplicate(0x80000000)), a); }

    static inline int SIMDCompareGTTestAny(const __m128& a, const __m128& b) { return SIMDMoveMask(SIMDCompareGT(a, b)); }
    static inline int SIMDOrTestAny(const __m128& a, const __m128& b) { return SIMDMoveMask(SIMDBitwiseOr(a, b)); }
    // Takes b where the mask is set and a elsewhere.
    #define SIMDSelect(a, b, mask) SIMDBitwiseOr(SIMDBitwiseAndNot(mask, a), SIMDBitwiseAnd(mask, b))

    // The reciprocal; zero counts as one.
    inline __m128 SIMDSafeReciprocal(const __m128& a)
    {
        __m128 zero = SIMDCompareEQ(SIMDZero(), a);
        return SIMDReciprocal(SIMDSelect(a, SIMDOne(), zero));
    }

    // Four-lane dot product, the same value in every lane.
    inline __m128 SIMDDot4(const __m128& a, const __m128& b)
    {
        __m128 p = SIMDMultiply(a, b);
        __m128 x = SIMDReplicateX(p);
        __m128 y = SIMDReplicateY(p);
        __m128 z = SIMDReplicateZ(p);
        __m128 w = SIMDReplicateW(p);
        return SIMDAdd(SIMDAdd(SIMDAdd(x, y), z), w);
    }

    // Raises the low corner of a rectangle to the bounds and lowers the high corner to them.
    inline __m128i clampRect(const __m128i& rect, const __m128i& bounds)
    {
        __m128i mn = SIMDBitwiseOr32(SIMDBitwiseAndNot32(SIMDCompareGT32(rect, bounds), rect), SIMDBitwiseAnd32(SIMDCompareGT32(rect, bounds), bounds));
        __m128i mx = SIMDBitwiseOr32(SIMDBitwiseAndNot32(SIMDCompareGT32(rect, bounds), bounds), SIMDBitwiseAnd32(SIMDCompareGT32(rect, bounds), rect));
        return SIMDFloatBitsToInt(SIMDSelect(SIMDIntToFloatBits(mn), SIMDIntToFloatBits(mx), SIMDSet(-1, -1, 0, 0)));
    }

    struct ClipMasks { __m128 left; __m128 right; __m128 bottom; __m128 top; };

    inline void getClipMasks(const __m128& x, const __m128& y, const __m128& w, ClipMasks& masks)
    {
        masks.left = SIMDCompareLT(SIMDNegate(w), x);
        masks.right = SIMDCompareLT(x, w);
        masks.bottom = SIMDCompareLT(SIMDNegate(w), y);
        masks.top = SIMDCompareLT(y, w);
    }

    inline __m128 combineMax(const __m128& x, const __m128& y)
    {
        __m128 lo = SIMDMergeLow(x, y);
        __m128 hi = SIMDMergeHigh(x, y);
        __m128 m = SIMDMax(lo, hi);
        return SIMDMax(m, SIMDMoveHighLow(m, m));
    }

    inline __m128 combineMin(const __m128& x, const __m128& y)
    {
        __m128 lo = SIMDMergeLow(x, y);
        __m128 hi = SIMDMergeHigh(x, y);
        __m128 m = SIMDMin(lo, hi);
        return SIMDMin(m, SIMDMoveHighLow(m, m));
    }

    inline __m128 getMinMaxXY(const __m128& x0, const __m128& x1, const __m128& y0, const __m128& y1)
    {
        __m128 minXY = combineMin(SIMDMin(x0, x1), SIMDMin(y0, y1));
        __m128 maxXY = combineMax(SIMDMax(x0, x1), SIMDMax(y0, y1));
        return SIMDMoveLowHigh(minXY, maxXY);
    }

    inline void SIMDTranspose(__m128& x, __m128& y, __m128& z, __m128& w, const __m128& a, const __m128& b, const __m128& c, const __m128& d)
    {
        __m128 t0 = SIMDMergeLow(a, c);
        __m128 t1 = SIMDMergeLow(b, d);
        __m128 t2 = SIMDMergeHigh(a, c);
        __m128 t3 = SIMDMergeHigh(b, d);
        x = SIMDMergeLow(t0, t1);
        y = SIMDMergeHigh(t0, t1);
        z = SIMDMergeLow(t2, t3);
        w = SIMDMergeHigh(t2, t3);
    }

    // Squared distance from a point to a box, the fourth lane left out.
    inline __m128 getDistanceSquared(const __m128& point, const __m128& mn, const __m128& mx)
    {
        __m128 d = SIMDBitwiseAnd(SIMDSub(SIMDMin(mx, SIMDMax(mn, point)), point), SIMDSet(-1, -1, -1, 0));
        return SIMDDot4(d, d);
    }

    // The bits of a float as an integer and back.
    static inline unsigned int floatToBits(float f)
    {
        union { float f; unsigned int u; } value;
        value.f = f;
        return value.u;
    }

    static inline float bitsToFloat(unsigned int u)
    {
        union { unsigned int u; float f; } value;
        value.u = u;
        return value.f;
    }

    // The bits of a float without its sign: larger absolute values give larger integers.
    static inline int getAbsoluteBits(float f) { return floatToBits(f) & 0x7fffffff; }
    // One for a negative float.
    static inline unsigned int getSignBit(const float& f) { return *(const unsigned int*)&f >> 31; }
    static inline float absolute(float f) { return (float)fabs(f); }

    class Vector2i
    {
    public:
        Vector2i() {}
        Vector2i(int ai, int aj) : i(ai), j(aj) {}
        // Q14: written out, but it copies member by member as the implicit one would.
        Vector2i& operator=(const Vector2i& v) { i = v.i; j = v.j; return *this; }

        int i;
        int j;
    };

    class Vector3i
    {
    public:
        Vector3i(int ai, int aj, int ak) : i(ai), j(aj), k(ak) {}

        const int& operator[](int axis) const { return (&i)[axis]; }

        int i;
        int j;
        int k;
    };

    class Vector3
    {
    public:
        Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
        Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

        const float& operator[](int axis) const { return (&x)[axis]; }

        float x;
        float y;
        float z;
    };

    class Vector4
    {
    public:
        Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
        Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}

        const float& operator[](int axis) const { return (&x)[axis]; }
        __m128 load() const { return SIMDLoadAligned(&x); }

        float x;
        float y;
        float z;
        float w;
    };

    class Vector4i
    {
    public:
        Vector4i() : i(0), j(0), k(0), l(0) {}
        Vector4i(int ai, int aj, int ak, int al) { i = ai; j = aj; k = ak; l = al; }

        __m128i load() const { return SIMDLoadAligned32(&i); }

        int i;
        int j;
        int k;
        int l;
    };

    // Whether a rectangle has any area.
    inline bool isNonEmpty(const Vector4i& rect) { return rect.k > rect.i && rect.l > rect.j; }

    struct AABB
    {
        Vector3 mn;
        Vector3 mx;
    };

    // The box of an object for the distance test: its low and its high corner, with the squared near limit and the squared
    // far limit in their fourth lanes.
    struct DistanceRange
    {
        Vector4 mn;
        Vector4 mx;
    };

    inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
    inline float dot(const Vector4& plane, const Vector3& p) { return plane.x * p.x + plane.y * p.y + plane.z * p.z + plane.w; }

    // A point with one in the fourth lane.
    inline __m128 SIMDLoadW1(const Vector3& v)
    {
        return SIMDSelect(SIMDLoad(&v.x), SIMDOne(), SIMDSet(0, 0, 0, -1));
    }

    // Whether the scaled squared distance from a point to the box is at least the near limit and less than the far one.
    inline bool isInRange(const __m128& point, const DistanceRange& range, const __m128& scale)
    {
        __m128 mn = range.mn.load();
        __m128 mx = range.mx.load();
        __m128 distanceSquared = SIMDMultiply(getDistanceSquared(point, mn, mx), scale);
        return SIMDOrTestAny(SIMDCompareGE(distanceSquared, SIMDReplicateW(mx)), SIMDCompareLT(distanceSquared, SIMDReplicateW(mn))) == 0;
    }

    // Test and set one bit of a bit array; the last one does both and returns the old value.
    static inline bool testBit(const unsigned int* bits, int index) { return (bits[index >> 5] & (1u << (index & 31))) != 0; }
    static inline void setBit(unsigned int* bits, int index) { bits[index >> 5] |= 1 << (index & 31); }
    static inline bool testAndSetBit(unsigned int* bits, int index)
    {
        unsigned int& word = bits[index >> 5];
        unsigned int mask = 1u << (index & 31);
        unsigned int old = word;
        word = old | mask;
        return (old & mask) != 0;
    }

    class Offset
    {
    public:
        const void* getAddress(const void* base) const
        {
            if (offset == 0)
                return 0;
            return (const unsigned char*)base + offset;
        }
        operator unsigned int() const { return offset; }
        unsigned int offset;
    };

    class DataArray
    {
    public:
        DataArray(const void* b, const Offset& o, int e, int c = -1) : base(b), offset(o), elementSize(e), count(c) {}

        template <class T> const T& get(int index) const { return ((const T*)((const unsigned char*)base + offset))[index]; }
        const void* getBase() const { return (const unsigned char*)base + offset; }
        int getCount() const { return count; }

        const void* base;
        Offset offset;
        int elementSize;
        int count;
    };

    // The words that hold a number of bits.
    static inline unsigned int getWordCount(unsigned int bits) { return (bits + 31) / 32; }

    // A bit field of a packed word.
    static inline unsigned int unpackBits(unsigned int word, int shift, int bits)
    {
        return (word >> shift) & ((1u << bits) - 1);
    }

    struct Range
    {
        unsigned int first;
        int count;
    };

    // The upper half of a packed pair of coordinates.
    static inline int getHighHalf(unsigned int pair) { return pair >> 16; }

    // A box in the grid of a tile.
    struct PackedAABB
    {
        __m128 getMin() const { return _mm_cvtepi32_ps(_mm_set_epi32(0, getHighHalf(zx), (unsigned short)xy, getHighHalf(xy))); }
        __m128 getMax() const { return _mm_cvtepi32_ps(_mm_set_epi32(0, (unsigned short)yz, getHighHalf(yz), (unsigned short)zx)); }

        unsigned int xy;
        unsigned int zx;
        unsigned int yz;
    };

    struct CellRecord
    {
        Range portals;
        Range objects;
        Range clusters;
        PackedAABB bounds;
    };

    class ImpTome
    {
    public:

        Offset getVisibility() const { return visibility; }
        Offset getVisibilityIndices() const { return visibilityIndices; }
        Offset getVisibilityLimits() const { return visibilityLimits; }
        int getVisibilityStride() const { return visibilityStride; }
        // The bits of an index and of a run length in the object lists, and the same for the cluster lists.
        int getObjectIndexBits() const { return unpackBits(listBits, 0, 5); }
        int getObjectRunBits() const { return unpackBits(listBits, 5, 5); }
        int getClusterIndexBits() const { return unpackBits(listBits, 10, 5); }
        int getClusterRunBits() const { return unpackBits(listBits, 15, 5); }

        // Q14: the bit counts are unpacked here again instead of calling the getters above
        DataArray getObjectLists() const { return DataArray(this, objectLists, sizeof(unsigned int), getWordCount((unpackBits(listBits, 0, 5) + unpackBits(listBits, 5, 5)) * objectListCount)); }
        DataArray getClusterLists() const { return DataArray(this, clusterLists, sizeof(unsigned int), getWordCount((unpackBits(listBits, 10, 5) + unpackBits(listBits, 15, 5)) * clusterListCount)); }

        uint32_t unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
        uint32_t unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
        uint32_t unk40, unk44, unk48, unk4c, unk50;
        unsigned int listBits;
        Offset objectLists;
        int objectListCount;
        Offset clusterLists;
        int clusterListCount;
        uint32_t unk68, unk6c;
        Offset vertices;
        uint32_t unk74, unk78, unk7c;
        uint32_t unk80, unk84, unk88, unk8c, unk90, unk94, unk98, unk9c;
        uint32_t unka0, unka4, unka8, unkac, unkb0, unkb4, unkb8, unkbc;
        uint32_t unkc0, unkc4, unkc8, unkcc, unkd0, unkd4, unkd8, unkdc;
        uint32_t unke0, unke4, unke8, unkec, unkf0, unkf4, unkf8, unkfc;
        uint32_t unk100, unk104, unk108, unk10c, unk110, unk114, unk118, unk11c;
        uint32_t unk120, unk124, unk128, unk12c, unk130, unk134, unk138;
        Offset visibility;
        Offset visibilityIndices;
        Offset visibilityLimits;
        int visibilityStride;
    };

    // A position on the cube around an object: the face, and the cell in its 16x16 grid.
    struct CubeCell
    {
        Vector2i uv;
        int face;
    };

    // The axis with the largest value.
    static inline int getMajorAxis(const Vector3i& v)
    {
        if (v.i >= v.j)
            return (v.i >= v.k) ? 0 : 2;
        return (v.j >= v.k) ? 1 : 2;
    }

    static inline int getNextAxis(int axis) { return (1 << axis) & 3; }
    static inline int getFaceAxis(int face) { return (face >> 1) & 3; }

    // The cell of the cube that a direction points to.
    static __forceinline CubeCell getCubeCell(const Vector3& direction)
    {
        CubeCell cell;
        Vector3i size(getAbsoluteBits(direction.x), getAbsoluteBits(direction.y), getAbsoluteBits(direction.z));
        int axis = getMajorAxis(size);
        int axis1 = getNextAxis(axis);
        if (size[axis] == 0)
        {
            cell.uv = Vector2i(0, 0);
            cell.face = 0;
            return cell;
        }
        float scale = 8.0f / absolute(direction[axis]);
        cell.face = (axis << 1) | (~getSignBit(direction[axis]) & 1);
        int axis2 = getNextAxis(axis1);
        cell.uv = Vector2i((int)(direction[axis1] * scale + 8.0f), (int)(direction[axis2] * scale + 8.0f));
        return cell;
    }

    // How far each object can be seen in every direction.
    class ObjectVisibility
    {
    public:
        struct Entry
        {
            struct Face
            {
                // Where the 4-bit limit numbers of the face start, and where its limits do.
                int first;
                unsigned int limits;
            };

            Face faces[6];
            Vector3 center;
            float unk3c;
        };

        ObjectVisibility(const ImpTome* tome)
            : m_entries((const Entry*)tome->getVisibility().getAddress(tome)), m_indices((const unsigned int*)tome->getVisibilityIndices().getAddress(tome)),
              m_limits((const uint16_t*)tome->getVisibilityLimits().getAddress(tome)), m_stride(tome->getVisibilityStride())
        {
        }

        const Entry& getEntry(int object) const { return m_entries[object]; }

        static int getBitOffset(int first, int stride, int u, int v) { return (((v << 4) + u) * stride + first) << 2; }

        // The distance limit of an object in a cell of the cube, along the axis of the face; it is stored as the high half
        // of a float.
        float getLimit(const Entry& entry, const CubeCell& cell) const
        {
            const Entry::Face& face = entry.faces[cell.face];
            int bit = getBitOffset(face.first, m_stride, cell.uv.i, cell.uv.j);
            uint16_t index = (uint16_t)((m_indices[bit >> 5] >> (bit & 31)) & 15);
            const uint16_t* limits = m_limits + face.limits;
            return bitsToFloat(limits[index] << 16);
        }

    private:
        const Entry* m_entries;
        const unsigned int* m_indices;
        const uint16_t* m_limits;
        int m_stride;
    };

    struct ExternalTile
    {
        uint32_t unk00, unk04;
        // The object index table.
        DataArray getObjectMap(const void* base) const { return DataArray(base, objectMap, sizeof(int)); }

        Offset objectMap;
        Offset tileMap;
    };

    struct ImpTile;
    struct ExternalCells;

    class MappedTile
    {
    public:
        const ImpTome* getTome() const { return tome; }
        bool hasExternalData() const { return ext != 0; }

        // The indices among all loaded objects and clusters of one named in this tile's own data.
        int mapObject(int object) const
        {
            if (!external)
                return object;
            return external->getObjectMap(base).get<int>(object);
        }

        int mapCluster(int cluster) const
        {
            if (external && cluster != -1)
                cluster += clusterOffset;
            return cluster;
        }

        int index;
        int unk04;
        const ExternalTile* external;
        const ImpTome* tome;
        const void* base;
        int clusterOffset;
        int unk24;
        uint64_t unk28;
        const ImpTile* tile;
        const ExternalCells* ext;
    };

    class DebugState
    {
    public:
        uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
        void* debugRenderer;
    };

    class QueryContext
    {
    public:
        enum Stat
        {
            STAT_OBJECTS_TESTED = 7,
            STAT_OBJECTS_VISIBLE = 8,
            STAT_OBJECTS_FRUSTUM_CULLED = 9,
            STAT_OBJECTS_DISTANCE_CULLED = 10,
            STAT_OBJECTS_VISIBILITY_CULLED = 11,
            STAT_OBJECTS_CONTRIBUTION_CULLED = 12
        };

        // Draws a box with the debug renderer; with faceLines as lines on each of its faces.
        void addQueryDebugAABB(const Vector3& mn, const Vector3& mx, const Vector4& color, bool faceLines);

        bool debugEnabled(unsigned int flag) const { return m_state->debugRenderer && (m_debugFlags & flag); }
        int getStat(int stat) const { return max2(m_stats[stat], 0); }
        void setStat(int stat, int value) { m_stats[stat] = value; }

        DebugState* m_state;
        uint64_t unk08, unk10, unk18, unk20, unk28;
        int unk30;
        int m_error;
        unsigned int m_debugFlags;
        unsigned int unk3c;
        uint64_t unk40, unk48, unk50, unk58, unk60;
        int* m_stats;
    };

    // An output array of the user; values past its end are counted only.
    template <class T> class UserList
    {
    public:
        bool isNull() const { return items == 0; }

        bool append(const T& value)
        {
            bool fits = count < capacity;
            if (fits)
                items[count] = value;
            count++;
            return fits;
        }

        T* items;
        int capacity;
        int count;
    };

    class DepthBuffer
    {
    public:
        uint64_t unk00;
        uint8_t* data;
        float maxValue;
        uint32_t unk14;
        uint64_t unk18, unk20, unk28, unk30, unk38, unk40;
    };

    class DepthResult;

    class QueryOutput
    {
    public:
        UserList<int>* getObjects() const { return objects; }
        UserList<int>* getClusters() const { return clusters; }
        unsigned int* getProcessedObjects() const { return processedObjects; }
        unsigned int* getObjectMask() const { return objectMask; }
        unsigned int* getClusterMask() const { return clusterMask; }
        DepthResult* getDepth() const { return depth; }
        void* getDepthMerge() const { return depthMerge; }
        // The squared distances and the contributions of the objects in the object list.
        UserList<float>& getDistances() { return distances; }
        UserList<float>& getContributions() { return contributions; }

        void* unk00;
        UserList<int>* objects;
        UserList<int>* clusters;
        unsigned int* processedObjects;
        unsigned int* objectMask;
        unsigned int* clusterMask;
        DepthResult* depth;
        void* depthMerge;
        uint64_t unk40;
        UserList<float> distances;
        UserList<float> contributions;
    };

    // The frustum planes that cross the current tile, by increasing index.
    struct ActivePlaneSet
    {
        int count;
        int planes[22];
    };

    class Transformer
    {
    public:
        bool isOrtho() const { return m_ortho; }
        const Vector3& getCameraPos() const { return m_cameraPos; }
        Vector4 getViewPlane() const { return m_viewPlane; }
        // Against the view direction: from the scene towards the camera of an orthographic view.
        Vector3 getDirectionToCamera() const { return Vector3(-m_viewPlane.x, -m_viewPlane.y, -m_viewPlane.z); }
        const Vector4* getMatrix() const { return m_worldToClip; }

        // The distance of the box corner that lies farthest inside a frustum plane.
        __m128 getPlaneDistance(int plane, __m128 mn, __m128 mx) const
        {
            __m128 corner = SIMDSelect(mn, mx, m_planeMasks[plane].load());
            return SIMDDot4(corner, m_planes[plane].load());
        }

        __m128 getExpand() const { return m_expand.load(); }

        // Whether a box is outside one of the planes or outside the bounds of the transformer. Without a set the active
        // planes of the transformer are taken; without any plane no box is outside.
        __forceinline bool isBoxOutside(const ActivePlaneSet* active, const __m128& mn, const __m128& mx) const
        {
            const int* planes = m_activePlanes;
            int count = m_activePlaneCount;
            if (active)
            {
                planes = active->planes;
                count = active->count;
            }
            if (count == 0)
                return false;

            __m128 outside = SIMDBitwiseOr(SIMDCompareGT(mn, m_boundsMax.load()), SIMDCompareLT(mx, m_boundsMin.load()));
            __m128 zero = SIMDZero();
            __m128 nearest = zero;
            while (count >= 4)
            {
                int plane0 = planes[0];
                int plane1 = planes[1];
                int plane2 = planes[2];
                int plane3 = planes[3];
                planes += 4;
                __m128 d0 = getPlaneDistance(plane0, mn, mx);
                __m128 d1 = getPlaneDistance(plane1, mn, mx);
                __m128 d2 = getPlaneDistance(plane2, mn, mx);
                __m128 d3 = getPlaneDistance(plane3, mn, mx);
                nearest = SIMDMin(nearest, SIMDMin(SIMDMin(d0, d1), SIMDMin(d2, d3)));
                count -= 4;
            }
            int plane;
            switch (count)
            {
            case 3:
                plane = *planes++;
                nearest = SIMDMin(nearest, getPlaneDistance(plane, mn, mx));
            case 2:
                plane = *planes++;
                nearest = SIMDMin(nearest, getPlaneDistance(plane, mn, mx));
            case 1:
                plane = *planes++;
                nearest = SIMDMin(nearest, getPlaneDistance(plane, mn, mx));
            }
            return SIMDOrTestAny(SIMDCompareLT(nearest, zero), outside) != 0;
        }

        // The depth, after the division by w, of the box corner that is farthest along the first plane. With the two corners
        // swapped it is the depth of the nearest one.
        float getDepth(const __m128& mn, const __m128& mx) const
        {
            __m128 corner = SIMDSelect(mn, mx, m_planeMasks[0].load());
            return getPointDepth(corner);
        }

        float getPointDepth(const __m128& p) const
        {
            __declspec(align(16)) Vector4 zw;
            _mm_store_ps(&zw.x, SIMDMergeLow(SIMDDot4(m_depthNumerator.load(), p), SIMDDot4(m_depthDenominator.load(), p)));
            if (zw.x <= 0.0f)
                return 0.0f;
            return zw.x / zw.y;
        }

        // src: symbol map, 0x1428b9130. Projects a box and clamps the pixel rectangle around it to the bounds; the
        // contribution is the part of the view it covers.
        // Q14: exact where it is inlined into this function; the corners come by reference here but by value in the symbol, so
        // a separate copy of it is not the game's.
        __forceinline void transformBox(Vector4i& rect, const __m128& mn, const __m128& mx, bool clip, const Vector4i& bounds, float& contribution) const
        {
            const Vector4* rows = getMatrix();
            __m128 d = SIMDSub(mx, mn);
            __m128 dx = SIMDMultiply(SIMDReplicateX(d), rows[0].load());
            __m128 dy = SIMDMultiply(SIMDReplicateY(d), rows[1].load());
            __m128 dz = SIMDMultiply(SIMDReplicateZ(d), rows[2].load());
            __m128 base = SIMDAdd(SIMDMultiply(SIMDReplicateX(mn), rows[0].load()), SIMDAdd(SIMDMultiply(SIMDReplicateY(mn), rows[1].load()), SIMDAdd(SIMDMultiply(SIMDReplicateZ(mn), rows[2].load()), rows[3].load())));
            __m128 c1 = SIMDAdd(base, dx);
            __m128 c3 = SIMDAdd(c1, dy);
            __m128 c2 = SIMDAdd(base, dy);
            __m128 x0;
            __m128 y0;
            __m128 z0;
            __m128 w0;
            SIMDTranspose(x0, y0, z0, w0, base, c1, c3, c2);
            __m128 x1 = SIMDAdd(SIMDReplicateX(dz), x0);
            __m128 y1 = SIMDAdd(SIMDReplicateY(dz), y0);
            __m128 w1 = SIMDAdd(SIMDReplicateW(dz), w0);
            __m128 rcp0 = SIMDSafeReciprocal(w0);
            // Q14: the same as SIMDSafeReciprocal, written out: the game takes the operands of its masking in another order here.
            __m128 zero1 = SIMDCompareEQ(SIMDZero(), w1);
            __m128 rcp1 = SIMDReciprocal(SIMDSelect(w1, SIMDOne(), zero1));
            __m128 px0 = SIMDMultiply(x0, rcp0);
            __m128 py0 = SIMDMultiply(y0, rcp0);
            __m128 px1 = SIMDMultiply(x1, rcp1);
            __m128 py1 = SIMDMultiply(y1, rcp1);
            __m128 screen;
            if (clip && SIMDCompareGTTestAny(SIMDZero(), SIMDMin(w0, w1)))
            {
                ClipMasks masks0;
                ClipMasks masks1;
                getClipMasks(x0, y0, w0, masks0);
                getClipMasks(x1, y1, w1, masks1);
                // Q14: the limit has a name of its own; the name is our choice
                __m128 one = SIMDOne();
                __m128 inX0 = SIMDBitwiseAnd(masks0.left, masks0.right);
                __m128 inY0 = SIMDBitwiseAnd(masks0.bottom, masks0.top);
                __m128 inX1 = SIMDBitwiseAnd(masks1.left, masks1.right);
                __m128 inY1 = SIMDBitwiseAnd(masks1.bottom, masks1.top);
                // A corner beyond a side of the view takes the limit of that side.
                __m128 minXY = combineMin(SIMDMin(SIMDSelect(SIMDMinusOne(), SIMDSelect(one, px0, inX0), masks0.left), SIMDSelect(SIMDMinusOne(), SIMDSelect(one, px1, inX1), masks1.left)), SIMDMin(SIMDSelect(SIMDMinusOne(), SIMDSelect(one, py0, inY0), masks0.bottom), SIMDSelect(SIMDMinusOne(), SIMDSelect(one, py1, inY1), masks1.bottom)));
                __m128 maxXY = combineMax(SIMDMax(SIMDSelect(one, SIMDSelect(SIMDMinusOne(), px0, inX0), masks0.right), SIMDSelect(one, SIMDSelect(SIMDMinusOne(), px1, inX1), masks1.right)), SIMDMax(SIMDSelect(one, SIMDSelect(SIMDMinusOne(), py0, inY0), masks0.top), SIMDSelect(one, SIMDSelect(SIMDMinusOne(), py1, inY1), masks1.top)));
                screen = SIMDMoveLowHigh(minXY, maxXY);
            }
            else
                screen = getMinMaxXY(px0, px1, py0, py1);
            __m128 clamped = SIMDMin(screen, SIMDOne());
            clamped = SIMDMax(clamped, SIMDMinusOne());
            __m128 size = SIMDSub(SIMDMoveHighLow(clamped, clamped), clamped);
            _mm_store_ss(&contribution, SIMDMultiply(size, SIMDReplicateY(size)));
            contribution *= 0.25f;
            _mm_store_si128((__m128i*)&rect, clampRect(SIMDFloatToInt32(SIMDAdd(SIMDMultiply(SIMDLoadConst(32.0f), screen), SIMDSet(32.0f, 32.0f, 32.999996185302734f, 32.999996185302734f))), _mm_load_si128((const __m128i*)&bounds)));
        }

        // Collects the planes of a set that a box is not fully inside of, and tells whether there are any.
        bool computeActivePlaneSet(ActivePlaneSet& active, const ActivePlaneSet* planes, __m128 mn, __m128 mx) const;
        // src: symbol map. Clips a box to a set of planes.
        void frustumShrinkBox(const ActivePlaneSet* planes, __m128 mn, __m128 mx, __m128& clippedMin, __m128& clippedMax) const;

        uint64_t unk00, unk08, unk10, unk18;
        Vector4 m_depthNumerator;
        Vector4 m_depthDenominator;
        Vector4 m_worldToClip[4];
        // The normal of this plane is the view direction.
        Vector4 m_viewPlane;
        uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
        uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
        uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
        Vector4 m_planes[22];
        Vector4 m_planeMasks[22];
        Vector3 m_cameraPos;
        int m_activePlaneCount;
        uint32_t unk4b0;
        bool m_flip;
        uint8_t unk4b5, unk4b6, unk4b7;
        uint64_t unk4b8;
        Vector4 m_expand;
        uint32_t unk4d0;
        int m_activePlanes[22];
        uint32_t unk52c;
        Vector4 m_boundsMin;
        Vector4 m_boundsMax;
        uint64_t unk550, unk558;
        uint8_t unk560;
        bool m_ortho;
    };

    // Up to 31 bits at a bit position.
    static __forceinline unsigned int extractNarrow(const unsigned int* data, int position, int bits)
    {
        unsigned int word = position >> 5;
        unsigned int shift = position & 31;
        unsigned int lo = data[word] >> shift;
        unsigned int hi = data[word + 1] << (32 - shift);
        hi &= ~((1u << (31 - shift)) - 1);
        return (hi | lo) & ((1u << bits) - 1);
    }

    // 32 bits at a bit position.
    static inline unsigned int extractWide(const unsigned int* data, int position)
    {
        unsigned int word = position >> 5;
        int shift = position & 31;
        unsigned int lo = data[word] >> shift;
        int up = 32 - shift;
        unsigned int hi = (data[word + 1] << up) & ~((1u << up) - 1);
        hi &= (unsigned int)((-shift) >> 31);
        return hi | lo;
    }

    // Reads values of any width from a packed bit stream.
    class BitReader
    {
    public:
        void init(const DataArray& words, int position, int bits)
        {
            if (!bits)
                return;
            m_words = (const unsigned int*)words.getBase();
            m_bitsLeft = bits;
            m_position = position;
        }

        __forceinline unsigned int readShort(int bits)
        {
            unsigned int value = extractNarrow(m_words, m_position, bits);
            m_position += bits;
            m_bitsLeft -= bits;
            return value;
        }

        __forceinline unsigned int read(int bits)
        {
            unsigned int value = (bits < 32) ? extractNarrow(m_words, m_position, bits) : extractWide(m_words, m_position);
            m_position += bits;
            m_bitsLeft -= bits;
            return value;
        }

    private:
        const unsigned int* m_words;
        int m_bitsLeft;
        int m_position;
    };

    // Reads a list of indices that is stored as runs of consecutive ones.
    class IndexListReader
    {
    public:
        void init(const DataArray& lists, int indexBits, int runBits, int first, int count)
        {
            int width = indexBits + runBits;
            int start = width * first;
            m_bits.init(lists, start, lists.getCount() * 32 - start);
            m_indexBits = indexBits;
            m_runBits = runBits;
            m_wide = width > 31;
            m_runLeft = 0;
            m_count = count;
        }

        __forceinline int next()
        {
            if (m_runLeft == 0)
            {
                if (!m_wide)
                {
                    unsigned int value = m_bits.readShort(m_indexBits + m_runBits);
                    m_next = value & ((1u << m_indexBits) - 1);
                    m_runLeft = value >> m_indexBits;
                }
                else
                {
                    m_next = m_bits.read(m_indexBits);
                    m_runLeft = m_bits.read(m_runBits);
                }
            }
            m_count--;
            m_runLeft--;
            return m_next++;
        }

    private:
        BitReader m_bits;
        int m_indexBits;
        int m_runBits;
        int m_count;
        int m_next;
        int m_runLeft;
        bool m_wide;
    };

    class BlockRect
    {
    public:
        // The rectangle in pixels.
        Vector4i getBounds() const { return Vector4i(minX << 3, minY << 2, maxX << 3, maxY << 2); }

        uint8_t minX;
        uint8_t minY;
        uint8_t maxX;
        uint8_t maxY;
    };

    class BlockRasterBuffer
    {
    public:
        Vector4i getBounds() const { return rect.getBounds(); }

        BlockRect rect;
        void* buffer;
    };

    class RasterOps
    {
    public:
        // Whether any set pixel of the buffer is inside a rectangle; with a depth buffer only pixels whose stored depth is at
        // least z count.
        static bool testRectAny(const BlockRasterBuffer& buffer, const Vector4i& rect);
        static bool testRectAny(const BlockRasterBuffer& buffer, const Vector4i& rect, const DepthBuffer& depth, float z);
        // Raises the depth buffer to z where the raster buffer has set pixels.
        static void updateDepthBuffer(const BlockRasterBuffer& buffer, DepthBuffer& depth, float z);
    };

    class ArrayMapper
    {
    public:
        template <class T> void get(T& value, int index) const { value = *(const T*)((const unsigned char*)data + (intptr_t)elementSize * index); }

        void* workStorage;
        const void* data;
        uint64_t unk10, unk18, unk20;
        int elementSize;
        uint32_t unk2c, unk30;
        int size;
    };

    // An array that is read through a list of indices.
    template <class T> class IndexedArray
    {
    public:
        bool isNull() const { return m_data == 0; }
        // Q14: the indices are read as unsigned ones.
        void setIndices(const int* indices) { m_indices = (const unsigned int*)indices; }

        // Loads the first two elements into the cache.
        void prefetch() const
        {
            _mm_prefetch((const char*)&m_data[m_indices[0]], _MM_HINT_T0);
            _mm_prefetch((const char*)&m_data[m_indices[1]], _MM_HINT_T0);
        }

        const T& get(int index) const
        {
            _mm_prefetch((const char*)&m_data[m_indices[index + 2]], _MM_HINT_T0);
            return m_data[m_indices[index]];
        }

    private:
        const T* m_data;
        const unsigned int* m_indices;
    };

    class BufferAllocator;

    class TileTraverseTree
    {
    public:
        uint64_t unk000, unk008, unk010;
        const uint32_t* m_traversable;
        uint64_t unk020, unk028, unk030, unk038, unk040, unk048;
        uint16_t* m_cellLists;
        uint64_t unk058, unk060, unk068, unk070, unk078;
        uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
        uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
        uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
        uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
        uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
        uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
        uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
        uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
        uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
        uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
        uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
        uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
        uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
        uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
        uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
        uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
        uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
        uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
        uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
        uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
        uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
        uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
        uint64_t unk6c0, unk6c8, unk6d0;
        int m_path[40];
        int m_pathLength;
        int m_pathTile;
    };

    struct AxisNormals
    {
        __m128 x;
        __m128 y;
        __m128 z;
    };

    class PortalCuller
    {
    public:
        class CellData
        {
        public:
            int getSlot() const { return slot; }
            const BlockRasterBuffer& getBuffer() const { return buffer; }

            uint16_t next;
            uint16_t prev;
            uint16_t slot;
            uint16_t unk06;
            BlockRasterBuffer buffer;
        };

    private:
        void finalizeCell(uint16_t cell);

        CellData& getCell(uint16_t cell) const { return m_cells[cell]; }
        QueryOutput& getOutput() const { return *m_output; }

        // Counts one more event of a kind.
        void countStat(int stat) { m_query->setStat(stat, m_query->getStat(stat) + 1); }

        // The farthest depth of the part of a cell's box that is inside the frustum.
        __forceinline float getCellDepth(const CellRecord& record) const
        {
            __m128 mn = SIMDAdd(SIMDMultiply(record.bounds.getMin(), m_cellSize.load()), SIMDSub(m_origin.load(), m_expand.load()));
            __m128 mx = SIMDAdd(SIMDMultiply(record.bounds.getMax(), m_cellSize.load()), SIMDAdd(m_origin.load(), m_expand.load()));
            if (m_activePlanes.count > 0)
            {
                ActivePlaneSet crossing;
                m_transformer->computeActivePlaneSet(crossing, &m_activePlanes, mn, mx);
                if (crossing.count > 0)
                    m_transformer->frustumShrinkBox(&crossing, mn, mx, mn, mx);
            }
            return m_transformer->getDepth(mn, mx);
        }

        __forceinline void outputCluster(int cluster)
        {
            if (!testAndSetBit(getOutput().getClusterMask(), cluster))
                getOutput().getClusters()->append(cluster);
        }

        QueryContext* m_query;
        Transformer* m_transformer;
        QueryOutput* m_output;
        IndexedArray<AABB> m_objectBounds;
        IndexedArray<DistanceRange> m_objectDistances;
        // The objects being tested: their indices among all loaded tomes and in the tome of the current tile.
        int m_objects[32];
        int m_objectLocals[32];
        uint64_t unk138;
        BufferAllocator* m_allocator;
        float unk148;
        // For each axis, whether the view direction points to its positive side.
        int m_dirSign[3];
        uint64_t unk158;
        // The factor on squared distances, and the point they are measured from.
        Vector4 m_distanceScale;
        Vector4 m_distancePoint;
        BlockRect m_depthRect;
        uint32_t unk184;
        uint64_t unk188;
        DepthBuffer m_depthBuffer;
        DepthBuffer m_depthMerge;
        TileTraverseTree m_traverse;
        int unk9a0;
        uint32_t unk9a4;
        CellData* m_cells;
        uint16_t m_freeCells;
        uint16_t m_readyCells;
        uint32_t unk9b4;
        uint64_t unk9b8;
        Vector4 m_origin;
        Vector4 m_cellSize;
        Vector4 m_expand;
        AxisNormals m_axisNormals[6];
        // The camera and the portal expansion in the grid of the current tile.
        Vector4i m_gridCamera;
        Vector4i m_gridExpand;
        // The face of the main axis of an orthographic view direction.
        int m_viewFace;
        uint32_t unkb34;
        MappedTile m_tile;
        int m_tileIndex;
        uint32_t unkb7c;
        // The frustum planes that cross the current tile.
        ActivePlaneSet m_activePlanes;
        uint32_t unkbdc;
        ArrayMapper m_cellRecords;
        ArrayMapper m_externalRanges;
        uint64_t unkc50;
        IndexListReader m_indexList;
        uint16_t m_slotCells[0x7ff];
        uint16_t m_rootCell;
        int m_numQueued;
        float m_visibilityTolerance;
        uint8_t unk1c88;
        bool m_testVisibility;
        uint8_t unk1c8a, unk1c8b;
        float m_minContribution;
        int m_reclaimBudget;
    };

    void PortalCuller::finalizeCell(uint16_t cell)
    {
        const CellData& cellData = getCell(cell);
        CellRecord record;
        m_cellRecords.get(record, cellData.getSlot());
        const ImpTome* tome = m_tile.getTome();
        ObjectVisibility visibility(tome);

        if (getOutput().getObjects() || getOutput().getObjectMask())
        {
            m_indexList.init(tome->getObjectLists(), tome->getObjectIndexBits(), tome->getObjectRunBits(), record.objects.first, record.objects.count);
            bool hasDistances = !m_objectDistances.isNull();
            __declspec(align(16)) Vector4i bounds = cellData.getBuffer().getBounds();
            bool hasExternalData = m_tile.hasExternalData();
            bool ortho = m_transformer->isOrtho();
            Vector3 orthoToCamera = m_transformer->getDirectionToCamera();

            // Q14: two counters with the same steps; the second is lowered after the batch is set up and ends the loop.
            int numUnread = record.objects.count;
            int numLeft = numUnread;
            while (numLeft)
            {
                int numObjects = 0;
                int batch = min2(numUnread, 32);
                numUnread -= batch;
                for (int j = 0; j < batch; j++)
                {
                    int local = m_indexList.next();
                    int object = m_tile.mapObject(local);
                    if (!testBit(getOutput().getProcessedObjects(), object))
                    {
                        m_objectLocals[numObjects] = local;
                        m_objects[numObjects] = object;
                        numObjects++;
                    }
                }
                // Q14: two tests of the same count, one after the other; an else would mean the same
                if (numObjects)
                {
                    if (hasDistances)
                        m_objectDistances.setIndices(m_objects);
                    m_objectBounds.setIndices(m_objects);
                }
                numLeft -= batch;
                if (!numObjects)
                    continue;

                if (hasDistances)
                    m_objectDistances.prefetch();
                m_objectBounds.prefetch();
                for (int i = 0; i < numObjects; i++)
                {
                    countStat(QueryContext::STAT_OBJECTS_TESTED);
                    int object = m_objects[i];
                    int local = m_objectLocals[i];

                    if (hasDistances && !isInRange(m_distancePoint.load(), m_objectDistances.get(i), m_distanceScale.load()))
                    {
                        setBit(getOutput().getProcessedObjects(), object);
                        countStat(QueryContext::STAT_OBJECTS_DISTANCE_CULLED);
                        continue;
                    }

                    const AABB& box = m_objectBounds.get(i);
                    const Transformer* transformer = m_transformer;
                    __m128 mn = SIMDLoadW1(box.mn);
                    __m128 mx = SIMDLoadW1(box.mx);
                    mn = SIMDSub(mn, transformer->getExpand());
                    mx = SIMDAdd(mx, transformer->getExpand());
                    if (transformer->isBoxOutside(&m_activePlanes, mn, mx))
                    {
                        setBit(getOutput().getProcessedObjects(), object);
                        countStat(QueryContext::STAT_OBJECTS_FRUSTUM_CULLED);
                        continue;
                    }

                    if (m_testVisibility)
                    {
                        bool visible = false;
                        if (!ortho)
                        {
                            const ObjectVisibility::Entry& entry = visibility.getEntry(local);
                            Vector3 toCamera = transformer->getCameraPos() - entry.center;
                            CubeCell cell = getCubeCell(toCamera);
                            float limit = visibility.getLimit(entry, cell);
                            if (absolute(toCamera[getFaceAxis(cell.face)]) < limit + m_visibilityTolerance)
                                visible = true;
                        }
                        else
                        {
                            const ObjectVisibility::Entry& entry = visibility.getEntry(local);
                            Vector4 plane = transformer->getViewPlane();
                            CubeCell cell = getCubeCell(orthoToCamera);
                            float distance = dot(plane, entry.center);
                            float limit = visibility.getLimit(entry, cell);
                            if (limit > absolute(distance * plane[getFaceAxis(cell.face)]))
                                visible = true;
                        }
                        if (!visible)
                        {
                            if (!hasExternalData)
                                setBit(getOutput().getProcessedObjects(), object);
                            countStat(QueryContext::STAT_OBJECTS_VISIBILITY_CULLED);
                            continue;
                        }
                    }

                    __declspec(align(16)) Vector4i rect;
                    float contribution;
                    transformer->transformBox(rect, mn, mx, true, bounds, contribution);
                    if (contribution < m_minContribution)
                    {
                        setBit(getOutput().getProcessedObjects(), object);
                        countStat(QueryContext::STAT_OBJECTS_CONTRIBUTION_CULLED);
                        continue;
                    }
                    if (!isNonEmpty(rect))
                        continue;

                    bool visible;
                    if (getOutput().getDepthMerge())
                        visible = RasterOps::testRectAny(cellData.getBuffer(), rect, m_depthMerge, transformer->getDepth(mx, mn)); // the nearest depth of the box
                    else
                        visible = RasterOps::testRectAny(cellData.getBuffer(), rect);
                    if (visible)
                    {
                        countStat(QueryContext::STAT_OBJECTS_VISIBLE);
                        setBit(getOutput().getProcessedObjects(), object);
                        if (getOutput().getObjects())
                            getOutput().getObjects()->append(object);
                        if (getOutput().getObjectMask())
                            setBit(getOutput().getObjectMask(), object);
                        if (!getOutput().getDistances().isNull())
                        {
                            __m128 lo = SIMDLoad(hasDistances ? &m_objectDistances.get(i).mn.x : &box.mn.x);
                            __m128 hi = SIMDLoad(hasDistances ? &m_objectDistances.get(i).mx.x : &box.mx.x);
                            float distanceSquared;
                            _mm_store_ss(&distanceSquared, getDistanceSquared(m_distancePoint.load(), lo, hi));
                            getOutput().getDistances().append(distanceSquared);
                        }
                        if (!getOutput().getContributions().isNull())
                            getOutput().getContributions().append(contribution);
                        // Q14: the corners are passed as copies, written out by component.
                        if (m_query->debugEnabled(0x80))
                            m_query->addQueryDebugAABB(Vector3(box.mn.x, box.mn.y, box.mn.z), Vector3(box.mx.x, box.mx.y, box.mx.z), Vector4(0.1f, 0.0f, 1.2f, 1.0f), false);
                    }
                }
            }
        }

        if (getOutput().getDepth())
        {
            float depth = getCellDepth(record);
            if (depth > 1.0f)
                depth = 1.0f;
            RasterOps::updateDepthBuffer(cellData.getBuffer(), m_depthBuffer, depth);
        }

        if (getOutput().getClusters())
        {
            // Q14: the range has a reference of its own; the name is our choice
            const Range& clusters = record.clusters;
            int count = clusters.count;
            if (!count)
                outputCluster(m_tile.mapCluster(clusters.first));
            else
            {
                m_indexList.init(tome->getClusterLists(), tome->getClusterIndexBits(), tome->getClusterRunBits(), clusters.first, count);
                while (count)
                {
                    count--;
                    outputCluster(m_tile.mapCluster(m_indexList.next()));
                }
            }
        }
    }
}
}   // namespace ns_Umbra_PortalCuller_finalizeCell
#pragma pop_macro("SIMDAdd")
#pragma pop_macro("SIMDBitwiseAnd")
#pragma pop_macro("SIMDBitwiseAnd32")
#pragma pop_macro("SIMDBitwiseAndNot")
#pragma pop_macro("SIMDBitwiseAndNot32")
#pragma pop_macro("SIMDBitwiseOr")
#pragma pop_macro("SIMDBitwiseOr32")
#pragma pop_macro("SIMDBitwiseXor")
#pragma pop_macro("SIMDCompareEQ")
#pragma pop_macro("SIMDCompareGE")
#pragma pop_macro("SIMDCompareGT")
#pragma pop_macro("SIMDCompareGT32")
#pragma pop_macro("SIMDCompareLT")
#pragma pop_macro("SIMDFloatBitsToInt")
#pragma pop_macro("SIMDFloatToInt32")
#pragma pop_macro("SIMDIntToFloatBits")
#pragma pop_macro("SIMDMax")
#pragma pop_macro("SIMDMergeHigh")
#pragma pop_macro("SIMDMergeLow")
#pragma pop_macro("SIMDMin")
#pragma pop_macro("SIMDMinusOne")
#pragma pop_macro("SIMDMoveHighLow")
#pragma pop_macro("SIMDMoveLowHigh")
#pragma pop_macro("SIMDMultiply")
#pragma pop_macro("SIMDOne")
#pragma pop_macro("SIMDReciprocal")
#pragma pop_macro("SIMDReplicateW")
#pragma pop_macro("SIMDReplicateX")
#pragma pop_macro("SIMDReplicateY")
#pragma pop_macro("SIMDReplicateZ")
#pragma pop_macro("SIMDSelect")
#pragma pop_macro("SIMDSub")
#pragma pop_macro("SIMDZero")

// @f4 0x142914fa0
namespace ns_Umbra_PortalCuller_getCellFarDeviceZ {
// src: Reasoned partial layouts. The storage groups cover members outside this query.
template <unsigned WordCount>
struct UnmappedMembers
{
    UnmappedMembers<WordCount / 2> first;
    UnmappedMembers<WordCount - WordCount / 2> second;
};

template <>
struct UnmappedMembers<1>
{
    uint64_t storage;
};

// src: Reasoned from the clipping calls and homogeneous projection.
struct PlaneList
{
    int count;
    int indices[23];
};

struct Transformer
{
    __m128 clipX;
    __m128 clipY;
    __m128 clipZ;
    __m128 clipW;
    UnmappedMembers<96> frustumState;
    __m128 depthCornerMask;
};

// src: Reasoned from the six quantized bounds coordinates.
struct QuantizedPortal
{
    UnmappedMembers<3> portalLink;
    uint16_t minY;
    uint16_t minX;
    uint16_t maxX;
    uint16_t minZ;
    uint16_t maxZ;
    uint16_t maxY;
};

// src: Reasoned from nearby portal culling symbols.
struct PortalCuller
{
    UnmappedMembers<1> queryState;
    Transformer* transformer;
    UnmappedMembers<310> traversalState;
    __m128 boundsOffset;
    __m128 boundsScale;
    __m128 boundsExpansion;
    UnmappedMembers<50> cellState;
    PlaneList clipPlanes;
};

void Umbra_Transformer_computeActivePlaneSet_2(Transformer* transformer, PlaneList& activePlanes,
    const PlaneList& clipPlanes, __m128 minimum, __m128 maximum);
void Umbra_Transformer_frustumShrinkBox(Transformer* transformer, const PlaneList& activePlanes,
    __m128 minimum, __m128 maximum, __m128& clippedMinimum, __m128& clippedMaximum);

// src: Reasoned name for the horizontal reduction used by the projection.
inline __m128 SumComponents(__m128 lanes)
{
    const __m128 x = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 w = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(3, 3, 3, 3));
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
}

// src: Reasoned as the nearest depth of a clipped portal.
float Umbra_PortalCuller_getCellFarDeviceZ(PortalCuller* culler, const QuantizedPortal& portal)
{
    const __m128i quantizedMinimum = _mm_set_epi32(0, portal.minZ, portal.minY, portal.minX);
    const __m128i quantizedMaximum = _mm_set_epi32(0, portal.maxZ, portal.maxY, portal.maxX);

    const __m128 minimumOffset = _mm_sub_ps(culler->boundsOffset, culler->boundsExpansion);
    const __m128 maximumOffset = _mm_add_ps(culler->boundsOffset, culler->boundsExpansion);
    __m128 maximum;
    __m128 minimum = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(quantizedMinimum), culler->boundsScale), minimumOffset);
    maximum = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(quantizedMaximum), culler->boundsScale), maximumOffset);

    if (culler->clipPlanes.count > 0)
    {
        PlaneList activePlanes;
        Umbra_Transformer_computeActivePlaneSet_2(culler->transformer, activePlanes, culler->clipPlanes, minimum, maximum);
        if (activePlanes.count > 0)
        {
            Umbra_Transformer_frustumShrinkBox(culler->transformer, activePlanes, minimum, maximum, minimum, maximum);
        }
    }

    const Transformer* transformer = culler->transformer;
    const __m128 mask = transformer->depthCornerMask;
    const __m128 corner = _mm_or_ps(_mm_and_ps(mask, maximum), _mm_andnot_ps(mask, minimum));

    __declspec(align(16)) float depth[4];
    depth[0] = 0.0f;
    depth[1] = 0.0f;
    _mm_store_ps(depth, _mm_unpacklo_ps(SumComponents(_mm_mul_ps(transformer->clipZ, corner)),
        SumComponents(_mm_mul_ps(transformer->clipW, corner))));

    return depth[0] <= 0.0f ? 0.0f : depth[0] / depth[1];
}
}   // namespace ns_Umbra_PortalCuller_getCellFarDeviceZ

// @f4 0x142915a90
namespace ns_Umbra_PortalCuller_init {
void operator_delete_jsoncpp(void* memory);

namespace Umbra
{
struct Vec3
{
    float x;
    float y;
    float z;
};

struct Vec4
{
    float x;
    float y;
    float z;
    float w;
};

struct AABB
{
    Vec3 min;
    Vec3 max;
};

struct Quad
{
    float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
    Quad() { x0=0; y0=0; z0=0; x1=0; y1=0; z1=0; x2=0; y2=0; z2=0; x3=0; y3=0; z3=0; }
    Quad& operator=(const Quad& r)
    {
        x0=r.x0; y0=r.y0; z0=r.z0;
        x1=r.x1; y1=r.y1; z1=r.z1;
        x2=r.x2; y2=r.y2; z2=r.z2;
        x3=r.x3; y3=r.y3; z3=r.z3;
        return *this;
    }
};

class Transformer
{
public:
    uint8_t unknown000[0x80];
    Vec4 direction;
    uint8_t unknown090[0x410];
    Vec4 plane;
    uint8_t unknown4b0[0x20];
    bool flag4d0;
    uint8_t unknown4d1[0x90];
    bool flag561;

    Quad getNearPlaneQuad() const; // ?getNearPlaneQuad@Transformer@Umbra@@QEBA?AUQuad@2@XZ (src: PDB 1.10.155)
};

class StackAlloc
{
public:
    uint8_t unknown000[0x2c];
    void* allocate(unsigned __int64 size, const char* name);
};

struct BoundsSource
{
    uint8_t unknown000[0x14];
    AABB bounds;
};

struct BoundsHolder
{
    BoundsSource* source;
};

struct CullState
{
    BoundsHolder* holder;
    StackAlloc stackAlloc;
    int error;
};

class _Umbra_BufferAllocator_ctor
{
public:
    uint8_t unknown000[0x8090];
    _Umbra_BufferAllocator_ctor(); // ??0BufferAllocator@Umbra@@QEAA@XZ (src: PDB 1.10.155)
    uint64_t field8090;
};
typedef _Umbra_BufferAllocator_ctor BufferAllocator;

class MemoryGuard
{
public:
    MemoryGuard(void* memory)
        : memory(memory)
    {
    }
    ~MemoryGuard()
    {
        if (memory)
        {
            operator_delete_jsoncpp(memory);
        }
    }

    void* memory;
};

struct FrustumPlane
{
    FrustumPlane() {}
    FrustumPlane(const Vec4& d, int)
    {
        float dx = d.x;
        float dy = d.y;
        float dz = d.z;
        x = 0;
        y = 0;
        z = 0;
        signX = dx >= 0;
        signY = dy >= 0;
        signZ = dz >= 0;
        hasPlane = false;
    }
    FrustumPlane(const Vec4& p)
        : x(p.x), y(p.y), z(p.z), hasPlane(true) {}
    float x;
    float y;
    float z;
    bool signX;
    bool signY;
    bool signZ;
    bool hasPlane;
};

class TileTraverseTree
{
public:
    uint8_t unknown000[8];
    FrustumPlane plane;
};

class PortalCuller;

struct IntersectFilter;

struct StartCellFinder
{
    PortalCuller* culler;
    IntersectFilter* filter;
    int value;
};

struct Cell
{
    union
    {
        uint32_t firstWord;
        struct
        {
            uint16_t nextFree;
            uint16_t unknown002;
        };
    };
    uint8_t unknown004[0x14];
};

class PortalCuller
{
public:
    CullState* pState;
    Transformer* pTransformer;
    uint8_t unknown010[0x130];
    BufferAllocator* pBufferAllocator;
    float field148;
    uint8_t unknown14c[0x3c];
    uint64_t field188;
    uint8_t unknown190[0x90];
    TileTraverseTree tile;
    uint8_t unknown238[0x78];
    int field2b0;
    uint8_t unknown2b4[0x6ec];
    struct CellPool
    {
        uint16_t cellCount;
        uint8_t unknown002[6];
        Cell* pCells;
        uint16_t freeHead;
        uint16_t usedHead;
        void initPool()
        {
            usedHead = 0;
            pCells[0].firstWord = 0;
            Cell* cells = pCells;
            uint16_t count = cellCount;
            freeHead = 1;
            uint16_t index = 1;
            if (index < count)
            {
                Cell* cell = &cells[1];
                do
                {
                    cell->nextFree = ++index;
                    ++cell;
                }
                while (index < count);
            }
            cells[count - 1].nextFree = 0;
        }
    } pool;
    uint8_t unknown9b4[0x2c8];
    uint8_t cellBuffer[0xffe];
    uint16_t freeCell;
    uint8_t unknown1c80[4];
    float distance;
    bool field1c88;
    uint8_t unknown1c89[7];
    bool init(bool useNearPlane, bool secondFlag, const Umbra::AABB& aabb, int param);
};
}

struct UmbraShape
{
    const void* data;
    int type;
};

struct UmbraAABB
{
    Umbra::Vec3 min;
    Umbra::Vec3 max;
};

namespace Umbra
{
struct IntersectFilter
{
    UmbraShape shape;
};
}

unsigned char UmbraShapeInsideAABB(const UmbraShape* shape, const UmbraAABB* aabb); // ?UmbraShapeInsideAABB@@YAEPEBUUmbraShape@@PEBUUmbraAABB@@@Z (src: shared map)

uint16_t Umbra_PortalCuller_getFreeCell(Umbra::PortalCuller* culler, int param); // ?getFreeCell@PortalCuller@Umbra@@AEAAGH@Z (src: PDB 1.10.155)
bool Umbra_TileTraverseTree_init_Umbra_StartCellFinder(Umbra::TileTraverseTree* tile, const Umbra::Transformer& transformer, const Umbra::IntersectFilter& filter, Umbra::StartCellFinder finder, float value); // ??$init@VStartCellFinder@Umbra@@@TileTraverseTree@Umbra@@QEAA_NAEBVTransformer@1@AEBVIntersectFilter@1@VStartCellFinder@1@M@Z (src: PDB 1.10.155)

// src: PDB 1.10.155
bool Umbra::PortalCuller::init(bool useNearPlane, bool secondFlag, const Umbra::AABB& aabb, int param)
{
    this->pool.initPool();
    this->freeCell = Umbra_PortalCuller_getFreeCell(this, 0);
    this->field1c88 = secondFlag && this->pTransformer->flag4d0 == 0;
    if (this->pTransformer->flag561)
        useNearPlane = true;
    if (useNearPlane)
    {
        float dirX = this->pTransformer->direction.x;
        float dirY = this->pTransformer->direction.y;
        float dirZ = this->pTransformer->direction.z;
        float dot = dirY * this->pTransformer->plane.y + dirX * this->pTransformer->plane.x + dirZ * this->pTransformer->plane.z + this->pTransformer->direction.w;
        this->distance = -(dot / sqrtf(dirY * dirY + dirX * dirX + dirZ * dirZ));
    }
    Umbra::IntersectFilter filter;
    Umbra::Quad quad;
    if (aabb.max.x >= aabb.min.x && aabb.max.y >= aabb.min.y && aabb.max.z >= aabb.min.z)
    {
        filter.shape.type = 0;
        filter.shape.data = &aabb;
    }
    else if (useNearPlane)
    {
        quad = this->pTransformer->getNearPlaneQuad();
        filter.shape.type = 1;
        filter.shape.data = &quad;
    }
    else
    {
        filter.shape.data = &this->pTransformer->plane;
        filter.shape.type = 2;
    }
    Umbra::CullState* state = this->pState;
    {
        Umbra::BoundsSource* source = state->holder->source;
        UmbraAABB bounds;
        bounds.min.x = source->bounds.min.x;
        bounds.min.y = source->bounds.min.y;
        bounds.min.z = source->bounds.min.z;
        bounds.max = source->bounds.max;
        if (!UmbraShapeInsideAABB(&filter.shape, &bounds))
        {
            state->error = 5;
            return false;
        }
    }
    this->tile.plane = this->pTransformer->flag561
        ? Umbra::FrustumPlane(this->pTransformer->direction, 0)
        : Umbra::FrustumPlane(this->pTransformer->plane);
    {
        Umbra::StartCellFinder finder;
        finder.culler = this;
        finder.filter = &filter;
        finder.value = param;
        if (!Umbra_TileTraverseTree_init_Umbra_StartCellFinder(&this->tile, *this->pTransformer, filter, finder, this->field148) || this->pool.freeHead == 0)
            this->pState->error = 2;
        else if (this->field2b0 == -1)
            this->pState->error = 5;
    }
    if (this->pState->error != 0)
        return false;
    Umbra::MemoryGuard guard(this->pState->stackAlloc.allocate(0x80a0, 0));
    Umbra::BufferAllocator* allocator = new (guard.memory) Umbra::BufferAllocator();
    guard.memory = 0;
    this->pBufferAllocator = allocator;
    if (!allocator)
    {
        this->pState->error = 2;
        return false;
    }
    allocator->field8090 = this->field188;
    memset(this->cellBuffer, 0, 0xffe);
    return true;
}
}   // namespace ns_Umbra_PortalCuller_init

// @f4 0x142917340
namespace ns_Umbra_PortalCuller_traverse {
// src: class Umbra::PortalCuller from its constructor 0x142910bf0, enterTile 0x142911ef0, execute 0x1429121e0 and
// nextCellToProcess 0x142916410 in the symbol map; the function itself has no known name
// Umbra occlusion runtime: the portal culler's main traversal. Tiles are entered in the order of the tile tree. Every
// cell queued in a tile is processed: its portals are projected and rasterised into the buffer of the cell behind them,
// and that cell is queued in turn. When the tile is done its cells go to finalizeCell and are freed. Portals to the outside end
// in the root cell, whose buffer updates the depth buffer at the end.
// Names that are not in the symbol map are our own, from what the code does; layouts are stand-ins from the uses in this
// function and in the functions around it.

namespace Umbra
{
    template <class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }

    static inline __m128 SIMDAdd(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
    static inline __m128 SIMDSub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
    static inline __m128 SIMDMultiply(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
    static inline __m128 SIMDBitwiseAnd(__m128 a, __m128 b) { return _mm_and_ps(a, b); }
    static inline __m128 SIMDBitwiseOr(__m128 a, __m128 b) { return _mm_or_ps(a, b); }
    static inline __m128 SIMDBitwiseAndNot(__m128 a, __m128 b) { return _mm_andnot_ps(a, b); }
    static inline __m128 SIMDBitwiseXor(__m128 a, __m128 b) { return _mm_xor_ps(a, b); }
    static inline __m128 SIMDMax(__m128 a, __m128 b) { return _mm_max_ps(a, b); }
    static inline __m128 SIMDMin(__m128 a, __m128 b) { return _mm_min_ps(a, b); }
    static inline __m128 SIMDMergeLow(__m128 a, __m128 b) { return _mm_unpacklo_ps(a, b); }
    static inline __m128 SIMDMergeHigh(__m128 a, __m128 b) { return _mm_unpackhi_ps(a, b); }
    static inline __m128 SIMDMoveLowHigh(__m128 a, __m128 b) { return _mm_movelh_ps(a, b); }
    static inline __m128 SIMDMoveHighLow(__m128 a, __m128 b) { return _mm_movehl_ps(a, b); }
    static inline __m128 SIMDCompareEQ(__m128 a, __m128 b) { return _mm_cmpeq_ps(a, b); }
    static inline __m128 SIMDCompareLE(__m128 a, __m128 b) { return _mm_cmple_ps(a, b); }
    static inline __m128 SIMDCompareLT(__m128 a, __m128 b) { return _mm_cmplt_ps(a, b); }
    static inline __m128i SIMDBitwiseAnd32(__m128i a, __m128i b) { return _mm_and_si128(a, b); }
    static inline __m128i SIMDBitwiseOr32(__m128i a, __m128i b) { return _mm_or_si128(a, b); }
    static inline __m128i SIMDBitwiseAndNot32(__m128i a, __m128i b) { return _mm_andnot_si128(a, b); }
    static inline __m128i SIMDCompareGT32(__m128i a, __m128i b) { return _mm_cmpgt_epi32(a, b); }
    static inline __m128 SIMDReciprocal(__m128 a) { return _mm_rcp_ps(a); }
    static inline int SIMDMoveMask(__m128 a) { return _mm_movemask_ps(a); }
    static inline __m128i SIMDFloatToInt32(__m128 a) { return _mm_cvttps_epi32(a); }
    static inline __m128 SIMDIntToFloatBits(__m128i a) { return _mm_castsi128_ps(a); }
    static inline __m128i SIMDFloatBitsToInt(__m128 a) { return _mm_castps_si128(a); }
    static inline __m128 SIMDOne() { return _mm_set1_ps(1.0f); }
    static inline __m128 SIMDMinusOne() { return _mm_set1_ps(-1.0f); }
    static inline __m128 SIMDZero() { return _mm_setzero_ps(); }
    static inline __m128 SIMDLoadConst(float v) { return _mm_set1_ps(v); }
    static inline __m128 SIMDReplicateX(__m128 a) { return _mm_shuffle_ps(a, a, 0x00); }
    static inline __m128 SIMDReplicateY(__m128 a) { return _mm_shuffle_ps(a, a, 0x55); }
    static inline __m128 SIMDReplicateZ(__m128 a) { return _mm_shuffle_ps(a, a, 0xaa); }
    static inline __m128 SIMDReplicateW(__m128 a) { return _mm_shuffle_ps(a, a, 0xff); }
    inline __m128 SIMDNegate(const __m128& a) { return SIMDBitwiseXor(SIMDIntToFloatBits(_mm_set1_epi32(0x80000000)), a); }
    // Raises the low corner of a rectangle to the bounds and lowers the high corner to them.
    inline __m128i clampRect(const __m128i& rect, const __m128i& bounds)
    {
        __m128i mn = SIMDBitwiseOr32(SIMDBitwiseAndNot32(SIMDCompareGT32(rect, bounds), rect), SIMDBitwiseAnd32(SIMDCompareGT32(rect, bounds), bounds));
        __m128i mx = SIMDBitwiseOr32(SIMDBitwiseAndNot32(SIMDCompareGT32(rect, bounds), bounds), SIMDBitwiseAnd32(SIMDCompareGT32(rect, bounds), rect));
        // Q14: the mask of the low corner is the same value both times, given once in each argument order
        return SIMDFloatBitsToInt(SIMDBitwiseOr(SIMDBitwiseAndNot(SIMDIntToFloatBits(_mm_setr_epi32(-1, -1, 0, 0)), SIMDIntToFloatBits(mn)), SIMDBitwiseAnd(SIMDIntToFloatBits(_mm_set_epi32(0, 0, -1, -1)), SIMDIntToFloatBits(mx))));
    }
    struct ClipMasks { __m128 left; __m128 right; __m128 bottom; __m128 top; };
    inline void getClipMasks(const __m128& x, const __m128& y, const __m128& w, ClipMasks& masks)
    {
        __m128 nw = SIMDNegate(w);
        masks.left = SIMDCompareLT(nw, x);
        masks.right = SIMDCompareLT(x, w);
        masks.bottom = SIMDCompareLT(nw, y);
        masks.top = SIMDCompareLT(y, w);
    }
    inline __m128 combineMax(const __m128& x, const __m128& y)
    {
        __m128 lo = SIMDMergeLow(x, y);
        __m128 hi = SIMDMergeHigh(x, y);
        __m128 m = SIMDMax(lo, hi);
        return SIMDMax(m, SIMDMoveHighLow(m, m));
    }
    inline __m128 combineMin(const __m128& x, const __m128& y)
    {
        __m128 lo = SIMDMergeLow(x, y);
        __m128 hi = SIMDMergeHigh(x, y);
        __m128 m = SIMDMin(lo, hi);
        return SIMDMin(m, SIMDMoveHighLow(m, m));
    }
    inline __m128 getMinMaxXY(const __m128& x0, const __m128& x1, const __m128& y0, const __m128& y1)
    {
        __m128 minXY = combineMin(SIMDMin(x0, x1), SIMDMin(y0, y1));
        __m128 maxXY = combineMax(SIMDMax(x0, x1), SIMDMax(y0, y1));
        return SIMDMoveLowHigh(minXY, maxXY);
    }
    inline void SIMDTranspose(__m128& x, __m128& y, __m128& z, __m128& w, const __m128& a, const __m128& b, const __m128& c, const __m128& d)
    {
        __m128 t0 = SIMDMergeLow(a, c);
        __m128 t1 = SIMDMergeLow(b, d);
        __m128 t2 = SIMDMergeHigh(a, c);
        __m128 t3 = SIMDMergeHigh(b, d);
        x = SIMDMergeLow(t0, t1);
        y = SIMDMergeHigh(t0, t1);
        z = SIMDMergeLow(t2, t3);
        w = SIMDMergeHigh(t2, t3);
    }

    class Vector3
    {
    public:
        Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
        Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

        const float& operator[](int axis) const { return (&x)[axis]; }

        float x;
        float y;
        float z;
    };

    static inline __m128 SIMDLoadAligned(const float* source) { return _mm_load_ps(source); }
    static inline __m128i SIMDLoadAligned32(const int* source) { return _mm_load_si128((const __m128i*)source); }

    class __declspec(align(16)) Vector4
    {
    public:
        Vector4(const Vector3& v, float aw) : x(v.x), y(v.y), z(v.z), w(aw) {}

        const float& operator[](int axis) const { return (&x)[axis]; }
        Vector3 xyz() const { return Vector3(x, y, z); }
        __m128 load() const { return SIMDLoadAligned(&x); }

        float x;
        float y;
        float z;
        float w;
    };

    class Vector4i
    {
    public:
        Vector4i(int ai, int aj, int ak, int al) { i = ai; j = aj; k = ak; l = al; }

        int& operator[](int axis) { return (&i)[axis]; }
        const int& operator[](int axis) const { return (&i)[axis]; }
        __m128i load() const { return SIMDLoadAligned32(&i); }

        int i;
        int j;
        int k;
        int l;
    };

    // Grid coordinates of a tile to world space.
    static inline __m128 dequantize(const Vector4i& position, const __m128& scale, const __m128& origin)
    {
        return SIMDAdd(SIMDMultiply(_mm_cvtepi32_ps(position.load()), scale), origin);
    }

    // The blocks touched by a pixel rectangle.
    inline Vector4i getBlockRect(const Vector4i& rect) { return Vector4i(rect.i >> 3, rect.j >> 2, (rect.k + 7) >> 3, (rect.l + 3) >> 2); }

    // Whether a rectangle has any area.
    inline bool isNonEmpty(const Vector4i& rect) { return rect.i < rect.k && rect.j < rect.l; }

    struct AABB
    {
        Vector3 mn;
        Vector3 mx;
    };

    inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
    inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }

    struct VQuad
    {
        __m128 x;
        __m128 y;
        __m128 w;
        __m128 edge;
    };

    struct AxisNormals
    {
        __m128 x;
        __m128 y;
        __m128 z;
    };

    // The axis of a face and its side on that axis.
    static inline int getFaceAxis(int face) { return (face >> 1) & 3; }
    static inline int getFaceDirection(int face) { return face & 1; }
    static inline int getNextAxis(int axis) { return (1 << axis) & 3; }

    // Distance from b to a along the axis of a face, counted in the direction of the face.
    static inline int getSignedDistance(int a, int b, int face)
    {
        int sign = (face & 1) - 1;
        return ((a - b) ^ sign) - sign;
    }

    // The two halves of a packed pair of coordinates.
    static inline int getLowHalf(unsigned int pair) { return pair & 0xffff; }
    static inline int getHighHalf(unsigned int pair) { return pair >> 16; }

    // Keeps the face with the largest distance.
    static inline void keepLargest(int distance, int face, int& best, int& bestFace)
    {
        if (distance > best)
        {
            best = distance;
            bestFace = face;
        }
    }

    class Offset
    {
    public:
        Offset(unsigned int value = 0) : offset(value) {}
        operator unsigned int() const { return offset; }
        unsigned int offset;
    };

    // A bit field of a packed word.
    static inline unsigned int unpackBits(unsigned int word, int shift, int bits)
    {
        return (word >> shift) & ((1u << bits) - 1);
    }

    class Portal
    {
    public:
        int getTarget() const { return unpackBits(link, 0, 26); }
        bool isGate() const { return unpackBits(link, 27, 1) != 0; }
        bool isOutside() const { return unpackBits(link, 28, 1) != 0; }
        int getFace() const { return unpackBits(link, 29, 3); }
        int getPlane() const { return unpackBits(plane, 0, 16); }
        int getTargetCell() const { return unpackBits(plane, 16, 16); }
        unsigned int getVertexOffset() const { return unpackBits(second, 12, 20); }
        unsigned int getFirst() const { return first; }
        unsigned int getSecond() const { return second; }

        unsigned int link;
        unsigned int plane;
        unsigned int first;
        unsigned int second;
    };

    struct PortalRange
    {
        PortalRange() : first(0), count(0) {}

        unsigned int first;
        int count;
    };

    struct CellRecord
    {
        PortalRange portals;
        PortalRange objects;
        unsigned int unk10;
        unsigned int unk14;
        unsigned int bounds0;
        unsigned int bounds1;
        unsigned int bounds2;
    };

    class DataArray
    {
    public:
        DataArray() : base(0), offset(0), elementSize(0), count(0) {}
        DataArray(const void* b, const Offset& o, int e, int c = -1) : base(b), offset(o), elementSize(e), count(c) {}

        template <class T> const T& get(int index) const { return ((const T*)((const unsigned char*)base + offset))[index]; }

        int getCount() const { return count; }
        const Portal* getPtr() const
        {
            if (offset == 0)
                return 0;
            return (const Portal*)((const unsigned char*)base + offset);
        }

        const void* base;
        Offset offset;
        int elementSize;
        int count;
    };

    // Reads a packed value from the tome data.
    template <class T> inline T loadUnaligned(const void* source)
    {
        T value;
        memcpy(&value, source, sizeof(T));
        return value;
    }

    class ImpTome
    {
    public:
        const Vector3* getVertices() const { return (const Vector3*)((const unsigned char*)this + vertices); }
        AABB getPortalBounds(const Portal& portal) const { return loadUnaligned<AABB>(&getVertices()[portal.getVertexOffset()]); }

        uint32_t unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
        uint32_t unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
        uint32_t unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c;
        uint32_t unk60, unk64, unk68, unk6c;
        Offset vertices;
    };

    struct ImpTile
    {
        uint32_t unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
        uint32_t unk20, unk24, unk28, unk2c, unk30, unk34;
        Offset cells;
        Offset portals;

        DataArray getPortals(const PortalRange& range) const { return DataArray(this, range.first * sizeof(Portal) + portals, sizeof(Portal), range.count); }
    };

    struct ExternalTile
    {
        uint32_t unk00, unk04, unk08;
        // The tile index table.
        DataArray getTileMap(const void* base) const { return DataArray(base, tileMap, sizeof(int)); }

        Offset tileMap;
    };

    struct ExternalCells
    {
        uint32_t unk00;
        uint32_t faceMask;
        Offset cells;
        Offset portals;

        DataArray getPortals(const void* base, unsigned int first, int count) const { return DataArray(base, first * sizeof(Portal) + portals, sizeof(Portal), count); }
    };

    class MappedTile
    {
    public:
        const ImpTome* getTome() const { return tome; }
        const ImpTile* getTile() const { return tile; }
        bool hasExternalCells() const { return ext && ext->cells; }

        // The portals of the external cell data; none when the tile has no such data.
        DataArray getExternalPortals(const PortalRange& range) const
        {
            if (!ext)
                return DataArray();
            return ext->getPortals(base, range.first, range.count);
        }

        unsigned int getFaceMask() const { return ext ? ext->faceMask : 0x3f; }

        // The index among all loaded tiles of a tile named in this tile's own data.
        int mapTile(int target) const
        {
            if (!external)
                return target;
            return external->getTileMap(base).get<int>(target);
        }

        int index;
        int unk04;
        const ExternalTile* external;
        const ImpTome* tome;
        const void* base;
        int unk20;
        int unk24;
        uint64_t unk28;
        const ImpTile* tile;
        const ExternalCells* ext;
    };

    // Reads the portals of one array in order.
    class PortalReader
    {
    public:
        int getCount() const { return m_count; }

        void setPortals(const DataArray& portals)
        {
            const Portal* portal = portals.getPtr();
            m_count = portal ? portals.getCount() : 0;
            m_portal = portal;
            _mm_prefetch((const char*)portal, _MM_HINT_T0);
        }

        const Portal& next()
        {
            m_count--;
            const Portal* portal = m_portal++;
            _mm_prefetch((const char*)m_portal, _MM_HINT_T0);
            return *portal;
        }

    private:
        const ImpTile* m_tile;
        const Portal* m_portal;
        int m_count;
    };

    // Walks the portals of a cell: first those of the tile, then those of the external cell data.
    class CellPortalIterator
    {
    public:
        // Without external only the portals of the tile are walked.
        void init(const MappedTile& tile, const PortalRange& portals, const PortalRange* external)
        {
            m_external.count = 0;
            m_isExternal = 0;
            if (external && tile.hasExternalCells())
                m_external = tile.getExternalPortals(*external);
            m_portals.setPortals(tile.getTile()->getPortals(portals));
        }

        int getRemaining() const { return m_external.count + m_portals.getCount(); }
        bool isExternal() const { return m_isExternal != 0; }

        const Portal& next()
        {
            if (!m_portals.getCount())
            {
                m_isExternal = 1;
                m_portals.setPortals(m_external);
                m_external = DataArray();
            }
            return m_portals.next();
        }

    private:
        PortalReader m_portals;
        DataArray m_external;
        uint8_t m_isExternal;
    };

    class DebugState
    {
    public:
        uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
        void* debugRenderer;
    };

    class QueryContext
    {
    public:
        bool isGateOpen(const MappedTile& tile, const Portal& portal);

        void setError(int error) { m_error = error; }
        bool debugEnabled(unsigned int flag) const { return m_state->debugRenderer && (m_debugFlags & flag); }
        int getStat(int stat) const { return max2(m_stats[stat], 0); }
        void setStat(int stat, int value) { m_stats[stat] = value; }

        DebugState* m_state;
        uint64_t unk08, unk10, unk18, unk20, unk28;
        int unk30;
        int m_error;
        unsigned int m_debugFlags;
        unsigned int unk3c;
        uint64_t unk40, unk48, unk50, unk58, unk60;
        int* m_stats;
    };

    class DepthResult
    {
    public:
        uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
        uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
        uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
        uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
        uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
        uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
        uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
        uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
        uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
        uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
        uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
        uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
        uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
        uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
        uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
        uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
        uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
        uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
        uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
        uint64_t unk580, unk588, unk590;
        uint32_t unk598;
        float m_depth;

        void setDepth(float depth) { m_depth = depth; }
    };

    class QueryOutput
    {
    public:
        uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
        DepthResult* depth;
        void* depthMerge;

        DepthResult* getDepth() const { return depth; }
        void* getDepthMerge() const { return depthMerge; }
    };

    class Transformer
    {
    public:
        uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
        __m128 m_worldToClip[4];
        uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
        uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
        uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
        uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
        uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
        uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
        uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
        uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
        uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
        uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
        uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
        uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
        uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
        uint64_t unk480, unk488, unk490, unk498;
        Vector3 m_cameraPos;
        uint32_t unk4ac, unk4b0;
        bool m_flip;
        uint8_t unk4b5, unk4b6, unk4b7;
        uint64_t unk4b8;
        uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
        uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
        uint64_t unk540, unk548, unk550, unk558;
        uint8_t unk560;
        bool m_ortho;

        bool isOrtho() const { return m_ortho; }

        const Vector3& getCameraPos() const { return m_cameraPos; }

        const __m128* getMatrix() const { return m_worldToClip; }
        bool isFlipped() const { return m_flip; }

        // src: symbol map, 0x142916e70. Projects a portal box: the corners of one side go to the quad together with the edge
        // to the opposite side, and the pixel rectangle around all eight corners is clamped to the bounds.
        // Q14: forced inline; the game has it inside this caller and also as a function of its own
        // Q14: exact where it is inlined into traverse; compiled on its own it is not byte equal to the game's separate copy.
        __forceinline void transformPortal(Vector4i& rect, VQuad& quad, const __m128& mn, const __m128& mx, int face, bool clip, const Vector4i& bounds) const
        {
            const __m128* rows = getMatrix();
            __m128 a = mn;
            __m128 base = SIMDAdd(SIMDMultiply(SIMDReplicateX(a), rows[0]), SIMDAdd(SIMDMultiply(SIMDReplicateY(a), rows[1]), SIMDAdd(SIMDMultiply(SIMDReplicateZ(a), rows[2]), rows[3])));
            __m128 d = SIMDSub(mx, a);
            __m128 dx = SIMDMultiply(SIMDReplicateX(d), rows[0]);
            __m128 dy = SIMDMultiply(SIMDReplicateY(d), rows[1]);
            __m128 dz = SIMDMultiply(SIMDReplicateZ(d), rows[2]);
            __m128 edge;
            __m128 left;
            __m128 right;
            switch ((face >> 1) & 3)
            {
            case 0:
                edge = dx;
                left = dy;
                right = dz;
                break;
            case 1:
                edge = dy;
                left = dz;
                right = dx;
                break;
            default:
                edge = dz;
                left = dx;
                right = dy;
                break;
            }
            if ((face & 1) != isFlipped())
            {
                __m128 t = right;
                right = left;
                left = t;
            }
            __m128 c1 = SIMDAdd(left, base);
            __m128 c3 = SIMDAdd(c1, right);
            __m128 c2 = SIMDAdd(base, right);
            __m128 x0;
            __m128 y0;
            __m128 z0;
            __m128 w0;
            SIMDTranspose(x0, y0, z0, w0, base, c1, c3, c2);
            quad.edge = edge;
            quad.x = x0;
            quad.y = y0;
            quad.w = w0;
            __m128 x1 = SIMDAdd(SIMDReplicateX(edge), x0);
            __m128 y1 = SIMDAdd(SIMDReplicateY(edge), y0);
            __m128 z1 = SIMDAdd(SIMDReplicateZ(edge), z0);
            __m128 w1 = SIMDAdd(SIMDReplicateW(edge), w0);
            __m128 visible = SIMDBitwiseAnd(SIMDBitwiseOr(SIMDCompareLE(z0, w0), SIMDCompareLE(z1, w1)), SIMDCompareLE(SIMDZero(), SIMDMax(w0, w1)));
            __m128 zero0 = SIMDCompareEQ(SIMDZero(), w0);
            __m128 rcp0 = SIMDReciprocal(SIMDBitwiseOr(SIMDBitwiseAndNot(zero0, w0), SIMDBitwiseAnd(zero0, SIMDOne())));
            __m128 zero1 = SIMDCompareEQ(SIMDZero(), w1);
            __m128 rcp1 = SIMDReciprocal(SIMDBitwiseOr(SIMDBitwiseAndNot(zero1, w1), SIMDBitwiseAnd(zero1, SIMDOne())));
            __m128 px0 = SIMDMultiply(x0, rcp0);
            __m128 py0 = SIMDMultiply(y0, rcp0);
            __m128 px1 = SIMDMultiply(x1, rcp1);
            __m128 py1 = SIMDMultiply(y1, rcp1);
            if (SIMDMoveMask(visible) == 0)
            {
                rect = Vector4i(0, 0, 0, 0);
                return;
            }
            __m128 screen;
            if (clip && SIMDMoveMask(SIMDCompareLT(SIMDMin(w0, w1), SIMDZero())))
            {
                ClipMasks masks0;
                ClipMasks masks1;
                getClipMasks(x0, y0, w0, masks0);
                getClipMasks(x1, y1, w1, masks1);
                __m128 inX0 = SIMDBitwiseAnd(masks0.left, masks0.right);
                __m128 inY0 = SIMDBitwiseAnd(masks0.bottom, masks0.top);
                __m128 inX1 = SIMDBitwiseAnd(masks1.left, masks1.right);
                __m128 inY1 = SIMDBitwiseAnd(masks1.bottom, masks1.top);
                __m128 maxXY = combineMax(SIMDMax(SIMDBitwiseOr(SIMDBitwiseAndNot(masks0.right, SIMDOne()), SIMDBitwiseAnd(masks0.right, SIMDBitwiseOr(SIMDBitwiseAndNot(inX0, SIMDMinusOne()), SIMDBitwiseAnd(inX0, px0)))), SIMDBitwiseOr(SIMDBitwiseAndNot(masks1.right, SIMDOne()), SIMDBitwiseAnd(masks1.right, SIMDBitwiseOr(SIMDBitwiseAndNot(inX1, SIMDMinusOne()), SIMDBitwiseAnd(inX1, px1))))), SIMDMax(SIMDBitwiseOr(SIMDBitwiseAndNot(masks0.top, SIMDOne()), SIMDBitwiseAnd(masks0.top, SIMDBitwiseOr(SIMDBitwiseAndNot(inY0, SIMDMinusOne()), SIMDBitwiseAnd(inY0, py0)))), SIMDBitwiseOr(SIMDBitwiseAndNot(masks1.top, SIMDOne()), SIMDBitwiseAnd(masks1.top, SIMDBitwiseOr(SIMDBitwiseAndNot(inY1, SIMDMinusOne()), SIMDBitwiseAnd(inY1, py1))))));
                __m128 minXY = combineMin(SIMDMin(SIMDBitwiseOr(SIMDBitwiseAndNot(masks0.left, SIMDMinusOne()), SIMDBitwiseAnd(masks0.left, SIMDBitwiseOr(SIMDBitwiseAndNot(inX0, SIMDOne()), SIMDBitwiseAnd(inX0, px0)))), SIMDBitwiseOr(SIMDBitwiseAndNot(masks1.left, SIMDMinusOne()), SIMDBitwiseAnd(masks1.left, SIMDBitwiseOr(SIMDBitwiseAndNot(inX1, SIMDOne()), SIMDBitwiseAnd(inX1, px1))))), SIMDMin(SIMDBitwiseOr(SIMDBitwiseAndNot(masks0.bottom, SIMDMinusOne()), SIMDBitwiseAnd(masks0.bottom, SIMDBitwiseOr(SIMDBitwiseAndNot(inY0, SIMDOne()), SIMDBitwiseAnd(inY0, py0)))), SIMDBitwiseOr(SIMDBitwiseAndNot(masks1.bottom, SIMDMinusOne()), SIMDBitwiseAnd(masks1.bottom, SIMDBitwiseOr(SIMDBitwiseAndNot(inY1, SIMDOne()), SIMDBitwiseAnd(inY1, py1))))));
                screen = SIMDMoveLowHigh(minXY, maxXY);
            }
            else
                screen = getMinMaxXY(px0, px1, py0, py1);
            _mm_store_si128((__m128i*)&rect, clampRect(SIMDFloatToInt32(SIMDAdd(SIMDMultiply(SIMDLoadConst(32.0f), screen), _mm_setr_ps(32.0f, 32.0f, 32.999996185302734f, 32.999996185302734f))), _mm_load_si128((const __m128i*)&bounds)));
        }
    };

    class BlockRect
    {
    public:
        BlockRect() : minX(0), minY(0), maxX(0), maxY(0) {}

        // The rectangle in pixels.
        Vector4i getBounds() const { return Vector4i(minX << 3, minY << 2, maxX << 3, maxY << 2); }

        Vector4i getRect() const { return Vector4i(minX, minY, maxX, maxY); }

        uint8_t minX;
        uint8_t minY;
        uint8_t maxX;
        uint8_t maxY;
    };

    class BlockRasterBuffer
    {
    public:
        Vector4i getBounds() const { return rect.getBounds(); }
        bool isNull() const { return buffer == 0; }

        // Clears the rectangle and the block pointer.
        void reset()
        {
            rect = BlockRect();
            buffer = 0;
        }

        BlockRect rect;
        void* buffer;
    };

    class DepthBuffer
    {
    public:
        uint64_t unk00;
        uint8_t* data;
        float getMaxValue() const { return maxValue; }
        // Raises the largest value of the buffer.
        void raiseMaxValue(float value) { maxValue = max2(maxValue, value); }
        float maxValue;
        uint32_t unk14;
        uint64_t unk18, unk20, unk28, unk30, unk38, unk40;
    };

    // One row of a pair of depth tiles.
    // Q14: helpers of our own; the row is read through a reference
    static inline const __m128& SIMDLoadRow(const __m128* row) { return *row; }
    static inline void SIMDStoreRow(__m128 a, __m128* row) { *row = a; }

    // One 128-byte pair of depth tiles: eight rows of four lanes.
    class DepthTile
    {
    public:
        DepthTile(__m128* data) : rows(data) {}

        __m128* rows;
    };

    // Keeps the smaller depths of two tile pairs in the first one.
    static inline void combineMin(const DepthTile& tile, const DepthTile& other)
    {
        __m128* a = tile.rows;
        const __m128* b = other.rows;
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[0]), SIMDLoadRow(&b[0])), &a[0]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[1]), SIMDLoadRow(&b[1])), &a[1]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[2]), SIMDLoadRow(&b[2])), &a[2]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[3]), SIMDLoadRow(&b[3])), &a[3]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[4]), SIMDLoadRow(&b[4])), &a[4]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[5]), SIMDLoadRow(&b[5])), &a[5]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[6]), SIMDLoadRow(&b[6])), &a[6]);
        SIMDStoreRow(SIMDMin(SIMDLoadRow(&a[7]), SIMDLoadRow(&b[7])), &a[7]);
    }

    // Walks the tile rows of a depth buffer.
    class DepthRowIterator
    {
    public:
        DepthRowIterator() {}
        DepthRowIterator(DepthBuffer& buffer, int y, int height) : m_buffer(&buffer), m_unk08(0)
        {
            m_row = m_buffer->data + y * 0x400;
            m_end = m_row + height * 0x400;
        }

        // Q14: written out, but it copies member by member as the implicit one would
        DepthRowIterator& operator=(const DepthRowIterator& other)
        {
            m_buffer = other.m_buffer;
            m_unk08 = other.m_unk08;
            m_row = other.m_row;
            m_end = other.m_end;
            return *this;
        }

        uint8_t* getRow() const { return m_row; }
        bool isEnd() const { return m_row >= m_end; }
        void next() { m_row += 0x400; }

    private:
        DepthBuffer* m_buffer;
        int m_unk08;
        uint8_t* m_row;
        uint8_t* m_end;
    };

    // Walks the tile pairs of a depth buffer inside a rectangle, row by row.
    class DepthTileIterator
    {
    public:
        DepthTileIterator(DepthBuffer& buffer, const Vector4i& rect)
        {
            m_rows = DepthRowIterator(buffer, rect.j, rect.l - rect.j);
            m_column = rect.i * 0x40;
            m_width = (rect.k - rect.i) / 2 - 1;
            m_remaining = m_width;
            m_tile = m_rows.getRow() + m_column;
        }

        bool done() const { return m_remaining == 0 && m_rows.isEnd(); }
        DepthTile getTile() const { return DepthTile((__m128*)m_tile); }

        void next()
        {
            if (m_remaining == 0)
            {
                m_rows.next();
                if (!m_rows.isEnd())
                {
                    m_tile = m_rows.getRow() + m_column;
                    m_remaining = m_width;
                }
            }
            else
            {
                m_tile += 0x80;
                m_remaining--;
            }
        }

    private:
        DepthRowIterator m_rows;
        int m_column;
        int m_width;
        uint8_t* m_tile;
        int m_remaining;
    };

    class BufferAllocator
    {
    public:
        // Grows a buffer to take in a block rectangle, from the upper end of the pool or the lower one; false when no blocks are left.
        bool expandBuffer(BlockRasterBuffer& buffer, const Vector4i& rect, bool top);
        void releaseBuffer(BlockRasterBuffer& buffer);

        // Gives back the upper end of the pool, where the buffers of the current tile are placed.
        void resetTop() { m_freeEnd = 0x400; }

        uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
        uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
        uint32_t unk80;
        int m_freeBegin;
        int m_freeEnd;
    };

    class RasterOps
    {
    public:
        static bool rasterizePortal(BlockRasterBuffer& dst, const Vector4i& rect, const VQuad& quad, const AxisNormals& normals, const BlockRasterBuffer& src);
        static bool blitOr(BlockRasterBuffer& dst, const BlockRasterBuffer& src);
        static void updateDepthBuffer(const BlockRasterBuffer& buffer, DepthBuffer& depth, float scale);
    };

    struct Tile
    {
        Tile() : leaf(-1) {}

        // The node of the tile in the tile tree, and the tile itself.
        int index;
        int leaf;
    };

    template <class T, class I> class DoublyLinkedList
    {
    public:
        DoublyLinkedList(T* nodes) : m_nodes(nodes), m_head(nodes) {}

        void insertTail(I node)
        {
            T& head = m_nodes[0];
            T& entry = m_nodes[node];
            entry.prev = head.prev;
            entry.next = 0;
            m_nodes[head.prev].next = node;
            head.prev = node;
        }

        T* m_nodes;
        T* m_head;
    };

    // Singly linked index list over an element array, with its head index stored elsewhere.
    template <class T, class I> class LinkedList
    {
    public:
        LinkedList(T* nodes, I& head) : m_nodes(nodes), m_head(&head) {}

        bool isEmpty() const { return *m_head == 0; }
        I first() const { return *m_head; }
        I next(I node) const { return m_nodes[node].next; }
        T& get(I node) const { return m_nodes[node]; }

        I pop()
        {
            I node = *m_head;
            if (node)
                *m_head = m_nodes[node].next;
            return node;
        }

        void push(I node)
        {
            m_nodes[node].next = *m_head;
            *m_head = node;
        }

        void remove(I node)
        {
            I* link = m_head;
            while (*link != node)
                link = &m_nodes[*link].next;
            *link = m_nodes[node].next;
        }

        T* m_nodes;
        I* m_head;
    };

    // Tests one bit of a bit array.
    static inline bool testBit(const uint32_t* bits, int index) { return (bits[index >> 5] & (1u << (index & 31))) != 0; }

    class TileTraverseTree
    {
    public:
        // The node of the next tile to enter, or zero, and the tile in leaf.
        int next(int& leaf);
        // The node of a tile; the path to it is kept.
        int getTraversableTile(int tile);

        // Marks the nodes on the path to the tile looked up last: cells are queued below them.
        void markPath()
        {
            for (ptrdiff_t i = m_pathLength; i != 0;)
            {
                i--;
                m_cellLists[(uint16_t)m_path[i]] |= 0x4000;
            }
        }

        uint16_t& getCellList(int node) { return m_cellLists[node]; }

        bool isTraversable(int tile) const { return testBit(m_traversable, tile); }

        uint64_t unk000, unk008, unk010;
        const uint32_t* m_traversable;
        uint64_t unk020, unk028, unk030, unk038, unk040, unk048;
        uint16_t* m_cellLists;
        uint64_t unk058, unk060, unk068, unk070, unk078;
        uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
        uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
        uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
        uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
        uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
        uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
        uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
        uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
        uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
        uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
        uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
        uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
        uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
        uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
        uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
        uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
        uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
        uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
        uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
        uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
        uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
        uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
        uint64_t unk6c0, unk6c8, unk6d0;
        int m_path[40];
        int m_pathLength;
        int m_pathTile;
    };

    class ArrayMapper
    {
    public:
        template <class T> void get(T& value, int index) const { value = *(const T*)((const unsigned char*)data + (intptr_t)elementSize * index); }

        int getCount() const { return size; }

        void* workStorage;
        const void* data;
        uint64_t unk10, unk18, unk20;
        int elementSize;
        uint32_t unk2c, unk30;
        int size;
    };

    // The frustum planes that cross the current tile, by increasing index.
    struct ActivePlaneSet
    {
        // Whether plane 0 is one of them; the projection of a portal is clipped only then.
        bool hasFirstPlane() const { return count > 0 && planes[0] == 0; }

        int count;
        int planes[22];
    };

    class PortalCuller
    {
    public:
        // The state of a slot of the current tile: no cell, a processed cell, a cell in the traversal list.
        enum SlotState { SLOT_EMPTY = 0, SLOT_READY = 1, SLOT_QUEUED = 2 };

        class CellData
        {
        public:
            uint16_t next;
            uint16_t prev;
            uint16_t slot;
            uint16_t unk06;
            BlockRasterBuffer buffer;

            int getSlot() const { return slot; }
            void setSlot(uint16_t value) { slot = value; }
            BlockRasterBuffer& getBuffer() { return buffer; }
            const BlockRasterBuffer& getBuffer() const { return buffer; }
        };

        typedef LinkedList<CellData, uint16_t> CellList;
        typedef DoublyLinkedList<CellData, uint16_t> CellTraversalList;

        uint16_t reclaimReadyCell();

    private:
        void traverse();
        void enterTile(const Tile& tile);
        uint16_t nextCellToProcess(DoublyLinkedList<CellData, uint16_t>& list);
        void visualizePortal(const Portal& portal, bool leavesTile, bool external) const;
        void finalizeCell(uint16_t cell);

        // Whether a portal faces away from the camera, or from the view direction of an orthographic view.
        bool isBackFacing(const Portal& portal) const
        {
            int face = portal.getFace();
            unsigned int axis = getFaceAxis(face);
            if (!m_transformer->isOrtho())
            {
                return getSignedDistance(m_gridCamera[axis], portal.getPlane(), face) > m_gridExpand[axis];
            }
            return getFaceDirection(face) != m_dirSign[axis];
        }

        bool isOpen(const Portal& portal) const
        {
            if (!portal.isGate())
                return !isBackFacing(portal);
            return m_query->isGateOpen(m_tile, portal);
        }

        CellData& getCell(uint16_t cell) const { return m_cells[cell]; }
        QueryOutput& getOutput() const { return *m_output; }
        uint16_t getRootCell() const { return m_rootCell; }
        DepthBuffer& getDepthBuffer() { return m_depthBuffer; }
        DepthBuffer& getDepthMergeBuffer() { return m_depthMerge; }
        const BlockRect& getDepthRect() const { return m_depthRect; }
        CellTraversalList getTraversalList() { return CellTraversalList(m_cells); }
        CellList getFreeCells() { return CellList(m_cells, m_freeCells); }
        CellList getReadyCells() { return CellList(m_cells, m_readyCells); }
        CellList getQueuedCells(const Tile& tile) { return CellList(m_cells, m_traverse.getCellList(tile.index)); }

        int getSlotState(int slot) const { return m_slotCells[slot] >> 14; }
        int getSlotCell(int slot) const { return m_slotCells[slot] & 0x3fff; }
        void setCellState(uint16_t cell, uint16_t state) { m_slotCells[getCell(cell).getSlot()] = (uint16_t)((state << 14) | cell); }

        // A free cell for a slot, reclaiming a ready one when the free list is empty; zero when there is none.
        uint16_t getFreeCell(int slot)
        {
            uint16_t cell = getFreeCells().pop();
            if (!cell)
            {
                cell = reclaimReadyCell();
                if (!cell)
                    return 0;
            }
            getCell(cell).setSlot((uint16_t)slot);
            return cell;
        }

        // The cell of a slot in the current tile.
        uint16_t getActiveCell(int slot, int& state)
        {
            state = getSlotState(slot);
            if (state)
                return getSlotCell(slot);
            return getFreeCell(slot);
        }

        // The cell of a slot queued in another tile.
        uint16_t getQueuedCell(Tile& tile, int leaf, int slot, int& state)
        {
            const int index = m_traverse.getTraversableTile(leaf);
            CellList queued(m_cells, m_traverse.getCellList(index));
            uint16_t cell = queued.first();
            while (cell && queued.get(cell).slot != slot)
                cell = queued.next(cell);
            if (cell)
                state = SLOT_QUEUED;
            else
            {
                state = SLOT_EMPTY;
                cell = getFreeCell(slot);
            }
            tile.index = index;
            tile.leaf = leaf;
            return cell;
        }

        BufferAllocator& getAllocator() const { return *m_allocator; }

        // src: symbol map, 0x142914b90
        void freeCellBuffer(uint16_t cell)
        {
            CellData& data = getCell(cell);
            getAllocator().releaseBuffer(data.getBuffer());
            data.getBuffer().reset();
        }

        QueryContext* m_query;
        Transformer* m_transformer;
        QueryOutput* m_output;
        uint64_t unk018, unk020, unk028, unk030, unk038;
        uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
        uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        BufferAllocator* m_allocator;
        float unk148;
        // For each axis, whether the view direction points to its positive side.
        int m_dirSign[3];
        uint64_t unk158, unk160, unk168, unk170, unk178;
        BlockRect m_depthRect;
        uint32_t unk184;
        uint64_t unk188;
        DepthBuffer m_depthBuffer;
        DepthBuffer m_depthMerge;
        TileTraverseTree m_traverse;
        int unk9a0;
        uint32_t unk9a4;
        CellData* m_cells;
        uint16_t m_freeCells;
        uint16_t m_readyCells;
        uint32_t unk9b4;
        uint64_t unk9b8;
        Vector4 m_origin;
        Vector4 m_cellSize;
        Vector4 m_expand;
        AxisNormals m_axisNormals[6];
        // The camera and the portal expansion in the grid of the current tile.
        Vector4i m_gridCamera;
        Vector4i m_gridExpand;
        // The face of the main axis of an orthographic view direction.
        int m_viewFace;
        uint32_t unkb34;
        MappedTile m_tile;
        int m_tileIndex;
        uint32_t unkb7c;
        ActivePlaneSet m_activePlanes;
        ArrayMapper m_cellRecords;
        ArrayMapper m_externalRanges;
        uint64_t unkc50, unkc58, unkc60, unkc68, unkc70, unkc78;
        uint16_t m_slotCells[0x7ff];
        uint16_t m_rootCell;
        // The number of cells in the traversal list.
        int m_numQueued;
        uint32_t unk1c84, unk1c88, unk1c8c;
        // How many more ready cells may be reclaimed before their tile is done.
        int m_reclaimBudget;
    };

    void PortalCuller::traverse()
    {
        CellTraversalList list = getTraversalList();
        // Q14: a second object for the same list; cells are taken from the first and added through this one
        CellTraversalList queued = getTraversalList();
        CellList readyCells = getReadyCells();
        CellList freeCells = getFreeCells();
        // Q14: used for two of the calls; the others name the member
        TileTraverseTree& tree = m_traverse;
        Tile tile;

        while ((tile.index = tree.next(tile.leaf)) != 0)
        {
            enterTile(tile);

            for (;;)
            {
                if (m_reclaimBudget < 0)
                {
                    m_query->setError(2);
                    return;
                }

                uint16_t cell = nextCellToProcess(list);
                if (!cell)
                    break;

                const CellData& cellData = getCell(cell);
                CellPortalIterator it;
                PortalRange external;
                CellRecord record;
                m_cellRecords.get(record, cellData.getSlot());
                if (m_externalRanges.getCount())
                    m_externalRanges.get(external, cellData.getSlot());
                it.init(m_tile, record.portals, &external);
                __declspec(align(16)) Vector4i bounds = cellData.getBuffer().getBounds();

                while (it.getRemaining())
                {
                    const Portal& portal = it.next();
                    if (!isOpen(portal))
                        continue;

                    bool sameTile = !it.isExternal() && !portal.isOutside() && portal.getTarget() == m_tileIndex;
                    int target = -1;
                    if (!sameTile)
                    {
                        if (portal.isOutside())
                        {
                            if (!getOutput().getDepth())
                                continue;
                            if (!(m_tile.getFaceMask() & (1u << portal.getFace())))
                                continue;
                        }
                        else
                        {
                            target = portal.getTarget();
                            if (!it.isExternal())
                                target = m_tile.mapTile(target);
                            if (!m_traverse.isTraversable(target))
                                continue;
                        }
                    }

                    int face = portal.getFace();
                    __m128 mn;
                    __m128 mx;
                    int bestFace;
                    if (!portal.isGate())
                    {
                        int plane = portal.getPlane();
                        int axis = getFaceAxis(face);
                        __declspec(align(16)) Vector4i lo(0, 0, 0, 0);
                        __declspec(align(16)) Vector4i hi(0, 0, 0, 0);
                        hi[axis] = plane;
                        lo[axis] = plane;
                        int axis1 = getNextAxis(axis);
                        lo[axis1] = getHighHalf(portal.getFirst());
                        hi[axis1] = getLowHalf(portal.getFirst());
                        int axis2 = getNextAxis(axis1);
                        lo[axis2] = getHighHalf(portal.getSecond());
                        hi[axis2] = getLowHalf(portal.getSecond());
                        __m128 expand = m_expand.load();
                        __m128 cellSize = m_cellSize.load();
                        __m128 origin = m_origin.load();
                        mn = SIMDSub(dequantize(lo, cellSize, origin), expand);
                        mx = SIMDAdd(dequantize(hi, cellSize, origin), expand);

                        // When the camera is not clearly in front of the portal's own face, take the side of the box it is
                        // farthest in front of; -1 when it is in front of none.
                        bestFace = face;
                        if (!m_transformer->isOrtho())
                        {
                            // Q14: the axis is worked out a second time for this test
                            int faceAxis = getFaceAxis(face);
                            if (!(getSignedDistance(portal.getPlane(), m_gridCamera[faceAxis], face) > m_gridExpand[faceAxis]))
                            {
                                bestFace = -1;
                                int best = 0;
                                int a = getNextAxis(faceAxis);
                                int b = getNextAxis(a);
                                keepLargest(lo[a] - m_gridCamera[a] - m_gridExpand[a], (a << 1) | 1, best, bestFace);
                                keepLargest(m_gridCamera[a] - hi[a] - m_gridExpand[a], a << 1, best, bestFace);
                                keepLargest(lo[b] - m_gridCamera[b] - m_gridExpand[b], (b << 1) | 1, best, bestFace);
                                keepLargest(m_gridCamera[b] - hi[b] - m_gridExpand[b], b << 1, best, bestFace);
                            }
                        }
                    }
                    else
                    {
                        AABB box = m_tile.getTome()->getPortalBounds(portal);
                        Vector3 expand = m_expand.xyz();
                        Vector4 lo(box.mn - expand, 1.0f);
                        Vector4 hi(box.mx + expand, 1.0f);
                        mn = lo.load();
                        mx = hi.load();
                        if (m_transformer->isOrtho())
                            bestFace = m_viewFace;
                        else
                        {
                            const Vector3& camera = m_transformer->getCameraPos();
                            bestFace = -1;
                            float best = 0.0f;
                            for (int axis = 0; axis < 3; axis++)
                            {
                                float d = lo[axis] - camera[axis];
                                if (d > best)
                                {
                                    best = d;
                                    bestFace = (axis << 1) | 1;
                                }
                                else
                                {
                                    d = camera[axis] - hi[axis];
                                    if (d > best)
                                    {
                                        best = d;
                                        bestFace = axis << 1;
                                    }
                                }
                            }
                        }
                    }

                    VQuad quad;
                    __declspec(align(16)) Vector4i rect(0, 0, 0, 0);
                    if (bestFace != -1)
                    {
                        m_transformer->transformPortal(rect, quad, mn, mx, bestFace, m_activePlanes.hasFirstPlane(), bounds);
                        if (!isNonEmpty(rect))
                            continue;
                    }
                    else
                        rect = bounds; // the camera is at the portal: everything visible in the cell passes

                    Tile targetTile;
                    targetTile.index = 0;
                    int state;
                    uint16_t targetCell;
                    if (sameTile)
                        targetCell = getActiveCell(portal.getTargetCell(), state);
                    else if (portal.isOutside())
                    {
                        targetCell = getRootCell();
                        state = SLOT_QUEUED;
                    }
                    else
                        targetCell = getQueuedCell(targetTile, target, portal.getTargetCell(), state);
                    if (!targetCell)
                        continue;

                    if (getAllocator().expandBuffer(getCell(targetCell).getBuffer(), getBlockRect(rect), sameTile))
                    {
                        m_query->setStat(1, m_query->getStat(1) + 1);
                        if (!sameTile)
                            m_query->setStat(2, m_query->getStat(2) + 1);

                        bool drawn;
                        if (bestFace != -1)
                            drawn = RasterOps::rasterizePortal(getCell(targetCell).getBuffer(), rect, quad, m_axisNormals[bestFace], getCell(cell).getBuffer());
                        else
                            drawn = RasterOps::blitOr(getCell(targetCell).getBuffer(), getCell(cell).getBuffer());
                        if (!drawn)
                        {
                            if (state == SLOT_EMPTY)
                            {
                                freeCellBuffer(targetCell);
                                freeCells.push(targetCell);
                            }
                            continue;
                        }
                        if (m_query->debugEnabled(0x20))
                            visualizePortal(portal, !sameTile, it.isExternal());
                    }

                    if (state == SLOT_QUEUED)
                        continue;
                    if (state == SLOT_READY)
                    {
                        m_query->setStat(6, m_query->getStat(6) + 1);
                        readyCells.remove(targetCell);
                    }
                    if (sameTile)
                    {
                        setCellState(targetCell, SLOT_QUEUED);
                        m_numQueued++;
                        queued.insertTail(targetCell);
                    }
                    else
                    {
                        getQueuedCells(targetTile).push(targetCell);
                        tree.markPath();
                    }
                }

                readyCells.push(cell);
                setCellState(cell, SLOT_READY);
                m_query->setStat(3, m_query->getStat(3) + 1);
            }

            // Q14: the test asks a new list object; readyCells is the same list
            while (!getReadyCells().isEmpty())
            {
                uint16_t cell = readyCells.pop();
                finalizeCell(cell);
                freeCellBuffer(cell);
                freeCells.push(cell);
                setCellState(cell, SLOT_EMPTY);
            }

            getAllocator().resetTop();
        }

        if (getOutput().getDepth())
        {
            if (!getCell(getRootCell()).getBuffer().isNull())
                RasterOps::updateDepthBuffer(getCell(getRootCell()).getBuffer(), getDepthBuffer(), 1.0f);
            if (getOutput().getDepthMerge())
            {
                getDepthBuffer().raiseMaxValue(getDepthMergeBuffer().getMaxValue());
                Vector4i rect = getDepthRect().getRect();
                rect.i *= 2;
                rect.k *= 2;
                DepthTileIterator dst(getDepthBuffer(), rect);
                DepthTileIterator src(getDepthMergeBuffer(), rect);
                while (!dst.done())
                {
                    combineMin(dst.getTile(), src.getTile());
                    dst.next();
                    src.next();
                }
            }
            getOutput().getDepth()->setDepth(getDepthBuffer().getMaxValue());
        }

        freeCellBuffer(getRootCell());
        // Q14: a new list object here as well; freeCells is the same list
        getFreeCells().push(getRootCell());
    }
}
}   // namespace ns_Umbra_PortalCuller_traverse

// @f4 0x142918880
namespace ns_Umbra_PortalCuller_visualizePortal {
namespace Umbra // src: PDB 1.10.155
{

    class Vector3
    {
    public:
        Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

        Vector3& operator=(const Vector3& other)
        {
            x = other.x;
            y = other.y;
            z = other.z;
            return *this;
        }

        float x;
        float y;
        float z;
    };

    class Vector4
    {
    public:
        union
        {
            __m128 mValues;
            float components[4];
        };

        Vector4() {}
        Vector4(float ax, float ay, float az) { components[0] = ax; components[1] = ay; components[2] = az; }
    };

    class QueryContext
    {
    public:
        void addQueryDebugAABB(const Vector3& mn, const Vector3& mx, const Vector4& color, bool solid); // addQueryDebugAABB in PDB 1.10.155; no address binding for that name yet
    };

#pragma pack(push, 4)
    union PortalBounds
    {
        struct
        {
            uint64_t minimumXY;
            uint64_t minimumZMaximumX;
            uint64_t maximumYZ;
        } pairs;
        struct { float minX, minY, minZ, maxX, maxY, maxZ; } coordinates;
    };

#pragma pack(pop)

    inline Vector3 ToVector3(__m128 lanes)
    {
        struct Coordinates
        {
            union
            {
                struct { float x, y, z, w; };
                float values[4];
            };

            Coordinates() : x(0.0f), y(0.0f), z(0.0f) {}
        };

        Coordinates point;
        _mm_storeu_ps(point.values, lanes);
        return Vector3(point.x, point.y, point.z);
    }

    struct GridData
    {
        uint64_t reserved000;
        uint64_t reserved008;
        uint64_t reserved010;
        uint64_t reserved018;
        uint64_t reserved020;
        uint64_t reserved028;
        uint64_t reserved030;
        uint64_t reserved038;
        uint64_t reserved040;
        uint64_t reserved048;
        uint64_t reserved050;
        uint64_t reserved058;
        uint64_t reserved060;
        uint64_t reserved068;
        uint32_t portalBoundsOffset;
    };

    class Portal
    {
    public:
        uint32_t link;
        uint32_t depth;
        uint32_t firstSpan;
        uint32_t secondSpan;
    };

    inline PortalBounds ReadPortalBounds(const GridData* grid, int boundsIndex)
    {
        const Vector3* points = reinterpret_cast<const Vector3*>(reinterpret_cast<const uint8_t*>(grid) + grid->portalBoundsOffset);
        const PortalBounds* packed = reinterpret_cast<const PortalBounds*>(&points[boundsIndex]);
        PortalBounds bounds;
        bounds.pairs.minimumXY = packed->pairs.minimumXY;
        bounds.pairs.minimumZMaximumX = packed->pairs.minimumZMaximumX;
        bounds.pairs.maximumYZ = packed->pairs.maximumYZ;
        return bounds;
    }

    class PortalCuller
    {
    public:
        QueryContext* pQueryContext;
        uint64_t reserved008;
        uint64_t reserved010;
        uint64_t reserved018;
        uint64_t reserved020;
        uint64_t reserved028;
        uint64_t reserved030;
        uint64_t reserved038;
        uint64_t reserved040;
        uint64_t reserved048;
        uint64_t reserved050;
        uint64_t reserved058;
        uint64_t reserved060;
        uint64_t reserved068;
        uint64_t reserved070;
        uint64_t reserved078;
        uint64_t reserved080;
        uint64_t reserved088;
        uint64_t reserved090;
        uint64_t reserved098;
        uint64_t reserved0A0;
        uint64_t reserved0A8;
        uint64_t reserved0B0;
        uint64_t reserved0B8;
        uint64_t reserved0C0;
        uint64_t reserved0C8;
        uint64_t reserved0D0;
        uint64_t reserved0D8;
        uint64_t reserved0E0;
        uint64_t reserved0E8;
        uint64_t reserved0F0;
        uint64_t reserved0F8;
        uint64_t reserved100;
        uint64_t reserved108;
        uint64_t reserved110;
        uint64_t reserved118;
        uint64_t reserved120;
        uint64_t reserved128;
        uint64_t reserved130;
        uint64_t reserved138;
        uint64_t reserved140;
        uint64_t reserved148;
        uint64_t reserved150;
        uint64_t reserved158;
        uint64_t reserved160;
        uint64_t reserved168;
        uint64_t reserved170;
        uint64_t reserved178;
        uint64_t reserved180;
        uint64_t reserved188;
        uint64_t reserved190;
        uint64_t reserved198;
        uint64_t reserved1A0;
        uint64_t reserved1A8;
        uint64_t reserved1B0;
        uint64_t reserved1B8;
        uint64_t reserved1C0;
        uint64_t reserved1C8;
        uint64_t reserved1D0;
        uint64_t reserved1D8;
        uint64_t reserved1E0;
        uint64_t reserved1E8;
        uint64_t reserved1F0;
        uint64_t reserved1F8;
        uint64_t reserved200;
        uint64_t reserved208;
        uint64_t reserved210;
        uint64_t reserved218;
        uint64_t reserved220;
        uint64_t reserved228;
        uint64_t reserved230;
        uint64_t reserved238;
        uint64_t reserved240;
        uint64_t reserved248;
        uint64_t reserved250;
        uint64_t reserved258;
        uint64_t reserved260;
        uint64_t reserved268;
        uint64_t reserved270;
        uint64_t reserved278;
        uint64_t reserved280;
        uint64_t reserved288;
        uint64_t reserved290;
        uint64_t reserved298;
        uint64_t reserved2A0;
        uint64_t reserved2A8;
        uint64_t reserved2B0;
        uint64_t reserved2B8;
        uint64_t reserved2C0;
        uint64_t reserved2C8;
        uint64_t reserved2D0;
        uint64_t reserved2D8;
        uint64_t reserved2E0;
        uint64_t reserved2E8;
        uint64_t reserved2F0;
        uint64_t reserved2F8;
        uint64_t reserved300;
        uint64_t reserved308;
        uint64_t reserved310;
        uint64_t reserved318;
        uint64_t reserved320;
        uint64_t reserved328;
        uint64_t reserved330;
        uint64_t reserved338;
        uint64_t reserved340;
        uint64_t reserved348;
        uint64_t reserved350;
        uint64_t reserved358;
        uint64_t reserved360;
        uint64_t reserved368;
        uint64_t reserved370;
        uint64_t reserved378;
        uint64_t reserved380;
        uint64_t reserved388;
        uint64_t reserved390;
        uint64_t reserved398;
        uint64_t reserved3A0;
        uint64_t reserved3A8;
        uint64_t reserved3B0;
        uint64_t reserved3B8;
        uint64_t reserved3C0;
        uint64_t reserved3C8;
        uint64_t reserved3D0;
        uint64_t reserved3D8;
        uint64_t reserved3E0;
        uint64_t reserved3E8;
        uint64_t reserved3F0;
        uint64_t reserved3F8;
        uint64_t reserved400;
        uint64_t reserved408;
        uint64_t reserved410;
        uint64_t reserved418;
        uint64_t reserved420;
        uint64_t reserved428;
        uint64_t reserved430;
        uint64_t reserved438;
        uint64_t reserved440;
        uint64_t reserved448;
        uint64_t reserved450;
        uint64_t reserved458;
        uint64_t reserved460;
        uint64_t reserved468;
        uint64_t reserved470;
        uint64_t reserved478;
        uint64_t reserved480;
        uint64_t reserved488;
        uint64_t reserved490;
        uint64_t reserved498;
        uint64_t reserved4A0;
        uint64_t reserved4A8;
        uint64_t reserved4B0;
        uint64_t reserved4B8;
        uint64_t reserved4C0;
        uint64_t reserved4C8;
        uint64_t reserved4D0;
        uint64_t reserved4D8;
        uint64_t reserved4E0;
        uint64_t reserved4E8;
        uint64_t reserved4F0;
        uint64_t reserved4F8;
        uint64_t reserved500;
        uint64_t reserved508;
        uint64_t reserved510;
        uint64_t reserved518;
        uint64_t reserved520;
        uint64_t reserved528;
        uint64_t reserved530;
        uint64_t reserved538;
        uint64_t reserved540;
        uint64_t reserved548;
        uint64_t reserved550;
        uint64_t reserved558;
        uint64_t reserved560;
        uint64_t reserved568;
        uint64_t reserved570;
        uint64_t reserved578;
        uint64_t reserved580;
        uint64_t reserved588;
        uint64_t reserved590;
        uint64_t reserved598;
        uint64_t reserved5A0;
        uint64_t reserved5A8;
        uint64_t reserved5B0;
        uint64_t reserved5B8;
        uint64_t reserved5C0;
        uint64_t reserved5C8;
        uint64_t reserved5D0;
        uint64_t reserved5D8;
        uint64_t reserved5E0;
        uint64_t reserved5E8;
        uint64_t reserved5F0;
        uint64_t reserved5F8;
        uint64_t reserved600;
        uint64_t reserved608;
        uint64_t reserved610;
        uint64_t reserved618;
        uint64_t reserved620;
        uint64_t reserved628;
        uint64_t reserved630;
        uint64_t reserved638;
        uint64_t reserved640;
        uint64_t reserved648;
        uint64_t reserved650;
        uint64_t reserved658;
        uint64_t reserved660;
        uint64_t reserved668;
        uint64_t reserved670;
        uint64_t reserved678;
        uint64_t reserved680;
        uint64_t reserved688;
        uint64_t reserved690;
        uint64_t reserved698;
        uint64_t reserved6A0;
        uint64_t reserved6A8;
        uint64_t reserved6B0;
        uint64_t reserved6B8;
        uint64_t reserved6C0;
        uint64_t reserved6C8;
        uint64_t reserved6D0;
        uint64_t reserved6D8;
        uint64_t reserved6E0;
        uint64_t reserved6E8;
        uint64_t reserved6F0;
        uint64_t reserved6F8;
        uint64_t reserved700;
        uint64_t reserved708;
        uint64_t reserved710;
        uint64_t reserved718;
        uint64_t reserved720;
        uint64_t reserved728;
        uint64_t reserved730;
        uint64_t reserved738;
        uint64_t reserved740;
        uint64_t reserved748;
        uint64_t reserved750;
        uint64_t reserved758;
        uint64_t reserved760;
        uint64_t reserved768;
        uint64_t reserved770;
        uint64_t reserved778;
        uint64_t reserved780;
        uint64_t reserved788;
        uint64_t reserved790;
        uint64_t reserved798;
        uint64_t reserved7A0;
        uint64_t reserved7A8;
        uint64_t reserved7B0;
        uint64_t reserved7B8;
        uint64_t reserved7C0;
        uint64_t reserved7C8;
        uint64_t reserved7D0;
        uint64_t reserved7D8;
        uint64_t reserved7E0;
        uint64_t reserved7E8;
        uint64_t reserved7F0;
        uint64_t reserved7F8;
        uint64_t reserved800;
        uint64_t reserved808;
        uint64_t reserved810;
        uint64_t reserved818;
        uint64_t reserved820;
        uint64_t reserved828;
        uint64_t reserved830;
        uint64_t reserved838;
        uint64_t reserved840;
        uint64_t reserved848;
        uint64_t reserved850;
        uint64_t reserved858;
        uint64_t reserved860;
        uint64_t reserved868;
        uint64_t reserved870;
        uint64_t reserved878;
        uint64_t reserved880;
        uint64_t reserved888;
        uint64_t reserved890;
        uint64_t reserved898;
        uint64_t reserved8A0;
        uint64_t reserved8A8;
        uint64_t reserved8B0;
        uint64_t reserved8B8;
        uint64_t reserved8C0;
        uint64_t reserved8C8;
        uint64_t reserved8D0;
        uint64_t reserved8D8;
        uint64_t reserved8E0;
        uint64_t reserved8E8;
        uint64_t reserved8F0;
        uint64_t reserved8F8;
        uint64_t reserved900;
        uint64_t reserved908;
        uint64_t reserved910;
        uint64_t reserved918;
        uint64_t reserved920;
        uint64_t reserved928;
        uint64_t reserved930;
        uint64_t reserved938;
        uint64_t reserved940;
        uint64_t reserved948;
        uint64_t reserved950;
        uint64_t reserved958;
        uint64_t reserved960;
        uint64_t reserved968;
        uint64_t reserved970;
        uint64_t reserved978;
        uint64_t reserved980;
        uint64_t reserved988;
        uint64_t reserved990;
        uint64_t reserved998;
        uint64_t reserved9A0;
        uint64_t reserved9A8;
        uint64_t reserved9B0;
        uint64_t reserved9B8;
        __m128 quantizationOrigin;
        __m128 quantizationScale;
        __m128 boundsExpansion;
        uint64_t reserved9F0;
        uint64_t reserved9F8;
        uint64_t reservedA00;
        uint64_t reservedA08;
        uint64_t reservedA10;
        uint64_t reservedA18;
        uint64_t reservedA20;
        uint64_t reservedA28;
        uint64_t reservedA30;
        uint64_t reservedA38;
        uint64_t reservedA40;
        uint64_t reservedA48;
        uint64_t reservedA50;
        uint64_t reservedA58;
        uint64_t reservedA60;
        uint64_t reservedA68;
        uint64_t reservedA70;
        uint64_t reservedA78;
        uint64_t reservedA80;
        uint64_t reservedA88;
        uint64_t reservedA90;
        uint64_t reservedA98;
        uint64_t reservedAA0;
        uint64_t reservedAA8;
        uint64_t reservedAB0;
        uint64_t reservedAB8;
        uint64_t reservedAC0;
        uint64_t reservedAC8;
        uint64_t reservedAD0;
        uint64_t reservedAD8;
        uint64_t reservedAE0;
        uint64_t reservedAE8;
        uint64_t reservedAF0;
        uint64_t reservedAF8;
        uint64_t reservedB00;
        uint64_t reservedB08;
        uint64_t reservedB10;
        uint64_t reservedB18;
        uint64_t reservedB20;
        uint64_t reservedB28;
        uint64_t reservedB30;
        uint64_t reservedB38;
        uint64_t reservedB40;
        GridData* pGridData;

    private:
        void visualizePortal(const Portal& portal, bool highlight, bool isOccluded) const;
    };
}

extern float real_3f4ccccd;
extern float real_3f000000;
extern float real_3f800000;


// src: PDB 1.10.155
void Umbra::PortalCuller::visualizePortal(const Portal& arPortal, bool highlight, bool isOccluded) const
{
    Umbra::Vector4 color;
    if (isOccluded)
    {
        color.components[0] = real_3f4ccccd;
        color.components[1] = 0.0f;
        color.components[2] = 0.0f;
    }
    else if (highlight)
    {
        color.components[0] = 0.6f;
        color.components[1] = real_3f4ccccd;
        color.components[2] = 0.6f;
    }
    else
    {
        color.components[0] = 0.6f;
        color.components[1] = 0.6f;
        color.components[2] = real_3f4ccccd;
    }
    color.components[3] = real_3f000000;

    Umbra::Vector4 drawColor = color;
    Umbra::Vector3 minimum;
    Umbra::Vector3 maximum;

    uint32_t flags = arPortal.link;
    bool hasExplicitBounds = (flags >> 27) & 1;
    if (hasExplicitBounds)
    {
        Umbra::Vector3 margin(boundsExpansion.m128_f32[0], boundsExpansion.m128_f32[1], boundsExpansion.m128_f32[2]);
        const Umbra::GridData* grid = pGridData;
        int boundsIndex = arPortal.secondSpan >> 12;
        drawColor.components[0] = real_3f800000;
        Umbra::PortalBounds bounds = Umbra::ReadPortalBounds(grid, boundsIndex);
        minimum = Umbra::Vector3(bounds.coordinates.minX - margin.x, bounds.coordinates.minY - margin.y, bounds.coordinates.minZ - margin.z);
        maximum = Umbra::Vector3(bounds.coordinates.maxX + margin.x, bounds.coordinates.maxY + margin.y, bounds.coordinates.maxZ + margin.z);
    }
    else
    {
        __m128 margin = boundsExpansion;
        int axisBits = (flags >> 29) & 6;
        int axis = axisBits >> 1;
        int axis1 = (1 << axis) & 3;
        int axis2 = (1 << axis1) & 3;
        union IndexLanes { __m128i v; int i[4]; };
        IndexLanes minimumIndices;
        IndexLanes maximumIndices;
        minimumIndices.i[axis1] = arPortal.firstSpan >> 16;
        minimumIndices.i[axis2] = arPortal.secondSpan >> 16;
        minimumIndices.i[axis] = arPortal.depth & 0xffff;
        minimumIndices.i[3] = 0;
        maximumIndices.i[axis1] = arPortal.firstSpan & 0xffff;
        maximumIndices.i[axis2] = arPortal.secondSpan & 0xffff;
        maximumIndices.i[axis] = arPortal.depth & 0xffff;
        maximumIndices.i[3] = 0;

        __m128 origin = quantizationOrigin;
        __m128 cellSize = quantizationScale;
        __m128 offsetMinimum = _mm_sub_ps(origin, margin);
        __m128 offsetMaximum = _mm_add_ps(origin, margin);
        __m128 minimumPosition = _mm_cvtepi32_ps(minimumIndices.v);
        __m128 maximumPosition = _mm_cvtepi32_ps(maximumIndices.v);
        minimumPosition = _mm_add_ps(_mm_mul_ps(minimumPosition, cellSize), offsetMinimum);
        maximumPosition = _mm_add_ps(_mm_mul_ps(maximumPosition, cellSize), offsetMaximum);

        minimum = Umbra::ToVector3(minimumPosition);
        maximum = Umbra::ToVector3(maximumPosition);
    }

    pQueryContext->addQueryDebugAABB(minimum, maximum, drawColor, false);
}
}   // namespace ns_Umbra_PortalCuller_visualizePortal

// Functions of Umbra/QueryExt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <string.h>

// @f4 0x1428ae240
namespace ns_Umbra_QueryExt_getMemoryRequirement {
namespace Umbra
{
class StackAlloc;
class ImpTome;
class Tome;
void Umbra_StackAlloc_ctor_uint64(StackAlloc* allocator, void* buffer, int size);
void Umbra_StackAlloc_dtor(StackAlloc* allocator);
ImpTome* Umbra_QueryState_importRemoteObj(StackAlloc* allocator, const Tome* tome, int size);
int Umbra_Tome_getStatus(const ImpTome* tome);
size_t Umbra_PathFinder_getMemoryRequirement(const ImpTome* tome);

class StackAlloc
{
 public:
    StackAlloc(void* buffer, int size)
    {
        Umbra_StackAlloc_ctor_uint64(this, buffer, size);
    }

    ~StackAlloc()
    {
        Umbra_StackAlloc_dtor(this);
    }

 private:
    unsigned char m_state[0x28];
};

class QueryExt
{
 public:
    enum QueryType
    {
        QUERYTYPE_PATH = 0
    };

    static size_t getMemoryRequirement(QueryType type, const Tome* tome);
};

// src: PDB 1.10.155 0x1428ae240 (Umbra::QueryExt::getMemoryRequirement); shape from the CK twin 0x142bd5da0
size_t QueryExt::getMemoryRequirement(QueryType type, const Tome* tome)
{
    if (type != QUERYTYPE_PATH)
        return 0;
    if (!tome)
        return 0;
    unsigned char buffer[0x170];
    StackAlloc allocator(buffer, sizeof(buffer));
    ImpTome* imp = Umbra_QueryState_importRemoteObj(&allocator, tome, 0x150);
    size_t result;
    if (Umbra_Tome_getStatus(imp))
        result = 0;
    else
        result = Umbra_PathFinder_getMemoryRequirement(imp);
    return result;
}
}
}   // namespace ns_Umbra_QueryExt_getMemoryRequirement

// @f4 0x1428b5920
#pragma push_macro("SIMDAdd")
#pragma push_macro("SIMDBitwiseAnd")
#pragma push_macro("SIMDBitwiseAnd32")
#pragma push_macro("SIMDBitwiseAndNot")
#pragma push_macro("SIMDBitwiseAndNot32")
#pragma push_macro("SIMDBitwiseOr")
#pragma push_macro("SIMDBitwiseOr32")
#pragma push_macro("SIMDCompareEQ")
#pragma push_macro("SIMDCompareGT")
#pragma push_macro("SIMDCompareGT32")
#pragma push_macro("SIMDFloatBitsToInt")
#pragma push_macro("SIMDIntToFloatBits")
#pragma push_macro("SIMDLoadConst")
#pragma push_macro("SIMDMax")
#pragma push_macro("SIMDMergeHigh")
#pragma push_macro("SIMDMergeLow")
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
namespace ns_Umbra_QueryExt_queryStaticShadowCasters {
// Umbra occlusion runtime: the query for the objects that can throw a shadow into the view.
//
// The names Query, QueryContext, QueryState, StackAlloc, ArrayMapper and calculateTaskRange come from the symbol map, with the
// functions of theirs that are only declared here. The other names, this query's own among them, are our guess, and the
// classes are stand-ins with the members that this code reaches. A function without a known name has its address as its name.

namespace Umbra
{
    template <class T> inline const T& min2(const T& a, const T& b) { return (a <= b) ? a : b; }

    // Vector operations. Q14: which of them are macros and which are functions, and how those take their values, is chosen for
    // the order of the operands in the sums; the results are the same.
    #define SIMDAdd(a, b) _mm_add_ps((a), (b))
    #define SIMDSub(a, b) _mm_sub_ps((a), (b))
    #define SIMDMultiply(a, b) _mm_mul_ps((a), (b))
    #define SIMDBitwiseAnd(a, b) _mm_and_ps((a), (b))
    #define SIMDBitwiseOr(a, b) _mm_or_ps((a), (b))
    #define SIMDBitwiseAndNot(a, b) _mm_andnot_ps((a), (b))
    static inline __m128 SIMDBitwiseXor(const __m128& a, const __m128& b) { return _mm_xor_ps(a, b); }
    #define SIMDMax(a, b) _mm_max_ps((a), (b))
    static inline __m128 SIMDMin(const __m128& a, const __m128& b) { return _mm_min_ps(a, b); }
    #define SIMDMergeLow(a, b) _mm_unpacklo_ps((a), (b))
    #define SIMDMergeHigh(a, b) _mm_unpackhi_ps((a), (b))
    #define SIMDMoveLowHigh(a, b) _mm_movelh_ps((a), (b))
    #define SIMDMoveHighLow(a, b) _mm_movehl_ps((a), (b))
    #define SIMDCompareEQ(a, b) _mm_cmpeq_ps((a), (b))
    static inline __m128 SIMDCompareGE(__m128 a, __m128 b) { return _mm_cmpge_ps(a, b); }
    #define SIMDCompareGT(a, b) _mm_cmpgt_ps((a), (b))
    static inline __m128 SIMDCompareLT(__m128 a, __m128 b) { return _mm_cmplt_ps(a, b); }
    #define SIMDBitwiseAnd32(a, b) _mm_and_si128((a), (b))
    #define SIMDBitwiseOr32(a, b) _mm_or_si128((a), (b))
    #define SIMDBitwiseAndNot32(a, b) _mm_andnot_si128((a), (b))
    #define SIMDCompareGT32(a, b) _mm_cmpgt_epi32((a), (b))
    #define SIMDReciprocal(a) _mm_rcp_ps((a))
    static inline int SIMDMoveMask(__m128 a) { return _mm_movemask_ps(a); }
    static inline __m128i SIMDFloatToInt32(__m128 a) { return _mm_cvttps_epi32(a); }
    #define SIMDIntToFloatBits(a) _mm_castsi128_ps((a))
    #define SIMDFloatBitsToInt(a) _mm_castps_si128((a))
    #define SIMDZero() _mm_setzero_ps()
    #define SIMDLoadConst(v) _mm_set1_ps((v))
    #define SIMDOne() SIMDLoadConst(1.0f)
    #define SIMDMinusOne() SIMDLoadConst(-1.0f)
    #define SIMDReplicateX(a) _mm_shuffle_ps((a), (a), 0x00)
    #define SIMDReplicateY(a) _mm_shuffle_ps((a), (a), 0x55)
    #define SIMDReplicateZ(a) _mm_shuffle_ps((a), (a), 0xaa)
    #define SIMDReplicateW(a) _mm_shuffle_ps((a), (a), 0xff)
    // Q14: the result has a name first; returning it directly gives the same value.
    static inline __m128 SIMDLoadAligned(const float* source)
    {
        const __m128 value = _mm_load_ps(source);
        return value;
    }
    static inline __m128 SIMDLoad(const float* source) { return _mm_loadu_ps(source); }
    // Q14: the four integers go through an array that is read back as a vector.
    static inline __m128 SIMDSet(int i, int j, int k, int l) { __declspec(align(16)) int v[4]; v[0] = i; v[1] = j; v[2] = k; v[3] = l; return SIMDLoadAligned((const float*)v); }
    static inline __m128 SIMDSet(float i, float j, float k, float l) { return _mm_setr_ps(i, j, k, l); }
    static inline __m128i SIMDReplicate(int v) { return _mm_set1_epi32(v); }
    inline __m128 SIMDNegate(const __m128& a) { return SIMDBitwiseXor(SIMDIntToFloatBits(SIMDReplicate(0x80000000)), a); }

    static inline int SIMDCompareGTTestAny(const __m128& a, const __m128& b) { return SIMDMoveMask(SIMDCompareGT(a, b)); }
    static inline int SIMDOrTestAny(__m128 a, __m128 b) { return SIMDMoveMask(SIMDBitwiseOr(a, b)); }
    // Takes b where the mask is set and a elsewhere.
    #define SIMDSelect(a, b, mask) SIMDBitwiseOr(SIMDBitwiseAndNot(mask, a), SIMDBitwiseAnd(mask, b))

    // Four-lane dot product, the same value in every lane.
    inline __m128 SIMDDot4(const __m128& a, const __m128& b)
    {
        __m128 p = SIMDMultiply(a, b);
        __m128 s = SIMDAdd(SIMDReplicateX(p), SIMDReplicateY(p));
        s = SIMDAdd(s, SIMDReplicateZ(p));
        return SIMDAdd(s, SIMDReplicateW(p));
    }

    // Squared distance from a point to a box, the fourth lane left out.
    inline __m128 getDistanceSquared(__m128 point, __m128 mn, __m128 mx)
    {
        __m128 nearest = SIMDMin(mx, SIMDMax(mn, point));
        __m128 d = SIMDBitwiseAnd(SIMDSub(nearest, point), SIMDSet(-1, -1, -1, 0));
        return SIMDDot4(d, d);
    }

    // The bits of a float as an integer and back.
    // Q14: the bits have a name first here; returning them directly gives the same value.
    static inline unsigned int floatToBits(const float& f)
    {
        union { float f; unsigned int u; } value;
        value.f = f;
        const unsigned int bits = value.u;
        return bits;
    }

    static inline float bitsToFloat(unsigned int u)
    {
        union { unsigned int u; float f; } value;
        value.u = u;
        return value.f;
    }

    // The bits of a float without its sign: larger absolute values give larger integers.
    static inline int getAbsoluteBits(float f)
    {
        const unsigned int bits = floatToBits(f);
        return bits & 0x7fffffff;
    }
    // Zero for a negative float.
    static inline unsigned int getPositiveBit(const float& f)
    {
        unsigned int bits = ~*(const unsigned int*)&f;
        // Q14: in steps; the shift alone leaves the same bit.
        bits >>= 31;
        return bits & 1;
    }
    static inline float absolute(float f) { return fabsf(f); }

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
        Vector3() {}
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
        Vector4() {}
        Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
        // Q14: written out, but it copies member by member as the implicit one would.
        Vector4(const Vector4& v) : x(v.x), y(v.y), z(v.z), w(v.w) {}

        const float& operator[](int axis) const { return (&x)[axis]; }
        __m128 load() const { return _mm_load_ps(&x); }

        float x;
        float y;
        float z;
        float w;
    };

    class Vector4i
    {
    public:
        Vector4i() : i(0), j(0), k(0), l(0) {}

        int i;
        int j;
        int k;
        int l;
    };

    struct AABB
    {
        AABB() : mn(0.0f, 0.0f, 0.0f), mx(0.0f, 0.0f, 0.0f) {}

        Vector3 mn;
        Vector3 mx;
    };

    // The box of an object for the distance test: its low and its high corner, with the squared near limit and the squared
    // far limit in their fourth lanes.
    struct __declspec(align(16)) DistanceRange
    {
        DistanceRange() : mn(0.0f, 0.0f, 0.0f, 0.0f), mx(0.0f, 0.0f, 0.0f, FLT_MAX) {}

        Vector4 mn;
        Vector4 mx;
    };

    inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
    inline Vector3 operator-(const Vector3& a) { return Vector3(-a.x, -a.y, -a.z); }
    inline float dot(const Vector4& plane, const Vector3& p) { return plane.x * p.x + plane.y * p.y + plane.z * p.z + plane.w; }

    // A point with one in the fourth lane. It is put together in memory and then loaded.
    inline __m128 SIMDLoadPoint(const Vector3& v, float w = 1.0f)
    {
        __declspec(align(16)) Vector4 point(v.x, v.y, v.z, w);
        return SIMDLoadAligned(&point.x);
    }

    // Whether the scaled squared distance from a point to the box is at least the near limit and less than the far one.
    inline bool isInRange(__m128 point, const DistanceRange& range, __m128 scale)
    {
        __m128 mn = range.mn.load();
        __m128 mx = range.mx.load();
        __m128 distanceSquared = SIMDMultiply(getDistanceSquared(point, mn, mx), scale);
        __m128 tooNear = SIMDCompareLT(distanceSquared, SIMDReplicateW(mn));
        __m128 tooFar = SIMDCompareGE(distanceSquared, SIMDReplicateW(mx));
        return SIMDOrTestAny(tooFar, tooNear) == 0;
    }

    // Test and set one bit of a bit array.
    static inline bool testBit(const unsigned int* bits, int index) { return (bits[index >> 5] & (1u << (index & 31))) != 0; }
    static inline void setBit(unsigned int* bits, int index)
    {
        bits[index >> 5] |= 1 << (index & 31);
    }

    class Offset
    {
    public:
        Offset() {}
        Offset(unsigned int o) : offset(o) {}

        bool isNull() const { return offset == 0; }
        const void* getAddress(const void* base) const
        {
            return isNull() ? 0 : (const unsigned char*)base + offset;
        }
        operator unsigned int() const { return offset; }
        unsigned int offset;
    };

    class DataArray
    {
    public:
        DataArray(const void* b, Offset o, int e, int c = -1) : base(b), offset(o), elementSize(e), count(c) {}

        template <class T> const T& get(int index) const
        {
            const T* elements = (const T*)((const unsigned char*)base + offset);
            return elements[index];
        }
        bool isNull() const { return offset.offset == 0; }
        const void* getPtr() const { return offset.getAddress(base); }
        DataArray getSubArray(int first, int n) const { return DataArray(base, Offset(offset.offset + first * elementSize), elementSize, n); }
        int getCount() const { return count; }

        const void* base;
        Offset offset;
        int elementSize;
        int count;
    };

    // A bit field of a packed word.
    static inline unsigned int unpackBits(unsigned int word, int shift, int bits)
    {
        const unsigned int mask = (1u << bits) - 1;
        return (word >> shift) & mask;
    }

    class ImpTome
    {
    public:
        bool hasAnyVisibility() const { return (flags & 3) != 0; }
        bool hasDenseVisibility() const { return unpackBits(flags, 1, 1) != 0; }
        int getNumObjects() const { return numObjects; }
        const AABB& getBounds() const { return bounds; }
        DataArray getObjectBounds() const { return DataArray(this, objectBounds, sizeof(AABB), getNumObjects()); }
        DataArray getObjectDistances() const { return DataArray(this, objectDistances, sizeof(DistanceRange), getNumObjects()); }
        Offset getVisibility() const { return visibility; }
        Offset getVisibilityIndices() const { return visibilityIndices; }
        Offset getVisibilityLimits() const { return visibilityLimits; }
        int getVisibilityStride() const { return visibilityStride; }

        uint32_t unk00, unk04, unk08, unk0c;
        unsigned int flags;
        AABB bounds;
        uint32_t unk2c, unk30, unk34, unk38, unk3c;
        int numObjects;
        Offset objectBounds;
        Offset objectDistances;
        uint32_t unk4c, unk50, unk54, unk58, unk5c, unk60, unk64;
        uint32_t unk68, unk6c, unk70, unk74, unk78, unk7c;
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

    class ImpTomeCollection
    {
    public:
        uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
        bool partitioned;
        uint64_t unk38, unk40, unk48;
        int numTomes;
    };

    // How the distance of an object from the camera counts.
    class ImpObjectDistanceParams
    {
    public:
        static float getMinContribution(const ImpObjectDistanceParams* params) { return params ? params->minContribution : 0.0f; }
        static float getScale(const ImpObjectDistanceParams* params)
        {
            if (!params || params->distanceScale <= 0.0f)
                return 1.0f;
            return params->distanceScale;
        }
        static float getScaleSqr(const ImpObjectDistanceParams* params)
        {
            float scale = getScale(params);
            return scale * scale;
        }
        // The point that distances are measured from: the camera if none was given.
        static Vector3 getReferencePoint(const ImpObjectDistanceParams* params, const Vector3& camera)
        {
            if (params && params->hasReferencePoint)
                return params->referencePoint;
            return camera;
        }

        Vector3 referencePoint;
        float distanceScale;
        bool hasReferencePoint;
        float minContribution;
    };

    template <class T> inline T* alignPointer(const void* p, uintptr_t alignment) { return !p ? 0 : (T*)(((uintptr_t)p + alignment - 1) & ~(alignment - 1)); }

    class ObjectDistanceParams
    {
    public:
        const ImpObjectDistanceParams* getImplementation() const { return alignPointer<const ImpObjectDistanceParams>(this, 4); }
        float getDistanceScale() const { return getImplementation()->distanceScale; }

        uint32_t m_storage[16];
    };

    struct ExternalTile
    {
        uint32_t unk00, unk04;
        // The object index table.
        DataArray getObjectMap(const void* base) const { return DataArray(base, objectMap, sizeof(int)); }

        Offset objectMap;
        Offset tileMap;
    };

    class MappedTome
    {
    public:
        MappedTome() : index(-1), external(0), tome(0), base(0) {}

        const ImpTome* getTome() const { return tome; }
        // The index among all loaded objects of one named in this tome's own data.
        int mapObject(int object) const
        {
            // Q14: the pointer has a second name; testing external directly gives the same result.
            const ExternalTile* tile = external;
            if (!tile)
                return object;
            return tile->getObjectMap(base).get<int>(object);
        }

        int index;
        const ExternalTile* external;
        const ImpTome* tome;
        const void* base;
        int clusterOffset;
        int unk24;
        uint64_t unk28;
    };

    // Memory that is given back in the opposite order.
    class StackAlloc
    {
    public:
        void* allocate(uint64_t size, const char* tag);
        void deallocate(void* memory);

    private:
        StackAlloc* m_parent;
        unsigned char* m_base;
        unsigned char* m_end;
        unsigned char* m_top;
        uint64_t unk20, unk28, unk30, unk38, unk40;
    };

    // Numbers the arrays that are in use at the same time.
    struct ArrayTags
    {
        unsigned int take() { return next++; }

        unsigned int unk00;
        unsigned int next;
    };

    // Takes a number and gives it back at the end.
    class ArrayTag
    {
    public:
        ArrayTag(ArrayTags* tags) : m_tags(tags), m_tag(tags->take()) {}
        ~ArrayTag() { if (m_tags) m_tags->next = m_tag; }

        ArrayTags* m_tags;
        unsigned int m_tag;
    };

    struct QueryState
    {
        const ImpTome* getTome() const { return m_tome; }
        int getNumTomes() const { return m_collection ? m_collection->numTomes : 0; }
        bool hasSeveralTomes() const { return getNumTomes() > 1; }
        bool isPartitioned() const { const ImpTomeCollection* collection = m_collection; return collection ? collection->partitioned : false; }
        void mapTome(MappedTome& mapped, int index);

        const ImpTome* m_tome;
        const ImpTomeCollection* m_collection;
    };

    class QueryContext
    {
    public:
        QueryContext(QueryState* state, unsigned int flags);
        ~QueryContext();

        QueryState* getState() const { return m_state; }
        bool hasTome() const { return m_state->getTome() != 0; }
        StackAlloc& getAllocator() { return m_allocator; }
        ArrayTags& getArrayTags() { return m_arrayTags; }

    private:
        QueryState* m_state;
        StackAlloc m_allocator;
        ArrayTags m_arrayTags;
        uint64_t unk58, unk60, unk68;
    };

    // An array of the tome data that is read an element at a time.
    class ArrayMapper
    {
    public:
        ArrayMapper(QueryContext& context, const DataArray& array, int elementSize) : m_allocator(&context.getAllocator()), m_tag(&context.getArrayTags())
        {
            init(elementSize, 64);
            set(array);
        }
        void set(const DataArray& array)
        {
            set(array.getPtr(), array.getCount());
        }
        ~ArrayMapper();
        void init(int elementSize, int cacheSize);

        void set(const void* data, int count)
        {
            m_count = count;
            m_data = data;
        }

        template <class T> T get(int index) const
        {
            T value;
            value = *(const T*)((const unsigned char*)m_data + (intptr_t)m_elementSize * index);
            return value;
        }

    private:
        StackAlloc* m_allocator;
        const void* m_data;
        uint64_t unk10;
        ArrayTag m_tag;
        int m_elementSize;
        uint32_t unk2c, unk30;
        int m_count;
    };

    // A position on the cube around an object: the face, and the cell in its 16x16 grid.
    struct CubeCell
    {
        CubeCell() : uv(0, 0), face(0) {}

        Vector2i uv;
        int face;
    };

    // The axis with the largest value.
    static inline int getMajorAxis(const Vector3i& v)
    {
        if (v.i >= v.j)
        {
            if (v.i >= v.k)
                return 0;
            return 2;
        }
        if (v.j >= v.k)
            return 1;
        return 2;
    }

    static inline int getNextAxis(int axis) { return (1 << axis) & 3; }

    // The cell of the cube that a direction points to.
    static __forceinline CubeCell getCubeCell(const Vector3& direction)
    {
        CubeCell cell;
        Vector3i size(getAbsoluteBits(direction.x), getAbsoluteBits(direction.y), getAbsoluteBits(direction.z));
        int axis = getMajorAxis(size);
        cell.face = axis * 2 | getPositiveBit(direction[axis]);
        int axis1 = getNextAxis(axis);
        if (size[axis] == 0)
        {
            cell.uv.i = 0;
            cell.uv.j = 0;
            cell.face = 0;
            return cell;
        }
        int axis2 = getNextAxis(axis1);
        float scale = 8.0f / absolute(direction[axis]);
        cell.uv.i = (int)(direction[axis1] * scale + 8.0f);
        cell.uv.j = (int)(direction[axis2] * scale + 8.0f);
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

        ObjectVisibility() : m_entries(0), m_indices(0), m_limits(0), m_stride(0) {}

        __forceinline void init(const ImpTome* tome)
        {
            m_entries = (const Entry*)tome->visibility.getAddress(tome);
            m_indices = (const unsigned int*)tome->visibilityIndices.getAddress(tome);
            m_limits = (const uint16_t*)tome->visibilityLimits.getAddress(tome);
            m_stride = tome->getVisibilityStride();
        }

        const Entry& getEntry(int object) const { return m_entries[object]; }

        // The bit offset of a cell, and whether an object has no distance limit in it.
        int getCellOffset(const CubeCell& cell) const { return (cell.uv.j * 16 + cell.uv.i) * (m_stride * 4); }

        __forceinline bool isUnlimited(int object, int face, int cellOffset) const
        {
            const Entry& entry = getEntry(object);
            const uint16_t* limits = m_limits + entry.faces[face].limits;
            int bit = cellOffset + entry.faces[face].first * 4;
            uint8_t index = (uint8_t)((m_indices[bit >> 5] >> (bit & 31)) & 15);
            const uint16_t& limit = limits[index];
            return limit == 0x7f7f;
        }

    private:
        const Entry* m_entries;
        const unsigned int* m_indices;
        const uint16_t* m_limits;
        int m_stride;
    };

    // Reads the elements of an array in order; the element after the current one is loaded into the cache.
    template <class T> class PrefetchStream
    {
    public:
        PrefetchStream() {}

        // Q14: the count is cleared first and the new one has a name of its own; only the last value counts.
        void init(const DataArray& array)
        {
            const T* ptr = (const T*)array.getPtr();
            m_count = 0;
            int count = ptr ? array.getCount() : 0;
            m_count = count;
            m_ptr = ptr;
            _mm_prefetch((const char*)m_ptr, _MM_HINT_T0);
        }

        const T& next()
        {
            m_count--;
            const T& value = *m_ptr++;
            _mm_prefetch((const char*)m_ptr, _MM_HINT_T0);
            return value;
        }

        uint64_t unk00;
        const T* m_ptr;
        int m_count;
    };

    // The largest multiple of a granularity that is not above a value.
    static inline int roundDown(int value, int granularity)
    {
        int rest = value % granularity;
        if (rest)
            value -= rest;
        return value;
    }

    // Splits a number of items among jobs. Every job gets whole groups of a granularity; the first jobs get one group more
    // when the groups do not divide evenly, and the last job that has any gets the items after the last whole group.
    // @f4-second-body 0x1428aa720
    void calculateTaskRange(int job, int jobs, int total, int granularity, int* first, int* count)
    {
        if (total == 0 || jobs == 0)
        {
            *first = 0;
            *count = 0;
            return;
        }
        int rest = total % granularity;
        int whole = total - rest;
        int perJob = roundDown(whole / jobs, granularity);
        int extra = (whole - perJob * jobs) / granularity;
        *first = perJob * job;
        *count = perJob;
        *first += min2(job, extra) * granularity;
        if (job < extra)
            *count += granularity;
        if (perJob == 0)
        {
            if (job == min2(extra, jobs - 1))
                *count += rest;
        }
        else if (job == jobs - 1)
            *count += rest;
        if (*count == 0)
            *first = 0;
    }

    // Walks the objects of the tomes that belong to one job, a tome at a time.
    class ObjectIterator
    {
    public:
        // With single the objects are taken from the one tome of the query even when the scene is partitioned.
        // Q14: this query always passes false for it.
        __forceinline ObjectIterator(QueryContext& context, bool single, int job, int jobs) : m_job(job), m_jobs(jobs)
        {
            m_state = context.getState();
            if (context.getState()->isPartitioned() && !single)
            {
                // Q14: the number has a name first; it is not needed for the result.
                int numTomes = m_state->getNumTomes();
                m_tomeCount = numTomes;
                calculateTaskRange(m_job, m_jobs, m_tomeCount, 1, &m_tomeIndex, &m_tomesLeft);
                m_remaining = 0;
                m_single = false;
            }
            else
            {
                m_tomeCount = 1;
                m_tomesLeft = 1;
                m_tomeIndex = 0;
                m_remaining = 0;
                m_tome = m_state->getTome();
                m_single = true;
            }
        }

        const ImpTome* getTome() const { return m_tome; }
        bool isSingle() const { return m_single; }
        int getLocal() const { return m_local; }
        int getGlobal() const { return m_global; }
        int getRemaining() const { return m_remaining; }
        int getTomesLeft() const { return m_tomesLeft; }
        bool hasDistances() const { return m_hasDistances; }
        const AABB& getBounds() const { return m_bounds; }
        const DistanceRange& getDistanceRange() const { return m_range; }

        // Starts on the objects of a tome.
        __forceinline void initTome(const ImpTome* tome)
        {
            DataArray bounds(tome->getObjectBounds());
            DataArray distances(tome->getObjectDistances());
            if (!bounds.isNull())
                bounds = bounds.getSubArray(m_next, m_remaining);
            if (!distances.isNull())
                distances = distances.getSubArray(m_next, m_remaining);
            m_hasDistances = !distances.isNull();
            initStreams(bounds, distances);
        }
        __forceinline void initStreams(const DataArray& bounds, const DataArray& distances)
        {
            m_boundsStream.init(bounds);
            m_distanceStream.init(distances);
        }

        // Goes on to the next tome with objects; a single tome is split among the jobs by object.
        __forceinline void nextTome()
        {
            if (m_single)
            {
                calculateTaskRange(m_job, m_jobs, m_tome->getNumObjects(), 2, &m_next, &m_remaining);
                m_tomesLeft--;
            }
            else
            {
                do
                {
                    m_state->mapTome(m_mapped, m_tomeIndex);
                    m_tome = m_mapped.getTome();
                    m_next = 0;
                    m_remaining = m_tome->getNumObjects();
                    m_tomeIndex++;
                    m_tomesLeft--;
                }
                while (getRemaining() == 0 && getTomesLeft() != 0);
            }
            initTome(m_tome);
        }

        // Steps to the next object of the tome.
        __forceinline void next()
        {
            if (m_single)
            {
                m_local = m_next;
                m_global = m_local;
                m_next++;
                m_remaining--;
            }
            else
            {
                m_local = m_next;
                m_global = m_mapped.mapObject(m_local);
                m_next++;
                m_remaining--;
            }
        }

        // Reads the box and the distance limits of the current object.
        __forceinline void load()
        {
            m_bounds = m_boundsStream.next();
            if (m_hasDistances)
                m_range = m_distanceStream.next();
        }

        QueryState* m_state;
        int m_remaining;
        int m_next;
        int m_job;
        int m_jobs;
        MappedTome m_mapped;
        int m_tomeCount;
        int m_tomesLeft;
        int m_tomeIndex;
        const ImpTome* m_tome;
        bool m_single;
        int m_local;
        int m_global;
        bool m_hasDistances;
        PrefetchStream<AABB> m_boundsStream;
        PrefetchStream<DistanceRange> m_distanceStream;
        AABB m_bounds;
        DistanceRange m_range;
    };

    // Which objects of one tome can be seen from infinitely far away in one direction.
    class DirectionVisibility
    {
    public:
        // Q14: INFERRED from the returns, which the game keeps apart as for an object with a destructor.
        ~DirectionVisibility() {}
        __forceinline DirectionVisibility(const Vector3& direction) : m_offset(0), m_denseBits(0) { m_cell = getCubeCell(direction); }

        __forceinline void init(const ImpTome* tome)
        {
            // Q14: the flag has a name first; testing it directly gives the same result.
            const bool dense = tome->hasDenseVisibility();
            if (dense)
            {
                m_offset = (m_cell.uv.j * 16 + m_cell.uv.i) * tome->getNumObjects() + tome->getNumObjects() * m_cell.face * 256;
                m_denseBits = (const unsigned int*)((const unsigned char*)tome + tome->getVisibilityIndices());
            }
            else
            {
                m_visibility.init(tome);
                m_offset = m_visibility.getCellOffset(m_cell);
            }
        }

        __forceinline bool isVisible(int object) const
        {
            if (m_denseBits)
            {
                const int bit = m_offset + object;
                return testBit(m_denseBits, bit);
            }
            return m_visibility.isUnlimited(object, m_cell.face, m_offset);
        }

    private:
        ObjectVisibility m_visibility;
        CubeCell m_cell;
        int m_offset;
        const unsigned int* m_denseBits;
        // Q14: nothing here uses it; the object takes this much more room in the game.
        uint64_t unk38;
    };

    // An output array of the user; values past its end are counted only.
    template <class T> class UserList
    {
    public:
        bool isNull() const { return items == 0; }

        void set(int index, const T& value) { items[index] = value; }
        bool append(T value)
        {
            bool fits = count < capacity;
            if (fits)
                set(count, value);
            count++;
            return fits;
        }

        // Whether more values were appended than there is room for.
        bool isOverflowed() const { return count > capacity; }

        T* items;
        int capacity;
        int count;
    };

    // The frustum planes that cross a box, by increasing index.
    struct ActivePlaneSet
    {
        int count;
        int planes[22];
    };

    // The distance of the box corner that lies farthest inside a plane.
    inline __m128 getCornerDistance(const __m128& plane, const __m128& mask, const __m128& mn, const __m128& mx)
    {
        __m128 corner = SIMDSelect(mn, mx, mask);
        return SIMDDot4(corner, plane);
    }

    class Transformer
    {
    public:
        // Whether a box is at least partly inside the active planes, or inside all frustum planes without a set.
        __forceinline bool isBoxInside(const ActivePlaneSet* active, __m128 mn, __m128 mx) const
        {
            int count = m_activePlaneCount;
            const int* planes = m_activePlanes;
            if (active)
            {
                count = active->count;
                planes = active->planes;
            }
            if (count == 0)
                return true;

            __m128 outside = SIMDBitwiseOr(SIMDCompareGT(mn, m_boundsMax), SIMDCompareGT(m_boundsMin, mx));
            __m128 zero = SIMDZero();
            __m128 nearest = zero;
            while (count >= 4)
            {
                int plane0 = *planes++;
                int plane1 = *planes++;
                int plane2 = *planes++;
                int plane3 = *planes++;
                __m128 d0 = SIMDDot4(SIMDSelect(mn, mx, m_planeMasks[plane0]), m_planes[plane0]);
                __m128 d1 = SIMDDot4(SIMDSelect(mn, mx, m_planeMasks[plane1]), m_planes[plane1]);
                __m128 d2 = SIMDDot4(SIMDSelect(mn, mx, m_planeMasks[plane2]), m_planes[plane2]);
                __m128 d3 = SIMDDot4(SIMDSelect(mn, mx, m_planeMasks[plane3]), m_planes[plane3]);
                nearest = SIMDMin(nearest, SIMDMin(SIMDMin(d0, d1), SIMDMin(d2, d3)));
                count -= 4;
            }
            switch (count)
            {
            case 3:
                {
                    int plane = *planes++;
                    nearest = SIMDMin(nearest, SIMDDot4(SIMDSelect(mn, mx, m_planeMasks[plane]), m_planes[plane]));
                }
            case 2:
                {
                    int plane = *planes++;
                    nearest = SIMDMin(nearest, SIMDDot4(SIMDSelect(mn, mx, m_planeMasks[plane]), m_planes[plane]));
                }
            case 1:
                {
                    int plane = *planes++;
                    nearest = SIMDMin(nearest, SIMDDot4(SIMDSelect(mn, mx, m_planeMasks[plane]), m_planes[plane]));
                }
            }
            nearest = SIMDCompareLT(nearest, zero);
            return SIMDOrTestAny(nearest, outside) == 0;
        }

        // The same for all planes of the frustum.
        // @f4-second-body 0x1428acba0
        bool frustumTestBounds(__m128 mn, __m128 mx) const { return isBoxInside(0, mn, mx); }
        // Collects the planes of a set that a box is not fully inside of, and tells whether there are any.
        bool computeActivePlaneSet(ActivePlaneSet& active, const ActivePlaneSet* planes, __m128 mn, __m128 mx) const;
        // Whether a box is fully inside the planes of a set.
        bool frustumTestBoundsFully(const ActivePlaneSet* planes, __m128 mn, __m128 mx) const;

    private:
        uint64_t unk000[60];
        __m128 m_planes[22];
        __m128 m_planeMasks[22];
        Vector3 m_cameraPos;
        int m_activePlaneCount;
        uint64_t unk4b0[4];
        uint32_t unk4d0;
        int m_activePlanes[22];
        uint32_t unk52c;
        __m128 m_boundsMin;
        __m128 m_boundsMax;
        uint64_t unk550[8];
    };

    // The four rows of a matrix.
    inline void loadRows(__m128* rows, const __m128* matrix)
    {
        for (int i = 0; i < 4; i++)
            rows[i] = matrix[i];
    }

    // Q14: the depth of the near side of a box, in the first lane of a vector that is stored as a whole.
    struct NearDepth
    {
        NearDepth() : depth(0) {}

        int depth;
        int unk04;
        int unk08;
        int unk0c;
    };

    // A rectangle in the units of the depth map. The high corner moves one unit up.
    static inline __m128i toPixels(const __m128& lo, const __m128& hi, const __m128& scale, const __m128& limit)
    {
        __m128 offset = SIMDAdd(SIMDSet(0.0f, 0.0f, 1.0f, 1.0f), scale);
        __m128 area = SIMDAdd(SIMDMultiply(SIMDMoveLowHigh(lo, hi), scale), offset);
        return SIMDFloatToInt32(SIMDMin(limit, SIMDMax(SIMDZero(), area)));
    }

    // A depth in the units of the depth map, clamped to them.
    static inline __m128i toDepth(const __m128& z, const __m128& scale)
    {
        return SIMDFloatToInt32(SIMDMin(scale, SIMDMax(SIMDZero(), SIMDMultiply(z, scale))));
    }

    class ImpShadowCuller
    {
    public:
        enum { DEPTH_SIZE = 128 };

        const Vector3& getCameraPos() const { return m_cameraPos; }
        const Vector3& getDirection() const { return m_direction; }
        const Transformer& getTransformer() const { return m_transformer; }
        int getNumCascades() const { return m_numCascades; }
        const Transformer& getCascade(int index) const { return m_cascades[index]; }
        bool hasDepthMap() const { return m_hasDepthMap; }
        bool hasNearPlane() const { return m_hasNearPlane; }
        bool isNested() const { return unpackBits(m_flags, 4, 1) != 0; }
        // @f4-second-body 0x1428aef80
        const unsigned int* getVisibleStaticObjs() const { return m_hasVisibleObjects ? m_visibleObjects : 0; }

        // Whether a box is at least partly in front of the near plane.
        bool isInFront(__m128 mn, __m128 mx) const
        {
            __m128 distance = getCornerDistance(m_nearPlane, m_nearPlaneMask, mn, mx);
            return SIMDMoveMask(SIMDCompareLT(distance, SIMDZero())) == 0;
        }

        int getDepth(int x, int y) const { return m_depth[y * DEPTH_SIZE + x]; }

        // Whether a box is in front of something in the depth map.
        __forceinline bool testDepth(const __m128& mn, const __m128& mx) const
        {
            // Q14: the rows are copied to an array first; reading the members gives the same values.
            __m128 rows[4];
            loadRows(rows, m_worldToDepth);
            __m128 ax = SIMDMultiply(rows[0], SIMDReplicateX(mn));
            __m128 ay = SIMDMultiply(rows[1], SIMDReplicateY(mn));
            __m128 az = SIMDMultiply(rows[2], SIMDReplicateZ(mn));
            __m128 bx = SIMDMultiply(rows[0], SIMDReplicateX(mx));
            __m128 by = SIMDMultiply(rows[1], SIMDReplicateY(mx));
            __m128 bz = SIMDMultiply(rows[2], SIMDReplicateZ(mx));
            __m128 maskX = SIMDCompareLT(bx, ax);
            __m128 maskY = SIMDCompareLT(by, ay);
            __m128 maskZ = SIMDCompareLT(bz, az);
            __m128 lo = rows[3];
            lo = SIMDAdd(lo, SIMDSelect(ax, bx, maskX));
            lo = SIMDAdd(lo, SIMDSelect(ay, by, maskY));
            lo = SIMDAdd(lo, SIMDSelect(az, bz, maskZ));
            __m128 hi = rows[3];
            hi = SIMDAdd(hi, SIMDSelect(bx, ax, maskX));
            hi = SIMDAdd(hi, SIMDSelect(by, ay, maskY));
            hi = SIMDAdd(hi, SIMDSelect(bz, az, maskZ));
            __m128i pixels = toPixels(lo, hi, m_rectScale, m_rectMax);
            __m128i depth = toDepth(SIMDReplicateZ(lo), m_depthScale);
            __declspec(align(16)) Vector4i rect;
            __declspec(align(16)) NearDepth nearest;
            _mm_store_si128((__m128i*)&rect, pixels);
            _mm_store_si128((__m128i*)&nearest, depth);
            for (int y = rect.j; y < rect.l; y++)
            {
                for (int x = rect.i; x < rect.k; x++)
                {
                    if (nearest.depth < m_depth[y * DEPTH_SIZE + x])
                        return true;
                }
            }
            return false;
        }

    private:
        uint64_t unk00[8];
        __m128 m_worldToDepth[4];
        uint64_t unk80[8];
        __m128 m_rectScale;
        __m128 m_rectMax;
        __m128 m_depthScale;
        uint16_t m_depth[DEPTH_SIZE * DEPTH_SIZE];
        __m128 m_nearPlaneMask;
        __m128 m_nearPlane;
        Transformer m_transformer;
        Vector3 m_cameraPos;
        Vector3 m_direction;
        bool m_hasDepthMap;
        bool m_hasNearPlane;
        bool m_hasVisibleObjects;
        unsigned int m_flags;
        int m_numCascades;
        uint32_t unk86c4;
        uint64_t unk86c8;
        Transformer m_cascades[8];
        unsigned int m_visibleObjects[1];
    };

    class ShadowCuller
    {
    public:
        const ImpShadowCuller* getImplementation() const { return alignPointer<const ImpShadowCuller>(this, 16); }

        uint64_t m_storage[2];
    };

    class IndexList
    {
    public:
        __forceinline UserList<int>* getImplementation() { return alignPointer<UserList<int> >(this, 8); }

        uint64_t m_storage[4];
    };

    // What a query keeps for each cascade of the shadow map: the planes that cross the current tome, and whether any of the
    // tome is inside.
    struct CascadeState
    {
        ActivePlaneSet planes;
        bool visible;
    };

    // Room for the state of every cascade, with no planes yet.
    static __forceinline CascadeState* createCascades(StackAlloc& allocator, const ImpShadowCuller* culler)
    {
        const size_t size = culler->getNumCascades() * sizeof(CascadeState);
        CascadeState* cascades = (CascadeState*)allocator.allocate(size, 0);
        for (int i = 0; i < culler->getNumCascades(); i++)
            cascades[i].planes.count = 0;
        return cascades;
    }

    // Puts out an object and the cascades that it is in; false when the output is full.
    static __forceinline bool appendCaster(const ImpShadowCuller* culler, const CascadeState* cascades, const ArrayMapper* objectBounds, IndexList* cascadeMasks, UserList<int>* output, bool testCascades, bool nested, int object, __m128& mn, __m128& mx)
    {
        if (testCascades)
        {
            if (objectBounds)
            {
                AABB bounds = objectBounds->get<AABB>(object);
                mn = SIMDLoadPoint(bounds.mn);
                mx = SIMDLoadPoint(bounds.mx);
            }
            if (nested)
            {
                unsigned int mask = 0;
                for (int i = 0; i < culler->getNumCascades(); i++)
                {
                    if (cascades[i].visible && culler->getCascade(i).isBoxInside(&cascades[i].planes, mn, mx))
                    {
                        mask |= 1 << i;
                        if (culler->getCascade(i).frustumTestBoundsFully(&cascades[i].planes, mn, mx))
                            break;
                    }
                }
                if (mask == 0)
                    return true;
                cascadeMasks->getImplementation()->append(mask);
            }
            else
            {
                unsigned int mask = 0;
                for (int i = 0; i < culler->getNumCascades(); i++)
                {
                    if (cascades[i].visible && culler->getCascade(i).isBoxInside(&cascades[i].planes, mn, mx))
                        mask |= 1 << i;
                }
                if (mask == 0)
                    return true;
                cascadeMasks->getImplementation()->append(mask);
            }
            if (!output->append(object))
                return false;
        }
        else if (!output->append(object))
            return false;
        return true;
    }

    class Query
    {
    public:
        enum ErrorCode
        {
            ERROR_OK = 0,
            ERROR_OUT_OF_MEMORY = 2,
            ERROR_INVALID_ARGUMENT = 3,
            ERROR_NO_TOME = 6
        };

        ErrorCode queryStaticShadowCasters(const ShadowCuller& shadowCuller, IndexList& casters, const ObjectDistanceParams* distanceParams, int job, int jobs, IndexList* cascadeMasks);

    private:
        QueryState* getState() { return alignPointer<QueryState>(this, 8); }

        uint64_t m_storage[16];
    };

    // src: 0x1428b5920 (the name of the function is our guess)
    Query::ErrorCode Query::queryStaticShadowCasters(const ShadowCuller& shadowCuller, IndexList& casters, const ObjectDistanceParams* distanceParams, int job, int jobs, IndexList* cascadeMasks)
    {
        QueryContext context(getState(), 0);
        if (!context.hasTome())
            return ERROR_NO_TOME;
        if (job < 0 || job >= jobs)
            return ERROR_INVALID_ARGUMENT;

        const ImpShadowCuller* culler = shadowCuller.getImplementation();
        const Vector3 cameraPos = culler->getCameraPos();
        bool hasVisibility = false;
        CascadeState* cascades = 0;
        bool testCascades = false;
        if (cascadeMasks && !culler->getNumCascades())
            return ERROR_INVALID_ARGUMENT;
        if (culler->getNumCascades() && cascadeMasks)
        {
            testCascades = true;
            cascades = createCascades(context.getAllocator(), culler);
        }
        const bool nested = culler->isNested();

        ObjectIterator it(context, false, job, jobs);
        ArrayMapper* objectBounds = 0;
        if (!it.isSingle() && testCascades)
            objectBounds = new (context.getAllocator().allocate(sizeof(ArrayMapper), 0)) ArrayMapper(context, context.getState()->getTome()->getObjectBounds(), sizeof(AABB));

        UserList<int>* output = casters.getImplementation();
        output->count = 0;
        const ImpObjectDistanceParams* distances = distanceParams->getImplementation();
        const __m128 scaleSqr = SIMDLoadConst(ImpObjectDistanceParams::getScaleSqr(distances));
        const __m128 reference = SIMDLoadPoint(ImpObjectDistanceParams::getReferencePoint(distances, cameraPos));
        const Vector3 toCamera = -culler->getDirection();
        DirectionVisibility directionVisibility(toCamera);

        unsigned int* processed = 0;
        if (context.getState()->hasSeveralTomes())
        {
            const size_t size = ((context.getState()->getTome()->getNumObjects() + 31) >> 5) * sizeof(unsigned int);
            processed = (unsigned int*)context.getAllocator().allocate(size, 0);
            if (processed)
                memset(processed, 0, size);
        }

        ActivePlaneSet planes;
        while (it.getTomesLeft() || it.getRemaining())
        {
            if (it.getRemaining() == 0)
            {
                bool inside;
                do
                {
                    it.nextTome();
                    Vector3 lo;
                    Vector3 hi;
                    lo = it.getTome()->getBounds().mn;
                    hi = it.getTome()->getBounds().mx;
                    const __m128 mn = SIMDLoadPoint(lo);
                    const __m128 mx = SIMDLoadPoint(hi);
                    const Transformer& transformer = culler->getTransformer();
                    inside = transformer.frustumTestBounds(mn, mx);
                    if (inside)
                    {
                        transformer.computeActivePlaneSet(planes, 0, mn, mx);
                        if (testCascades)
                        {
                            bool any = false;
                            for (int i = 0; i < culler->getNumCascades(); i++)
                            {
                                culler->getCascade(i).computeActivePlaneSet(cascades[i].planes, 0, mn, mx);
                                cascades[i].visible = culler->getCascade(i).isBoxInside(&cascades[i].planes, mn, mx);
                                any = any || cascades[i].visible;
                            }
                            if (!any)
                                inside = false;
                        }
                    }
                } while (!inside && it.getTomesLeft());
                if (!inside)
                    break;
                if (it.getTomesLeft() == 0 && it.getRemaining() == 0)
                    break;

                const ImpTome* tome = it.getTome();
                hasVisibility = tome->hasAnyVisibility();
                if (hasVisibility)
                    directionVisibility.init(tome);
            }

            it.next();
            it.load();
            const int local = it.getLocal();
            const int object = it.getGlobal();
            if (processed && testBit(processed, object))
                continue;

            __m128 mn = SIMDLoadPoint(it.getBounds().mn);
            __m128 mx = SIMDLoadPoint(it.getBounds().mx);
            if (culler->getVisibleStaticObjs() && testBit(culler->getVisibleStaticObjs(), object))
            {
                if (!culler->hasNearPlane() || culler->isInFront(mn, mx))
                {
                    if (hasVisibility && !directionVisibility.isVisible(local))
                        continue;
                    if (processed)
                        setBit(processed, object);
                    if (!appendCaster(culler, cascades, objectBounds, cascadeMasks, output, testCascades, nested, object, mn, mx))
                        break;
                    continue;
                }
            }
            else if (it.hasDistances())
            {
                if (!isInRange(reference, it.getDistanceRange(), scaleSqr))
                    continue;
            }

            if (!culler->getTransformer().isBoxInside(&planes, mn, mx))
                continue;
            if (hasVisibility && !directionVisibility.isVisible(local))
                continue;
            if (culler->hasDepthMap() && !culler->testDepth(mn, mx))
                continue;
            if (processed)
                setBit(processed, object);
            if (!appendCaster(culler, cascades, objectBounds, cascadeMasks, output, testCascades, nested, object, mn, mx))
                break;
        }

        if (processed)
            context.getAllocator().deallocate(processed);
        if (objectBounds)
        {
            objectBounds->~ArrayMapper();
            context.getAllocator().deallocate(objectBounds);
        }
        context.getAllocator().deallocate(cascades);
        return output->isOverflowed() ? ERROR_OUT_OF_MEMORY : ERROR_OK;
    }
}
}   // namespace ns_Umbra_QueryExt_queryStaticShadowCasters
#pragma pop_macro("SIMDAdd")
#pragma pop_macro("SIMDBitwiseAnd")
#pragma pop_macro("SIMDBitwiseAnd32")
#pragma pop_macro("SIMDBitwiseAndNot")
#pragma pop_macro("SIMDBitwiseAndNot32")
#pragma pop_macro("SIMDBitwiseOr")
#pragma pop_macro("SIMDBitwiseOr32")
#pragma pop_macro("SIMDCompareEQ")
#pragma pop_macro("SIMDCompareGT")
#pragma pop_macro("SIMDCompareGT32")
#pragma pop_macro("SIMDFloatBitsToInt")
#pragma pop_macro("SIMDIntToFloatBits")
#pragma pop_macro("SIMDLoadConst")
#pragma pop_macro("SIMDMax")
#pragma pop_macro("SIMDMergeHigh")
#pragma pop_macro("SIMDMergeLow")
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

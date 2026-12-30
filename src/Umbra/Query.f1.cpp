// Functions of Umbra/Query in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <float.h>
#include <math.h>
#include <new>
#include <string.h>

// @f4 0x1428b3560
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
namespace ns_Umbra_Query_queryFrustumVisibility {
// Umbra occlusion runtime: the frustum query. The objects of all tomes that belong to one job are taken in order. A tome
// outside the frustum is skipped as a whole. Each object is tested against the frustum planes that cross its tome, its
// distance range and its visibility from the camera, and objects that cover too little of the view are dropped. The rest go to
// the output of the query with their distance and their contribution.
// Names that are not in the symbol map are our own, from what the code does; layouts are stand-ins from the uses in this
// function and in the functions around it.
// Q14: __forceinline marks the larger helpers that are inlined in this function in the game.

namespace Umbra
{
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
        __m128 s = SIMDAdd(SIMDReplicateX(p), SIMDReplicateY(p));
        s = SIMDAdd(s, SIMDReplicateZ(p));
        return SIMDAdd(s, SIMDReplicateW(p));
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

    // Coordinates on the low edge of the view: the edge itself for corners beyond it, the far edge for corners beyond that.
    inline __m128 clipLow(const __m128& p, const __m128& low, const __m128& inside) { return SIMDSelect(SIMDMinusOne(), SIMDSelect(SIMDOne(), p, inside), low); }

    // The same for the high edge.
    inline __m128 clipHigh(const __m128& p, const __m128& high, const __m128& inside) { return SIMDSelect(SIMDOne(), SIMDSelect(SIMDMinusOne(), p, inside), high); }

    inline __m128 combineMax(const __m128& x, const __m128& y)
    {
        __m128 low = SIMDMergeLow(x, y);
        __m128 high = SIMDMergeHigh(x, y);
        __m128 m = SIMDMax(low, high);
        return SIMDMax(m, SIMDMoveHighLow(m, m));
    }

    inline __m128 combineMin(const __m128& x, const __m128& y)
    {
        __m128 low = SIMDMergeLow(x, y);
        __m128 high = SIMDMergeHigh(x, y);
        __m128 m = SIMDMin(low, high);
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
    inline __m128 getDistanceSquared(__m128 point, __m128 mn, __m128 mx)
    {
        __m128 nearest = SIMDMin(mx, SIMDMax(mn, point));
        __m128 d = SIMDBitwiseAnd(SIMDSub(nearest, point), SIMDSet(-1, -1, -1, 0));
        return SIMDDot4(d, d);
    }

    // The bits of a float as an integer and back.
    // Q14: the bits have a name first here; returning them directly gives the same value.
    static inline unsigned int floatToBits(float f)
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
    static inline int getAbsoluteBits(float f) { return floatToBits(f) & 0x7fffffff; }
    // One for a negative float.
    static inline unsigned int getSignBit(const float& f) { return *(const unsigned int*)&f >> 31; }
    static inline float absolute(const float& f) { return (float)fabs(f); }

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
    inline __m128 SIMDLoadPoint(const Vector3& v)
    {
        __declspec(align(16)) Vector4 point;
        point.x = v.x;
        point.y = v.y;
        point.z = v.z;
        point.w = 1.0f;
        return SIMDLoadAligned(&point.x);
    }

    // Whether the scaled squared distance from a point to the box is at least the near limit and less than the far one.
    inline bool isInRange(__m128 point, const DistanceRange& range, __m128 scale)
    {
        __m128 mn = range.mn.load();
        __m128 mx = range.mx.load();
        __m128 distanceSquared = SIMDMultiply(getDistanceSquared(point, mn, mx), scale);
        __m128 tooFar = SIMDCompareGE(distanceSquared, SIMDReplicateW(mx));
        __m128 tooNear = SIMDCompareGT(SIMDReplicateW(mn), distanceSquared);
        return SIMDOrTestAny(tooFar, tooNear) == 0;
    }

    // Test and set one bit of a bit array.
    static inline bool testBit(const unsigned int* bits, int index) { return (bits[index >> 5] & (1u << (index & 31))) != 0; }
    static inline void setBit(unsigned int* bits, int index) { bits[index >> 5] |= 1 << (index & 31); }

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

        template <class T> const T& get(int index) const { return ((const T*)((const unsigned char*)base + offset))[index]; }
        bool isNull() const { return offset.isNull(); }
        const void* getPtr() const { return offset.getAddress(base); }
        DataArray getSubArray(int first, int n) const { return DataArray(base, Offset(offset + first * elementSize), elementSize, n); }
        int getCount() const { return count; }

        const void* base;
        Offset offset;
        int elementSize;
        int count;
    };

    // A bit field of a packed word.
    static inline unsigned int unpackBits(unsigned int word, int shift, int bits)
    {
        return (word >> shift) & ((1u << bits) - 1);
    }

    class ImpTome
    {
    public:
        bool hasVisibility() const { return (flags & 1) != 0; }
        bool hasDenseVisibility() const { return unpackBits(flags, 1, 1) != 0; }
        int getNumObjects() const { return numObjects; }
        const AABB& getBounds() const { return bounds; }
        DataArray getObjectBounds() const { return DataArray(this, objectBounds, sizeof(AABB), numObjects); }
        DataArray getObjectDistances() const { return DataArray(this, objectDistances, sizeof(DistanceRange), numObjects); }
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
            if (!external)
                return object;
            return external->getObjectMap(base).get<int>(object);
        }

        int index;
        const ExternalTile* external;
        const ImpTome* tome;
        const void* base;
        int clusterOffset;
        int unk24;
        uint64_t unk28;
    };

    struct QueryState
    {
        const ImpTome* getTome() const { return m_tome; }
        int getNumTomes() const { return m_collection ? m_collection->numTomes : 0; }
        // Q14: the collection has a name first; it is not needed for the result.
        bool isPartitioned() const { const ImpTomeCollection* collection = m_collection; return collection ? collection->partitioned : false; }
        void mapTome(MappedTome& mapped, int index);

        const ImpTome* m_tome;
        const ImpTomeCollection* m_collection;
    };

    class Transformer;

    class QueryContext
    {
    public:
        QueryContext(QueryState* state, unsigned int flags);
        ~QueryContext();

        QueryState* getState() const { return m_state; }
        bool hasTome() const { return m_state->getTome() != 0; }
        int getError() const { return m_error; }
        void visualizeFrustum(const Transformer& transformer, Vector4 color);

    private:
        QueryState* m_state;
        uint64_t unk08, unk10, unk18, unk20, unk28;
        uint32_t unk30;
        int m_error;
        unsigned int m_debugFlags;
        uint32_t unk3c;
        uint64_t unk40, unk48, unk50, unk58, unk60;
        int* m_stats;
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

        ObjectVisibility() : m_entries(0), m_indices(0), m_limits(0), m_stride(0) {}

        __forceinline void init(const ImpTome* tome)
        {
            m_entries = (const Entry*)tome->getVisibility().getAddress(tome);
            m_indices = (const unsigned int*)tome->getVisibilityIndices().getAddress(tome);
            m_limits = (const uint16_t*)tome->getVisibilityLimits().getAddress(tome);
            m_stride = tome->getVisibilityStride();
        }

        // Q14: through a pointer with a name; m_entries[object] is the same entry.
        const Entry& getEntry(int object) const { const Entry* entry = m_entries + object; return *entry; }

        static int getBitOffset(int first, int stride, int u, int v) { return (((v << 4) + u) * stride + first) << 2; }

        // The distance limit of an object in a cell of the cube, along the axis of the face; it is stored as the high half
        // of a float.
        // Q14: the bits have a name first; it is not needed for the result.
        float getLimit(const Entry& entry, const CubeCell& cell) const
        {
            const Entry::Face& face = entry.faces[cell.face];
            int bit = getBitOffset(face.first, m_stride, cell.uv.i, cell.uv.j);
            uint16_t index = (uint16_t)((m_indices[bit >> 5] >> (bit & 31)) & 15);
            const uint16_t* limits = m_limits + face.limits;
            const unsigned int bits = limits[index] << 16;
            return bitsToFloat(bits);
        }

        // Whether an object can be seen from a camera position, or along the direction of an orthographic view.
        __forceinline bool isVisible(int object, const Vector3& camera, const float& tolerance) const
        {
            const Entry& entry = getEntry(object);
            Vector3 toCamera = camera - entry.center;
            CubeCell cell = getCubeCell(toCamera);
            float limit = getLimit(entry, cell);
            const int axis = getFaceAxis(cell.face);
            return absolute(toCamera[axis]) < limit + tolerance;
        }

        __forceinline bool isVisible(int object, const CubeCell& cell, const Vector4& plane) const
        {
            const Entry& entry = getEntry(object);
            float distance = dot(plane, entry.center);
            float limit = getLimit(entry, cell);
            const int axis = getFaceAxis(cell.face);
            return limit > absolute(distance * plane[axis]);
        }

        // The bit offset of a cell, and whether an object has no distance limit in it.
        int getCellOffset(const CubeCell& cell) const { return ((cell.uv.j * 16 + cell.uv.i) * m_stride) * 4; }

        __forceinline bool isUnlimited(int object, int face, int cellOffset) const
        {
            const Entry& entry = getEntry(object);
            int bit = cellOffset + entry.faces[face].first * 4;
            uint16_t index = (uint16_t)((m_indices[bit >> 5] >> (bit & 31)) & 15);
            const uint16_t* limits = m_limits + entry.faces[face].limits;
            return limits[index] == 0x7f7f;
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
            _mm_prefetch((const char*)ptr, _MM_HINT_T0);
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
                m_tome = context.getState()->getTome();
                m_single = true;
            }
        }

        const ImpTome* getTome() const { return m_tome; }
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
            DataArray bounds = tome->getObjectBounds();
            DataArray distances = tome->getObjectDistances();
            if (!bounds.isNull())
                bounds = bounds.getSubArray(m_next, m_remaining);
            if (!distances.isNull())
                distances = distances.getSubArray(m_next, m_remaining);
            m_hasDistances = !distances.isNull();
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
                while (m_remaining == 0 && m_tomesLeft != 0);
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
        // Q14: the cell is cleared by its own constructor first and then assigned; only the assignment counts.
        DirectionVisibility(const CubeCell& cell) : m_offset(0), m_denseBits(0) { m_cell = cell; }

        __forceinline void init(const ImpTome* tome)
        {
            if (tome->hasDenseVisibility())
            {
                m_offset = ((m_cell.face * 16 + m_cell.uv.j) * 16 + m_cell.uv.i) * tome->getNumObjects();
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
                return testBit(m_denseBits, m_offset + object);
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

    // The frustum planes that cross a box, by increasing index.
    struct ActivePlaneSet
    {
        int count;
        int planes[22];
    };

    class ImpCameraTransform;
    class Visibility;
    class CameraTransform;

    class Transformer
    {
    public:
        Transformer(const ImpCameraTransform* camera, float accurateDistance, int a, int b, int c) { Umbra_Transformer_ctor_ImpCameraTransform(camera, accurateDistance, a, b, c); }

        // The constructor in the game. It has no name in the symbol map, so it is called by its address; what the last three
        // arguments select is not known.
        void Umbra_Transformer_ctor_ImpCameraTransform(const ImpCameraTransform* camera, float accurateDistance, int a, int b, int c);

        bool isOrtho() const { return m_ortho; }
        // Q14: a copy of the position, taken from the last coordinate to the first as in the game; the order does not matter
        // for the result.
        Vector3 getCameraPos() const
        {
            Vector3 position;
            position.z = m_cameraPos.z;
            position.y = m_cameraPos.y;
            position.x = m_cameraPos.x;
            return position;
        }
        Vector4 getViewPlane() const { return m_viewPlane; }
        // Against the view direction: from the scene towards the camera of an orthographic view.
        Vector3 getDirectionToCamera() const { return -Vector3(m_viewPlane.x, m_viewPlane.y, m_viewPlane.z); }
        const Vector4* getMatrix() const { return m_worldToClip; }
        __m128i getScissor() const { return m_scissor; }

        // The distance of the box corner that lies farthest inside a frustum plane.
        __m128 getPlaneDistance(int plane, __m128 mn, __m128 mx) const
        {
            __m128 corner = SIMDSelect(mn, mx, m_planeMasks[plane]);
            return SIMDDot4(corner, m_planes[plane]);
        }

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

            __m128 outside = SIMDBitwiseOr(SIMDCompareGT(mn, m_boundsMax), SIMDCompareLT(mx, m_boundsMin));
            __m128 zero = SIMDZero();
            __m128 nearest = zero;
            while (count >= 4)
            {
                int plane0 = *planes++;
                int plane1 = *planes++;
                int plane2 = *planes++;
                int plane3 = *planes++;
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
            return SIMDOrTestAny(SIMDCompareLT(nearest, zero), outside) == 0;
        }

        // The same for a set that is always given.
        // Q14: written out a second time instead of calling the function above. It compares with the two bounds in the other
        // order; the result is the same.
        __forceinline bool isBoxInside(const ActivePlaneSet& active, __m128 mn, __m128 mx) const
        {
            int count = active.count;
            const int* planes = active.planes;
            if (count == 0)
                return true;

            __m128 outside = SIMDBitwiseOr(SIMDCompareGT(m_boundsMin, mx), SIMDCompareGT(mn, m_boundsMax));
            __m128 zero = SIMDZero();
            __m128 nearest = zero;
            while (count >= 4)
            {
                int plane0 = *planes++;
                int plane1 = *planes++;
                int plane2 = *planes++;
                int plane3 = *planes++;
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
            return SIMDOrTestAny(SIMDCompareLT(nearest, zero), outside) == 0;
        }

        // src: symbol map, 0x1428b9130. Projects a box and clamps the pixel rectangle around it to the bounds; the
        // contribution is the part of the view it covers.
        // Q14: exact where it is inlined into this function; the bounds come as a vector here but as a Vector4i in the symbol, so
        // a separate copy of it is not the game's.
        __forceinline void transformBox(Vector4i& rect, __m128 mn, __m128 mx, bool clip, const __m128i& bounds, float& contribution) const
        {
            const Vector4* rows = getMatrix();
            // Q14: a second name for the low corner; it is not needed for the result.
            __m128 a = mn;
            __m128 d = SIMDSub(mx, a);
            __m128 dx = SIMDMultiply(SIMDReplicateX(d), rows[0].load());
            __m128 dy = SIMDMultiply(SIMDReplicateY(d), rows[1].load());
            __m128 dz = SIMDMultiply(SIMDReplicateZ(d), rows[2].load());
            __m128 base = SIMDAdd(SIMDMultiply(SIMDReplicateX(a), rows[0].load()), SIMDAdd(SIMDMultiply(SIMDReplicateY(a), rows[1].load()), SIMDAdd(SIMDMultiply(SIMDReplicateZ(a), rows[2].load()), rows[3].load())));
            __m128 c1 = SIMDAdd(base, dx);
            __m128 c3 = SIMDAdd(c1, dy);
            __m128 c2 = SIMDAdd(base, dy);
            __m128 x0, y0, z0, w0;
            SIMDTranspose(x0, y0, z0, w0, base, c1, c3, c2);
            __m128 x1 = SIMDAdd(SIMDReplicateX(dz), x0);
            __m128 y1 = SIMDAdd(SIMDReplicateY(dz), y0);
            __m128 w1 = SIMDAdd(SIMDReplicateW(dz), w0);
            __m128 rcp0 = SIMDSafeReciprocal(w0);
            __m128 rcp1 = SIMDSafeReciprocal(w1);
            __m128 px0 = SIMDMultiply(x0, rcp0);
            __m128 py0 = SIMDMultiply(y0, rcp0);
            __m128 px1 = SIMDMultiply(x1, rcp1);
            __m128 py1 = SIMDMultiply(y1, rcp1);
            __m128 screen;
            __m128 smallest = SIMDMin(w0, w1);
            if (clip && SIMDCompareGTTestAny(SIMDZero(), smallest))
            {
                ClipMasks masks0;
                ClipMasks masks1;
                getClipMasks(x0, y0, w0, masks0);
                getClipMasks(x1, y1, w1, masks1);
                __m128 inX0 = SIMDBitwiseAnd(masks0.left, masks0.right);
                __m128 inY0 = SIMDBitwiseAnd(masks0.bottom, masks0.top);
                __m128 inX1 = SIMDBitwiseAnd(masks1.left, masks1.right);
                __m128 inY1 = SIMDBitwiseAnd(masks1.bottom, masks1.top);
                __m128 lowX0 = clipLow(px0, masks0.left, inX0);
                __m128 lowX1 = clipLow(px1, masks1.left, inX1);
                __m128 lowY0 = clipLow(py0, masks0.bottom, inY0);
                __m128 lowY1 = clipLow(py1, masks1.bottom, inY1);
                __m128 minXY = combineMin(SIMDMin(lowX0, lowX1), SIMDMin(lowY0, lowY1));
                __m128 highX0 = clipHigh(px0, masks0.right, inX0);
                __m128 highX1 = clipHigh(px1, masks1.right, inX1);
                __m128 highY0 = clipHigh(py0, masks0.top, inY0);
                __m128 highY1 = clipHigh(py1, masks1.top, inY1);
                __m128 maxXY = combineMax(SIMDMax(highX0, highX1), SIMDMax(highY0, highY1));
                screen = SIMDMoveLowHigh(minXY, maxXY);
            }
            else
                screen = getMinMaxXY(px0, px1, py0, py1);
            __m128 clamped = SIMDMax(SIMDMin(screen, SIMDOne()), SIMDMinusOne());
            __m128 size = SIMDSub(SIMDMoveHighLow(clamped, clamped), clamped);
            _mm_store_ss(&contribution, SIMDMultiply(size, SIMDReplicateY(size)));
            contribution *= 0.25f;
            __m128 scaled = SIMDMultiply(SIMDLoadConst(32.0f), screen);
            __m128i pixels = SIMDFloatToInt32(SIMDAdd(scaled, SIMDSet(32.0f, 32.0f, 32.999996185302734f, 32.999996185302734f)));
            _mm_store_si128((__m128i*)&rect, clampRect(pixels, bounds));
        }

        // Collects the planes of a set that a box is not fully inside of, and tells whether there are any.
        bool computeActivePlaneSet(ActivePlaneSet& active, const ActivePlaneSet* planes, __m128 mn, __m128 mx) const;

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
        __m128 m_planes[22];
        __m128 m_planeMasks[22];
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
        __m128 m_boundsMin;
        __m128 m_boundsMax;
        uint64_t unk550, unk558;
        uint8_t unk560;
        bool m_ortho;
        __m128i m_scissor;
        uint64_t unk580, unk588;
    };

    class VisibilityResult
    {
    public:
        VisibilityResult(QueryContext& query, const Visibility& visibility, const Transformer& transformer, bool merge) { Umbra_VisibilityResult_ctor(query, visibility, transformer, merge); }
        ~VisibilityResult() { Umbra_VisibilityResult_dtor(); }

        // The constructor and the destructor in the game, called by their addresses: the symbol map has the constructor with
        // struct where this file has class, and it has no name for the destructor.
        void Umbra_VisibilityResult_ctor(QueryContext& query, const Visibility& visibility, const Transformer& transformer, bool merge);
        void Umbra_VisibilityResult_dtor();

        bool hasObjects() const { return objects || objectMask; }
        UserList<int>* getObjects() const { return objects; }
        unsigned int* getProcessedObjects() const { return processedObjects; }
        unsigned int* getObjectMask() const { return objectMask; }
        UserList<float>& getDistances() { return distances; }
        UserList<float>& getContributions() { return contributions; }

        // Adds an object unless it was found before.
        __forceinline void addObject(int object)
        {
            unsigned int& word = processedObjects[object >> 5];
            _mm_prefetch((const char*)&word, _MM_HINT_T0);
            // Q14: the number of the bit has a name first; it is not needed for the result.
            const int bit = object & 31;
            unsigned int mask = 1u << bit;
            if (word & mask)
                return;
            word |= mask;
            if (objects)
                objects->append(object);
            if (objectMask)
                setBit(objectMask, object);
        }

    private:
        QueryContext* context;
        UserList<int>* objects;
        UserList<int>* clusters;
        unsigned int* processedObjects;
        unsigned int* objectMask;
        unsigned int* clusterMask;
        void* depth;
        void* depthMerge;
        uint64_t unk40;
        UserList<float> distances;
        UserList<float> contributions;
        uint64_t unk68;
    };

    // Q14: INFERRED: the switch and the class are our own stand-ins for something that was compiled out of the game; see their
    // use at the end of the query. The switch is off, so the class is never used.
    static const bool s_traceQueries = false;

    // Writes the arguments of a query to a log, and the end of the query when it goes out of scope.
    class QueryTrace
    {
    public:
        QueryTrace();
        ~QueryTrace();

        void writeArguments(const unsigned int& flags, const int& job, const int& jobs);
    };

    class Query
    {
    public:
        enum ErrorCode
        {
            ERROR_OK = 0,
            ERROR_INVALID_ARGUMENT = 3,
            ERROR_NO_TOME = 6
        };

        enum QueryFlags
        {
            QUERY_IGNORE_VISIBILITY = 0x8,
            DEBUG_FRUSTUM = 0x200
        };

        ErrorCode queryFrustumVisibility(unsigned int flags, const Visibility& visibility, const CameraTransform& camera, float accurateDistance, const ObjectDistanceParams* distanceParams, int job, int jobs);

    private:
        QueryState* getState() { return alignPointer<QueryState>(this, 8); }

        uint64_t m_storage[16];
    };

    // src: class Umbra::Query and its ErrorCode from queryPortalVisibility 0x1428b5430 in the symbol map. This function has no
    // name there: its name and the names of its parameters are our own, after that query, which begins with the same kinds of
    // parameters.
    Query::ErrorCode Query::queryFrustumVisibility(unsigned int flags, const Visibility& visibility, const CameraTransform& camera, float accurateDistance, const ObjectDistanceParams* distanceParams, int job, int jobs)
    {
        QueryContext context(getState(), flags);
        if (!context.hasTome())
            return ERROR_NO_TOME;
        if (jobs < 1 || jobs > 16 || job < 0 || job >= jobs)
            return ERROR_INVALID_ARGUMENT;

        Transformer transformer(alignPointer<const ImpCameraTransform>(&camera, 4), accurateDistance, 0, 1, 0);
        if (flags & DEBUG_FRUSTUM)
            context.visualizeFrustum(transformer, Vector4(1.0f, 1.0f, 0.0f, 1.0f));

        {
            VisibilityResult output(context, visibility, transformer, false);
            const float minContribution = ImpObjectDistanceParams::getMinContribution(distanceParams->getImplementation());
            const bool needsContribution = minContribution > 0.0f || !output.getContributions().isNull();
            const __m128i scissor = transformer.getScissor();

            if (output.hasObjects())
            {
                const Vector3 cameraPos(transformer.getCameraPos());
                // Q14: declared first and then assigned; an initializer would give the same point.
                Vector3 referencePoint;
                referencePoint = ImpObjectDistanceParams::getReferencePoint(distanceParams->getImplementation(), cameraPos);
                const __m128 reference = SIMDLoadPoint(referencePoint);
                const __m128 scaleSqr = SIMDLoadConst(ImpObjectDistanceParams::getScaleSqr(distanceParams->getImplementation()));
                const bool ortho = transformer.isOrtho();
                const Vector3 orthoToCamera(transformer.getDirectionToCamera());

                const ActivePlaneSet* parentPlanes = 0;
                ActivePlaneSet rootPlanes;
                ActivePlaneSet planes;
                planes.count = 0;
                const bool testVisibility = !(flags & QUERY_IGNORE_VISIBILITY);
                bool hasVisibility = false;

                const QueryState* state = context.getState();
                if (state->getNumTomes() > 1)
                {
                    const AABB& bounds = state->getTome()->getBounds();
                    const __m128 mn = SIMDLoadPoint(bounds.mn);
                    const __m128 mx = SIMDLoadPoint(bounds.mx);
                    transformer.computeActivePlaneSet(rootPlanes, 0, mn, mx);
                    parentPlanes = &rootPlanes;
                }

                const bool ignoreDistance = distanceParams && distanceParams->getDistanceScale() == 0.0f;

                ObjectVisibility objectVisibility;
                CubeCell cell;
                ObjectIterator it(context, false, job, jobs);
                while (it.getTomesLeft() || it.getRemaining())
                {
                    if (it.getRemaining() == 0)
                    {
                        __m128 mn;
                        __m128 mx;
                        bool inside;
                        do
                        {
                            it.nextTome();
                            mn = SIMDLoadPoint(it.getTome()->getBounds().mn);
                            mx = SIMDLoadPoint(it.getTome()->getBounds().mx);
                            inside = transformer.isBoxInside(parentPlanes, mn, mx);
                        } while (!inside && it.getTomesLeft());
                        if (!inside)
                            break;

                        transformer.computeActivePlaneSet(planes, 0, mn, mx);
                        if (it.getTomesLeft() == 0 && it.getRemaining() == 0)
                            break;

                        const ImpTome* tome = it.getTome();
                        if (testVisibility)
                        {
                            hasVisibility = tome->hasVisibility();
                            if (hasVisibility)
                                objectVisibility.init(tome);
                            cell = getCubeCell(orthoToCamera);
                        }

                        // Without any test per object the visibility bits decide alone.
                        if (planes.count == 0 && (hasVisibility || tome->hasDenseVisibility()) && ortho &&
                            (!it.hasDistances() || ignoreDistance) && output.getDistances().isNull() && !needsContribution)
                        {
                            DirectionVisibility directionVisibility(cell);
                            directionVisibility.init(tome);
                            while (it.getRemaining())
                            {
                                it.next();
                                if (directionVisibility.isVisible(it.getLocal()))
                                    output.addObject(it.getGlobal());
                            }
                            continue;
                        }
                    }

                    it.next();
                    it.load();
                    const int local = it.getLocal();
                    const int object = it.getGlobal();
                    const unsigned int mask = 1u << (object & 31);
                    unsigned int& word = output.getProcessedObjects()[object >> 5];
                    if (word & mask)
                        continue;

                    const __m128 mn = SIMDLoadPoint(it.getBounds().mn);
                    const __m128 mx = SIMDLoadPoint(it.getBounds().mx);
                    if (!transformer.isBoxInside(planes, mn, mx))
                        continue;

                    if (it.hasDistances() && !ignoreDistance)
                    {
                        if (!isInRange(reference, it.getDistanceRange(), scaleSqr))
                            continue;
                    }

                    if (hasVisibility)
                    {
                        if (!ortho)
                        {
                            if (!objectVisibility.isVisible(local, cameraPos, 0.0f))
                                continue;
                        }
                        else if (!objectVisibility.isVisible(local, cell, transformer.getViewPlane()))
                            continue;
                    }

                    float contribution = 1.0f;
                    if (needsContribution)
                    {
                        __declspec(align(16)) Vector4i rect;
                        transformer.transformBox(rect, mn, mx, true, scissor, contribution);
                        if (contribution < minContribution)
                            continue;
                    }

                    word |= mask;
                    if (output.getObjects())
                        output.getObjects()->append(object);
                    if (output.getObjectMask())
                        setBit(output.getObjectMask(), object);
                    if (!output.getDistances().isNull())
                    {
                        __m128 lo = SIMDLoad(it.hasDistances() ? &it.getDistanceRange().mn.x : &it.getBounds().mn.x);
                        __m128 hi = SIMDLoad(it.hasDistances() ? &it.getDistanceRange().mx.x : &it.getBounds().mx.x);
                        float distance;
                        _mm_store_ss(&distance, getDistanceSquared(reference, lo, hi));
                        output.getDistances().append(distance);
                    }
                    if (!output.getContributions().isNull())
                        output.getContributions().append(contribution);
                }
            }
        }
        // Q14: INFERRED: this block never runs in this build and is not needed for the result. The game's exception table for this
        // function has three states: one for the query context, one for the query output, and a third one that follows the
        // output while only the context is alive. The third has no cleanup and no code shows an object for it, so something was
        // compiled out at this place. What it was is not known. That it was a trace, and that it took these arguments by
        // reference, is our guess: the game keeps these three arguments in memory, as if something had taken their addresses.
        // Without this block the compiled function is not the same as the game's (exception table and code).
        if (s_traceQueries)
        {
            QueryTrace trace;
            trace.writeArguments(flags, job, jobs);
        }

        return (ErrorCode)context.getError();
    }
}
}   // namespace ns_Umbra_Query_queryFrustumVisibility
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

// @f4 0x1428b5430
namespace ns_Umbra_Query_queryPortalVisibility {
namespace Umbra {

class Vector3 {
public:
    float x, y, z;
};

class Vector4 {
public:
    Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    // Q14: Copy each component of the frustum color.
    Vector4(const Vector4& v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    float x, y, z, w;
};

// Q14: Store the six bounds in min/max coordinate order.
struct AABB {
    AABB()
    {
        minX = FLT_MAX;
        minY = FLT_MAX;
        minZ = FLT_MAX;
        maxX = -FLT_MAX;
        maxY = -FLT_MAX;
        maxZ = -FLT_MAX;
    }
    float minX, minY, minZ, maxX, maxY, maxZ;
};

class Visibility;
class CameraTransform;
class ObjectDistanceParams;

// Q14: Pass the optional distance settings by a non-owning handle.
// The public declaration is inferred. The handle carries just the settings pointer.
struct DistanceParams {
    const ObjectDistanceParams* ptr;
    operator const ObjectDistanceParams*() const { return ptr; }
};

static_assert(sizeof(DistanceParams) == sizeof(const ObjectDistanceParams*), "distance settings handle");

struct PortalOptions {
    PortalOptions(const unsigned int& flags, const float& threshold)
        : flags(flags), threshold(threshold) {}

    const unsigned int& flags;
    const float& threshold;
};

class Query {
public:
    enum ErrorCode {
        ERROR_OK = 0,
        ERROR_OUT_OF_MEMORY = 2,
        ERROR_INVALID_ARGUMENT = 3,
        ERROR_NO_TOME = 6
    };
    enum Flags {
        IGNORE_CAMERA_POSITION = 2,
        REFERENCE_MODE = 4,
        IGNORE_OBJECTS = 8,
        DEBUG_VISUALIZE_BUFFER = 0x40,
        DEBUG_VISUALIZE_FRUSTUM = 0x200
    };
    ErrorCode queryPortalVisibility(unsigned int flags, Visibility& visibility, const CameraTransform& camera,
                                    float distance, float threshold, DistanceParams distances,
                                    int jobIndex, int numJobs, int gridWidth);
};

template <class Impl, class Storage>
Impl* implementation(Storage* storage)
{
    if (!storage)
        return 0;
    const uintptr_t mask = __alignof(Impl) - 1;
    return reinterpret_cast<Impl*>((reinterpret_cast<uintptr_t>(storage) + mask) & ~mask);
}

class StackAlloc {
public:
    void* allocate(size_t size, const char* description);
    void deallocate(void* ptr);
    StackAlloc* parent;
    void* begin;
    void* end;
    void* current;
    size_t available;
};

struct QueryState {
    const void* tome;
    void* stateData[7];
    void* debugRenderer;
};

class Transformer;
struct QueryContext {
    QueryContext(QueryState* state, unsigned int flags);
    ~QueryContext();
    void visualizeFrustum(const Transformer& transformer, Vector4 color);

    QueryState* state;
    StackAlloc stack;
    int queryStatus;
    Query::ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    void* tagManager;
    void* tagStorage;
    void* debugRenderer;
    void* debugData;
};

class ImpCameraTransform {
public:
    float matrix[4][4];
    unsigned char transformData[0x174];
    bool separate;
};

class Transformer {
public:
    void Umbra_Transformer_ctor_ImpCameraTransform(const ImpCameraTransform& camera, float distance, int jobIndex, int numJobs, int gridWidth);
    unsigned char projection[0x4a0];
    Vector3 cameraPosition;
    unsigned char frustum[0xe4];
};

class ImpObjectDistanceParams {
public:
    float scale;
};

class OcclusionBuffer;
class __declspec(align(16)) ImpOcclusionBuffer {
public:
    void visualizeHull(QueryContext& context);
};
class ImpVisibility {
public:
    void* objects;
    void* clusters;
    OcclusionBuffer* buffer;
};

// The output record is shared by the culler and the reference ray tracer.
struct QueryOutput {
    QueryOutput(QueryContext* context, Visibility& visibility, Transformer& transformer, bool portal)
    {
        Umbra_VisibilityResult_ctor(context, visibility, transformer, portal);
    }
    ~QueryOutput() { Umbra_VisibilityResult_dtor(); }
    void Umbra_VisibilityResult_ctor(QueryContext* context, Visibility& visibility, Transformer& transformer, bool portal);
    void Umbra_VisibilityResult_dtor();

    QueryContext* context;
    void* objects;
    void* clusters;
    void* distances;
    void* contributions;
    void* objectMask;
    void* clusterMask;
    void* buffer;
    int count;
    void* objectStorage;
    void* clusterStorage;
    void* distanceStorage;
    void* contributionStorage;
    void* maskStorage;
};

static_assert(sizeof(QueryOutput) == 0x70, "visibility output");

class PortalCuller {
public:
    ~PortalCuller();
    unsigned int execute(QueryOutput* output, bool objects, bool ignoreCamera, void* bounds, int startCell);
    static const size_t StorageSize = 0x1ca0;
};
class Umbra_PortalCuller_ctor_ : public PortalCuller {
public:
    Umbra_PortalCuller_ctor_(QueryContext* context, const Transformer& transformer, float threshold,
                              const ImpObjectDistanceParams* params, int cells, int portals);
};
class PortalRayTracer {
public:
    ~PortalRayTracer();
    Query::ErrorCode execute(QueryOutput* output);
    static const size_t StorageSize = 0x11a0;
};
class Umbra_PortalRayTracer_ctor_ : public PortalRayTracer {
public:
    Umbra_PortalRayTracer_ctor_(QueryContext* context, const Vector3& camera,
                                 const ImpObjectDistanceParams* params, const Transformer& transformer);
};

// src: inferred from the visibility output, transformer and PortalCuller::execute
Query::ErrorCode Query::queryPortalVisibility(unsigned int flags, Visibility& visibility, const CameraTransform& camera,
                                               float distance, float threshold, DistanceParams distances,
                                               int jobIndex, int numJobs, int gridWidth)
{
    // Q14: Keep separate snapshots of the caller options while running the query.
    const unsigned int queryFlags = flags;
    const float portalThreshold = threshold;
    const ObjectDistanceParams* parameters = distances;
    const PortalOptions& options = PortalOptions(queryFlags, portalThreshold);
    QueryContext context(implementation<QueryState>(this), options.flags);
    if (!context.state->tome)
        return ERROR_NO_TOME;
    if (numJobs < 1 || numJobs > 16 || jobIndex < 0 || jobIndex >= numJobs ||
        gridWidth < 0 || gridWidth > 4 || (gridWidth && (numJobs % gridWidth || numJobs / gridWidth > 4)))
        return ERROR_INVALID_ARGUMENT;

    const ImpCameraTransform* transform = implementation<const ImpCameraTransform>(&camera);
    const float (&matrix)[4][4] = transform->matrix;
    if (!transform->separate && matrix[0][0] == matrix[1][1] && matrix[1][1] == matrix[2][2] &&
        matrix[0][1] == 0.f && matrix[0][2] == 0.f && matrix[1][2] == 0.f &&
        matrix[1][0] == 0.f && matrix[2][0] == 0.f && matrix[2][1] == 0.f) {
        context.error = ERROR_INVALID_ARGUMENT;
        return context.error;
    }
    Transformer transformer;
    transformer.Umbra_Transformer_ctor_ImpCameraTransform(*transform, distance, jobIndex, numJobs, gridWidth);
    if (options.flags & DEBUG_VISUALIZE_FRUSTUM)
        context.visualizeFrustum(transformer, Vector4(1.f, 1.f, 0.f, 1.f));

    {
        QueryOutput output(&context, visibility, transformer, true);
        if (context.error != ERROR_OK)
            return context.error;
        if (!(options.flags & REFERENCE_MODE)) {
            AABB bounds;
            PortalCuller* culler = new (context.stack.allocate(PortalCuller::StorageSize, 0))
                Umbra_PortalCuller_ctor_(&context, transformer, options.threshold,
                    implementation<const ImpObjectDistanceParams>(parameters), 1024, 4096);
            if (!culler)
                return ERROR_OUT_OF_MEMORY;
            if (context.error == ERROR_OK)
                context.error = static_cast<ErrorCode>(culler->execute(&output, !(options.flags & IGNORE_OBJECTS),
                    (options.flags & IGNORE_CAMERA_POSITION) != 0, &bounds, -1));
            culler->~PortalCuller();
            context.stack.deallocate(culler);
        } else {
            PortalRayTracer* tracer = new (context.stack.allocate(PortalRayTracer::StorageSize, 0))
                Umbra_PortalRayTracer_ctor_(&context, transformer.cameraPosition,
                    implementation<const ImpObjectDistanceParams>(parameters), transformer);
            if (!tracer)
                return ERROR_OUT_OF_MEMORY;
            context.error = tracer->execute(&output);
            tracer->~PortalRayTracer();
            context.stack.deallocate(tracer);
        }
    }
    if (context.error == ERROR_OK && context.state->debugRenderer && (context.flags & DEBUG_VISUALIZE_BUFFER)) {
        OcclusionBuffer* buffer = implementation<ImpVisibility>(&visibility)->buffer;
        if (buffer)
            implementation<ImpOcclusionBuffer>(buffer)->visualizeHull(context);
    }
    return context.error;
}
}
}   // namespace ns_Umbra_Query_queryPortalVisibility

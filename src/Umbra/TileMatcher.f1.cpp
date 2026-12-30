// Functions of Umbra/TileMatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <float.h>
#include <limits.h>

// @f4 0x1428eeea0
#pragma push_macro("BUILD_PORTAL_LINK")
#pragma push_macro("SIMDCompareGT32")
#pragma push_macro("SIMDMax32")
#pragma push_macro("SIMDMin32")
#pragma push_macro("SIMDSelect32")
#pragma push_macro("SIMDStoreAligned32")
#pragma push_macro("UMBRA_ALIGNED")
#pragma push_macro("UMBRA_ASSERT")
#pragma push_macro("UMBRA_ATTRIBUTE_ALIGNED")
#pragma push_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma push_macro("UMBRA_BIT_DWORD")
#pragma push_macro("UMBRA_BIT_IDX")
#pragma push_macro("UMBRA_FORCE_INLINE")
#pragma push_macro("UMBRA_INLINE")
#pragma push_macro("getFaceAxis")
#pragma push_macro("getFaceDirection")

namespace Umbra
{

typedef uint8_t  UINT8;
typedef uint32_t UINT32;
typedef int32_t  INT32;

#define UMBRA_FORCE_INLINE __forceinline
#define UMBRA_INLINE __inline
#define UMBRA_ASSERT(x) ((void)0)
#define UMBRA_ALIGNED(X) __declspec(align(X))
#define UMBRA_ATTRIBUTE_ALIGNED(X,T) UMBRA_ALIGNED(X) T
#define UMBRA_ATTRIBUTE_ALIGNED16(T) UMBRA_ALIGNED(16) T

template <class T> static inline const T& min2 (const T& a, const T& b) { return a<=b ? a : b; }
template <class T> static inline const T& max2 (const T& a, const T& b) { return a>=b ? a : b; }

class Allocator;

class Base
{
public:
    Base(Allocator* heap = 0) : m_heap(heap) {}
protected:
    Allocator* m_heap;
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
    UMBRA_FORCE_INLINE bool operator==(const Vector2i& v) const { return (i == v.i && j == v.j); }
    UMBRA_FORCE_INLINE bool operator!=(const Vector2i& v) const { return !(i == v.i && j == v.j); }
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
    enum Corner
    {
        MINX_MINY = 0,
        MAXX_MINY = 1,
        MINX_MAXY = 2,
        MAXX_MAXY = 3
    };
    enum Empty { NO_INIT };

    UMBRA_FORCE_INLINE RectBase(Empty) : m_min(VectorT::NO_INIT), m_max(VectorT::NO_INIT) {}
    UMBRA_FORCE_INLINE RectBase(void) : m_min(INT_MAX, INT_MAX), m_max(-INT_MAX, -INT_MAX) {}
    UMBRA_FORCE_INLINE RectBase(const RectBase& s) : m_min(s.m_min), m_max(s.m_max) {}
    UMBRA_FORCE_INLINE RectBase(const VectorT& mn, const VectorT& mx) { set(mn, mx); }
    UMBRA_FORCE_INLINE RectBase& operator=(const RectBase& s) { m_min = s.m_min; m_max = s.m_max; return *this; }
    UMBRA_FORCE_INLINE void set(const VectorT& mn, const VectorT& mx) { m_min = mn; m_max = mx; }
    UMBRA_FORCE_INLINE void setMin(int i, Elem f) { m_min[i] = f; }
    UMBRA_FORCE_INLINE void setMax(int i, Elem f) { m_max[i] = f; }
    UMBRA_FORCE_INLINE const VectorT& getMin(void) const { return m_min; }
    UMBRA_FORCE_INLINE const VectorT& getMax(void) const { return m_max; }
    UMBRA_FORCE_INLINE Elem getMaxAxisLength(void) const
    {
        Elem x = m_max[0] - m_min[0];
        Elem y = m_max[1] - m_min[1];
        return max2(x, y);
    }
    UMBRA_FORCE_INLINE bool intersectsWithArea(const RectBase& s) const
    {
        return (m_min.i < s.m_max.i && m_min.j < s.m_max.j &&
                m_max.i > s.m_min.i && m_max.j > s.m_min.j);
    }
    UMBRA_FORCE_INLINE bool operator==(const RectBase& s) const { return m_min == s.m_min && m_max == s.m_max; }
    UMBRA_FORCE_INLINE void split(int axis, Elem split, RectBase& left, RectBase& right) const
    {
        left = *this;
        left.setMax(axis, split);
        right = *this;
        right.setMin(axis, split);
    }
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
    UMBRA_FORCE_INLINE const Vector3& getMin(void) const { return m_min; }
    UMBRA_FORCE_INLINE const Vector3& getMax(void) const { return m_max; }
    UMBRA_FORCE_INLINE Vector3 getDimensions(void) const
    {
        return Vector3(m_max.x - m_min.x, m_max.y - m_min.y, m_max.z - m_min.z);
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
    bool operator!(void) const { return !m_ofs; }
    int getCount(void) const { return m_count; }
    template <class T> void getElem(T& elem, int idx) const
    {
        const void* addr = m_ofs.getAddrNoCheck(m_base);
        elem = *((const T*)addr + idx);
    }
    const void* m_base;
    DataPtr m_ofs;
    int m_elemSize;
    int m_count;
};

class KDTree;

int Umbra_KDTree_rank(const KDTree* tree, int idx);

class KDTree
{
public:
    enum Split
    {
        SPLIT_X = 0,
        SPLIT_Y = 1,
        SPLIT_Z = 2,
        LEAF    = 3
    };

    UMBRA_INLINE int getLeafIdx(int idx) const { return idx - Umbra_KDTree_rank(this, idx); }
    UMBRA_INLINE int getRightChildIdx(int idx) const { return Umbra_KDTree_rank(this, idx) << 1; }
    UMBRA_INLINE int getLeftChildIdx(int idx) const { return getRightChildIdx(idx) - 1; }

    UMBRA_INLINE bool isNonMedianSplit(int idx) const
    {
        return idx < m_splitValues.getCount();
    }

    UMBRA_INLINE float getNonMedianSplit(int idx) const
    {
        float f;
        m_splitValues.getElem(f, idx);
        return f;
    }

    UMBRA_INLINE Split getSplit(int idx) const
    {
        int dword = (idx << 1) >> 5;
        int offset = (idx << 1) & 0x1f;
        return (Split)((m_data[dword] >> offset) & 0x3);
    }

private:
    int rank(int idx) const;

    UINT32          m_numNodes;
    const UINT32*   m_data;
    const UINT32*   m_lut;
    DataArray       m_splitValues;
};

class RuntimeTomeGenerator
{
public:
    struct ExternalPortal
    {
        UINT32  link;
        UINT32  idx_z;
        Recti   rect;
        int     next;
    };
};

typedef RuntimeTomeGenerator::ExternalPortal ExternalPortal;

template<class T> class Array : public Base
{
public:
    UMBRA_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    UMBRA_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    UMBRA_FORCE_INLINE int getSize(void) const { return m_size; }
    bool pushBack(const T& element);

private:
    T*              m_data;
    int             m_allocated;
    int             m_size;
};

#define BUILD_PORTAL_LINK(face, outside, user, hierarchy, slot) ((face) << 29 | (outside) << 28 | (user) << 27 | (hierarchy) << 26 | (slot))

#define getFaceAxis(face)           ((Umbra::Axis)(((face) >> 1) & 3))
#define getFaceDirection(face)      ((face & 1))

enum Axis { AXIS_X = 0, AXIS_Y = 1, AXIS_Z = 2 };

typedef __m128  SIMDRegister;
typedef __m128i SIMDRegister32;
#define SIMDCompareGT32(a,b)        _mm_cmpgt_epi32(a,b)
#define SIMDSelect32(a,b,c)         _mm_or_si128(_mm_andnot_si128(c,a), _mm_and_si128(b,c))
#define SIMDMin32(a,b)              SIMDSelect32(a, b, SIMDCompareGT32(a,b))
#define SIMDMax32(a,b)              SIMDSelect32(b, a, SIMDCompareGT32(a,b))
#define SIMDStoreAligned32(a,dst)   _mm_store_si128((__m128i*)(dst), (a))

UMBRA_FORCE_INLINE SIMDRegister32 SIMDLoad32(int a, int b, int c, int d) { return _mm_set_epi32(d, c, b, a); }

UMBRA_FORCE_INLINE int SIMDCompareGTTestAny32(const SIMDRegister32& a, const SIMDRegister32& b)
{
    return _mm_movemask_epi8(SIMDCompareGT32(a, b));
}

#define UMBRA_BIT_IDX(x)            ((x) & 0x1F)
#define UMBRA_BIT_DWORD(x)          ((x) >> 5)

static UMBRA_FORCE_INLINE UINT32 unpackElem(const UINT32* bv, int idx, UINT32 width)
{
    UMBRA_ASSERT(width < 32);
    UINT32 dword = UMBRA_BIT_DWORD(idx);
    UINT32 shift = idx & 0x1F;
    UINT32 left = bv[dword] >> shift;
    UINT32 right = (bv[dword + 1] << (32 - shift)) & ~((1 << (31 - shift)) - 1);
    UINT32 mask = (1u << (UINT32)width) - 1u;
    return (left | right) & mask;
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

class TileMatcher
{
public:
    void matchTiles(int idxA, const Recti& rectA,
                    int idxB, const Recti& rectB);

private:
    Array<ExternalPortal>&                      m_portals;
    Array<int>&                                 m_heads;
    int                                         m_faceA;
    AABB                                        m_boundsA;

    KDTree&                                     m_treeA;
    const UINT32*                               m_mappingA;
    int                                         m_widthA;
    int                                         m_invalidA;

    KDTree&                                     m_treeB;
    const UINT32*                               m_mappingB;
    int                                         m_widthB;
    int                                         m_slotB;
    int                                         m_invalidB;

    float                                       m_portalExpand;
    int                                         m_faceAxes[3];

    TileMatcher& operator=(const TileMatcher&);
};

void TileMatcher::matchTiles(
                int _idxA, const Recti& _rectA,
                int _idxB, const Recti& _rectB)
{

    struct StackEntry
    {
        StackEntry() :
            rectA(Recti::NO_INIT),
            rectB(Recti::NO_INIT)
        {}

        void set(int pidxA, const Recti& prectA,
                 int pidxB, const Recti& prectB)
        {
            idxA   = pidxA;
            rectA  = prectA;
            idxB   = pidxB;
            rectB  = prectB;
        }

        Recti   rectA;
        Recti   rectB;
        int     idxA;
        int     idxB;
    };

    int        stackHead = 0;
    StackEntry stack[64];

    stack[stackHead++].set(_idxA, _rectA, _idxB, _rectB);

    while (stackHead > 0)
    {
        stackHead--;
        StackEntry UMBRA_ATTRIBUTE_ALIGNED16(current) = stack[stackHead];

        // Get splits for both nodes
        KDTree::Split splitA = m_treeA.getSplit(current.idxA);
        KDTree::Split splitB = m_treeB.getSplit(current.idxB);

        // Both nodes are leaves, generate a portal
        if (splitA == KDTree::LEAF && splitB == KDTree::LEAF)
        {
            int cellA = unpackElem(m_mappingA, m_treeA.getLeafIdx(current.idxA) * m_widthA, m_widthA);
            int cellB = unpackElem(m_mappingB, m_treeB.getLeafIdx(current.idxB) * m_widthB, m_widthB);

            // Ignore invalid cell (outside cell)

            if (cellA == m_invalidA || cellB == m_invalidB)
                continue;

            // Get common rectangle
            SIMDRegister32 rectMn,  rectMx;
            SIMDRegister32 rectMnB, rectMxB;
            loadSIMDRect(current.rectA, rectMn, rectMx);
            loadSIMDRect(current.rectB, rectMnB, rectMxB);

            rectMn = SIMDMax32(rectMn, rectMnB);
            rectMx = SIMDMin32(rectMx, rectMxB);

            if (SIMDCompareGTTestAny32(rectMn, rectMx))
                continue;

            // Figure out z
            UINT32 z     = getFaceDirection(m_faceA) * 65535;

            // Compute plink and idx_z for the portal
            UINT32 plink = BUILD_PORTAL_LINK(m_faceA, 0, 0, 0, m_slotB);
            UINT32 idx_z = (cellB << 16) | z;

            // Traverse previously generated portals for this cell
            // to see if there's already matching portal
            int idx = m_heads[cellA];
            while(idx)
            {
                if (m_portals[idx-1].link  == plink &&
                    m_portals[idx-1].idx_z == idx_z)
                {
                    SIMDRegister32 rectMnB, rectMxB;
                    loadSIMDRect(m_portals[idx-1].rect, rectMnB, rectMxB);

                    rectMn = SIMDMin32(rectMn, rectMnB);
                    rectMx = SIMDMax32(rectMx, rectMxB);

                    break;
                }
                idx = m_portals[idx-1].next;
            }

            if (idx)
            {
                // Combine with old portal
                storeSIMDRect(m_portals[idx-1].rect, rectMn, rectMx);
            } else
            {
                // Create new portal
                ExternalPortal extPortal;
                extPortal.link  = plink;
                extPortal.idx_z = idx_z;
                storeSIMDRect(extPortal.rect, rectMn, rectMx);
                extPortal.next  = m_heads[cellA];
                m_portals.pushBack(extPortal);

                m_heads[cellA] = m_portals.getSize(); // note +1, 0 means end
            }

            continue;
        }

        // Expand both A and B as special case

        if ((current.rectA == current.rectB) &&
            !m_treeA.isNonMedianSplit(current.idxA) &&
            !m_treeB.isNonMedianSplit(current.idxB))
        {
            if (splitA == splitB)
            {
                int rightChildA = m_treeA.getRightChildIdx(current.idxA);
                int leftChildA  = rightChildA - 1;
                int rectAxisA   = m_faceAxes[splitA];

                int rightChildB = m_treeB.getRightChildIdx(current.idxB);
                int leftChildB  = rightChildB - 1;

                int split = (current.rectA.getMin()[rectAxisA] + current.rectA.getMax()[rectAxisA]) / 2;

                Recti rectLeft, rectRight;
                current.rectA.split(rectAxisA, split, rectLeft, rectRight);

                stack[stackHead++].set(leftChildA,  rectLeft,  leftChildB,  rectLeft);
                stack[stackHead++].set(rightChildA, rectRight, rightChildB, rectRight);

                continue;
            }
            else if (splitA != KDTree::LEAF && splitB != KDTree::LEAF)
            {
                // unequal splits, practically never happens

                int rightChildA = m_treeA.getRightChildIdx(current.idxA);
                int leftChildA  = rightChildA - 1;
                int rectAxisA   = m_faceAxes[splitA];

                int rightChildB = m_treeB.getRightChildIdx(current.idxB);
                int leftChildB  = rightChildB - 1;
                int rectAxisB   = m_faceAxes[splitB];

                int splitA = (current.rectA.getMin()[rectAxisA] + current.rectA.getMax()[rectAxisA]) / 2;
                int splitB = (current.rectB.getMin()[rectAxisB] + current.rectB.getMax()[rectAxisB]) / 2;

                Recti rectLeftA, rectRightA;
                current.rectA.split(rectAxisA, splitA, rectLeftA, rectRightA);
                Recti rectLeftB, rectRightB;
                current.rectB.split(rectAxisB, splitB, rectLeftB, rectRightB);

                stack[stackHead++].set(leftChildA,  rectLeftA,
                                       leftChildB,  rectLeftB);
                stack[stackHead++].set(rightChildA, rectRightA,
                                       rightChildB, rectRightB);
                stack[stackHead++].set(leftChildA,  rectLeftA,
                                       rightChildB, rectRightB);
                stack[stackHead++].set(rightChildA, rectRightA,
                                       leftChildB,  rectLeftB);

                continue;
            }
        }

        // Node A, B or both are non-leaves.
        // Select which one to recurse into next.
        bool expandA = true;
        if (splitA != KDTree::LEAF && splitB != KDTree::LEAF)
        {
            // Both non-leaves: recurse into one with longer axis
            int aMax = current.rectA.getMaxAxisLength();
            int bMax = current.rectB.getMaxAxisLength();
            expandA = aMax >= bMax;
        } else
            // Only one of them is a leaf, choose the one that's not
            expandA = (splitA == KDTree::LEAF) ? false : true;

        if (expandA)
        {
            // If we chose to expand A
            int rightChild = m_treeA.getRightChildIdx(current.idxA);
            int leftChild  = rightChild - 1;
            int rectAxis   = m_faceAxes[splitA];

            // Get split position
            int split;
            if (m_treeA.isNonMedianSplit(current.idxA))
                split = (int)(((m_treeA.getNonMedianSplit(current.idxA) - m_boundsA.getMin()[splitA]) / m_boundsA.getDimensions()[splitA]) * 65535.f);
            else
                split = (current.rectA.getMin()[rectAxis] + current.rectA.getMax()[rectAxis]) / 2;

            // Get rectangles for left and right subtree
            Recti rectLeft, rectRight;
            current.rectA.split(rectAxis, split, rectLeft, rectRight);

            // Recurse into children
            if (rectLeft.intersectsWithArea(current.rectB))
                stack[stackHead++].set(leftChild,      rectLeft,
                                       current.idxB,   current.rectB);

            if (rectRight.intersectsWithArea(current.rectB))
                stack[stackHead++].set(rightChild,     rectRight,
                                       current.idxB,   current.rectB);
        }
        else
        {
            // If we chose to expand B

            int rightChild = m_treeB.getRightChildIdx(current.idxB);
            int leftChild  = rightChild - 1;
            int rectAxis   = m_faceAxes[splitB];

            int split;
            if (m_treeB.isNonMedianSplit(current.idxB))
                split = (int)(((m_treeB.getNonMedianSplit(current.idxB) - m_boundsA.getMin()[splitB]) / m_boundsA.getDimensions()[splitB]) * 65535.f);
            else
                split = (current.rectB.getMin()[rectAxis] + current.rectB.getMax()[rectAxis]) / 2;

            Recti rectLeft, rectRight;
            current.rectB.split(rectAxis, split, rectLeft, rectRight);

            if (current.rectA.intersectsWithArea(rectLeft))
                stack[stackHead++].set(current.idxA,   current.rectA,
                                       leftChild,      rectLeft);

            if (current.rectA.intersectsWithArea(rectRight))
                stack[stackHead++].set(current.idxA,   current.rectA,
                                       rightChild,     rectRight);
        }
    }
}

} // namespace Umbra
#pragma pop_macro("BUILD_PORTAL_LINK")
#pragma pop_macro("SIMDCompareGT32")
#pragma pop_macro("SIMDMax32")
#pragma pop_macro("SIMDMin32")
#pragma pop_macro("SIMDSelect32")
#pragma pop_macro("SIMDStoreAligned32")
#pragma pop_macro("UMBRA_ALIGNED")
#pragma pop_macro("UMBRA_ASSERT")
#pragma pop_macro("UMBRA_ATTRIBUTE_ALIGNED")
#pragma pop_macro("UMBRA_ATTRIBUTE_ALIGNED16")
#pragma pop_macro("UMBRA_BIT_DWORD")
#pragma pop_macro("UMBRA_BIT_IDX")
#pragma pop_macro("UMBRA_FORCE_INLINE")
#pragma pop_macro("UMBRA_INLINE")
#pragma pop_macro("getFaceAxis")
#pragma pop_macro("getFaceDirection")

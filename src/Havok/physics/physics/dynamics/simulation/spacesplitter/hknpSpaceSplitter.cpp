// Functions of Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "shared/AllocatorVtable.h"
#include "shared/HashSlot.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"

// @f4 0x141777140  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:29
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpSpaceSplitter_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// For each pair of grid cells (with 0 meaning "no cell" on that side), the index of the link between them; 0xff
// for no cell on either side.  src: reasoned; the symbol map does not name this table
extern unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];
// Splits the world into grid cells so the solver can run links between cells on several threads.
// src: PC_PDB_2019 0x141777140 (class, fields)
class hknpSpaceSplitter : public hkBaseObject {
public:
    // How the space is split.  src: PC_PDB_2019 (type name); values not needed here
    enum SpaceSplitterType {};
    // A pair of cells solved together.  src: PC_PDB_2019 (type name); fields src: reasoned
    struct Link {
        int m_cellA;
        int m_cellB;
    };
    // src: PC_PDB_2019 (bound name)
    hknpSpaceSplitter(SpaceSplitterType type);
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpSpaceSplitter();

    hkArray<Link, hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;    // +08
    hkPadSpu<unsigned int> m_type;                                                  // +18
    hkPadSpu<int> m_numGridCells;                                                   // +1C
    hkPadSpu<int> m_numLinks;                                                       // +20
};

// Keeps the type and fills the table of link indexes: cell pair (a, b) with a <= b gets b * (b + 1) / 2 + a.
// src: PC_PDB_2019 0x141777140
hknpSpaceSplitter::hknpSpaceSplitter(SpaceSplitterType type)
{
    m_type = type;
    for (int i = 0; i < 17; i++) {
        for (int j = 0; j < 17; j++) {
            unsigned char& entry = hknpSpaceSplitter_s_cellPairToLinkIdlookup[j][i];
            if (i == 0 && j == 0) {
                entry = 0xff;
            } else {
                int a = i - 1;
                int b = j - 1;
                if (i == 0) a = b;
                if (j == 0) b = a;
                if (a <= b) {
                    entry = (unsigned char)(((b + 1) * b >> 1) + a);
                } else {
                    entry = (unsigned char)(((a + 1) * a >> 1) + b);
                }
            }
        }
    }
}
}   // namespace ns_hknpSpaceSplitter_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141777240  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:141
namespace ns_hknpSpaceSplitter_setNumCells {
class hknpSpaceSplitter
{
public:
    void setNumCells(int numCells);

    char pad_0[0x1c];
    int m_numGridCells;    // 0x1C
    int m_numLinks;        // 0x20
};

void hknpSpaceSplitter::setNumCells(int numCells) // src: PC_PDB_2019 0x141777240
{
    m_numGridCells = numCells;
    m_numLinks = (numCells * (numCells + 1)) >> 1;
}
}   // namespace ns_hknpSpaceSplitter_setNumCells

// @f4 0x141777810  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:214
namespace ns_hknpGridSpaceSplitter_getCellIdxImpl {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkVector4f
{
    __m128 value;
};

struct hknpGridSpaceSplitter
{
    uint8_t unknown000[0x40];
    hkVector4f offset;
    hkVector4f unknown050;
    hkVector4f scale;
    hkVector4f invScale;
    uint32_t stride;
    uint32_t mask;
    void getCellIdxImpl(const hkVector4f& point, int* result) const;
};

void hknpGridSpaceSplitter::getCellIdxImpl(const hkVector4f& pos, int* cellOut) const
{
    __m128 scaledZ = invScale.value;
    __m128 scaledY = scale.value;
    scaledZ = _mm_mul_ps(scaledZ, pos.value);
    scaledY = _mm_mul_ps(scaledY, pos.value);
    uint32_t mask = this->mask;

    __m128 z0 = scaledZ;
    __m128 z1 = scaledZ;
    z0 = _mm_shuffle_ps(z0, scaledZ, _MM_SHUFFLE(1, 1, 1, 1));
    z1 = _mm_shuffle_ps(z1, scaledZ, 0);
    scaledZ = _mm_shuffle_ps(scaledZ, scaledZ, _MM_SHUFFLE(2, 2, 2, 2));
    z0 = _mm_add_ps(z0, z1);
    z0 = _mm_add_ps(z0, scaledZ);
    z0 = _mm_add_ps(z0, unknown050.value);
    __m128i zInt = _mm_cvttps_epi32(z0);

    __m128 y0 = scaledY;
    y0 = _mm_shuffle_ps(y0, scaledY, _MM_SHUFFLE(1, 1, 1, 1));
    uint32_t zi = _mm_cvtsi128_si32(zInt);
    __m128 y1 = scaledY;
    y1 = _mm_shuffle_ps(y1, scaledY, 0);
    scaledY = _mm_shuffle_ps(scaledY, scaledY, _MM_SHUFFLE(2, 2, 2, 2));
    zi &= mask;
    zi *= stride;
    y0 = _mm_add_ps(y0, y1);
    y0 = _mm_add_ps(y0, scaledY);
    y0 = _mm_add_ps(y0, offset.value);
    __m128i yInt = _mm_cvttps_epi32(y0);
    uint32_t yi = _mm_cvtsi128_si32(yInt);
    yi &= mask;
    zi += yi;
    *cellOut = zi;
}
}   // namespace ns_hknpGridSpaceSplitter_getCellIdxImpl

// @f4 0x141777890  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:228
namespace ns_hknpGridSpaceSplitter_onShiftWorld {
// src: PC_PDB_2019 0x141777890

class hkSimdFloat32
{
public:
    __m128 m_real;

    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 q) : m_real(q) {}

    __forceinline void setSub(const hkSimdFloat32& a, const hkSimdFloat32& b) {
        m_real = _mm_sub_ps(a.m_real, b.m_real);
    }
};

extern "C" const hkSimdFloat32 g_vectorfConstants_13_m128_f32_0;

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void add(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }

    __forceinline hkVector4f& operator+=(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
        return *this;
    }

    __forceinline hkSimdFloat32 dot3(const hkVector4f& b) const
    {
        __m128 p = _mm_mul_ps(m_quad, b.m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 xy = _mm_add_ps(y, x);
        return hkSimdFloat32(_mm_add_ps(xy, z));
    }
};

class hknpSpaceSplitter
{
public:
    virtual ~hknpSpaceSplitter();
    virtual void func1();
    virtual void onShiftWorld(const hkVector4f& offset) = 0;

    char m_padSpaceSplitter[40];
};

class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    virtual ~hknpGridSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f& offset);

    hkVector4f m_origin;
    hkSimdFloat32 m_shiftAxis0;
    hkSimdFloat32 m_shiftAxis1;
    hkVector4f m_axis0;
    hkVector4f m_axis1;
    int m_numSplits;
    int m_splitMask;
};

void hknpGridSpaceSplitter::onShiftWorld(const hkVector4f& offset)
{
    m_origin += offset;
    m_shiftAxis0.setSub(g_vectorfConstants_13_m128_f32_0, m_axis0.dot3(m_origin));
    m_shiftAxis1.setSub(g_vectorfConstants_13_m128_f32_0, m_axis1.dot3(m_origin));
}
}   // namespace ns_hknpGridSpaceSplitter_onShiftWorld

// @f4 0x141777900  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:242
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDynamicSpaceSplitter_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019, constructor and member function symbols
class hknpSpaceSplitter : public hkBaseObject
{
public:
    enum SpaceSplitterType
    {
        SST_DYNAMIC = 1
    };

    hknpSpaceSplitter(SpaceSplitterType type);
    virtual ~hknpSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f& offset);

    void setNumCells(int numCells) throw(); // Q14: Cell setup does not throw.
    void initSortedLinks(int numCells) throw(); // Q14: Link setup does not throw.

private:
    struct Link;

    // src: reasoned names for the splitter type, cell and link counts, and sorted links
    SpaceSplitterType m_type;
    int m_numCells;
    int m_numLinks;
    hkArray<Link> m_sortedLinks;
};

// src: PC_PDB_2019, class and member layout
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    hknpDynamicSpaceSplitter(int numCells);
    virtual ~hknpDynamicSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f& offset);

private:
    int m_totalPopulation;
    int m_populationCount[16];
    hkVector4f m_clusterCenters[16];
};

// src: PC_PDB_2019 0x141777900
hknpDynamicSpaceSplitter::hknpDynamicSpaceSplitter(int numCells)
    : hknpSpaceSplitter(SST_DYNAMIC)
{
    m_totalPopulation = 0;
    for (int cell = 0; cell < numCells; ++cell)
    {
        m_clusterCenters[cell].set(static_cast<hkFloat32>(cell % 4) * 10.0f,
                                   static_cast<hkFloat32>(cell / 4) * 10.0f,
                                   static_cast<hkFloat32>(cell / 4) * 5.0f);
        m_populationCount[cell] = 0;
    }
    setNumCells(numCells);
    initSortedLinks(numCells);
}
}   // namespace ns_hknpDynamicSpaceSplitter_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417779c0  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:424
// src: PC_PDB_2019 0x1417779c0 (hknpSpaceSplitter.cpp)
class hknpSpaceSplitter : public hkReferencedObject
{
public:
	int m_type;
	int m_numLinks;
	int m_linkStride;
	int m_numGrids;
	int m_cellIdxBits;
	int m_maxNumGrids;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
	void getCellIdxImpl(const hkVector4f& pos, int* cellOut) const;

	int m_totalPopulation;
	int m_populationCount[16];
	hkVector4f m_clusterCenters[16];
};

// Havok int-vector constants (0,1,2,3) and (4,4,4,4)
extern const hkIntVector g_intVectorConstants_5_0;
extern const hkIntVector g_intVectorConstants_4_0;

// src: PC_PDB_2019 0x1417779c0
void hknpDynamicSpaceSplitter::getCellIdxImpl(const hkVector4f& pos, int* cellOut) const
{
	hkIntVector minIndex = g_intVectorConstants_5_0;
	hkIntVector index = minIndex;
	hkVector4f minDist;
	{
		hkVector4f d0; d0.setSub(m_clusterCenters[0], pos);
		hkVector4f d1; d1.setSub(m_clusterCenters[1], pos);
		hkVector4f d2; d2.setSub(m_clusterCenters[2], pos);
		hkVector4f d3; d3.setSub(m_clusterCenters[3], pos);
		hkVector4Util::dot3_4vs4(d0, d0, d1, d1, d2, d2, d3, d3, minDist);
	}
	for (int i = 4; i < m_numGrids; i += 4)
	{
		index.setAddU32(index, g_intVectorConstants_4_0);
		hkVector4f d0; d0.setSub(m_clusterCenters[i + 0], pos);
		hkVector4f d1; d1.setSub(m_clusterCenters[i + 1], pos);
		hkVector4f d2; d2.setSub(m_clusterCenters[i + 2], pos);
		hkVector4f d3; d3.setSub(m_clusterCenters[i + 3], pos);
		hkVector4f dist;
		hkVector4Util::dot3_4vs4(d0, d0, d1, d1, d2, d2, d3, d3, dist);
		hkVector4fComparison closer = minDist.less(dist);
		minIndex.setSelect(closer, minIndex, index);
		minDist.setSelect(closer, minDist, dist);
	}
	{
		hkIntVector j; j.setPermutation<hkVectorPermutation::ZWXY>(minIndex);
		hkVector4f d; d.setPermutation<hkVectorPermutation::ZWXY>(minDist);
		hkVector4fComparison closer = minDist.less(d);
		minIndex.setSelect(closer, minIndex, j);
		minDist.setSelect(closer, minDist, d);
	}
	{
		hkIntVector j; j.setPermutation<hkVectorPermutation::YZWX>(minIndex);
		hkVector4f d; d.setPermutation<hkVectorPermutation::YZWX>(minDist);
		hkVector4fComparison closer = minDist.less(d);
		minIndex.setSelect(closer, minIndex, j);
	}
	minIndex.store<1>(cellOut);
}

// @f4 0x141777b90  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:463
namespace ns_hknpDynamicSpaceSplitter_islandActivatedImpl {
class hknpSpaceSplitter {
public:
    virtual ~hknpSpaceSplitter();

protected:
    struct Link { hkUint8 m_cellA; hkUint8 m_cellB; };
    hkArray<Link> m_sortedLinks;
    enum SpaceSplitterType { SINGLE, DYNAMIC, GRID };
    SpaceSplitterType m_type;
    int m_numCells;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter {
public:
    void islandActivatedImpl(int numBodies, const hkAabb& aabb);

private:
    unsigned char m_otherCellState[8];
    int m_numBodies;
    int m_cellPopulation[16];
    hkVector4f m_cellCenters[16];
};

// src: PC_PDB_2019 0x141777b90
void hknpDynamicSpaceSplitter::islandActivatedImpl(int bodyCount, const hkAabb& aabb)
{
    if (bodyCount == 0)
        return;

    const int maxCount = bodyCount >> 3;
    const int totalBodies = m_numBodies + bodyCount;
    m_numBodies = totalBodies;
    const int proportionalCount = m_numCells * bodyCount / totalBodies;
    const int numCells = proportionalCount < maxCount ? proportionalCount : maxCount;
    if (numCells > 0) {
        hkVector4f diagonal;
        diagonal.setSub(aabb.m_max, aabb.m_min);
        const int population = bodyCount / numCells;
        for (int i = 0; i < numCells; ++i) {
            int bestCell = -1;
            int minPopulation = m_numBodies;
            for (int cell = 0; cell < m_numCells; ++cell) {
                const int cellPopulation = m_cellPopulation[cell];
                if (cellPopulation < minPopulation) {
                    minPopulation = cellPopulation;
                    bestCell = cell;
                }
            }
            const float step = 1.0f / (numCells + 1);
            const hkSimdFloat32 fraction = hkSimdFloat32::fromFloat((i + 1.0f) * step);
            m_cellCenters[bestCell].setAddMul(aabb.m_min, diagonal, fraction);
            m_cellPopulation[bestCell] = population;
        }
    }
}
}   // namespace ns_hknpDynamicSpaceSplitter_islandActivatedImpl

// @f4 0x141777ca0  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:376
namespace ns_hknpDynamicSpaceSplitter_applyThreadDataImpl {
class hknpDynamicSpaceSplitter;
void hknpDynamicSpaceSplitter_updateCenters(hknpDynamicSpaceSplitter* splitter, int cellCount);

class hknpSpaceSplitter
{
public:
    struct Link;
    enum SpaceSplitterType : int;
    virtual ~hknpSpaceSplitter();

    hkArray<Link> m_links;
    SpaceSplitterType m_type;
    int m_numCells;
    int m_maxNumCells;
};

struct hknpSpaceSplitterData
{
    struct Int64Vector4
    {
        hkInt64 m_x;
        hkInt64 m_y;
        hkInt64 m_z;
        hkInt64 m_w;

        inline void setZero()
        {
            m_x = 0;
            m_y = 0;
            m_z = 0;
            m_w = 0;
        }
        inline void add(const Int64Vector4& other)
        {
            m_x += other.m_x;
            m_y += other.m_y;
            m_z += other.m_z;
            m_w += other.m_w;
        }
        inline void convertToVector4(hkVector4f& out) const
        {
            out.set(static_cast<float>(m_x),
                    static_cast<float>(m_y),
                    static_cast<float>(m_z),
                    static_cast<float>(m_w));
        }
    };
    Int64Vector4 m_cellCenter[16];
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    int m_totalPopulation;
    int m_populationCount[16];
    hkVector4f m_clusterCenters[16];

    void applyThreadDataImpl(hknpSpaceSplitterData const* threadData, int numThreads, hkIntSpaceUtil const* intSpaceUtil);
};

// src: PC_PDB_2019 0x141777ca0
void hknpDynamicSpaceSplitter::applyThreadDataImpl(
    hknpSpaceSplitterData const* threadData, int numThreads, hkIntSpaceUtil const* intSpaceUtil)
{
    hknpSpaceSplitterData::Int64Vector4 accumulatedCellPositions[16];

    for (int i = 0; i < m_numCells; ++i) {
        accumulatedCellPositions[i].setZero();
    }
    for (int t = 0; t < numThreads; ++t) {
        for (int i = 0; i < m_numCells; ++i) {
            accumulatedCellPositions[i].add(threadData[t].m_cellCenter[i]);
        }
    }

    m_totalPopulation = 0;

    for (int i = 0; i < m_numCells; ++i) {
        int pop = static_cast<int>(accumulatedCellPositions[i].m_w);
        m_populationCount[i] = pop;
        if (pop) {
            m_totalPopulation += pop;
            hkVector4f raw;
            accumulatedCellPositions[i].convertToVector4(raw);
            hkSimdFloat32 invPop;
            invPop.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(raw.getComponent<3>());
            raw.mul(invPop);
            raw.mul(intSpaceUtil->m_bitScaleInv);
            raw.sub(intSpaceUtil->m_bitOffsetLow);
            m_clusterCenters[i] = raw;
        } else {
            m_clusterCenters[i].setZero();
        }
    }

    hknpDynamicSpaceSplitter_updateCenters(this, m_numCells);
}
}   // namespace ns_hknpDynamicSpaceSplitter_applyThreadDataImpl

// @f4 0x141777e20  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:505
namespace ns_hknpDynamicSpaceSplitter_onShiftWorld {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 quad;
};

class hknpDynamicSpaceSplitter
{
public:
    uint8_t unknown000[0x1c];
    int32_t count;
    uint8_t unknown020[0xc];
    int32_t flags[16];
    hkVector4f vectors[16];
};

void hknpDynamicSpaceSplitter_onShiftWorld(hknpDynamicSpaceSplitter* object, const hkVector4f& offset)
{
    for (int32_t i = 0; i < object->count; ++i)
    {
        if (object->flags[i] != 0)
        {
            object->vectors[i].quad = _mm_add_ps(object->vectors[i].quad, offset.quad);
        }
    }
}
}   // namespace ns_hknpDynamicSpaceSplitter_onShiftWorld

// @f4 0x141778230  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:257
namespace ns_hknpDynamicSpaceSplitter_updateCenters {
struct hknpDynamicSpaceSplitter
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t m_linksSortedForMultithreadedSolving_m_size;
    uint32_t m_linksSortedForMultithreadedSolving_m_capacityAndFlags;
    uint32_t m_type;
    uint32_t m_numGridCells;
    uint32_t m_numLinks;
    uint32_t unk24;
    uint32_t m_totalPopulation;
    int32_t counts[17];
    __m128 points[16];
};

extern "C" __m128 g_vectorfConstants_35_m128_f32_0;
extern "C" __m128 g_vectorfConstants_14_m128_f32_0;
extern "C" __m128 g_vectorfConstants_15_m128_f32_0;

void hknpDynamicSpaceSplitter_updateCenters(hknpDynamicSpaceSplitter* self, int32_t numCells)
{
    int32_t minIndex = -1;
    int32_t total = 0;
    int32_t i = numCells - 1;
    int32_t maxCount = 0;
    int32_t positiveCount = 0;
    int32_t minCount = 0x7fffffff;
    int32_t maxIndex = minIndex;
    int32_t emptyIndex = minIndex;

    for (; i >= 0; --i)
    {
        int32_t value = self->counts[i];
        if (value > 0)
        {
            total += value;
            ++positiveCount;
            if (value > maxCount)
            {
                maxCount = value;
                maxIndex = i;
            }
            if (value <= minCount)
            {
                minCount = value;
                minIndex = i;
            }
        }
        else
        {
            emptyIndex = i;
        }
    }

    int32_t average = total >> 3;
    int32_t limit = 1;
    int32_t candidate = numCells;
    if (average < candidate)
        candidate = average;
    if (candidate > limit)
        limit = candidate;

    if (positiveCount > limit)
    {
        int32_t moved = self->counts[minIndex];
        self->counts[minIndex] = 0;
        self->counts[maxIndex] += moved;
    }
    else if (positiveCount < limit)
    {
        if (maxCount > 14)
        {
            __m128 color = _mm_mul_ps(g_vectorfConstants_35_m128_f32_0, g_vectorfConstants_14_m128_f32_0);
            color = _mm_add_ps(color, self->points[maxIndex]);
            self->points[emptyIndex] = color;
            int32_t halfCount = maxCount >> 1;
            self->counts[maxIndex] = halfCount;
            self->counts[emptyIndex] = halfCount;
        }
    }

    for (int32_t index = 0; index < numCells; ++index)
    {
        if (self->counts[index] == 0)
            self->points[index] = g_vectorfConstants_15_m128_f32_0;
    }
}
}   // namespace ns_hknpDynamicSpaceSplitter_updateCenters

// @f4 0x141778370  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:415
// src: PC_PDB_2019 0x141778370
void calc4DistsSquared(const __m128& v, const __m128& a0, const __m128& a1, const __m128& a2, const __m128& a3, __m128& distOut)
{
    __m128 origin = v;
    __m128 d0 = _mm_sub_ps(a0, origin);
    __m128 d1 = _mm_sub_ps(a1, origin);
    __m128 d2 = _mm_sub_ps(a2, origin);
    __m128 d3 = _mm_sub_ps(a3, origin);

    d0 = _mm_mul_ps(d0, d0);
    d1 = _mm_mul_ps(d1, d1);
    d2 = _mm_mul_ps(d2, d2);
    d3 = _mm_mul_ps(d3, d3);

    __m128 lo01 = _mm_shuffle_ps(d0, d1, 0x44);
    __m128 hi01 = _mm_shuffle_ps(d0, d1, 0xee);
    __m128 lo23 = _mm_shuffle_ps(d2, d3, 0x44);
    __m128 hi23 = _mm_shuffle_ps(d2, d3, 0xee);

    __m128 xs = _mm_shuffle_ps(lo01, lo23, 0x88);
    __m128 ys = _mm_shuffle_ps(lo01, lo23, 0xdd);
    __m128 zs = _mm_shuffle_ps(hi01, hi23, 0x88);

    distOut = _mm_add_ps(zs, _mm_add_ps(ys, xs));
}

// @f4 0x141778500  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hknpSpaceSplitter {
public:
    struct Link {
        uint16_t m_value;
    };
};


template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141778500
template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray() {
    this->_clearAndDeallocate(Allocator().get(this));
}

template hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_dtor

// @f4 0x141778570
namespace ns_hknpDynamicSpaceSplitter_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const hknpSpaceSplitter_vftable[];
extern const void* const hkBaseObject_vftable[];

struct hknpDynamicSpaceSplitter {
    const void* const* vtable;
    void* m_linksSortedForMultithreadedSolving_m_data;
    uint32_t m_linksSortedForMultithreadedSolving_m_size;
    int32_t m_linksSortedForMultithreadedSolving_m_capacityAndFlags;
};

void hknpDynamicSpaceSplitter_dtor(hknpDynamicSpaceSplitter* buffer)
{
    const void* const** vtableSlot = &buffer->vtable;
    *vtableSlot = hknpSpaceSplitter_vftable;
    int32_t count = buffer->m_linksSortedForMultithreadedSolving_m_capacityAndFlags;
    buffer->m_linksSortedForMultithreadedSolving_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(buffer->m_linksSortedForMultithreadedSolving_m_data, bytes);
    }
    buffer->m_linksSortedForMultithreadedSolving_m_data = 0;
    buffer->m_linksSortedForMultithreadedSolving_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpDynamicSpaceSplitter_dtor

// @f4 0x1417785e0
namespace ns_hknpGridSpaceSplitter_dtor {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*BufFree)(hkMemoryAllocator* self, void* memory, int bytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void BufFree(void* memory, int bytes) { vtbl->BufFree(this, memory, bytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct hkSplitArray
{
    void* data;                 // 0x08
    int size;                   // 0x10
    int capacityAndFlags;       // 0x14

    ~hkSplitArray() throw()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.BufFree(data, (capacityAndFlags & 0x3fffffff) * 2);
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hknpSpaceSplitter : public hkBaseObject
{
public:
    virtual ~hknpSpaceSplitter() throw() {}
    hkSplitArray splits;  // 0x08
};

// src: PC_PDB_2019 0x1417785e0
class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    virtual ~hknpGridSpaceSplitter() throw();
    char pad18[0x90 - 0x18];
};

hknpGridSpaceSplitter::~hknpGridSpaceSplitter() throw()
{
}
}   // namespace ns_hknpGridSpaceSplitter_dtor

// @f4 0x141778650
namespace ns_hknpSingleCellSpaceSplitter_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const hknpSpaceSplitter_vftable[];
extern const void* const hkBaseObject_vftable[];

struct hknpSingleCellSpaceSplitter {
    const void* const* vtable;
    void* m_linksSortedForMultithreadedSolving_m_data;
    uint32_t m_linksSortedForMultithreadedSolving_m_size;
    int32_t m_linksSortedForMultithreadedSolving_m_capacityAndFlags;
};

void hknpSingleCellSpaceSplitter_dtor(hknpSingleCellSpaceSplitter* buffer)
{
    const void* const** vtableSlot = &buffer->vtable;
    *vtableSlot = hknpSpaceSplitter_vftable;
    int32_t count = buffer->m_linksSortedForMultithreadedSolving_m_capacityAndFlags;
    buffer->m_linksSortedForMultithreadedSolving_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(buffer->m_linksSortedForMultithreadedSolving_m_data, bytes);
    }
    buffer->m_linksSortedForMultithreadedSolving_m_data = 0;
    buffer->m_linksSortedForMultithreadedSolving_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpSingleCellSpaceSplitter_dtor

// @f4 0x141778730  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.h:225
namespace ns_hknpDynamicSpaceSplitter_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct ThreadContext
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;
};

void hknpDynamicSpaceSplitter_operator_delete(void* p)
{
    if (p == 0)
        return;

    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    hkMemoryAllocator* allocator = context->allocator;
    allocator->blockFree(p, 0x170);
}
}   // namespace ns_hknpDynamicSpaceSplitter_operator_delete

// @f4 0x141778770  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.h:192
namespace ns_hknpGridSpaceSplitter_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpGridSpaceSplitter_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x90));
  }
  return;
}
}   // namespace ns_hknpGridSpaceSplitter_operator_delete

// @f4 0x1417787b0  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.h:171
namespace ns_hknpSingleCellSpaceSplitter_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void hknpSingleCellSpaceSplitter_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_hknpSingleCellSpaceSplitter_operator_delete

// @f4 0x1417787f0  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.h:28
namespace ns_hknpSpaceSplitter_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void hknpSpaceSplitter_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_hknpSpaceSplitter_operator_delete

// @f4 0x141778840
namespace ns_hknpDynamicSpaceSplitter_scalar_deleting_dtor {
struct hknpDynamicSpaceSplitter;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct hknpDynamicSpaceSplitter
{
    void* m0; // +0x0
    void* m_linksSortedForMultithreadedSolving_m_data; // +0x8
    int m_linksSortedForMultithreadedSolving_m_size; // +0x10
    int m_linksSortedForMultithreadedSolving_m_capacityAndFlags; // +0x14
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpSpaceSplitter_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpDynamicSpaceSplitter_scalar_deleting_dtor(hknpDynamicSpaceSplitter* apArg1, int apArg2)
{
    apArg1->m0 = hknpSpaceSplitter_vftable;
    int value = (&apArg1->m_linksSortedForMultithreadedSolving_m_capacityAndFlags)[0];
    apArg1->m_linksSortedForMultithreadedSolving_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_linksSortedForMultithreadedSolving_m_data, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m_linksSortedForMultithreadedSolving_m_data = 0;
    apArg1->m_linksSortedForMultithreadedSolving_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(apArg1, 0x170);
    }
    return apArg1;
}
}   // namespace ns_hknpDynamicSpaceSplitter_scalar_deleting_dtor

// @f4 0x1417788e0
namespace ns_hknpGridSpaceSplitter_scalar_deleting_dtor {
struct hknpGridSpaceSplitter;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct hknpGridSpaceSplitter
{
    void* m0; // +0x0
    void* m_linksSortedForMultithreadedSolving_m_data; // +0x8
    int m_linksSortedForMultithreadedSolving_m_size; // +0x10
    int m_linksSortedForMultithreadedSolving_m_capacityAndFlags; // +0x14
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpSpaceSplitter_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpGridSpaceSplitter_scalar_deleting_dtor(hknpGridSpaceSplitter* apArg1, int apArg2)
{
    apArg1->m0 = hknpSpaceSplitter_vftable;
    int value = (&apArg1->m_linksSortedForMultithreadedSolving_m_capacityAndFlags)[0];
    apArg1->m_linksSortedForMultithreadedSolving_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_linksSortedForMultithreadedSolving_m_data, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m_linksSortedForMultithreadedSolving_m_data = 0;
    apArg1->m_linksSortedForMultithreadedSolving_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(apArg1, 0x90);
    }
    return apArg1;
}
}   // namespace ns_hknpGridSpaceSplitter_scalar_deleting_dtor

// @f4 0x141778980
namespace ns_hknpSingleCellSpaceSplitter_scalar_deleting_dtor {
struct hknpSingleCellSpaceSplitter;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct hknpSingleCellSpaceSplitter
{
    void* m0; // +0x0
    void* m_linksSortedForMultithreadedSolving_m_data; // +0x8
    int m_linksSortedForMultithreadedSolving_m_size; // +0x10
    int m_linksSortedForMultithreadedSolving_m_capacityAndFlags; // +0x14
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpSpaceSplitter_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpSingleCellSpaceSplitter_scalar_deleting_dtor(hknpSingleCellSpaceSplitter* apArg1, int apArg2)
{
    apArg1->m0 = hknpSpaceSplitter_vftable;
    int value = (&apArg1->m_linksSortedForMultithreadedSolving_m_capacityAndFlags)[0];
    apArg1->m_linksSortedForMultithreadedSolving_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_linksSortedForMultithreadedSolving_m_data, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m_linksSortedForMultithreadedSolving_m_data = 0;
    apArg1->m_linksSortedForMultithreadedSolving_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(apArg1, 0x28);
    }
    return apArg1;
}
}   // namespace ns_hknpSingleCellSpaceSplitter_scalar_deleting_dtor

// @f4 0x141778a20
namespace ns_hknpSpaceSplitter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};




class hknpSpaceSplitter : public hkBaseObject
{
public:
    struct Link { short pad; };

    virtual ~hknpSpaceSplitter() throw() {}

    static void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* hknpSpaceSplitter_scalar_deleting_dtor(uint32_t flags);

    hkArray<Link> m_linksSortedForMultithreadedSolving;     // 0x08
    unsigned int m_type;                                    // 0x18
    int m_numGridCells;                                     // 0x1c
    int m_numLinks;                                         // 0x20
};

// src: PC_PDB_2019 0x141778a20
void* hknpSpaceSplitter::hknpSpaceSplitter_scalar_deleting_dtor(uint32_t flags)
{
    this->hknpSpaceSplitter::~hknpSpaceSplitter();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hknpSpaceSplitter_scalar_deleting_dtor

// @f4 0x141778ac0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_clearAndDeallocate {
// src: PC_PDB_2019 0x141778ac0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141778ac0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_clearAndDeallocate

// @f4 0x141778b20  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_unsigned_char_pushBack_hknpSpaceSplitter {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141778b20
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned char>::_pushBack(hkMemoryAllocator& alloc, unsigned char const& t);
}   // namespace ns_hkArrayBase_unsigned_char_pushBack_hknpSpaceSplitter

// @f4 0x141778b70  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e1240 (the real name: void hkArrayBase<struct hknpMotionPropertiesId>::_pushBack(class hkMemoryAllocator &,struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e1240); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionPropertiesId>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionPropertiesId& t);
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_pushBack

// @f4 0x141778bd0  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpSpaceSplitter_Link_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141778c20  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_setSize {
struct Elem {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141778c20
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_setSize

// @f4 0x141778cd0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpSpaceSplitter {
// src: PC_PDB_2019 0x141778cd0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpSpaceSplitter
{
	class Link;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141778cd0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141778cd0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpSpaceSplitter

// @f4 0x141778da0  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.h:180
namespace ns_hknpSingleCellSpaceSplitter_onShiftWorld {

// src: PC_PDB_2019 (hknpSingleCellSpaceSplitter), 40 bytes
class hknpSingleCellSpaceSplitter {
public:
    virtual void onShiftWorld(const hkVector4f& offset);
};

// The single-cell splitter covers the whole world and never shifts.
// src: PC_PDB_2019 0x141778da0
void hknpSingleCellSpaceSplitter::onShiftWorld(const hkVector4f& offset)
{
}
}   // namespace ns_hknpSingleCellSpaceSplitter_onShiftWorld

// @f4 0x141778db0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hknpSpaceSplitter {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141778db0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned char, hkContainerHeapAllocator>::pushBack(unsigned char const& e);
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hknpSpaceSplitter

// @f4 0x141778e00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e27b0 (the real name: void hkArray<struct hknpMotionPropertiesId,struct hkContainerTempAllocator>::pushBack(struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)


class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e27b0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::pushBack(const hknpMotionPropertiesId& e);
}   // namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_pushBack

// @f4 0x141778e60  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141778e60
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_setSize

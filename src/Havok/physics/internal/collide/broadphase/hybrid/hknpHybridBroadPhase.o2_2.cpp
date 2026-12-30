// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <cstdint>
#include "shared/StackAlloc.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpShapeQueryInfo.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpQueryFilterData.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "types/hknpCollisionQuery.h"
#include "types/TreeSortData.h"
#include "types/KeyCenter2.h"

// @f4 0x1417973e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpHybridBroadPhase {
// src: PC_PDB_2019 0x1417973e0



class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};


class hknpCollisionFilter;


struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody* m_body;
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape_hknpHybridBroadPhase(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void swap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpHybridBroadPhase(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    targetToQuery.setInverse(queryToTarget);

    hknpClosestPointsQuery flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape_hknpHybridBroadPhase(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector);

    swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpHybridBroadPhase

// @f4 0x141797580  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_unsigned_char {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes);

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char m_pad0[0x10];
    int m_slabSize;
    char m_pad1[4];
    char* m_cur;
    char* m_end;
};

template <typename T>
T* hkAllocateStack(int n, char const* what);

class hkThreadMemory
{
public:
    static hkThreadMemory& getInstance();

    hkLifoAllocator* getStack()
    {
        return &m_stack;
    }

private:
    hkLifoAllocator m_stack;
};

// src: PC_PDB_2019 0x141797580
template <>
unsigned char* hkAllocateStack<unsigned char>(int n, char const* what)
{
    hkLifoAllocator* allocator = hkThreadMemory::getInstance().getStack();
    return (unsigned char*)allocator->fastBlockAlloc(n * (int)sizeof(unsigned char));
}

hkThreadMemory& hkThreadMemory::getInstance()
{
    return *(hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
}

void* hkLifoAllocator::fastBlockAlloc(int numBytes)
{
    int rounded = (numBytes + 127) & ~127;
    char* cur = m_cur;
    char* next = cur + rounded;
    if (rounded <= m_slabSize && next <= m_end)
    {
        m_cur = next;
        return cur;
    }
    return allocateFromNewSlab(rounded);
}
}   // namespace ns_hkAllocateStack_unsigned_char

// @f4 0x1417975d0  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_KeyCenter2 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_KeyCenter2(int n)
{
    hkLifoAllocator* mem = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return mem->fastBlockAlloc(n * 16);
}
}   // namespace ns_hkAllocateStack_KeyCenter2

// @f4 0x141797620  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_hkRadixSort_SortData32 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141797620)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkRadixSort_SortData32(int n, const char*) {
    StackAlloc* mem = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = mem->cur;
    char* next = p + sz;
    if (sz <= mem->maxSize && next <= mem->end) {
        mem->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(mem, sz);
}
}   // namespace ns_hkAllocateStack_hkRadixSort_SortData32

// @f4 0x141797670  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_TreeSortData {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141797670)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_TreeSortData(int n, const char*) {
    StackAlloc* mem = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = mem->cur;
    char* next = p + sz;
    if (sz <= mem->maxSize && next <= mem->end) {
        mem->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(mem, sz);
}
}   // namespace ns_hkAllocateStack_TreeSortData

// @f4 0x1417976c0  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_hkAabb16 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkAabb16(int n)
{
    hkLifoAllocator* mem = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return mem->fastBlockAlloc(n * 16);
}
}   // namespace ns_hkAllocateStack_hkAabb16

// @f4 0x141797710  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_unsigned_char {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141797710
void hkDeallocateStack(unsigned char* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && ptr + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace ns_hkDeallocateStack_unsigned_char

// @f4 0x141797780  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_KeyCenter2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree



// src: PC_PDB_2019 0x141797780 (hkDeallocateStack<KeyCenter2>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_KeyCenter2(KeyCenter2* ptr, int n)
{
    int numBytes = (n * (int)sizeof(KeyCenter2) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_KeyCenter2

// @f4 0x1417977f0  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_hkRadixSort_SortData32 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1417977f0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkRadixSort_SortData32(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkRadixSort_SortData32

// @f4 0x141797860  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_TreeSortData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void blockFree(void* p, int numBytes)
	{
		const int nbytes = (numBytes + 15) & ~15;
		if (numBytes <= m_slabSize && static_cast<char*>(p) + nbytes == m_cur && m_firstNonLifoEnd != p)
			m_cur = p;
		else
			slowBlockFree(p, nbytes);
	}

	uint64_t unk00;           // 00
	uint64_t m_impl;           // 08
	int m_slabSize;           // 10
	int pad14;                // 14
	void* m_cur;              // 18
	void* m_end;              // 20
	void* m_firstNonLifoEnd;  // 28

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
	static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
	hkLifoAllocator& stack() { return m_stack; }

	hkLifoAllocator m_stack;  // 00
};


template <class T> void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x141797860
template <>
void hkDeallocateStack<TreeSortData>(TreeSortData* ptr, int n)
{
	const int bytes = (n * static_cast<int>(sizeof(TreeSortData)) + 127) & ~127;
	hkMemoryRouter::getInstance().stack().blockFree(ptr, bytes);
}
}   // namespace ns_hkDeallocateStack_TreeSortData

// @f4 0x1417978d0  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_hkAabb16 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree



// src: PC_PDB_2019 0x1417978d0 (hkDeallocateStack<hkAabb16>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hkAabb16(hkAabb16* ptr, int n)
{
    int numBytes = (n * (int)sizeof(hkAabb16) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkAabb16

// @f4 0x141797940  Havok/common/base/algorithm/sort/hkSort.h:174
namespace ns_hkAlgorithm_insertionSort_hkAabb16 {
typedef unsigned short hkUint16;

struct __declspec(align(16)) hkAabb16
{
    bool operator<(const hkAabb16& other) const { return m_min[0] < other.m_min[0]; }

    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts with hkAlgorithm::less (the comparator overload, inlined).
    // src: PC_PDB_2019 0x141797940
    template<typename T>
    void insertionSort(T* pArr, int size)
    {
        less<T> cmpLess;
        for (int i = 0; i < size; i++)
        {
            const T temp = pArr[i];
            int j = i;
            while (j > 0 && cmpLess(temp, pArr[j - 1]))
            {
                pArr[j] = pArr[j - 1];
                j--;
            }
            pArr[j] = temp;
        }
    }

    template void insertionSort<hkAabb16>(hkAabb16* pArr, int size);
}
}   // namespace ns_hkAlgorithm_insertionSort_hkAabb16

// @f4 0x1417979b0  Havok/common/base/algorithm/sort/hkSort.inl:76
namespace ns_hkAlgorithm_insertionSort_hkAabb16_hkAlgorithm_less_hkAabb16 {
typedef unsigned short hkUint16;

struct __declspec(align(16)) hkAabb16
{
    bool operator<(const hkAabb16& other) const { return m_min[0] < other.m_min[0]; }

    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // src: PC_PDB_2019 0x1417979b0
    template<typename T, typename L>
    void insertionSort(T* pArr, int size, L cmpLess)
    {
        for (int i = 0; i < size; i++)
        {
            const T key = pArr[i];
            int j = i;
            while (j > 0 && cmpLess(key, pArr[j - 1]))
            {
                pArr[j] = pArr[j - 1];
                j--;
            }
            pArr[j] = key;
        }
    }

    template void insertionSort<hkAabb16, less<hkAabb16> >(hkAabb16* pArr, int size, less<hkAabb16> cmpLess);
}
}   // namespace ns_hkAlgorithm_insertionSort_hkAabb16_hkAlgorithm_less_hkAabb16

// @f4 0x141797a20  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hkRadixSort_SortData32_Less {
// src: PC_PDB_2019 0x141797a20

struct TreeSortData;

namespace hkAlgorithm
{
template <typename T>
struct less
{
};
}

// The recursion step's instantiation is reached by its address.
void hkAlgorithm_quickSortRecursive_hkRadixSort_SortData32_Less(TreeSortData* pArr, int lo, int hi, hkAlgorithm::less<TreeSortData> cmpLess);

void hkAlgorithm_quickSort_hkRadixSort_SortData32_Less(TreeSortData* pArr, int iSize, hkAlgorithm::less<TreeSortData> cmpLess)
{
    if (iSize > 1)
    {
        hkAlgorithm_quickSortRecursive_hkRadixSort_SortData32_Less(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_hkRadixSort_SortData32_Less

// @f4 0x141797a60  Havok/common/base/algorithm/sort/hkSort.inl:143
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_TreeSortData(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x141797a60
void hkAlgorithm_quickSort_TreeSortData_hkAlgorithm_less_TreeSortData(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_TreeSortData(apData, 0, count - 1, less);
}

// @f4 0x141797aa0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hkAabb16_hkAlgorithm_less_hkAabb16 {
// src: PC_PDB_2019 0x141797aa0
// hkAlgorithm::quickSort<hkAabb16, hkAlgorithm::less<hkAabb16>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm


template void hkAlgorithm::quickSort<hkAabb16, hkAlgorithm::less<hkAabb16>>(hkAabb16* pArr, int iSize, hkAlgorithm::less<hkAabb16> cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_hkAabb16_hkAlgorithm_less_hkAabb16

// @f4 0x141797ac0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkRadixSort_SortData32_Less {
class hkRadixSort
{
public:
    struct SortData32
    {
        union
        {
            unsigned int  m_key;
            unsigned char m_keys[4];
        };
        unsigned int m_userData;
    };
};

class Less
{
public:
    bool operator()(const hkRadixSort::SortData32& a, const hkRadixSort::SortData32& b) { return a.m_key < b.m_key; }
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141797ac0
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<hkRadixSort::SortData32, Less>(hkRadixSort::SortData32* pArr, int d, int h, Less cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkRadixSort_SortData32_Less

// @f4 0x141797b90  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_TreeSortData {
struct TreeSortData
{
    bool operator<(const TreeSortData& other) const { return m_key < other.m_key; }

    unsigned int m_key;
    unsigned int m_userData;
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141797b90
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<TreeSortData, less<TreeSortData> >(TreeSortData* pArr, int d, int h, less<TreeSortData> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_TreeSortData

// @f4 0x141797c60  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkAabb16_hkAlgorithm_less_hkAabb16 {
struct __declspec(align(16)) hkAabb16
{
    bool operator<(const hkAabb16& other) const { return m_min[0] < other.m_min[0]; }

    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(y);
        y = x;
        x = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141797c60
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[i], pArr[j]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<hkAabb16, less<hkAabb16> >(hkAabb16* pArr, int d, int h, less<hkAabb16> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkAabb16_hkAlgorithm_less_hkAabb16

// @f4 0x141797db0  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:451
namespace ns_TraverseHelper_unsigned_int_unsigned_int_hkAabb16_ctor {
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc

struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };


template <class A, class B, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node { char data[0x20]; };
};

template <class T, int N>
struct hkInplaceArrayT
{
    hkInplaceArrayT() throw() : m_data(m_storage), m_size(0), m_capacityAndFlags(0x80000000 | N) {}

    void setSize(int newSize)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < newSize)
        {
            int c2 = cap * 2;
            hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newSize < c2 ? c2 : newSize, sizeof(T));
        }
        m_size = newSize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T m_storage[N];
};

template <class A, class B, class Aabb>
class TraverseHelper
{
public:
    typedef hknpHybridAabbTree<A, B, Aabb> Tree;
    struct LevelData { char data[0x14]; };

    TraverseHelper(int numLeaves, typename Tree::Node* root, const Tree* tree);
    int fillAndReturn(typename Tree::Node* node, int& dataLocation, int level);

    hkInplaceArrayT<LevelData, 32> m_treeStructure;
    hkInplaceArrayT<const typename Tree::Node*, 128> m_leaves;
    const Tree* m_tree;
};

// src: PC_PDB_2019 0x141797db0
template <class A, class B, class Aabb>
TraverseHelper<A, B, Aabb>::TraverseHelper(int numLeaves, typename Tree::Node* root, const Tree* tree)
{
    m_treeStructure.setSize(numLeaves * 2 - 1);
    m_leaves.setSize(numLeaves);
    m_tree = tree;
    int dataLocation = 0;
    fillAndReturn(root, dataLocation, 0);
}

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> TreeU;
template TraverseHelper<unsigned int, unsigned int, hkAabb16>::TraverseHelper(int, TreeU::Node*, const TreeU*);
}   // namespace ns_TraverseHelper_unsigned_int_unsigned_int_hkAabb16_ctor

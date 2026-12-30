// Functions of Havok/common/base/math/util/hkVector2fUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "types/hkArrayUtil.h"

// @f4 0x141a85b90  Havok/common/base/algorithm/sort/hkSort.inl:143
struct CmpLess
{
    void* m_pContext;
};

void hkAlgorithm_quickSortRecursive_int_hkVector2Util_IndexedLess(void* pArr, int iLow, int iHigh, CmpLess cmpLess);

void hkAlgorithm_quickSort_int_hkVector2Util_IndexedLess(void* pArr, int iSize, CmpLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_int_hkVector2Util_IndexedLess(pArr, 0, iSize - 1, cmpLess);
}

// @f4 0x141a85cd0  Havok/common/base/math/util/hkVector2fUtil.cpp:39
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* allocator, int numBytes);

struct Deque
{
    int64_t* data;
    int n;
    int pad;
    int head;
    int tail;
};

__forceinline void Help_1(Deque*& d, int& half)
{
    (&d->head)[0] = half;
}

int64_t* hkVector2Util_Deque_int_ctor(int64_t* self, int n)
{
    Deque* d = (Deque*)self;

    void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int64_t result = *(int64_t*)((uint8_t*)router + 0x18);
    int alignedSize = (n * 4 + 0x7fu) & 0xffffff80;
    int64_t next = (int64_t)alignedSize + result;

    if (alignedSize > *(int*)((uint8_t*)router + 0x10) ||
        (uint64_t)next > *(uint64_t*)((uint8_t*)router + 0x20))
    {
        result = (int64_t)hkLifoAllocator_allocateFromNewSlab(router, alignedSize);
    }
    else
    {
        *(uint64_t*)((uint8_t*)router + 0x18) = (uint64_t)next;
    }

    auto* fieldPtr2 = &d->data;
    (fieldPtr2)[0] = (int64_t*)(result);
    auto* fieldPtr1 = &d->n;
    (fieldPtr1)[0] = n;

    int half = (&d->n)[0] / 2 + 1;
    Help_1(d, half);
    (&d->tail)[0] = half;

    return (int64_t*)d;
}

// @f4 0x141a85d50  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkVector2f_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* p = m_cur;
        void* nextPtr = static_cast<char*>(p) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
inline T* hkAllocateStack(int n, const char* what) {
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
class hkVector2f { public: float x, y; };
template <typename T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
    T* m_storage;     // 00
    int m_capacity;   // 08
};

// src: PC_PDB_2019 0x141a85d50
template <>
hkLocalBuffer<hkVector2f>::hkLocalBuffer(int capacity, const char* what) : m_storage(hkAllocateStack<hkVector2f>(capacity, what)), m_capacity(capacity) {}
}   // namespace ns_hkLocalBuffer_hkVector2f_ctor

// @f4 0x141a85dd0
namespace ns_hkVector2Util_Deque_int_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element {
    char bytes[0x4];
};

struct Buffer {
    Element* m_p;  // 00
    int m_size;       // 08
};

// src: PC_PDB_2019 0x141a85dd0 (hkVector2Util::`anonymous namespace'::Deque<int>::~Deque<int>)
// Frees the buffer's stack (LIFO) allocation: pops it when it is the top block, otherwise the slow path.
void hkVector2Util_Deque_int_dtor(Buffer* buffer)
{
    void* p = buffer->m_p;
    int numBytes = (buffer->m_size * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(p, numBytes);
}
}   // namespace ns_hkVector2Util_Deque_int_dtor

// @f4 0x141a85e40  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkVector2f_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141a85e40
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem>;
}   // namespace ns_hkLocalBuffer_hkVector2f_dtor

// @f4 0x141a85f30  Havok/common/base/container/array/hkarray.inl:65
// src: placeholder name hkArrayBase_hkVector2f_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_hkVector2f_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_hkVector2f_reserveExactly(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}

// @f4 0x141a86000  Havok/common/base/math/util/hkVector2fUtil.cpp:72
namespace ns_hkVector2Util_Deque_int_get {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Arr
{
    int* data;
    int size;
    int cap;
    int begin;
    int end;
};

void hkVector2Util_Deque_int_get(Arr* src, Arr* out)
{
    hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
    __int64 first = src->begin;
    int count = src->end - src->begin;
    int* srcStart = src->data + first;
    int flags = out->cap;
    int capacity = flags & 0x3fffffff;
    int newFlags = count | 0x80000000;
    if (capacity < count)
    {
        if (flags >= 0)
            alloc.bufFree(out->data, capacity * 4);
        int bytes = count * 4;
        out->data = static_cast<int*>(alloc.bufAlloc(bytes));
        out->cap = bytes / 4;
    }
    int* dstData = out->data;
    out->size = count;
    for (int i = 0; i < count; ++i)
        dstData[i] = srcStart[i];
    if (newFlags >= 0)
        alloc.bufFree(srcStart, (newFlags & 0x3fffffff) * 4);
}
}   // namespace ns_hkVector2Util_Deque_int_get

// @f4 0x141a86240  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_hkVector2f_hkContainerHeapAllocator_reserveExactly {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkVector2f
{
    float m_x;
    float m_y;
};

// src: PC_PDB_2019 0x141a86240
template <>
hkResult hkArray<hkVector2f, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkVector2f));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkVector2f_hkContainerHeapAllocator_reserveExactly

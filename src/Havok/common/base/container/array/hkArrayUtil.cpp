// Functions of Havok/common/base/container/array/hkArrayUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x1414d7140  Havok/common/base/container/array/hkArrayUtil.cpp:17
namespace ns_hkArrayUtil_reserve {



template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& mem, void* array, int numElem, int sizeElem);
};

// src: PC_PDB_2019 0x1414d7140
hkResult hkArrayUtil::_reserve(hkMemoryAllocator& mem, void* array, int numElem, int sizeElem) {
    hkArray<char>* self = static_cast<hkArray<char>*>(array);
    int reqNumBytes = numElem * sizeElem;
    void* p;
    if ((self->m_capacityAndFlags & hkArray<char>::DONT_DEALLOCATE_FLAG) == 0) {
        p = mem.bufRealloc(self->m_data, (self->m_capacityAndFlags & hkArray<char>::CAPACITY_MASK) * sizeElem, reqNumBytes);
    } else {
        p = mem.bufAlloc(reqNumBytes);
        if (p)
            memcpy(p, self->m_data, self->m_size * sizeElem);
    }
    self->m_data = static_cast<char*>(p);
    self->m_capacityAndFlags = p ? reqNumBytes / sizeElem : 0;
    return p ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace ns_hkArrayUtil_reserve

// @f4 0x1414d7200  Havok/common/base/container/array/hkArrayUtil.cpp:55
namespace ns_hkArrayUtil_reserveMore {

template <typename T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkString
{
public:
    static void memCpy(void* dst, const void* src, int nbytes) { memcpy(dst, src, nbytes); }
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem);
};

// src: PC_PDB_2019 0x1414d7200
void hkArrayUtil::_reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem)
{
    hkArray<char>* arr = static_cast<hkArray<char>*>(array);
    int reqNumBytes = (arr->getSize() ? arr->getSize() * 2 : 1) * sizeElem;
    if ((arr->m_capacityAndFlags & hkArray<char>::DONT_DEALLOCATE_FLAG) == 0)
    {
        arr->m_data = static_cast<char*>(mem.bufRealloc(arr->m_data, arr->getCapacity() * sizeElem, reqNumBytes));
    }
    else
    {
        char* p = static_cast<char*>(mem.bufAlloc(reqNumBytes));
        hkString::memCpy(p, arr->m_data, arr->getSize() * sizeElem);
        arr->m_data = p;
    }
    arr->m_capacityAndFlags = reqNumBytes / sizeElem;
}
}   // namespace ns_hkArrayUtil_reserveMore

// @f4 0x1414d72a0  Havok/common/base/container/array/hkArrayUtil.cpp:84
namespace ns_hkArrayUtil_reduce {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* AllocateMemoryBlock(int numBytes);
    virtual void ReleaseBlock(void* p, int numBytes);
    virtual void* AllocateBufferWithSize(int& reqNumBytesInOut);
    virtual void ReturnMemory(void* p, int numBytes);
    virtual void* BufRealloc(void* p, int oldNumBytes, int& reqNumBytesInOut);
};

struct hkArrayVoid
{
    void* m_data;
    int m_iElementCount;
    int m_iCapacityState;
};

extern "C" void* __cdecl memcpy(void*, const void*, size_t);

// Reallocates an hkArrayVoid buffer to requestedCapacity, reusing inplaceMem when provided, otherwise calling BufRealloc on the allocator.
// src: New Vegas hkArrayUtil reallocation reference.
void __cdecl hkArrayUtil_reduce(hkMemoryAllocator& mem, void* array, int sizeElem, void* inplaceMem,
                          int requestedCapacity)
{
    hkArrayVoid& arr = *static_cast<hkArrayVoid*>(array);
    if (inplaceMem && arr.m_iElementCount < requestedCapacity)
    {
        memcpy(inplaceMem, arr.m_data, arr.m_iElementCount * sizeElem);
        mem.ReturnMemory(arr.m_data, (arr.m_iCapacityState & 0x3fffffff) * sizeElem);
        arr.m_iCapacityState = requestedCapacity | 0x80000000;
        arr.m_data = inplaceMem;
    }
    else
    {
        int reqNumBytes = requestedCapacity * sizeElem;
        arr.m_data = mem.BufRealloc(arr.m_data, arr.m_iCapacityState * sizeElem, reqNumBytes);
        arr.m_iCapacityState = reqNumBytes / sizeElem;
    }
}
}   // namespace ns_hkArrayUtil_reduce

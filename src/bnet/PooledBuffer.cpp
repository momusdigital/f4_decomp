// Functions of bnet/PooledBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1426daa00
namespace ns_bnet_impl_PooledBuffer_clear {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_impl_PooledBuffer_clear_Struct {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void bnet_impl_PooledBuffer_clear(bnet_impl_PooledBuffer_clear_Struct* self)
{
    if (self->unk20 != 0) {
        void* obj = self->unk00;
        void* arg = self->unk08;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[1]);
        fn(obj, arg);
        self->unk20 = 0;
        return;
    }
    void* p = self->unk08;
    if (p != nullptr) {
        typedef void (*FreeFn)(void*);
        FreeFn fn = reinterpret_cast<FreeFn>(bnet_impl_detail_ToValue_ctor_helper);
        fn(p);
    }
}
}   // namespace ns_bnet_impl_PooledBuffer_clear

// @f4 0x1426daa50
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);

void* memcpy_2(void* dst, const void* src, size_t n);

class IBufferAllocator
{
public:
    virtual void* GetBuffer();                  // 0x00
    virtual void ReleaseBuffer(void* buffer);   // 0x08
    virtual size_t GetCapacity();               // 0x10
};

class Buffer
{
public:
    void bnet_impl_PooledBuffer_resize(size_t newSize);

    IBufferAllocator* pAllocator;     // 0x00
    char* pData;                                // 0x08
    size_t size;                                // 0x10
    size_t capacity;                            // 0x18
    bool bUsingAllocator;                       // 0x20
};

void Buffer::bnet_impl_PooledBuffer_resize(size_t newSize)
{
    if (newSize > capacity)
    {
        if (size == 0 && newSize <= pAllocator->GetCapacity())
        {
            pData = (char*)pAllocator->GetBuffer();
            size_t bufferCapacity = pAllocator->GetCapacity();
            bUsingAllocator = true;
            size = newSize;
            capacity = bufferCapacity;
            return;
        }
        char* newData = (char*)bnet_impl_Memory_s_allocator(newSize);
        memcpy_2(newData, pData, size);
        if (bUsingAllocator)
        {
            pAllocator->ReleaseBuffer(pData);
            bUsingAllocator = false;
        }
        else if (pData)
        {
            bnet_impl_detail_ToValue_ctor_helper(pData);
        }
        pData = newData;
        capacity = newSize;
        size = newSize;
        return;
    }
    size = newSize;
}

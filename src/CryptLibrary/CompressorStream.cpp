// Functions of CryptLibrary/CompressorStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>
#include <stdexcept>

// @f4 0x14264aed0
namespace ns_CryptLibrary_CompressorStream_ctor {
struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
	char pad21[0xf];
	unsigned __int64 u30;
	unsigned short u38;
};
void CryptLibrary_CompressorStream_Reset(Object* apThis);

Object* CryptLibrary_CompressorStream_ctor(Object* apThis)
{
	apThis->u20 = 1;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	CryptLibrary_CompressorStream_Reset(apThis);
	return apThis;
}
}   // namespace ns_CryptLibrary_CompressorStream_ctor

// @f4 0x14264af00
namespace ns_CryptLibrary_CompressorStream_dtor {
// A buffer holder with two blocks, a size flag and two ownership flags.  src: reasoned name
struct BufferHolder {
    char pad00[0x10];       // +0x00
    void* first;            // +0x10
    char pad18[8];          // +0x18
    uint8_t firstOwned;     // +0x20
    char pad21[0x0f];       // +0x21
    void* second;           // +0x30
    uint8_t secondOwned;    // +0x38
    uint8_t secondShared;   // +0x39
};

// The allocator's block release entry point.  src: reasoned name
extern "C" void (*CryptLibrary_Hasher_256_dtor_data)(void* block);

extern "C" void inflateEnd_2(void* block);
extern "C" void deflateEnd_2(void* block);

// Releases both blocks the holder owns.  src: reasoned name
void ReleaseBlocks(BufferHolder* self)
{
    if (self->second != NULL) {
        if (self->secondOwned) {
            if (self->secondShared)
                deflateEnd_2(self->second);
            else
                inflateEnd_2(self->second);
        }
        CryptLibrary_Hasher_256_dtor_data(self->second);
    }

    if (self->firstOwned && self->first != NULL)
        CryptLibrary_Hasher_256_dtor_data(self->first);
}
}   // namespace ns_CryptLibrary_CompressorStream_dtor

// @f4 0x14264b600
namespace ns_CryptLibrary_CompressorStream_DeleteData {
struct ResourceState;

void deflateEnd_2(ResourceState* resource);
void inflateEnd_2(ResourceState* resource);

extern void (*CryptLibrary_Hasher_256_dtor_data)(void* allocation);

struct ResourceBuffer
{
    void* storageOwner;
    size_t storageSize;
    void* buffer;
    size_t bufferSize;
    bool ownsBuffer;
    void* allocator;
    ResourceState* resource;
    bool releaseResource;
    bool releaseExtendedResource;

    void CryptLibrary_CompressorStream_DeleteData();
};

void ResourceBuffer::CryptLibrary_CompressorStream_DeleteData()
{
    ResourceState* current = resource;
    if (current)
    {
        if (releaseResource)
        {
            if (releaseExtendedResource)
                deflateEnd_2(current);
            else
                inflateEnd_2(current);
        }
        CryptLibrary_Hasher_256_dtor_data(resource);
    }

    if (ownsBuffer)
    {
        void* allocation = buffer;
        if (allocation)
            CryptLibrary_Hasher_256_dtor_data(allocation);
    }
}
}   // namespace ns_CryptLibrary_CompressorStream_DeleteData

// @f4 0x14264b670
extern uint64_t (*CryptLibrary_CryptLibrary_sAllocator)(uint32_t);
extern uint64_t (*CryptLibrary_Hasher_256_dtor_data)(uint64_t);

extern unsigned char CryptLibrary_CompressorAllocator_zalloc_address[];
extern unsigned char CryptLibrary_CompressorAllocator_zfree_address[];

uint64_t CryptLibrary_CompressorStream_Reset(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value131 == 0)) {
        CryptLibrary_Hasher_256_dtor_data(value131);
    }
    const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arg1 + 0x20);
    if (!(value281 == 0)) {
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value341 == 0)) {
            CryptLibrary_Hasher_256_dtor_data(value341);
        }
    }
    const uint64_t callResult541 = CryptLibrary_CryptLibrary_sAllocator(0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x24) = 0xffffffffffffffffULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult541;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult541 + 0x30) = reinterpret_cast<uintptr_t>(CryptLibrary_CompressorAllocator_zalloc_address);
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value931 + 0x38) = reinterpret_cast<uintptr_t>(CryptLibrary_CompressorAllocator_zfree_address);
    const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1081 + 0x40) = static_cast<uint64_t>(0);
    const uint64_t value1161 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1161) = static_cast<uint64_t>(0);
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint32_t*>(value1231 + 0x8) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(0);
    return value1231;
}

// @f4 0x14264b700
namespace ns_CryptLibrary_CompressorStream_SetDeflateMode {
struct Object;

struct Object
{
    uint8_t pad0[0x24];
    int m24;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
    uint8_t m38;
    uint8_t m39;
};

void CryptLibrary_CompressorStream_Reset(Object*);
extern "C" int deflateInit2_(void*, int, int, int, int, int, const char*, int);

int CryptLibrary_CompressorStream_SetDeflateMode(Object* self)
{
    if (self->m38 != 0 && self->m39 == 0)
    {
        CryptLibrary_CompressorStream_Reset(self);
    }
    if (self->m38 == 0)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        int errorCode = 4;
        int status = deflateInit2_(self->m30, self->m24, 8, 15, self->m28, 0, "1.2.8", 0x58);
        switch (status)
        {
        case -4:
            errorCode = 3;
            break;
        case 0:
            self->m38 = 1;
            self->m39 = 1;
            goto tail_p2;
        }
        return errorCode;
    }
    tail_p2:
    return 0;
}
}   // namespace ns_CryptLibrary_CompressorStream_SetDeflateMode

// @f4 0x14264b790
namespace ns_CryptLibrary_CompressorStream_SetInflateMode {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t m38;
    uint8_t m39;
};

void CryptLibrary_CompressorStream_Reset(Object*);
extern "C" int inflateInit2_(void*, int, const char*, int);

int CryptLibrary_CompressorStream_SetInflateMode(Object* apArg1)
{
    if (apArg1->m38 != 0 && apArg1->m39 != 0)
    {
        CryptLibrary_CompressorStream_Reset(apArg1);
    }
    if (apArg1->m38 == 0)
    {
        int errorCode = 4;
        int status = inflateInit2_(apArg1->m30, errorCode + 0xb, "1.2.8", errorCode + 0x54);
        switch (status)
        {
        case -4:
            errorCode = 3;
            break;
        case 0:
            apArg1->m38 = 1;
            apArg1->m39 = 0;
            break;
        }
        if (status != 0)
        {
            return errorCode;
        }
    }
    return 0;
}
}   // namespace ns_CryptLibrary_CompressorStream_SetInflateMode

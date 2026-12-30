// Functions of gamebryo/corelibs/nisystem/NiStandardAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "types/NiAllocator.h"
#include "enums/NiMemEventType.h"

// @f4 0x141b40950  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:61
namespace ns_NiStandardAllocator_Allocate {
enum NiMemEventType
{
    NI_UNKNOWN = 0,
    NI_OPER_NEW = 1,
    NI_OPER_NEW_ARRAY = 2,
    NI_OPER_DELETE = 3,
    NI_OPER_DELETE_ARRAY = 4,
    NI_MALLOC = 5,
    NI_REALLOC = 6,
    NI_ALIGNEDMALLOC = 7,
    NI_ALIGNEDREALLOC = 8,
    NI_FREE = 9,
    NI_ALIGNEDFREE = 10
};


class NiStandardAllocator : public NiAllocator
{
public:
    virtual void* Allocate(
        size_t& stSizeInBytes,
        size_t& stAlignment,
        NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate,
        const char* pcFile,
        int iLine,
        const char* pcFunction);
};

class NiSmallObjectAllocator
{
public:
    void* Allocate(size_t stNumBytes);
};

extern NiSmallObjectAllocator* NiStandardAllocator_ms_pkSmallAlloc;

void* _NiExternalAlignedMalloc(size_t stSizeInBytes, size_t stAlignment);

static inline void SetSizeToAddress(void* pvMemory, size_t stSize)
{
    char* pcMemory = static_cast<char*>(pvMemory);
    const char* pcSize = reinterpret_cast<const char*>(&stSize);
    pcMemory[0] = pcSize[0];
    pcMemory[1] = pcSize[1];
    pcMemory[2] = pcSize[2];
    pcMemory[3] = pcSize[3];
    pcMemory[4] = pcSize[4];
    pcMemory[5] = pcSize[5];
    pcMemory[6] = pcSize[6];
    pcMemory[7] = pcSize[7];
}

// src: PC_PDB_2019 0x141b40950
void* NiStandardAllocator::Allocate(
    size_t& stSizeInBytes,
    size_t& stAlignment,
    NiMemEventType eEventType,
    bool bProvideAccurateSizeOnDeallocate,
    const char* pcFile,
    int iLine,
    const char* pcFunction)
{
    bool bPrependSize = false;
    if (stAlignment == 8 && !bProvideAccurateSizeOnDeallocate &&
        eEventType != NI_ALIGNEDMALLOC && eEventType != NI_ALIGNEDREALLOC)
    {
        stSizeInBytes += sizeof(size_t);
        bPrependSize = true;
    }

    void* pvMemory = nullptr;
    if (eEventType != NI_ALIGNEDMALLOC && eEventType != NI_ALIGNEDREALLOC &&
        stSizeInBytes <= 256 && stAlignment == 8)
    {
        pvMemory = NiStandardAllocator_ms_pkSmallAlloc->Allocate(stSizeInBytes);
    }
    else
    {
        pvMemory = _NiExternalAlignedMalloc(stSizeInBytes, stAlignment);
    }

    if (pvMemory && bPrependSize)
    {
        SetSizeToAddress(pvMemory, stSizeInBytes);
        return static_cast<char*>(pvMemory) + sizeof(size_t);
    }

    return pvMemory;
}
}   // namespace ns_NiStandardAllocator_Allocate

// @f4 0x141b40a30  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:110
namespace ns_NiStandardAllocator_Deallocate {
class NiStandardAllocator;
extern void* NiStandardAllocator_ms_pkSmallAlloc;

void NiSmallObjectAllocator_Deallocate(void* table, uint8_t* data, uint64_t value);
void NiExternalAlignedFree(uint8_t* data);

struct Key {
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t b3;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
};

void NiStandardAllocator_Deallocate(NiStandardAllocator* context, uint8_t* data, uint32_t eEventType, uint64_t stSizeInBytes)
{
    if (data == 0)
        return;

    if (((eEventType - 8) & 0xfffffffdU) != 0 && stSizeInBytes == (uint64_t)-1) {
        Key key;
        data -= 8;
        key.b0 = data[0];
        key.b1 = data[1];
        key.b2 = data[2];
        key.b3 = data[3];
        key.b4 = data[4];
        key.b5 = data[5];
        key.b6 = data[6];
        key.b7 = data[7];
        stSizeInBytes = *(uint64_t*)&key;
    }

    if (stSizeInBytes <= 0x100)
        NiSmallObjectAllocator_Deallocate(NiStandardAllocator_ms_pkSmallAlloc, data, stSizeInBytes);
    else
        NiExternalAlignedFree(data);
}
}   // namespace ns_NiStandardAllocator_Deallocate

// @f4 0x141b40ac0  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:146
namespace ns_NiStandardAllocator_Reallocate {
enum MemoryEventType {
    MEMORY_EVENT_ALIGNED_ALLOCATE = 7,
    MEMORY_EVENT_ALIGNED_REALLOCATE = 8,
    MEMORY_EVENT_ALIGNED_FREE = 10
};

struct NiStandardAllocator {
    virtual ~NiStandardAllocator();
    virtual void* Allocate(size_t& size, size_t& alignment, MemoryEventType eventType, bool provideAccurateSize,
                           const char* file, int line, const char* function);
    virtual void Deallocate(void* memory, MemoryEventType eventType, size_t size);
    virtual void* Reallocate(void* memory, size_t& size, size_t& alignment, MemoryEventType eventType,
                             bool provideAccurateSize, size_t currentSize, const char* file, int line,
                             const char* function);
};

void* NiExternalAlignedRealloc(void* memory, size_t size, size_t alignment);

inline void CopySizeBytes(void* destination, const void* source)
{
    char* target = static_cast<char*>(destination);
    const char* bytes = static_cast<const char*>(source);
    target[0] = bytes[0];
    target[1] = bytes[1];
    target[2] = bytes[2];
    target[3] = bytes[3];
    target[4] = bytes[4];
    target[5] = bytes[5];
    target[6] = bytes[6];
    target[7] = bytes[7];
}

// Grows or shrinks a block, keeping the size header that small allocations carry in front of the user pointer.
// src: RTTI (NiStandardAllocator, virtual slot 3) and the New Vegas twin of the same name
void* NiStandardAllocator::Reallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment, MemoryEventType eEventType,
                                      bool bProvideAccurateSizeOnDeallocate, size_t currentSize, const char* pcFile, int iLine,
                                      const char* pcFunction)
{
    if (eEventType != MEMORY_EVENT_ALIGNED_REALLOCATE && eEventType != MEMORY_EVENT_ALIGNED_FREE &&
        currentSize == static_cast<size_t>(-1) && !bProvideAccurateSizeOnDeallocate) {
        pvMemory = static_cast<char*>(pvMemory) - sizeof(size_t);
        CopySizeBytes(&currentSize, pvMemory);
    }

    bool hasHeader = false;
    if (stAlignment == 8 && !bProvideAccurateSizeOnDeallocate && eEventType != MEMORY_EVENT_ALIGNED_ALLOCATE &&
        eEventType != MEMORY_EVENT_ALIGNED_REALLOCATE) {
        stSizeInBytes += sizeof(size_t);
        hasHeader = true;
    }

    if (currentSize != static_cast<size_t>(-1) && stSizeInBytes <= currentSize && hasHeader) {
        stSizeInBytes = currentSize;
        return static_cast<char*>(pvMemory) + sizeof(size_t);
    }

    void* newMemory;
    if (eEventType != MEMORY_EVENT_ALIGNED_ALLOCATE && eEventType != MEMORY_EVENT_ALIGNED_REALLOCATE &&
        (currentSize <= 0x100 || stSizeInBytes <= 0x100)) {
        stSizeInBytes -= sizeof(size_t);
        newMemory = Allocate(stSizeInBytes, stAlignment, eEventType, bProvideAccurateSizeOnDeallocate, pcFile, iLine, pcFunction);
        hasHeader = false;
        if (currentSize != static_cast<size_t>(-1)) {
            memcpy_s(newMemory, stSizeInBytes, static_cast<char*>(pvMemory) + sizeof(size_t), currentSize - sizeof(size_t));
            Deallocate(pvMemory, eEventType, currentSize);
        }
    } else {
        newMemory = NiExternalAlignedRealloc(pvMemory, stSizeInBytes, stAlignment);
    }

    if (newMemory && hasHeader) {
        size_t storedSize = stSizeInBytes;
        CopySizeBytes(newMemory, &storedSize);
        newMemory = static_cast<char*>(newMemory) + sizeof(size_t);
    }
    return newMemory;
}
}   // namespace ns_NiStandardAllocator_Reallocate

// @f4 0x141b40cf0  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:261
namespace ns_NiStandardAllocator_AllocateExternal {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, void*, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* memset_2(void*, int, void*);

void* NiStandardAllocator_AllocateExternal(void* apArg1, Object* stSizeInBytes, Object2* stAlignment, int eEventType)
{
    void* value11;
    if (eEventType != NI_EXTERNAL_ALIGNEDMALLOC)
    {
        void* value3 = stSizeInBytes->m0;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value = stSizeInBytes->m0;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value3 = value;
        }
        void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, value3, 0, 0);
        value11 = result2;
    }
    else
    {
        void* value8 = stSizeInBytes->m0;
        int value9 = stAlignment->m0;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value5 = stSizeInBytes->m0;
            int value6 = stAlignment->m0;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value8 = value5;
            value9 = value6;
        }
        void* result4 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, value8, value9, 1);
        value11 = result4;
    }
    memset_2(value11, 0, stSizeInBytes->m0);
    return value11;
}
}   // namespace ns_NiStandardAllocator_AllocateExternal

// @f4 0x141b40da0  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:283
namespace ns_NiStandardAllocator_DeallocateExternal {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: modding community (MemoryManager::GetSingleton: constructs the heap manager on first use)
inline MemoryManager& GetNiAllocatorHeap() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

class NiStandardAllocator;

// src: RTTI (slot 5 of NiStandardAllocator's vtable); the function's name is not known (NiAllocator::Deallocate in
// Gamebryo). Frees a block to the engine heap (as aligned for event type 0x10).
void NiStandardAllocator_DeallocateExternal(NiStandardAllocator* allocator, void* pvMemory, uint32_t eEventType)
{
    if (pvMemory) {
        if (eEventType != NI_EXTERNAL_ALIGNEDFREE) {
            GetNiAllocatorHeap().Deallocate(pvMemory, false);
        } else {
            GetNiAllocatorHeap().Deallocate(pvMemory, true);
        }
    }
}
}   // namespace ns_NiStandardAllocator_DeallocateExternal

// @f4 0x141b40e10  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:308
namespace ns_NiStandardAllocator_ReallocateExternal {
struct Arg2;
struct Arg3;

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned char u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 MemoryManager_Reallocate_uint(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned char);
unsigned __int64 ourMemalignRealloc(unsigned __int64, unsigned int, unsigned __int64);
extern "C" void* __cdecl memset(void*, int, size_t);

unsigned __int64 NiStandardAllocator_ReallocateExternal(void*, unsigned __int64 pvMemory, Arg2* stSizeInBytes, Arg3* stAlignment, unsigned int eEventType)
{
	unsigned __int64 v1;
	if ((unsigned int)eEventType != NI_EXTERNAL_ALGINEDREALLOC)
	{
	unsigned __int64 v0 = stSizeInBytes->u0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 uint = MemoryManager_Reallocate_uint(MemoryManager_Instance_cbuffer, pvMemory, v0, 0, 0);
	v1 = uint;
	}
	else
	{
	unsigned __int64 r2 = ourMemalignRealloc(pvMemory, stAlignment->u0, stSizeInBytes->u0);
	v1 = r2;
	}
	memset((void*)v1, 0, stSizeInBytes->u0);
	return v1;
}
}   // namespace ns_NiStandardAllocator_ReallocateExternal

// @f4 0x141b40ea0  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:330
namespace ns_NiStandardAllocator_Initialize {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* NiStandardAllocator_ms_pkSmallAlloc;

void* MemoryManager_Allocate(void*, uint32_t, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* NiSmallObjectAllocator_ctor(void*, uint32_t);

void NiStandardAllocator_Initialize()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x6800, 0, 0);
    if (result != 0) {
        NiStandardAllocator_ms_pkSmallAlloc = NiSmallObjectAllocator_ctor(result, 0x6400);
        return;
    }
    NiStandardAllocator_ms_pkSmallAlloc = 0;
}
}   // namespace ns_NiStandardAllocator_Initialize

// @f4 0x141b40f10  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:337
namespace ns_NiStandardAllocator_Shutdown {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: modding community (MemoryManager::GetSingleton: constructs the heap manager on first use)
inline MemoryManager& GetNiAllocatorHeap() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

class NiStandardAllocator;

// src: reasoned layout from this function: the allocator's 0x68-byte pools (256 of them)
struct NiAllocatorPool {
    uint8_t unk00[0x68];
};

extern NiAllocatorPool* NiStandardAllocator_ms_pkSmallAlloc;          // the pools
void NiFixedAllocator_dtor(NiAllocatorPool* pool) throw();  // a pool's destructor

// src: RTTI (slot 8 of NiStandardAllocator's vtable); the function's name is not known (NiAllocator::Shutdown in
// Gamebryo). Destroys the 256 pools from the last one down, frees them to the engine heap and clears the pointer.
void NiStandardAllocator_Shutdown(NiStandardAllocator* allocator)
{
    NiAllocatorPool* pools = NiStandardAllocator_ms_pkSmallAlloc;
    if (pools) {
        NiAllocatorPool* pool = pools + 256;
        for (int i = 255; i >= 0; --i) {
            --pool;
            NiFixedAllocator_dtor(pool);
        }
        GetNiAllocatorHeap().Deallocate(pools, false);
    }
    NiStandardAllocator_ms_pkSmallAlloc = 0;
}
}   // namespace ns_NiStandardAllocator_Shutdown

// @f4 0x141b40fa0  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:345
namespace ns_NiStandardAllocator_VerifyAddress {
class NiStandardAllocator;

bool NiStandardAllocator_VerifyAddress(const NiStandardAllocator*)
{
    return true;
}
}   // namespace ns_NiStandardAllocator_VerifyAddress

// @f4 0x141b40fb0  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:351
extern void* NiStandardAllocator_ms_pkSmallAlloc;

void* NiStandardAllocator_GetSmallAllocator()
{
    return NiStandardAllocator_ms_pkSmallAlloc;
}

// @f4 0x141b40fc0  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:357
extern "C" uint64_t NiStandardAllocator_GetSizeFromAddress(const uint8_t* self)
{
    uint64_t value;
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
    bytes[0] = self[0];
    bytes[1] = self[1];
    bytes[2] = self[2];
    bytes[3] = self[3];
    bytes[4] = self[4];
    bytes[5] = self[5];
    bytes[6] = self[6];
    bytes[7] = self[7];
    return value;
}

// @f4 0x141b41010  gamebryo/corelibs/nisystem/NiStandardAllocator.cpp:383
struct Byte8
{
    uint8_t bytes[8];
};

void NiStandardAllocator_SetSizeToAddress(Byte8* dest, uint64_t value)
{
    uint8_t* source = (uint8_t*)&value;
    dest->bytes[0] = source[0];
    dest->bytes[1] = source[1];
    dest->bytes[2] = source[2];
    dest->bytes[3] = source[3];
    dest->bytes[4] = source[4];
    dest->bytes[5] = source[5];
    dest->bytes[6] = source[6];
    dest->bytes[7] = source[7];
}

// @f4 0x141b41050
namespace ns_NiSmallObjectAllocator_dtor {
typedef uint8_t SlotStorage68[0x68];
extern void NiFixedAllocator_dtor(SlotStorage68*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy256SlotsInReverse(SlotStorage68* slots) {
    SlotStorage68* end = slots + 256;
    for (int remaining = 255; remaining >= 0; --remaining) {
        NiFixedAllocator_dtor(--end);
    }
}
}   // namespace ns_NiSmallObjectAllocator_dtor

// @f4 0x141b41090
namespace ns_NiSmallObjectAllocator_scalar_deleting_dtor {
extern "C" void NiFixedAllocator_dtor(void* a_item);
extern "C" void MemoryManager_UpdateInitState(void* a_manager, void* a_state);
extern "C" void MemoryManager_Deallocate(void* a_manager, void* a_object, int a_flags);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

// Clears the 256 inline sub-objects and, when requested, drops the object's
// handle bookkeeping.  src: NiSmallObjectAllocator_scalar_deleting_dtor (name unresolved)
void* NiSmallObjectAllocator_scalar_deleting_dtor(void* a_object, int a_flags)
{
    char* item = (char*)a_object + 0x6800;
    for (int i = 255; i >= 0; --i) {
        item -= 0x68;
        NiFixedAllocator_dtor(item);
    }
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a_object, 0);
    }
    return a_object;
}
}   // namespace ns_NiSmallObjectAllocator_scalar_deleting_dtor

// @f4 0x141b41120  bscore/newoverloads.h:191
namespace ns_ourMemalignRealloc {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned int MemoryManager_Reallocate_uint(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

unsigned int ourMemalignRealloc(unsigned __int64 apPtr, unsigned int aAlignment, unsigned __int64 aSize)
{
	if (apPtr)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned int uint = MemoryManager_Reallocate_uint(MemoryManager_Instance_cbuffer, apPtr, aSize, (unsigned int)aAlignment, 1);
	return (unsigned int)uint;
	}
	return 0;
}
}   // namespace ns_ourMemalignRealloc

// Functions of bnet/Network/NetworkLoopArrayAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <new>
#include <type_traits>
#include <utility>
#include <stdexcept>

// @f4 0x1425f16d0
namespace ns_bnet_Network_NetworkLoopArrayAllocator_ctor {
struct ResourceSlot
{
    uint8_t storage[0xa68];
};

struct ResourceSlots
{
    ResourceSlot slots[20];
};

struct ResourceSet
{
    ResourceSlots resources;
    uint64_t runtimeState;
    uint32_t activeCount;
    uint32_t nextSlot;
    void* owner;
    void* resourceTable;
    void* fallbackResource;
};

ResourceSlots* bnet_ConnectionInfo_ctor(ResourceSlots* destination, const ResourceSlots* source);

ResourceSet* bnet_Network_NetworkLoopArrayAllocator_ctor(ResourceSet* destination, const ResourceSet* source)
{
    bnet_ConnectionInfo_ctor(&destination->resources, &source->resources);
    destination->activeCount = source->activeCount;
    destination->nextSlot = source->nextSlot;
    destination->owner = source->owner;
    destination->resourceTable = source->resourceTable;
    destination->fallbackResource = source->fallbackResource;
    return destination;
}
}   // namespace ns_bnet_Network_NetworkLoopArrayAllocator_ctor

// @f4 0x1425f1740
namespace ns_bnet_Network_NetworkLoopArrayAllocator_ctor_ConnectionInfo {
struct Arg2;
struct Object;
struct Arg5;
struct Arg4;

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x1b0];
	unsigned int u1c8;
};

struct Object
{
	char pad00[0xd028];
	unsigned int ud028;
	unsigned int ud02c;
	unsigned __int64 ud030;
	unsigned __int64 ud038;
	unsigned __int64 ud040;
};

struct Arg5
{
	unsigned __int64 u0;
};

struct Arg4
{
	unsigned __int64 u0;
};

void bnet_ConnectionInfo_ctor();

Object* bnet_Network_NetworkLoopArrayAllocator_ctor_ConnectionInfo(Object* apThis, void*, Arg2* apArg2, unsigned __int64 auiArg3, Arg4* apArg4, Arg5* apArg5)
{
	bnet_ConnectionInfo_ctor();
	apThis->ud028 = apArg2->u14;
	apThis->ud02c = apArg2->u1c8;
	apThis->ud030 = auiArg3;
	apThis->ud038 = apArg5->u0;
	apThis->ud040 = apArg4->u0;
	return apThis;
}
}   // namespace ns_bnet_Network_NetworkLoopArrayAllocator_ctor_ConnectionInfo

// @f4 0x1425f5270
// src: reasoned name for the record used to initialize each array element.
struct RecordInitializer
{
    std::aligned_storage<0xd028, 8>::type recordData;
    uint32_t key;
    uint32_t flags;
    const void* payload;
    uintptr_t metadata;
    uintptr_t context;
};

// src: reasoned name for the records allocated and constructed here.
class LargeArrayElement
{
public:
    explicit LargeArrayElement(RecordInitializer& source);

private:
    std::aligned_storage<0xd590, 8>::type recordData;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void bnet_NetworkLoop_ctor(LargeArrayElement* element, RecordInitializer& source,
                          uint32_t flags, uint32_t* key, const void* payload,
                          uintptr_t* context, uintptr_t* metadata);

inline LargeArrayElement::LargeArrayElement(RecordInitializer& source)
{
    bnet_NetworkLoop_ctor(this, source, source.flags, &source.key, source.payload,
                  &source.context, &source.metadata);
}

LargeArrayElement* bnet_Network_NetworkLoopArrayAllocator_NewArray(RecordInitializer& source, size_t count)
{
    LargeArrayElement* records =
        static_cast<LargeArrayElement*>(bnet_impl_Memory_s_allocator(count * sizeof(LargeArrayElement)));
    if (count != 0)
    {
        LargeArrayElement* next = records;
        do
        {
            void* destination = next;
            new (destination) LargeArrayElement(source);
            ++next;
        } while (--count != 0);
    }
    return records;
}

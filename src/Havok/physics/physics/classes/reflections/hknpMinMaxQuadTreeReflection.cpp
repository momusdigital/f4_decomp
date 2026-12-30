// Functions of Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a1c0  Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection.cpp:62
namespace ns_hknpMinMaxQuadTree_MinMaxLevel_staticClass {
extern unsigned char hknpMinMaxQuadTreeMinMaxLevelClass[];

void* hknpMinMaxQuadTree_MinMaxLevel_staticClass()
{
    return hknpMinMaxQuadTreeMinMaxLevelClass;
}
}   // namespace ns_hknpMinMaxQuadTree_MinMaxLevel_staticClass

// @f4 0x141e0a1d0  Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection.cpp:117
namespace ns_hknpMinMaxQuadTree_staticClass {
extern unsigned char hknpMinMaxQuadTreeClass[];

void* hknpMinMaxQuadTree_staticClass()
{
    return hknpMinMaxQuadTreeClass;
}
}   // namespace ns_hknpMinMaxQuadTree_staticClass

// @f4 0x141e0a1e0  Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection.cpp:69
namespace ns_finishLoadedObjecthknpMinMaxQuadTreeMinMaxLevel {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpMinMaxQuadTreeMinMaxLevel() {
}
}   // namespace ns_finishLoadedObjecthknpMinMaxQuadTreeMinMaxLevel

// @f4 0x141e0a1f0  Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection.cpp:75
namespace ns_cleanupLoadedObjecthknpMinMaxQuadTreeMinMaxLevel {
// src: PC_PDB_2019 0x141e0a1f0

// Memory allocator interface: the game's global allocator at hkContainerHeapAllocator_s_alloc is one of these.
class hkMemoryAllocator
{
public:
    virtual void slot00();
    virtual void blockAlloc();
    virtual void slot10();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int numBytes);
};

// The allocator object itself, declared as raw storage and viewed as an allocator interface.
extern uint8_t hkContainerHeapAllocator_s_alloc[];

// An hkArray of 4-byte elements: data pointer, size, capacity with flags.
struct MinMaxLevelArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void cleanupLoadedObjecthknpMinMaxQuadTreeMinMaxLevel(MinMaxLevelArray* p)
{
    p->m_size = 0;
    if (p->m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = *(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        allocator.blockFree(p->m_data, (p->m_capacityAndFlags & 0x3fffffff) * 4);
    }
    p->m_data = 0;
    p->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_cleanupLoadedObjecthknpMinMaxQuadTreeMinMaxLevel

// @f4 0x141e0a260  Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection.cpp:124
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpMinMaxQuadTree() {
}

// @f4 0x141e0a270  Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection.cpp:130
namespace ns_cleanupLoadedObjecthknpMinMaxQuadTree {
extern "C" void hknpMinMaxQuadTree_dtor(void* self);
// src: PC_PDB_2019 0x141e0a270
void cleanupLoadedObjecthknpMinMaxQuadTree(void* p) { hknpMinMaxQuadTree_dtor(p); }
}   // namespace ns_cleanupLoadedObjecthknpMinMaxQuadTree

// @f4 0x141e0a280  Havok/physics/physics/collide/shape/composite/heightfield/hknpMinMaxQuadTree.inl:26
namespace ns_hknpMinMaxQuadTree_MinMaxLevel_ctor {
struct MinMaxLevel
{
    void* hknpMinMaxQuadTree_MinMaxLevel_ctor();
};

void* MinMaxLevel::hknpMinMaxQuadTree_MinMaxLevel_ctor()
{
    return this;
}
}   // namespace ns_hknpMinMaxQuadTree_MinMaxLevel_ctor

// @f4 0x141e0a290  Havok/physics/physics/collide/shape/composite/heightfield/hknpMinMaxQuadTree.h:29
namespace ns_hknpMinMaxQuadTree_MinMaxLevel_operator_new {
// src: PC_PDB_2019 0x141e0a290
namespace hknpMinMaxQuadTree {
class MinMaxLevel {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hknpMinMaxQuadTree::MinMaxLevel::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hknpMinMaxQuadTree_MinMaxLevel_operator_new

// @f4 0x141e0a2a0  Havok/physics/physics/collide/shape/composite/heightfield/hknpMinMaxQuadTree.h:56
namespace ns_hknpMinMaxQuadTree_operator_new {
// src: PC_PDB_2019 0x141e0a2a0
class hknpMinMaxQuadTree {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpMinMaxQuadTree::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hknpMinMaxQuadTree_operator_new

// @f4 0x141e0a2b0  Havok/physics/physics/collide/shape/composite/heightfield/hknpMinMaxQuadTree.h:56
namespace ns_hknpMinMaxQuadTree_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpMinMaxQuadTree_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x30));
  }
  return;
}
}   // namespace ns_hknpMinMaxQuadTree_operator_delete

// @f4 0x141e0a2f0
namespace ns_hknpMinMaxQuadTree_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpMinMaxQuadTree_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpMinMaxQuadTree_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hknpMinMaxQuadTree_scalar_deleting_dtor

// @f4 0x142b13150  Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection.cpp:114
namespace ns_init_hknpMinMaxQuadTreeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hknpMinMaxQuadTreeClass;
extern const hkClassMember hknpMinMaxQuadTreeClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hknpMinMaxQuadTreeClass()
{
    hkClass_ctor(&hknpMinMaxQuadTreeClass, "hknpMinMaxQuadTree", 0, 48,
        0, 0, 0, 0, &hknpMinMaxQuadTreeClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpMinMaxQuadTreeClass

// @f4 0x142b131b0  Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection.cpp:59
namespace ns_init_hknpMinMaxQuadTreeMinMaxLevelClass {
extern unsigned char hknpMinMaxQuadTree_MinMaxLevelClass_Members[];
extern unsigned char hknpMinMaxQuadTreeMinMaxLevelClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMinMaxQuadTreeMinMaxLevelClass()
{
    hkClass_ctor(hknpMinMaxQuadTreeMinMaxLevelClass, "hknpMinMaxQuadTreeMinMaxLevel", 0, 24, 0, 0, 0, 0, hknpMinMaxQuadTree_MinMaxLevelClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpMinMaxQuadTreeMinMaxLevelClass

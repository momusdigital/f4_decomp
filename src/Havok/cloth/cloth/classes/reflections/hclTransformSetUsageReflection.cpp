// Functions of Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141e0a360  Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection.cpp:144
namespace ns_hclTransformSetUsage_staticClass {
extern unsigned char hclTransformSetUsageClass[];

void* hclTransformSetUsage_staticClass()
{
    return hclTransformSetUsageClass;
}
}   // namespace ns_hclTransformSetUsage_staticClass

// @f4 0x141e0a370  Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection.cpp:91
extern unsigned char hclTransformSetUsageTransformTrackerClass[];

void* hclTransformSetUsage_TransformTracker_staticClass()
{
    return hclTransformSetUsageTransformTrackerClass;
}

// @f4 0x141e0a380  Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection.cpp:98
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclTransformSetUsageTransformTracker() {
}

// @f4 0x141e0a390  Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection.cpp:104
void hclTransformSetUsage_TransformTracker_dtor();

void cleanupLoadedObjecthclTransformSetUsageTransformTracker(void)
{
    hclTransformSetUsage_TransformTracker_dtor();
    return;
}

// @f4 0x141e0a3a0  Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection.cpp:151
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthclTransformSetUsage() {
}

// @f4 0x141e0a3b0  Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection.cpp:157
void hclTransformSetUsage_dtor();

void cleanupLoadedObjecthclTransformSetUsage(void)
{
    hclTransformSetUsage_dtor();
    return;
}

// @f4 0x141e0a3c0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsage.h:84
struct Obj
{
    void* hclTransformSetUsage_TransformTracker_ctor();
};

void* Obj::hclTransformSetUsage_TransformTracker_ctor()
{
    return this;
}

// @f4 0x141e0a3d0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsage.h:80
namespace ns_hclTransformSetUsage_TransformTracker_operator_new {
// src: PC_PDB_2019 0x141e0a3d0
namespace hclTransformSetUsage {
class TransformTracker {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hclTransformSetUsage::TransformTracker::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_operator_new

// @f4 0x141e0a3e0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsage.h:23
namespace ns_hclTransformSetUsage_operator_new {
// src: PC_PDB_2019 0x141e0a3e0
class hclTransformSetUsage {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hclTransformSetUsage::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hclTransformSetUsage_operator_new

// @f4 0x141e0a3f0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsage.h:23
namespace ns_hclTransformSetUsage_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hclTransformSetUsage_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hclTransformSetUsage_operator_delete

// @f4 0x141e0a430
namespace ns_hclTransformSetUsage_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclTransformSetUsage_dtor(void* self);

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
    hclTransformSetUsage_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hclTransformSetUsage_scalar_deleting_dtor

// @f4 0x142b13280  Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection.cpp:141
extern unsigned char hclTransformSetUsageEnums[];
extern unsigned char hclTransformSetUsageClass_Members[];
extern unsigned char hclTransformSetUsageClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclTransformSetUsageClass()
{
    hkClass_ctor(hclTransformSetUsageClass, "hclTransformSetUsage", 0, 24, 0, 0, hclTransformSetUsageEnums, 2, hclTransformSetUsageClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b132f0  Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection.cpp:88
namespace ns_init_hclTransformSetUsageTransformTrackerClass {
extern unsigned char hclTransformSetUsage_TransformTrackerClass_Members[];
extern unsigned char hclTransformSetUsageTransformTrackerClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclTransformSetUsageTransformTrackerClass()
{
    hkClass_ctor(hclTransformSetUsageTransformTrackerClass, "hclTransformSetUsageTransformTracker", 0, 72, 0, 0, 0, 0, hclTransformSetUsage_TransformTrackerClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclTransformSetUsageTransformTrackerClass

// Functions of Havok/behavior/behavior/classes/reflections/hkbMirroredSkeletonInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x1419b5d90  Havok/behavior/behavior/classes/reflections/hkbMirroredSkeletonInfoReflection.cpp:96
namespace ns_finishLoadedObjecthkbMirroredSkeletonInfo {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbMirroredSkeletonInfo_vftable;

void finishLoadedObjecthkbMirroredSkeletonInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbMirroredSkeletonInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbMirroredSkeletonInfo

// @f4 0x1419b5db0  Havok/behavior/behavior/classes/reflections/hkbMirroredSkeletonInfoReflection.cpp:102
namespace ns_cleanupLoadedObjecthkbMirroredSkeletonInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbMirroredSkeletonInfo;

struct hkbMirroredSkeletonInfo
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMirroredSkeletonInfo(hkbMirroredSkeletonInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbMirroredSkeletonInfo

// @f4 0x1419b5dc0  Havok/behavior/behavior/classes/reflections/hkbMirroredSkeletonInfoReflection.cpp:106
extern unsigned char hkbMirroredSkeletonInfo_vftable[];

void* getVtablehkbMirroredSkeletonInfo()
{
    return hkbMirroredSkeletonInfo_vftable;
}

// @f4 0x1419b5dd0  Havok/behavior/behavior/character/hkbMirroredSkeletonInfo.h:42
namespace ns_hkbMirroredSkeletonInfo_ctor {
struct hkbMirroredSkeletonInfo;

struct hkbMirroredSkeletonInfo
{
    void* m0; // +0x0
};

extern unsigned char hkbMirroredSkeletonInfo_vftable[];

hkbMirroredSkeletonInfo* hkbMirroredSkeletonInfo_ctor(hkbMirroredSkeletonInfo* apArg1)
{
    apArg1->m0 = hkbMirroredSkeletonInfo_vftable;
    return apArg1;
}
}   // namespace ns_hkbMirroredSkeletonInfo_ctor

// @f4 0x1419b5de0
namespace ns_hkbMirroredSkeletonInfo_dtor {
struct hkbMirroredSkeletonInfo;
struct hkMemoryAllocator;

struct hkbMirroredSkeletonInfo
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m_bonePairMap_m_data; // +0x20
    int m_bonePairMap_m_size; // +0x28
    int m_bonePairMap_m_capacityAndFlags; // +0x2c
    void* m_partitionPairMap_m_data; // +0x30
    int m_partitionPairMap_m_size; // +0x38
    int m_partitionPairMap_m_capacityAndFlags; // +0x3c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkbMirroredSkeletonInfo_dtor(hkbMirroredSkeletonInfo* apArg1)
{
    int value = apArg1->m_partitionPairMap_m_capacityAndFlags;
    apArg1->m_partitionPairMap_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_partitionPairMap_m_data, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m_partitionPairMap_m_data = 0;
    apArg1->m_partitionPairMap_m_capacityAndFlags = 0x80000000;
    int value2 = (&apArg1->m_bonePairMap_m_capacityAndFlags)[0];
    apArg1->m_bonePairMap_m_size = 0;
    if (value2 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_bonePairMap_m_data, (value2 & 0x3fffffff) + (value2 & 0x3fffffff));
    }
    apArg1->m_bonePairMap_m_data = 0;
    (&apArg1->m_bonePairMap_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbMirroredSkeletonInfo_dtor

// @f4 0x1419b5e80  Havok/behavior/behavior/character/hkbMirroredSkeletonInfo.h:22
namespace ns_hkbMirroredSkeletonInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbMirroredSkeletonInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbMirroredSkeletonInfo_operator_delete

// @f4 0x1419b5ed0
namespace ns_hkbMirroredSkeletonInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbMirroredSkeletonInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbMirroredSkeletonInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbMirroredSkeletonInfo_scalar_deleting_dtor

// @f4 0x142ae5770  Havok/behavior/behavior/classes/reflections/hkbMirroredSkeletonInfoReflection.cpp:86
// Havok type-info registration for hkbMirroredSkeletonInfo.  src: reasoned name (the
// binary has hkxSparselyAnimatedBool_Register; this fills the same kind of info record).
extern void* hkbMirroredSkeletonInfoClass;
extern void* hkReferencedObjectClass_2;
extern void* hkbMirroredSkeletonInfoClass_Members;
extern void* hkbMirroredSkeletonInfo_Default;

extern void* hkClass_ctor(void* info, const char* name, void* vtable, uint32_t size,
                           uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                           void* a9, uint32_t a10, void* a11, uint64_t a12,
                           uint32_t a13, uint32_t a14);

void hkbMirroredSkeletonInfo_Register()
{
    hkClass_ctor(&hkbMirroredSkeletonInfoClass, "hkbMirroredSkeletonInfo", &hkReferencedObjectClass_2, 0x40,
                  0, 0, 0, 0, &hkbMirroredSkeletonInfoClass_Members, 3, &hkbMirroredSkeletonInfo_Default, 0, 0, 1);
}

// @f4 0x142ae57e0  Havok/behavior/behavior/classes/reflections/hkbMirroredSkeletonInfoReflection.cpp:128
namespace ns_init_hkbMirroredSkeletonInfoTypeInfo {
extern const char* hkbMirroredSkeletonInfoTypeInfo;
extern const char* hkbMirroredSkeletonInfoTypeInfo_m_scopedName;
extern void* hkbMirroredSkeletonInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbMirroredSkeletonInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbMirroredSkeletonInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbMirroredSkeletonInfoTypeInfo_m_size;
void* getVtablehkbMirroredSkeletonInfo();
void finishLoadedObjecthkbMirroredSkeletonInfo(void* apObject);
void cleanupLoadedObjecthkbMirroredSkeletonInfo(void* apObject);

void init_hkbMirroredSkeletonInfoTypeInfo()
{
	void* pType = getVtablehkbMirroredSkeletonInfo();
	hkbMirroredSkeletonInfoTypeInfo = "hkbMirroredSkeletonInfo";
	hkbMirroredSkeletonInfoTypeInfo_m_scopedName = "!hkbMirroredSkeletonInfo";
	hkbMirroredSkeletonInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbMirroredSkeletonInfo;
	hkbMirroredSkeletonInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbMirroredSkeletonInfo;
	hkbMirroredSkeletonInfoTypeInfo_m_vtable = pType;
	hkbMirroredSkeletonInfoTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkbMirroredSkeletonInfoTypeInfo

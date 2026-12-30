// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedBoolReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ab8620  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedBoolReflection.cpp:71
namespace ns_finishLoadedObjecthkxSparselyAnimatedBool {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxSparselyAnimatedBool_vftable;

void finishLoadedObjecthkxSparselyAnimatedBool(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxSparselyAnimatedBool_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxSparselyAnimatedBool

// @f4 0x141ab8640  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedBoolReflection.cpp:77
namespace ns_cleanupLoadedObjecthkxSparselyAnimatedBool {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkxSparselyAnimatedBool;

struct hkxSparselyAnimatedBool
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxSparselyAnimatedBool(hkxSparselyAnimatedBool* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxSparselyAnimatedBool

// @f4 0x141ab8650  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedBoolReflection.cpp:81
extern unsigned char hkxSparselyAnimatedBool_vftable[];

void* getVtablehkxSparselyAnimatedBool()
{
    return hkxSparselyAnimatedBool_vftable;
}

// @f4 0x141ab8660  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x141ab8660  hkArrayBase<hkBool>::hkArrayBase<hkBool>(hkFinishLoadedObjectFlag f)
struct hkArray_hkBool_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag
{
    hkArray_hkBool_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag();
};

hkArray_hkBool_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag::hkArray_hkBool_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x141ab8670  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x141ab8670  hkArrayBase<hkBool>::hkArrayBase<hkBool>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkBool_ctor
{
    hkArrayBase_hkBool_ctor();
};

hkArrayBase_hkBool_ctor::hkArrayBase_hkBool_ctor()
{
}

// @f4 0x141ab8680  Havok/common/scenedata/attributes/hkxSparselyAnimatedBool.h:26
namespace ns_hkxSparselyAnimatedBool_ctor {
struct hkxSparselyAnimatedBool;

struct hkxSparselyAnimatedBool
{
    void* m0; // +0x0
};

extern unsigned char hkxSparselyAnimatedBool_vftable[];

hkxSparselyAnimatedBool* hkxSparselyAnimatedBool_ctor(hkxSparselyAnimatedBool* apArg1)
{
    apArg1->m0 = hkxSparselyAnimatedBool_vftable;
    return apArg1;
}
}   // namespace ns_hkxSparselyAnimatedBool_ctor

// @f4 0x141ab8690
namespace ns_hkxSparselyAnimatedBool_dtor {
struct hkxSparselyAnimatedBool;
struct hkMemoryAllocator;

class hkBool;
struct hkxSparselyAnimatedBool
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkBool* m_bools_m_data; // +0x10
    int m_bools_m_size; // +0x18
    int m_bools_m_capacityAndFlags; // +0x1c
    void* m_times_m_data; // +0x20
    int m_times_m_size; // +0x28
    int m_times_m_capacityAndFlags; // +0x2c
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

void* hkxSparselyAnimatedBool_dtor(hkxSparselyAnimatedBool* apArg1)
{
    int value = apArg1->m_times_m_capacityAndFlags;
    apArg1->m_times_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_times_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_times_m_data = 0;
    apArg1->m_times_m_capacityAndFlags = 0x80000000;
    int value2 = (&apArg1->m_bools_m_capacityAndFlags)[0];
    apArg1->m_bools_m_size = 0;
    if (value2 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_bools_m_data, value2 & 0x3fffffff);
    }
    apArg1->m_bools_m_data = 0;
    (&apArg1->m_bools_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkxSparselyAnimatedBool_dtor

// @f4 0x141ab8730  Havok/common/scenedata/attributes/hkxSparselyAnimatedBool.h:22
namespace ns_hkxSparselyAnimatedBool_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxSparselyAnimatedBool_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkxSparselyAnimatedBool_operator_delete

// @f4 0x141ab8780
namespace ns_hkxSparselyAnimatedBool_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;


class hkMemoryRouter
{
public:
    uint8_t m_stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};


class hkxSparselyAnimatedBool : public hkReferencedObject
{
public:
    virtual ~hkxSparselyAnimatedBool();

    void* hkxSparselyAnimatedBool_scalar_deleting_dtor(unsigned int flags);

    hkArray<bool> m_bools;
    hkArray<float> m_times;
};

// Scalar deleting destructor: destroy, then hand the block back to the thread's heap allocator.
void* hkxSparselyAnimatedBool::hkxSparselyAnimatedBool_scalar_deleting_dtor(unsigned int flags)
{
    this->hkxSparselyAnimatedBool::~hkxSparselyAnimatedBool();
    if (flags & 1)
    {
        int size = sizeof(hkxSparselyAnimatedBool);
        if (m_memSize != 0xFFFF)
            size = m_memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace ns_hkxSparselyAnimatedBool_scalar_deleting_dtor

// @f4 0x142aea680  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedBoolReflection.cpp:61
extern unsigned char hkxSparselyAnimatedBoolClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxSparselyAnimatedBoolClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedBoolClass()
{
    hkClass_ctor(hkxSparselyAnimatedBoolClass, "hkxSparselyAnimatedBool", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkxSparselyAnimatedBoolClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142aea6f0  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedBoolReflection.cpp:103
namespace ns_init_hkxSparselyAnimatedBoolTypeInfo {
// The class description a Havok serializer registers at start-up.
// src: STRING "hkxSparselyAnimatedBool" (class name in the executable)
struct hkClassDescription {
    const char* name;        // 0x00
    const char* typeName;    // 0x08
    void* first;             // 0x10
    void* second;            // 0x18
    void* registered;        // 0x20
    uint64_t objectSize;     // 0x28
};

extern hkClassDescription hkxSparselyAnimatedBoolTypeInfo;
extern "C" void* getVtablehkxSparselyAnimatedBool();
extern "C" unsigned char finishLoadedObjecthkxSparselyAnimatedBool[];
extern "C" unsigned char cleanupLoadedObjecthkxSparselyAnimatedBool[];

// src: STRING "hkxSparselyAnimatedBool"
void hkxSparselyAnimatedBool_Register()
{
    void* registered = getVtablehkxSparselyAnimatedBool();
    hkxSparselyAnimatedBoolTypeInfo.name = "hkxSparselyAnimatedBool";
    hkxSparselyAnimatedBoolTypeInfo.typeName = "!hkxSparselyAnimatedBool";
    hkxSparselyAnimatedBoolTypeInfo.first = finishLoadedObjecthkxSparselyAnimatedBool;
    hkxSparselyAnimatedBoolTypeInfo.second = cleanupLoadedObjecthkxSparselyAnimatedBool;
    hkxSparselyAnimatedBoolTypeInfo.registered = registered;
    hkxSparselyAnimatedBoolTypeInfo.objectSize = 0x30;
}
}   // namespace ns_init_hkxSparselyAnimatedBoolTypeInfo

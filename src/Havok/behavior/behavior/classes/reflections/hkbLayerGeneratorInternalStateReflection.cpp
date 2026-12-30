// Functions of Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"

// @f4 0x141de4e10  Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorInternalStateReflection.cpp:71
namespace ns_finishLoadedObjecthkbLayerGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbLayerGeneratorInternalState_vftable;

void finishLoadedObjecthkbLayerGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbLayerGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbLayerGeneratorInternalState

// @f4 0x141de4e30  Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorInternalStateReflection.cpp:77
namespace ns_cleanupLoadedObjecthkbLayerGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbLayerGeneratorInternalState;

struct hkbLayerGeneratorInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLayerGeneratorInternalState(hkbLayerGeneratorInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLayerGeneratorInternalState

// @f4 0x141de4e40  Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorInternalStateReflection.cpp:81
namespace ns_getVtablehkbLayerGeneratorInternalState {
extern unsigned char hkbLayerGeneratorInternalState_vftable[];

void* getVtablehkbLayerGeneratorInternalState()
{
    return hkbLayerGeneratorInternalState_vftable;
}
}   // namespace ns_getVtablehkbLayerGeneratorInternalState

// @f4 0x141de4e50  Havok/common/base/container/array/hkArrayUtil.inl:61
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hkbLayerGenerator_LayerInternalState() {
}

// @f4 0x141de4e60  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_ctor_hkbLayerGenerator {
struct Obj
{
    void* hkArray_ctor_hkbLayerGenerator();
};

void* Obj::hkArray_ctor_hkbLayerGenerator()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hkbLayerGenerator

// @f4 0x141de4e70  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_ctor {
struct Obj
{
    void* hkArrayBase_hkbLayerGenerator_LayerInternalState_ctor();
};

void* Obj::hkArrayBase_hkbLayerGenerator_LayerInternalState_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_ctor

// @f4 0x141de4e80  Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorInternalState.h:30
namespace ns_hkbLayerGeneratorInternalState_ctor {
struct hkbLayerGeneratorInternalState;

struct hkbLayerGeneratorInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbLayerGeneratorInternalState_vftable[];

hkbLayerGeneratorInternalState* hkbLayerGeneratorInternalState_ctor(hkbLayerGeneratorInternalState* apArg1)
{
    apArg1->m0 = hkbLayerGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbLayerGeneratorInternalState_ctor

// @f4 0x141de4e90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkbLayerGenerator {
// src: PC_PDB_2019 0x140060630 (twin 0x141de4e90)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkbLayerGenerator

// @f4 0x141de4f70  Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbLayerGeneratorInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de5060  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141de5060)


struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_clearAndDeallocate

// @f4 0x141de50d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbLayerGenerator {
// src: PC_PDB_2019 0x140060630 (twin 0x141de50d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbLayerGenerator

// @f4 0x142afd780  Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorInternalStateReflection.cpp:61
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbLayerGeneratorInternalStateClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkbLayerGeneratorInternalStateClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkbLayerGeneratorInternalStateClass()
{
    hkClass_ctor(&hkbLayerGeneratorInternalStateClass, "hkbLayerGeneratorInternalState", &hkReferencedObjectClass_2, 0x30,
        0, 0, 0, 0, hkbLayerGeneratorInternalStateClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142afd7f0  Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorInternalStateReflection.cpp:103
namespace ns_init_hkbLayerGeneratorInternalStateTypeInfo {
extern const char* hkbLayerGeneratorInternalStateTypeInfo;
extern const char* hkbLayerGeneratorInternalStateTypeInfo_m_scopedName;
extern void* hkbLayerGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbLayerGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbLayerGeneratorInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbLayerGeneratorInternalStateTypeInfo_m_size;
void* getVtablehkbLayerGeneratorInternalState();
void finishLoadedObjecthkbLayerGeneratorInternalState(void* apObject);
void cleanupLoadedObjecthkbLayerGeneratorInternalState(void* apObject);

void init_hkbLayerGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbLayerGeneratorInternalState();
	hkbLayerGeneratorInternalStateTypeInfo = "hkbLayerGeneratorInternalState";
	hkbLayerGeneratorInternalStateTypeInfo_m_scopedName = "!hkbLayerGeneratorInternalState";
	hkbLayerGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbLayerGeneratorInternalState;
	hkbLayerGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbLayerGeneratorInternalState;
	hkbLayerGeneratorInternalStateTypeInfo_m_vtable = pType;
	hkbLayerGeneratorInternalStateTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbLayerGeneratorInternalStateTypeInfo

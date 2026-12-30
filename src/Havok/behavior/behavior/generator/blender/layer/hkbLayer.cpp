// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "havok_base.h"
#include "types/hkbVariableBindingSet.h"
#include "types/hkbBoneWeightArray.h"

// @f4 0x141ee9be0  Havok/behavior/behavior/generator/blender/layer/hkbLayer.cpp:24
namespace ns_hkbLayer_ctor {
struct hkbLayer;

struct hkbLayer
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    hkbVariableBindingSet* m_variableBindingSet; // +0x10
    void* m_cachedBindables_m_data; // +0x18
    int m_cachedBindables_m_size; // +0x20
    unsigned int m_cachedBindables_m_capacityAndFlags; // +0x24
    unsigned short m28; // +0x28
    uint8_t pad2a[0x6];
    void* __restrict m30; // +0x30
    int m_weight; // +0x38
    uint8_t pad3c[0x4];
    hkbBoneWeightArray* m_boneWeights; // +0x40
    void* m48; // +0x48
    __int64 m50; // +0x50
    uint8_t m_onByDefault;
    uint8_t m_useMotion; // +0x58
    unsigned char m_forceFullFadeDurations; // +0x5a
};

extern unsigned char hkbLayer_vftable[];

hkbLayer* hkbLayer_ctor(hkbLayer* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_variableBindingSet = 0;
    (&apArg1->m_cachedBindables_m_data)[0] = 0;
    (&apArg1->m_cachedBindables_m_size)[0] = 0;
    apArg1->m_cachedBindables_m_capacityAndFlags = 0x80000000;
    apArg1->m28 = 0;
    (&apArg1->m0)[0] = hkbLayer_vftable;
    apArg1->m30 = 0;
    apArg1->m_weight = 0x3f800000;
    apArg1->m_boneWeights = 0;
    apArg1->m48 = 0;
    apArg1->m50 = -0x1;
    apArg1->m_onByDefault = 0x0; apArg1->m_useMotion = 0x1;
    (&apArg1->m_forceFullFadeDurations)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbLayer_ctor

// @f4 0x141ee9e60  Havok/behavior/behavior/generator/blender/layer/hkbLayer.cpp:64
namespace ns_hkbLayer_dtor {
struct hkbLayer;

struct hkbLayer
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    hkbBoneWeightArray* m_boneWeights; // +0x40
};

extern unsigned char hkbLayer_vftable[];
void hkbBindable_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbLayer_dtor(hkbLayer* apArg1)
{
    apArg1->m0 = hkbLayer_vftable;
    if (apArg1->m_boneWeights != 0)
    {
        HkRemoveReference(apArg1->m_boneWeights);
    }
    apArg1->m_boneWeights = 0;
    hkbBindable_dtor(apArg1);
}
}   // namespace ns_hkbLayer_dtor

// @f4 0x141ee9ed0  Havok/behavior/behavior/generator/blender/layer/hkbLayer.cpp:60
namespace ns_hkbLayer_ctor_hkFinishLoadedObjectFlag {
struct hkbLayer;

struct hkbLayer
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m_cachedBindables_m_data; // +0x18
    int m_cachedBindables_m_size; // +0x20
    unsigned int m_cachedBindables_m_capacityAndFlags; // +0x24
};

extern unsigned char hkbLayer_vftable[];

hkbLayer* hkbLayer_ctor_hkFinishLoadedObjectFlag(hkbLayer* apArg1)
{
    apArg1->m_cachedBindables_m_capacityAndFlags = 0x80000000;
    apArg1->m_cachedBindables_m_data = 0;
    apArg1->m_cachedBindables_m_size = 0;
    apArg1->m0 = hkbLayer_vftable;
    return apArg1;
}
}   // namespace ns_hkbLayer_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ee9ef0  Havok/behavior/behavior/generator/blender/layer/hkbLayer.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbLayer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ee9f40
namespace ns_hkbLayer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter {
    uint8_t m_pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkbLayer {
public:
    uint16_t m_pad8;
    uint16_t m_memSizeAndFlags;
    uint8_t m_pad[0x60 - 0x0C];

    virtual ~hkbLayer();
};

// src: PC_PDB_2019 0x141ee9f40
void* hkbLayer_scalar_deleting_dtor(hkbLayer* self, unsigned int flags)
{
    self->hkbLayer::~hkbLayer();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xFFFF) ? static_cast<int>(sizeof(hkbLayer)) : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkbLayer_scalar_deleting_dtor

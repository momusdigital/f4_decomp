// Functions of Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "fields/hkbExtrapolatingTransitionEffect.h"

// @f4 0x141de3590  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection.cpp:81
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbExtrapolatingTransitionEffect(void* apThis)
{
	if (apThis)
		hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de35b0  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection.cpp:87
namespace ns_cleanupLoadedObjecthkbExtrapolatingTransitionEffect {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbExtrapolatingTransitionEffect;

struct hkbExtrapolatingTransitionEffect
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtrapolatingTransitionEffect(hkbExtrapolatingTransitionEffect* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExtrapolatingTransitionEffect

// @f4 0x141de35c0  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection.cpp:91
namespace ns_getVtablehkbExtrapolatingTransitionEffect {
void hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbExtrapolatingTransitionEffect()
{
    char u[0x2b0];
    hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(u, 0);
    return *(void**)u;
}
}   // namespace ns_getVtablehkbExtrapolatingTransitionEffect

// @f4 0x141de35e0  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.h:147
extern uint8_t hkbExtrapolatingTransitionEffect_vftable[];
extern void hkbGeneratorPartitionInfo_ctor(uint64_t);
extern void hkbGeneratorSyncInfo_ctor(uint64_t);
extern void hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void);

uint64_t * hkbExtrapolatingTransitionEffect_ctor_hkFinishLoadedObjectFlag(uint64_t *self)
{
  hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag();
  *self = reinterpret_cast<uint64_t>(hkbExtrapolatingTransitionEffect_vftable);
  hkbGeneratorSyncInfo_ctor((uint64_t)(self + 0x28));
  hkbGeneratorPartitionInfo_ctor((uint64_t)(self + 0x3d));
  *(uint32_t *)&((fields::hkbExtrapolatingTransitionEffect *)self)->m_pose_m_capacityAndFlags = 0x80000000;
  self[0x4e] = 0;
  *(uint32_t *)(self + 0x4f) = 0;
  self[0x50] = 0;
  *(uint32_t *)(self + 0x51) = 0;
  *(uint32_t *)&((fields::hkbExtrapolatingTransitionEffect *)self)->m_additivePose_m_capacityAndFlags = 0x80000000;
  self[0x52] = 0;
  *(uint32_t *)(self + 0x53) = 0;
  *(uint32_t *)&((fields::hkbExtrapolatingTransitionEffect *)self)->m_boneWeights_m_capacityAndFlags = 0x80000000;
  return self;
}

// @f4 0x141de3710
namespace ns_hkbExtrapolatingTransitionEffect_dtor {
class hkMemoryAllocator {
public:
    virtual void* allocate(int numBytes);
    virtual void* allocateAligned(int numBytes, int alignment);
    virtual void* blockAllocate(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void deallocate(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct hkArrayQsTransform {
    hkQsTransformf* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArrayQsTransform()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hkQsTransformf));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayFloat {
    float* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArrayFloat()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(float));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkbBlendingTransitionEffect {
public:
    virtual ~hkbBlendingTransitionEffect();
    char m_padding[616];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    hkArrayQsTransform m_pose;
    hkArrayQsTransform m_additivePose;
    hkArrayFloat m_boneWeights;
    float m_toGeneratorDuration;
};

void hkbBlendingTransitionEffect_dtor(hkbExtrapolatingTransitionEffect* p);

// src: PC_PDB_2019 0x141de3710
void hkbExtrapolatingTransitionEffect_dtor(hkbExtrapolatingTransitionEffect* p)
{
    p->m_boneWeights.~hkArrayFloat();
    p->m_additivePose.~hkArrayQsTransform();
    p->m_pose.~hkArrayQsTransform();
    hkbBlendingTransitionEffect_dtor(p);
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_dtor

// @f4 0x141de3820  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.h:29
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbExtrapolatingTransitionEffect_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de3870
namespace ns_hkbExtrapolatingTransitionEffect_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbExtrapolatingTransitionEffect_dtor(void* self);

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
    hkbExtrapolatingTransitionEffect_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x2b0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_scalar_deleting_dtor

// @f4 0x142afc240  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection.cpp:71
extern unsigned char hkbExtrapolatingTransitionEffect_Members[];
extern unsigned char hkbBlendingTransitionEffectClass[];
extern unsigned char hkbExtrapolatingTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbExtrapolatingTransitionEffectClass()
{
    hkClass_ctor(hkbExtrapolatingTransitionEffectClass, "hkbExtrapolatingTransitionEffect", hkbBlendingTransitionEffectClass, 688, 0, 0, 0, 0, hkbExtrapolatingTransitionEffect_Members, 11, 0, 0, 0, 0);
}

// @f4 0x142afc2b0  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection.cpp:113
namespace ns_init_hkbExtrapolatingTransitionEffectTypeInfo {
extern const char* hkbExtrapolatingTransitionEffectTypeInfo;
extern const char* hkbExtrapolatingTransitionEffectTypeInfo_m_scopedName;
extern void* hkbExtrapolatingTransitionEffectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectTypeInfo_m_vtable;
extern unsigned __int64 hkbExtrapolatingTransitionEffectTypeInfo_m_size;
void* getVtablehkbExtrapolatingTransitionEffect();
void finishLoadedObjecthkbExtrapolatingTransitionEffect(void* apObject);
void cleanupLoadedObjecthkbExtrapolatingTransitionEffect(void* apObject);

void init_hkbExtrapolatingTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbExtrapolatingTransitionEffect();
	hkbExtrapolatingTransitionEffectTypeInfo = "hkbExtrapolatingTransitionEffect";
	hkbExtrapolatingTransitionEffectTypeInfo_m_scopedName = "!hkbExtrapolatingTransitionEffect";
	hkbExtrapolatingTransitionEffectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExtrapolatingTransitionEffect;
	hkbExtrapolatingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExtrapolatingTransitionEffect;
	hkbExtrapolatingTransitionEffectTypeInfo_m_vtable = pType;
	hkbExtrapolatingTransitionEffectTypeInfo_m_size = 0x2b0;
}
}   // namespace ns_init_hkbExtrapolatingTransitionEffectTypeInfo

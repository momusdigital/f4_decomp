// Functions of Havok/behavior/utilities/classes/reflections/hkbHoldFromBlendingTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dee600  Havok/behavior/utilities/classes/reflections/hkbHoldFromBlendingTransitionEffectReflection.cpp:92
extern uint8_t hkbHoldFromBlendingTransitionEffect_vftable[];
extern void hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void);

void finishLoadedObjecthkbHoldFromBlendingTransitionEffect(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag();
    *p = reinterpret_cast<uint64_t>(hkbHoldFromBlendingTransitionEffect_vftable);
  }
  return;
}

// @f4 0x141dee630  Havok/behavior/utilities/classes/reflections/hkbHoldFromBlendingTransitionEffectReflection.cpp:98
namespace ns_cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbHoldFromBlendingTransitionEffect;

struct hkbHoldFromBlendingTransitionEffect
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect(hkbHoldFromBlendingTransitionEffect* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect

// @f4 0x141dee640  Havok/behavior/utilities/classes/reflections/hkbHoldFromBlendingTransitionEffectReflection.cpp:102
namespace ns_getVtablehkbHoldFromBlendingTransitionEffect {
// src: PC_PDB_2019 0x141dee640


// The constraint data base; its constructor is external.
class hkbBlendingTransitionEffect
{
public:
    hkbBlendingTransitionEffect(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkbHoldFromBlendingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    hkbHoldFromBlendingTransitionEffect(hkFinishLoadedObjectFlag flag) : hkbBlendingTransitionEffect(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x180];
};

// src: PC_PDB_2019 0x141dee640
const void* getVtablehkbHoldFromBlendingTransitionEffect()
{
    hkbHoldFromBlendingTransitionEffect u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkbHoldFromBlendingTransitionEffect

// @f4 0x141dee670  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.h:73
namespace ns_hkbHoldFromBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag {
struct hkbHoldFromBlendingTransitionEffect;

struct hkbHoldFromBlendingTransitionEffect
{
    void* m0; // +0x0
};

extern unsigned char hkbHoldFromBlendingTransitionEffect_vftable[];
void hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbHoldFromBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(hkbHoldFromBlendingTransitionEffect* apArg1)
{
    hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbHoldFromBlendingTransitionEffect_vftable;
    return apArg1;
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dee6c0  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbHoldFromBlendingTransitionEffect_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141dee710
namespace ns_hkbHoldFromBlendingTransitionEffect_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlendingTransitionEffect_dtor(void* self);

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
    hkbBlendingTransitionEffect_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x190 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_scalar_deleting_dtor

// @f4 0x142b04b50  Havok/behavior/utilities/classes/reflections/hkbHoldFromBlendingTransitionEffectReflection.cpp:82
extern unsigned char hkbHoldFromBlendingTransitionEffect_Members[];
extern unsigned char hkbHoldFromBlendingTransitionEffect_Default[];
extern unsigned char hkbBlendingTransitionEffectClass[];
extern unsigned char hkbHoldFromBlendingTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHoldFromBlendingTransitionEffectClass()
{
    hkClass_ctor(hkbHoldFromBlendingTransitionEffectClass, "hkbHoldFromBlendingTransitionEffect", hkbBlendingTransitionEffectClass, 400, 0, 0, 0, 0, hkbHoldFromBlendingTransitionEffect_Members, 4, hkbHoldFromBlendingTransitionEffect_Default, 0, 0, 0);
}

// @f4 0x142b04bc0  Havok/behavior/utilities/classes/reflections/hkbHoldFromBlendingTransitionEffectReflection.cpp:124
extern const void* hkbHoldFromBlendingTransitionEffectTypeInfo;
extern const void* hkbHoldFromBlendingTransitionEffectTypeInfo_m_scopedName;
extern void (*hkbHoldFromBlendingTransitionEffectTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbHoldFromBlendingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbHoldFromBlendingTransitionEffectTypeInfo_m_vtable;
extern unsigned __int64 hkbHoldFromBlendingTransitionEffectTypeInfo_m_size;
extern char str_hkbHoldFromBlendingTransitionEffect[];
extern char str_hkbHoldFromBlendingTransitionEffect_2[];
void* getVtablehkbHoldFromBlendingTransitionEffect();
void finishLoadedObjecthkbHoldFromBlendingTransitionEffect();
void cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect();

void init_hkbHoldFromBlendingTransitionEffectTypeInfo()
{
	void* pResult = getVtablehkbHoldFromBlendingTransitionEffect();
	hkbHoldFromBlendingTransitionEffectTypeInfo = str_hkbHoldFromBlendingTransitionEffect;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_scopedName = str_hkbHoldFromBlendingTransitionEffect_2;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHoldFromBlendingTransitionEffect;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_vtable = pResult;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_size = 0x190;
}

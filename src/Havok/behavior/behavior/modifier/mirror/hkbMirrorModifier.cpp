// Functions of Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "enums/hkbNodeType.h"

// @f4 0x141eef380  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.cpp:19
namespace ns_hkbMirrorModifier_ctor {
struct hkbMirrorModifier;

struct hkbMirrorModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m_enable; // +0x50
    uint8_t pad51[0x7];
    unsigned char m_isAdditive; // +0x58
};

extern unsigned char hkbMirrorModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbMirrorModifier_ctor(hkbMirrorModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_MIRROR_MODIFIER);
    apArg1->m_enable = 1;
    apArg1->m0 = hkbMirrorModifier_vftable;
    apArg1->m_isAdditive = 0;
    return apArg1;
}
}   // namespace ns_hkbMirrorModifier_ctor

// @f4 0x141eef3c0  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.cpp:25
namespace ns_hkbMirrorModifier_ctor_2 {
struct hkbMirrorModifier;
struct Object2;

struct hkbMirrorModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbMirrorModifier_vftable[];
void hkbNode_ctor(void*, void*);

void* hkbMirrorModifier_ctor_2(hkbMirrorModifier* apArg1, Object2* mod)
{
    hkbNode_ctor(apArg1, mod);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = mod->m50;
    apArg1->m0 = hkbMirrorModifier_vftable;
    apArg1->m58 = mod->m58;
    return apArg1;
}
}   // namespace ns_hkbMirrorModifier_ctor_2

// @f4 0x141eef410  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.cpp:38
namespace ns_hkbMirrorModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbMirrorModifier_ctor_2(uint64_t, uint64_t);

void hkbMirrorModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 == 0) {
    return;
  }
  hkbMirrorModifier_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbMirrorModifier_cloneNode

// @f4 0x141eef460  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.cpp:43
// src: PC_PDB_2019 0x141eef460 (declaration types; members are read and written at byte offsets)

uint8_t* hkbCharacterSetup_getMirroredSkeleton(uint8_t*);
void hkbMirrorModifierUtils_modifyInternal(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*);

void hkbMirrorModifier_modify(uint8_t* self, uint8_t* context, uint8_t* inOut)
{
    uint64_t t0;
    uint64_t t1;
    uint8_t* mirroredSkeleton;
    t0 = *(uint64_t*)(context);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x78);
    mirroredSkeleton = hkbCharacterSetup_getMirroredSkeleton((uint8_t*)t1);
    if (((uint64_t)mirroredSkeleton != (uint64_t)0)) {
        hkbMirrorModifierUtils_modifyInternal(self, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x20), mirroredSkeleton, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x20) + 0x38), (uint8_t*)((uint64_t)(int64_t)*(int16_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(context) + 0x30)) + 0x14) + *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(context) + 0x30))), inOut);
    }
}

// @f4 0x141eef4e0  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.cpp:75
namespace ns_hkbMirrorModifier_predictiveModify {
struct hkbMirrorModifier;

struct hkbMirrorModifier
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void hkbMirrorModifier_predictiveModify(hkbMirrorModifier* apArg1)
{
    apArg1->vf23();
}
}   // namespace ns_hkbMirrorModifier_predictiveModify

// @f4 0x141eef4f0  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.cpp:60
void hkbGeneratorSyncInfo_mirrorSyncInfo(void*, void*, void*);

void hkbMirrorModifier_modifySyncInfo(void* apArg1, void* apArg2, void* apArg3)
{
    hkbGeneratorSyncInfo_mirrorSyncInfo(apArg3, apArg2, apArg3);
}

// @f4 0x141eef500  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.cpp:66
extern void hkbGeneratorPartitionInfo_mirror(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbCharacterSetup_getMirroredSkeleton(void);

void hkbMirrorModifier_modifyPartitionInfo(uint64_t self,int64_t *context,uint64_t partitionInfo)
{
  uint64_t value1;
  uint64_t mirroredSkeleton;

  value1 = *(uint64_t *)(*(int64_t *)(*context + 0x78) + 0x20);
  mirroredSkeleton = hkbCharacterSetup_getMirroredSkeleton();
  hkbGeneratorPartitionInfo_mirror((uint64_t)(partitionInfo), (uint64_t)(value1), (uint64_t)(mirroredSkeleton));
  return;
}

// @f4 0x141eef540  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.cpp:30
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbMirrorModifier : public hkbModifier {
public:
  virtual ~hkbMirrorModifier();
  hkbMirrorModifier(hkFinishLoadedObjectFlag f);
};
hkbMirrorModifier::hkbMirrorModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x51;
}

// @f4 0x141eef580  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.h:21
namespace ns_hkbMirrorModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbMirrorModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbMirrorModifier_operator_new

// @f4 0x141eef5b0  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifier.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbMirrorModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141eef600
namespace ns_hkbMirrorModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbMirrorModifier_scalar_deleting_dtor

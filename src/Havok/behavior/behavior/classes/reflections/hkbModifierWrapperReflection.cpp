// Functions of Havok/behavior/behavior/classes/reflections/hkbModifierWrapperReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141de5820  Havok/behavior/behavior/classes/reflections/hkbModifierWrapperReflection.cpp:79
extern uint8_t hkbModifierWrapper_vftable[];
extern void hkbNode_ctor_hkFinishLoadedObjectFlag(void);

void finishLoadedObjecthkbModifierWrapper(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    hkbNode_ctor_hkFinishLoadedObjectFlag();
    *p = reinterpret_cast<uint64_t>(hkbModifierWrapper_vftable);
  }
  return;
}

// @f4 0x141de5850  Havok/behavior/behavior/classes/reflections/hkbModifierWrapperReflection.cpp:85
namespace ns_cleanupLoadedObjecthkbModifierWrapper {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbModifierWrapper;

struct hkbModifierWrapper
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifierWrapper(hkbModifierWrapper* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbModifierWrapper

// @f4 0x141de5860  Havok/behavior/behavior/classes/reflections/hkbModifierWrapperReflection.cpp:89
namespace ns_getVtablehkbModifierWrapper {
// src: PC_PDB_2019 0x141de5860


// The constraint data base; its constructor is external.
class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkbModifierWrapper : public hkbNode
{
public:
    hkbModifierWrapper(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x50];
};

// src: PC_PDB_2019 0x141de5860
const void* getVtablehkbModifierWrapper()
{
    hkbModifierWrapper u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkbModifierWrapper

// @f4 0x141de58a0  Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper.h:58
namespace ns_hkbModifierWrapper_ctor_hkFinishLoadedObjectFlag {
struct hkbModifierWrapper;

struct hkbModifierWrapper
{
    void* m0; // +0x0
};

extern unsigned char hkbModifierWrapper_vftable[];
void hkbNode_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbModifierWrapper_ctor_hkFinishLoadedObjectFlag(hkbModifierWrapper* apArg1)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbModifierWrapper_vftable;
    return apArg1;
}
}   // namespace ns_hkbModifierWrapper_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de58d0  Havok/common/base/types/hkrefptr.inl:61
// src: PC_PDB_2019 0x141de58d0


// A behavior modifier; only the inherited reference handling is used here.
class hkbModifier : public hkReferencedObject
{
};


template class hkRefPtr<hkbModifier>;

// @f4 0x141de5940  Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbModifierWrapper_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de5990
namespace ns_hkbModifierWrapper_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbModifierWrapper_dtor(void* self);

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
    hkbModifierWrapper_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbModifierWrapper_scalar_deleting_dtor

// @f4 0x142afdfb0  Havok/behavior/behavior/classes/reflections/hkbModifierWrapperReflection.cpp:69
extern unsigned char hkbModifierWrapperClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbModifierWrapperClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbModifierWrapperClass()
{
    hkClass_ctor(hkbModifierWrapperClass, "hkbModifierWrapper", hkbModifierClass, 96, 0, 0, 0, 0, hkbModifierWrapperClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afe020  Havok/behavior/behavior/classes/reflections/hkbModifierWrapperReflection.cpp:111
namespace ns_init_hkbModifierWrapperTypeInfo {
void finishLoadedObjecthkbModifierWrapper(void* object);
void cleanupLoadedObjecthkbModifierWrapper(void* object);
void* getVtablehkbModifierWrapper();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbModifierWrapperTypeInfo;

void init_hkbModifierWrapperTypeInfo()
{
    void* classInfo = getVtablehkbModifierWrapper();
    hkbModifierWrapperTypeInfo.name = "hkbModifierWrapper";
    hkbModifierWrapperTypeInfo.scopedName = "!hkbModifierWrapper";
    hkbModifierWrapperTypeInfo.finishLoaded = finishLoadedObjecthkbModifierWrapper;
    hkbModifierWrapperTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbModifierWrapper;
    hkbModifierWrapperTypeInfo.classInfo = classInfo;
    hkbModifierWrapperTypeInfo.size = 0x60;
}
}   // namespace ns_init_hkbModifierWrapperTypeInfo

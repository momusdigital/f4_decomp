// Functions of Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x1418d14a0  Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection.cpp:280
extern unsigned char hkbPoseMatchingGeneratorClass[];

void* hkbPoseMatchingGenerator_staticClass()
{
    return hkbPoseMatchingGeneratorClass;
}

// @f4 0x1418d14b0  Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection.cpp:287
extern uint8_t hkbPoseMatchingGenerator_vftable[];
extern void hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag(void);

void finishLoadedObjecthkbPoseMatchingGenerator(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag();
    *p = reinterpret_cast<uint64_t>(hkbPoseMatchingGenerator_vftable);
  }
  return;
}

// @f4 0x1418d14e0  Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection.cpp:293
namespace ns_cleanupLoadedObjecthkbPoseMatchingGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbPoseMatchingGenerator;

struct hkbPoseMatchingGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPoseMatchingGenerator(hkbPoseMatchingGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbPoseMatchingGenerator

// @f4 0x1418d14f0  Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection.cpp:297
namespace ns_getVtablehkbPoseMatchingGenerator {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkbBlenderGenerator
{
public:
    hkbBlenderGenerator(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkbPoseMatchingGenerator : public hkbBlenderGenerator
{
public:
    hkbPoseMatchingGenerator(hkFinishLoadedObjectFlag flag) : hkbBlenderGenerator(flag) {}

    uint8_t m_pad[0x128];  // 0x08
};

void* getVtablehkbPoseMatchingGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbPoseMatchingGenerator u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbPoseMatchingGenerator

// @f4 0x1418d1580  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.h:201
namespace ns_hkbPoseMatchingGenerator_ctor_hkFinishLoadedObjectFlag {
struct hkbPoseMatchingGenerator;

struct hkbPoseMatchingGenerator
{
    void* m0; // +0x0
};

extern unsigned char hkbPoseMatchingGenerator_vftable[];
void hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbPoseMatchingGenerator_ctor_hkFinishLoadedObjectFlag(hkbPoseMatchingGenerator* apArg1)
{
    hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbPoseMatchingGenerator_vftable;
    return apArg1;
}
}   // namespace ns_hkbPoseMatchingGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418d15c0  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.h:28
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbPoseMatchingGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418d1610
namespace ns_hkbPoseMatchingGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbPoseMatchingGenerator_dtor(void* self);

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
    hkbPoseMatchingGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbPoseMatchingGenerator_scalar_deleting_dtor

// @f4 0x142ae2910  Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection.cpp:223
extern uint64_t hkbPoseMatchingGeneratorModeEnum;
extern uint64_t hkbPoseMatchingGenerator_Members_11_m_enum;

void init_hkbPoseMatchingGenerator_Members()
{
    hkbPoseMatchingGenerator_Members_11_m_enum = hkbPoseMatchingGeneratorModeEnum;
}

// @f4 0x142ae2920  Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection.cpp:277
extern unsigned char hkbPoseMatchingGeneratorEnums[];
extern const char hkbPoseMatchingGenerator_Default[];
extern unsigned char hkbPoseMatchingGenerator_Members[];
extern unsigned char hkbPoseMatchingGeneratorClass[];
extern unsigned char hkbBlenderGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbPoseMatchingGeneratorClass()
{
    hkClass_ctor(hkbPoseMatchingGeneratorClass, "hkbPoseMatchingGenerator", hkbBlenderGeneratorClass, 304, 0, 0, hkbPoseMatchingGeneratorEnums, 1, hkbPoseMatchingGenerator_Members, 18, hkbPoseMatchingGenerator_Default, 0, 0, 2);
}

// @f4 0x142ae29a0  Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection.cpp:319
void* getVtablehkbPoseMatchingGenerator();
void finishLoadedObjecthkbPoseMatchingGenerator();
void cleanupLoadedObjecthkbPoseMatchingGenerator();

extern const char* hkbPoseMatchingGeneratorTypeInfo;
extern const char* hkbPoseMatchingGeneratorTypeInfo_m_scopedName;
extern void (*hkbPoseMatchingGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbPoseMatchingGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbPoseMatchingGeneratorTypeInfo_m_vtable;
extern uint64_t hkbPoseMatchingGeneratorTypeInfo_m_size;

// Static initializer: fills the class description record for hkbPoseMatchingGenerator.
void init_hkbPoseMatchingGeneratorTypeInfo()
{
    void* parent = getVtablehkbPoseMatchingGenerator();
    hkbPoseMatchingGeneratorTypeInfo_m_size = 0x130;
    hkbPoseMatchingGeneratorTypeInfo = "hkbPoseMatchingGenerator";
    hkbPoseMatchingGeneratorTypeInfo_m_scopedName = "!hkbPoseMatchingGenerator";
    hkbPoseMatchingGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbPoseMatchingGenerator;
    hkbPoseMatchingGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbPoseMatchingGenerator;
    hkbPoseMatchingGeneratorTypeInfo_m_vtable = parent;
}

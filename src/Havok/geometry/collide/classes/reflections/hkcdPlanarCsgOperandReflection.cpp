// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include "havok_base.h"

// @f4 0x141de92f0  Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection.cpp:73
void hkcdPlanarCsgOperand_GeomSource_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkcdPlanarCsgOperandGeomSource(void* object)
{
    if (object != 0)
        hkcdPlanarCsgOperand_GeomSource_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de9310  Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection.cpp:79
namespace ns_cleanupLoadedObjecthkcdPlanarCsgOperandGeomSource {
void hkcdPlanarCsgOperand_GeomSource_dtor();

void cleanupLoadedObjecthkcdPlanarCsgOperandGeomSource(void)
{
    hkcdPlanarCsgOperand_GeomSource_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarCsgOperandGeomSource

// @f4 0x141de9320  Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection.cpp:131
namespace ns_finishLoadedObjecthkcdPlanarCsgOperand {
void hkcdPlanarCsgOperand_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkcdPlanarCsgOperand(void* p)
{
    if (p != 0)
        hkcdPlanarCsgOperand_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkcdPlanarCsgOperand

// @f4 0x141de9340  Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection.cpp:137
namespace ns_cleanupLoadedObjecthkcdPlanarCsgOperand {
struct hkcdPlanarCsgOperand;

struct hkcdPlanarCsgOperand
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdPlanarCsgOperand(hkcdPlanarCsgOperand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarCsgOperand

// @f4 0x141de9350  Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection.cpp:141
namespace ns_getVtablehkcdPlanarCsgOperand {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct LocalHkMemoryResourceContainer
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hkcdPlanarCsgOperand_ctor_hkFinishLoadedObjectFlag(LocalHkMemoryResourceContainer* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkcdPlanarCsgOperand()
{
    hkFinishLoadedObjectFlag flag = {0};
    LocalHkMemoryResourceContainer u;
    hkcdPlanarCsgOperand_ctor_hkFinishLoadedObjectFlag(&u, flag);
    return u.vtable;
}
}   // namespace ns_getVtablehkcdPlanarCsgOperand

// @f4 0x141de9390  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.h:35
namespace ns_hkcdPlanarCsgOperand_GeomSource_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkcdPlanarCsgOperand_GeomSource_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdPlanarCsgOperand_GeomSource_operator_delete

// @f4 0x141de93d0
namespace ns_hkcdPlanarCsgOperand_GeomSource_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarCsgOperand_GeomSource_dtor(void* self);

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
    hkcdPlanarCsgOperand_GeomSource_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdPlanarCsgOperand_GeomSource_scalar_deleting_dtor

// @f4 0x142b013b0  Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection.cpp:121
namespace ns_init_hkcdPlanarCsgOperandClass {
extern unsigned char hkcdPlanarCsgOperand_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarCsgOperandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarCsgOperandClass()
{
    hkClass_ctor(hkcdPlanarCsgOperandClass, "hkcdPlanarCsgOperand", hkReferencedObjectClass_2, 64, 0, 0, 0, 0, hkcdPlanarCsgOperand_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarCsgOperandClass

// @f4 0x142b01420  Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection.cpp:63
namespace ns_init_hkcdPlanarCsgOperandGeomSourceClass {
extern unsigned char hkcdPlanarCsgOperand_GeomSourceClass_Members[];
extern unsigned char hkcdPlanarCsgOperandGeomSourceClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarCsgOperandGeomSourceClass()
{
    hkClass_ctor(hkcdPlanarCsgOperandGeomSourceClass, "hkcdPlanarCsgOperandGeomSource", 0, 24, 0, 0, 0, 0, hkcdPlanarCsgOperand_GeomSourceClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarCsgOperandGeomSourceClass

// @f4 0x142b01480  Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection.cpp:163
namespace ns_init_hkcdPlanarCsgOperandTypeInfo {
extern const char* hkcdPlanarCsgOperandTypeInfo;
extern const char* hkcdPlanarCsgOperandTypeInfo_m_scopedName;
extern void* hkcdPlanarCsgOperandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarCsgOperandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarCsgOperandTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarCsgOperandTypeInfo_m_size;
void* getVtablehkcdPlanarCsgOperand();
void finishLoadedObjecthkcdPlanarCsgOperand(void* apObject);
void cleanupLoadedObjecthkcdPlanarCsgOperand(void* apObject);

void init_hkcdPlanarCsgOperandTypeInfo()
{
	void* pType = getVtablehkcdPlanarCsgOperand();
	hkcdPlanarCsgOperandTypeInfo = "hkcdPlanarCsgOperand";
	hkcdPlanarCsgOperandTypeInfo_m_scopedName = "!hkcdPlanarCsgOperand";
	hkcdPlanarCsgOperandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarCsgOperand;
	hkcdPlanarCsgOperandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarCsgOperand;
	hkcdPlanarCsgOperandTypeInfo_m_vtable = pType;
	hkcdPlanarCsgOperandTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkcdPlanarCsgOperandTypeInfo

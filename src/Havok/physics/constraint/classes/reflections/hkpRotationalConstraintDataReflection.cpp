// Functions of Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df3150  Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection.cpp:71
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpRotationalConstraintDataAtoms() {
}

// @f4 0x141df3160  Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection.cpp:77
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpRotationalConstraintDataAtoms() {
}

// @f4 0x141df3170  Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection.cpp:125
extern uint8_t hkpRotationalConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRotationalConstraintData(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpRotationalConstraintData_vftable);
  }
  return;
}

// @f4 0x141df31a0  Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection.cpp:131
namespace ns_cleanupLoadedObjecthkpRotationalConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpRotationalConstraintData;

struct hkpRotationalConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpRotationalConstraintData(hkpRotationalConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpRotationalConstraintData

// @f4 0x141df31b0  Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection.cpp:135
namespace ns_getVtablehkpRotationalConstraintData {

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpRotationalConstraintData : public hkpConstraintData
{
public:
    hkpRotationalConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x98];  // 0x08
};

void* getVtablehkpRotationalConstraintData()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpRotationalConstraintData u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkpRotationalConstraintData

// @f4 0x141df31f0  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.h:66
namespace ns_hkpRotationalConstraintData_ctor {
struct hkpRotationalConstraintData;

struct hkpRotationalConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hkpRotationalConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpRotationalConstraintData_ctor(hkpRotationalConstraintData* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpRotationalConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpRotationalConstraintData_ctor

// @f4 0x141df3250  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.h:59
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpRotationalConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141df32a0
namespace ns_hkpRotationalConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpRotationalConstraintData_scalar_deleting_dtor

// @f4 0x142b09470  Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection.cpp:61
extern unsigned char hkpRotationalConstraintData_AtomsClass_Members[];
extern unsigned char hkpRotationalConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRotationalConstraintDataAtomsClass()
{
    hkClass_ctor(hkpRotationalConstraintDataAtomsClass, "hkpRotationalConstraintDataAtoms", 0, 128, 0, 0, 0, 0, hkpRotationalConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b094d0  Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection.cpp:115
extern unsigned char hkpRotationalConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpRotationalConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRotationalConstraintDataClass()
{
    hkClass_ctor(hkpRotationalConstraintDataClass, "hkpRotationalConstraintData", hkpConstraintDataClass, 160, 0, 0, 0, 0, hkpRotationalConstraintDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b09540  Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection.cpp:157
extern const void* hkpRotationalConstraintDataTypeInfo;
extern const void* hkpRotationalConstraintDataTypeInfo_m_scopedName;
extern void (*hkpRotationalConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpRotationalConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpRotationalConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpRotationalConstraintDataTypeInfo_m_size;
extern char str_hkpRotationalConstraintData[];
extern char str_hkpRotationalConstraintData_2[];
void* getVtablehkpRotationalConstraintData();
void finishLoadedObjecthkpRotationalConstraintData();
void cleanupLoadedObjecthkpRotationalConstraintData();

void init_hkpRotationalConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpRotationalConstraintData();
	hkpRotationalConstraintDataTypeInfo = str_hkpRotationalConstraintData;
	hkpRotationalConstraintDataTypeInfo_m_scopedName = str_hkpRotationalConstraintData_2;
	hkpRotationalConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpRotationalConstraintData;
	hkpRotationalConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpRotationalConstraintData;
	hkpRotationalConstraintDataTypeInfo_m_vtable = pResult;
	hkpRotationalConstraintDataTypeInfo_m_size = 0xa0;
}

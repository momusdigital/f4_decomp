// Functions of Havok/physics/constraint/classes/reflections/hkpLinearClearanceConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df2470  Havok/physics/constraint/classes/reflections/hkpLinearClearanceConstraintDataReflection.cpp:108
void hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkpLinearClearanceConstraintDataAtoms(void* object)
{
    if (object != 0)
        hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141df2490  Havok/physics/constraint/classes/reflections/hkpLinearClearanceConstraintDataReflection.cpp:114
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpLinearClearanceConstraintDataAtoms() {
}

// @f4 0x141df24a0  Havok/physics/constraint/classes/reflections/hkpLinearClearanceConstraintDataReflection.cpp:162
extern uint8_t hkpLinearClearanceConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);
extern void hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(uint64_t, uint64_t);

void finishLoadedObjecthkpLinearClearanceConstraintData(uint64_t *p,uint32_t finishing)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpLinearClearanceConstraintData_vftable);
    hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag((uint64_t)(p + 4), (uint64_t)(finishing));
  }
  return;
}

// @f4 0x141df24e0  Havok/physics/constraint/classes/reflections/hkpLinearClearanceConstraintDataReflection.cpp:168
namespace ns_cleanupLoadedObjecthkpLinearClearanceConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpLinearClearanceConstraintData;

struct hkpLinearClearanceConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpLinearClearanceConstraintData(hkpLinearClearanceConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpLinearClearanceConstraintData

// @f4 0x141df2530  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.h:100
namespace ns_hkpLinearClearanceConstraintData_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction


extern "C" {
void hkpConstraintData_ctor(void* self, hkFinishLoadedObjectFlag flag);
void hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);
extern char hkpLinearClearanceConstraintData_vftable[];
}

struct hkpLinearClearanceConstraintData {
    char base[0x20];
    char atoms[1];
};

hkpLinearClearanceConstraintData* hkpLinearClearanceConstraintData_ctor_hkFinishLoadedObjectFlag(hkpLinearClearanceConstraintData* self, hkFinishLoadedObjectFlag f)
{
    hkpConstraintData_ctor(self, f);
    *(void**)self = hkpLinearClearanceConstraintData_vftable;
    hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(self->atoms, f);
    return self;
}
}   // namespace ns_hkpLinearClearanceConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df2590  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.h:93
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpLinearClearanceConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141df25e0
namespace ns_hkpLinearClearanceConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpLinearClearanceConstraintData_dtor(void* self);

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
    hkpLinearClearanceConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpLinearClearanceConstraintData_scalar_deleting_dtor

// @f4 0x142b08820  Havok/physics/constraint/classes/reflections/hkpLinearClearanceConstraintDataReflection.cpp:98
extern unsigned char hkpLinearClearanceConstraintDataAtomsEnums[];
extern unsigned char hkpLinearClearanceConstraintData_AtomsClass_Members[];
extern unsigned char hkpLinearClearanceConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinearClearanceConstraintDataAtomsClass()
{
    hkClass_ctor(hkpLinearClearanceConstraintDataAtomsClass, "hkpLinearClearanceConstraintDataAtoms", 0, 288, 0, 0, hkpLinearClearanceConstraintDataAtomsEnums, 1, hkpLinearClearanceConstraintData_AtomsClass_Members, 9, 0, 0, 0, 0);
}

// @f4 0x142b08890  Havok/physics/constraint/classes/reflections/hkpLinearClearanceConstraintDataReflection.cpp:152
struct HavokClass;
// The class, its parent class, enum and member tables.
extern HavokClass hkpLinearClearanceConstraintDataClass;
extern HavokClass hkpConstraintDataClass;
extern char hkpLinearClearanceConstraintDataEnums[];
extern char hkpLinearClearanceConstraintDataClass_Members[];
// hkClass constructor.
void hkClass_ctor(HavokClass* klass, const char* name, const HavokClass* parent, int32_t objectSize,
                   const void* interfaces, int32_t interfaceCount, const void* enums, int32_t enumCount,
                   const void* members, int32_t memberCount, const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

// src: string "hkpLinearClearanceConstraintData" - static initializer of its hkClass.
void init_hkpLinearClearanceConstraintDataClass()
{
    hkClass_ctor(&hkpLinearClearanceConstraintDataClass, "hkpLinearClearanceConstraintData", &hkpConstraintDataClass, 0x140, NULL, 0,
                  hkpLinearClearanceConstraintDataEnums, 1, hkpLinearClearanceConstraintDataClass_Members, 1, NULL, NULL, 0, 0);
}

// @f4 0x142b08900  Havok/physics/constraint/classes/reflections/hkpLinearClearanceConstraintDataReflection.cpp:194
extern const void* hkpLinearClearanceConstraintDataTypeInfo;
extern const void* hkpLinearClearanceConstraintDataTypeInfo_m_scopedName;
extern void (*hkpLinearClearanceConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpLinearClearanceConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpLinearClearanceConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpLinearClearanceConstraintDataTypeInfo_m_size;
extern char str_hkpLinearClearanceConstraintData[];
extern char str_hkpLinearClearanceConstraintData_2[];
void* getVtablehkpLinearClearanceConstraintData();
void finishLoadedObjecthkpLinearClearanceConstraintData();
void cleanupLoadedObjecthkpLinearClearanceConstraintData();

void init_hkpLinearClearanceConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpLinearClearanceConstraintData();
	hkpLinearClearanceConstraintDataTypeInfo = str_hkpLinearClearanceConstraintData;
	hkpLinearClearanceConstraintDataTypeInfo_m_scopedName = str_hkpLinearClearanceConstraintData_2;
	hkpLinearClearanceConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpLinearClearanceConstraintData;
	hkpLinearClearanceConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpLinearClearanceConstraintData;
	hkpLinearClearanceConstraintDataTypeInfo_m_vtable = pResult;
	hkpLinearClearanceConstraintDataTypeInfo_m_size = 0x140;
}

// Functions of shared/regions/TESRegionDataGrass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "types/TESRegionGrassObjectList.h"

// @f4 0x14028c5a0  shared/regions/TESRegionDataGrass.cpp:31
namespace ns_TESRegionDataGrass_ctor {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for TESRegionData (src: RTTI); its default constructor is TESRegionData_ctor.
class TESRegionData_ctor_
{
public:
    TESRegionData_ctor_() throw();
    virtual ~TESRegionData_ctor_();

    char pad08[0x10 - 0x8];
};

struct GrassList;
GrassList* TESRegionGrassObjectList_ctor(void* memory, bool flag) throw();

// src: RTTI (class name)
class TESRegionDataGrass : public TESRegionData_ctor_
{
public:
    TESRegionDataGrass() throw();
    virtual ~TESRegionDataGrass();

    GrassList* grass;     // 0x10
};

TESRegionDataGrass::TESRegionDataGrass() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    grass = memory ? TESRegionGrassObjectList_ctor(memory, true) : 0;
}
}   // namespace ns_TESRegionDataGrass_ctor

// @f4 0x14028c620  shared/regions/TESRegionDataGrass.cpp:38
namespace ns_TESRegionDataGrass_ctor_2 {
struct TESRegionDataGrass;
struct Arg1;

struct TESRegionDataGrass
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 pObjects;
};

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern void* TESRegionDataGrass_vftable[];
void TESRegionData_ctor_2();
unsigned __int64 TESRegionGrassObjectList_Copy(unsigned __int64, unsigned int);

TESRegionDataGrass* TESRegionDataGrass_ctor_2(TESRegionDataGrass* apThis, Arg1* aData)
{
	TESRegionData_ctor_2();
	apThis->pVtable = TESRegionDataGrass_vftable;
	unsigned __int64 copy = TESRegionGrassObjectList_Copy(aData->u10, 0);
	apThis->pObjects = copy;
	return apThis;
}
}   // namespace ns_TESRegionDataGrass_ctor_2

// @f4 0x14028c670  shared/regions/TESRegionDataGrass.cpp:45
namespace ns_TESRegionDataGrass_ctor_TESRegionData {
extern "C" void TESRegionData_ctor_2(void* self);
extern "C" void* TESRegionGrassObjectList_Copy(void* self, uint32_t flags);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* TESRegionGrassObjectList_ctor(void* self, bool flag);
extern "C" uint8_t TESRegionDataGrass_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

class TESRegionGrassObjectList;
struct TESRegionDataGrass {
    void* vtable;
    uint8_t unk08[8];
    void* pObjects;
};

extern "C" void* TESRegionDataGrass_ctor_TESRegionData(TESRegionDataGrass* self, void* aData)
{
    TESRegionData_ctor_2(self);
    self->vtable = &TESRegionDataGrass_vftable;
    void** vtbl = *reinterpret_cast<void***>(aData);
    uint32_t type = reinterpret_cast<uint32_t(*)(void*)>(vtbl[3])(aData);
    if (type == 6) {
        self->pObjects = TESRegionGrassObjectList_Copy(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(aData) + 0x10), 0);
        return self;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    void* result;
    if (mem != nullptr) {
        result = TESRegionGrassObjectList_ctor(mem, true);
    } else {
        result = mem;
    }
    self->pObjects = result;
    return self;
}
}   // namespace ns_TESRegionDataGrass_ctor_TESRegionData

// @f4 0x14028c730  shared/regions/TESRegionDataGrass.cpp:56
namespace ns_TESRegionDataGrass_dtor {
extern "C" void* TESRegionDataGrass_vftable;
extern "C" void TESRegionData_dtor(void* self);

struct TESRegionDataGrass {
    void* vtable;
    uint64_t unk08;
    TESRegionGrassObjectList* pObjects;
};

extern "C" void TESRegionDataGrass_dtor(TESRegionDataGrass* self)
{
    self->vtable = &TESRegionDataGrass_vftable;
    void* p = self->pObjects;
    if (p != nullptr) {
        delete reinterpret_cast<TESRegionGrassObjectList*>(p);
    }
    TESRegionData_dtor(self);
}
}   // namespace ns_TESRegionDataGrass_dtor

// @f4 0x14028c8f0  shared/regions/TESRegionDataGrass.cpp:242
namespace ns_TESRegionDataGrass_Copy {
struct MemoryManager;
class TESRegionGrassObjectList;

struct TESRegionDataGrass
{
    const void* const* vtable;
    uint8_t flags;
    uint8_t priority;
    bool overrideData;
    TESRegionGrassObjectList* grassObjects;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const TESRegionDataGrass_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TESRegionDataGrass* TESRegionData_ctor_2(TESRegionDataGrass* data, const TESRegionDataGrass& source);
TESRegionGrassObjectList* TESRegionGrassObjectList_Copy(const TESRegionGrassObjectList* source, TESRegionGrassObjectList* destination);

inline TESRegionDataGrass* CopyGrassData(TESRegionDataGrass* data, const TESRegionDataGrass& source)
{
    TESRegionData_ctor_2(data, source);
    data->vtable = TESRegionDataGrass_vftable;
    data->grassObjects = TESRegionGrassObjectList_Copy(source.grassObjects, 0);
    return data;
}

TESRegionDataGrass* TESRegionDataGrass_Copy(const TESRegionDataGrass& source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    TESRegionDataGrass* data = static_cast<TESRegionDataGrass*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(TESRegionDataGrass), 0, false));
    return data ? CopyGrassData(data, source) : 0;
}
}   // namespace ns_TESRegionDataGrass_Copy

// @f4 0x14028c980  shared/regions/TESRegionDataGrass.cpp:252
namespace ns_TESRegionDataGrass_Blend {
class TESRegionData;
struct TESRegionDataGrass
{
    virtual void unknown000();
    virtual void LoadRegionData();
    virtual void Initialize();
    virtual void GetID();
    virtual TESRegionDataGrass* Copy();
    virtual void Blend();
    virtual void BlendInto(void* source, int value);
};

TESRegionDataGrass* TESRegionDataGrass_Blend(TESRegionDataGrass* object, void* apRegionData)
{
    TESRegionDataGrass* result = object->Copy();
    result->BlendInto(apRegionData, 2);
    return result;
}
}   // namespace ns_TESRegionDataGrass_Blend

// @f4 0x14028cba0  shared/regions/TESRegionDataGrass.cpp:316
class TESRegionDataGrass;

bool TESRegionDataGrass_Validate(const TESRegionDataGrass*)
{
    return true;
}

// @f4 0x14028cbb0
namespace ns_TESRegionDataGrass_scalar_deleting_dtor {
extern "C" void* TESRegionDataGrass_vftable;
extern "C" void TESRegionData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct TESRegionDataGrass {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    TESRegionGrassObjectList* pObjects;
};

extern "C" void* TESRegionDataGrass_scalar_deleting_dtor(TESRegionDataGrass* self, uint32_t flags)
{
    self->vtable = &TESRegionDataGrass_vftable;
    void* p = self->pObjects;
    if (p != nullptr) {
        delete reinterpret_cast<TESRegionGrassObjectList*>(p);
    }
    TESRegionData_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_TESRegionDataGrass_scalar_deleting_dtor

// @f4 0x14028cc30  shared/regions/TESRegionDataGrass.h:55
class TESRegionDataGrass;

unsigned int TESRegionDataGrass_GetID(const TESRegionDataGrass*)
{
    return 0x6u;
}

// @f4 0x14028cc40  shared/regions/TESRegionDataGrass.h:59
namespace ns_TESRegionDataGrass_GetObjectList {
struct TESRegionDataGrass
{
    uint8_t unk00[0x10];
    uint64_t pObjects; // 0x10
};

// Returns the 64-bit field at offset 0x10.
uint64_t TESRegionDataGrass_GetObjectList(TESRegionDataGrass* object)
{
    return object->pObjects;
}
}   // namespace ns_TESRegionDataGrass_GetObjectList

// @f4 0x14028cc50  shared/regions/TESRegionData.h:92
namespace ns_TESRegionData_GetOverride {
struct TESRegionData {
    uint64_t unk00;
    uint8_t bOverride;
    unsigned int GetOverride();
};

unsigned int TESRegionData::GetOverride() {
    return bOverride;
}
}   // namespace ns_TESRegionData_GetOverride

// @f4 0x14028cc60  shared/regions/TESRegionData.h:96
struct TESRegionData {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t cPriority;
    unsigned int GetPriority();
};

unsigned int TESRegionData::GetPriority() {
    return cPriority;
}

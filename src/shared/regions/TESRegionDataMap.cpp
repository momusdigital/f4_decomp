// Functions of shared/regions/TESRegionDataMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/Member10_Object.h"
#include "shared/BGSLocalizedString.h"
#include "enums/REGION_DATA_ID.h"

// @f4 0x14028e650  shared/regions/TESRegionDataMap.cpp:25
namespace ns_TESRegionDataMap_ctor {
// TESRegionDataMap derives from TESRegionData.  Its constructor replaces the
// base vftable with its own and builds a name-indexed map.
// src: RTTI (vftable ??_7TESRegionDataMap@@6B@)

// Base constructor TESRegionData::TESRegionData().  src: RTTI (??_7TESRegionData@@6B@)
extern "C" void TESRegionData_ctor(void* self);

// Returns the printable name for a region map description.  src: modding community
extern "C" const char* BSFixedString_QString(void* description);

// Registers the map under a name (a null name selects the default).  src: modding community
extern "C" void BGSLocalizedString_ctor_char(void* map, const char* name);

// vftable of TESRegionDataMap.  src: RTTI
extern char TESRegionDataMap_vftable[];

// Region map description used to obtain the name.  src: data in the executable
extern char strDefaultRegionName[];

struct TESRegionDataMapMap {
    uint32_t count;
    uint32_t capacity;
    void* entries;
    void* allocator;
};

struct TESRegionDataMap {
    void* vftable;              // 0x00
    char pad08[8];              // 0x08
    TESRegionDataMapMap map;    // 0x10
    TESRegionDataMap();
};

TESRegionDataMap::TESRegionDataMap()
{
    TESRegionData_ctor(this);
    this->vftable = TESRegionDataMap_vftable;
    const char* name = BSFixedString_QString(strDefaultRegionName);
    BGSLocalizedString_ctor_char(&this->map, name);
}
}   // namespace ns_TESRegionDataMap_ctor

// @f4 0x14028e690  shared/regions/TESRegionDataMap.cpp:31
namespace ns_TESRegionDataMap_ctor_2 {
struct Arg1;
struct TESRegionDataMap;


struct Arg1
{
	char pad00[0x10];
	BGSLocalizedString k10;
};

struct TESRegionDataMap
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern void* TESRegionDataMap_vftable[];
void TESRegionData_ctor_2();
void BSFixedStringCS_ctor_2(void*, void*);

TESRegionDataMap* TESRegionDataMap_ctor_2(TESRegionDataMap* apThis, Arg1* aData)
{
	TESRegionData_ctor_2();
	apThis->pVtable = TESRegionDataMap_vftable;
	BSFixedStringCS_ctor_2(&apThis->k10, &aData->k10);
	return apThis;
}
}   // namespace ns_TESRegionDataMap_ctor_2

// @f4 0x14028e6d0  shared/regions/TESRegionDataMap.cpp:37
// The base subobject lives at offset zero of the map and supplies its vtable.
namespace TESRegionData_ctor_2 {
struct Base {
    Base(const Base& other);
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int GetType() const;
    unsigned char byte8;
    unsigned char byte9;
    unsigned char byte10;
};
}

extern "C" {
void BGSLocalizedString_ctor(void* array);
void BSFixedStringCS_operator_assign(void* dst, const void* src);
}

// src: RTTI (vtable of TESRegionDataMap) and the class name in that vtable's RTTI.
class TESRegionDataMap : public TESRegionData_ctor_2::Base {
public:
    TESRegionDataMap(const TESRegionDataMap& other);
    BSTArrayBase entries;
};

TESRegionDataMap::TESRegionDataMap(const TESRegionDataMap& other)
    : TESRegionData_ctor_2::Base(other)
{
    BGSLocalizedString_ctor(&entries);
    if (other.GetType() == 4)
        BSFixedStringCS_operator_assign(&entries, &other.entries);
}

// @f4 0x14028e740  shared/regions/TESRegionDataMap.cpp:47
namespace ns_TESRegionDataMap_dtor {
// TESRegionDataMap_dtor: TESRegionDataMap destructor body: releases the map name and runs the
// TESRegionData base teardown.

struct BGSLocalizedString
{
    void BSFixedStringCS_dtor();

    void* StringData;
};

class TESRegionDataMap
{
public:
    virtual ~TESRegionDataMap() {}

    void TESRegionDataMap_dtor();
    void TESRegionData_dtor();

    unsigned char pad08[0x8];
    BGSLocalizedString mapName;
};

void TESRegionDataMap::TESRegionDataMap_dtor()
{
    this->TESRegionDataMap::~TESRegionDataMap();
    mapName.BSFixedStringCS_dtor();
    TESRegionData_dtor();
}
}   // namespace ns_TESRegionDataMap_dtor

// @f4 0x14028e770  shared/regions/TESRegionDataMap.cpp:69
extern "C" uint32_t TESFile_GetTESChunk(void* self);
extern "C" void BGSLocalizedString_LoadChunk(void* self, void* ptr);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t unk10;
};

extern "C" bool TESRegionDataMap_LoadRegionDataMap(Cls* self, void* ptr)
{
    if (ptr != nullptr) {
        if (TESFile_GetTESChunk(ptr) == 0x504D4452U) {
            BGSLocalizedString_LoadChunk(&self->unk10, ptr);
            return true;
        }
    }
    return false;
}

// @f4 0x14028e7c0  shared/regions/TESRegionDataMap.cpp:82
namespace ns_TESRegionDataMap_GetID {
class TESRegionDataMap;

unsigned int TESRegionDataMap_GetID(const TESRegionDataMap*)
{
    return REGION_DATA_MAP_ID;
}
}   // namespace ns_TESRegionDataMap_GetID

// @f4 0x14028e7d0  shared/regions/TESRegionDataMap.cpp:90
namespace ns_TESRegionDataMap_Copy {
class TESRegionDataMap;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// The map's vtable.  src: RTTI (??_7TESRegionDataMap@@6B@)
extern "C" uint8_t TESRegionDataMap_vftable[];

extern "C" void* TESRegionData_ctor_2(void* object, void* source);
extern "C" void BSFixedStringCS_ctor_2(void* object, void* source);

// Copies a region data record into a fresh map object.  src: reasoned name
void* TESRegionDataMap_Copy(void* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
    if (memory != NULL) {
        TESRegionData_ctor_2(memory, source);
        *(void**)memory = TESRegionDataMap_vftable;
        BSFixedStringCS_ctor_2((char*)memory + 0x10, (char*)source + 0x10);
        return memory;
    }
    return memory;
}
}   // namespace ns_TESRegionDataMap_Copy

// @f4 0x14028e860  shared/regions/TESRegionDataMap.cpp:100
struct TESRegionDataGrass_Blend_Object;

typedef TESRegionDataGrass_Blend_Object* (*TESRegionDataGrass_Blend_Vfunc20)(TESRegionDataGrass_Blend_Object*);
typedef void (*TESRegionDataGrass_Blend_Vfunc30)(TESRegionDataGrass_Blend_Object*, void*, uint32_t);

struct TESRegionDataGrass_Blend_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESRegionDataGrass_Blend_Vfunc20 func20;
    uint64_t unk28;
    TESRegionDataGrass_Blend_Vfunc30 func30;
};

struct TESRegionDataGrass_Blend_Object {
    TESRegionDataGrass_Blend_Vtable* vtable;
};

extern "C" TESRegionDataGrass_Blend_Object* TESRegionDataMap_Blend(TESRegionDataGrass_Blend_Object* self, void* param)
{
    TESRegionDataGrass_Blend_Object* result = self->vtable->func20(self);
    TESRegionDataGrass_Blend_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}

// @f4 0x14028ea00  shared/regions/TESRegionDataMap.cpp:157
namespace ns_TESRegionDataMap_Validate {
class TESRegionDataMap;

bool TESRegionDataMap_Validate(const TESRegionDataMap*)
{
    return true;
}
}   // namespace ns_TESRegionDataMap_Validate

// @f4 0x14028ea10
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t TESRegionDataMap_vftable[];
void BSFixedStringCS_dtor(void* ptr);
void TESRegionData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* TESRegionDataMap_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = TESRegionDataMap_vftable;
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    TESRegionData_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1429bf6e0  shared/regions/TESRegionDataMap.cpp:20
namespace ns_init_strDefaultRegionName {
class BSFixedString;

extern BSFixedString strDefaultRegionName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strDefaultRegionName();
extern int atexit_atonexit(void (*cleanup)());

void init_strDefaultRegionName()
{
    BSFixedString_ctor_char(&strDefaultRegionName, "Default Region Name");
    atexit_atonexit(atexit_strDefaultRegionName);
}
}   // namespace ns_init_strDefaultRegionName

// @f4 0x142b61d40
namespace ns_atexit_strDefaultRegionName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strDefaultRegionName;
void BSFixedString_dtor(void *object);

void atexit_strDefaultRegionName() { BSFixedString_dtor(&strDefaultRegionName); }
}   // namespace ns_atexit_strDefaultRegionName

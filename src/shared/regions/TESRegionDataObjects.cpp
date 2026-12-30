// Functions of shared/regions/TESRegionDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "types/TESRegionObjectList.h"
#include "types/TESRegionDataObjects.h"

// @f4 0x14028eaa0  shared/regions/TESRegionDataObjects.cpp:25
namespace ns_TESRegionDataObjects_ctor {
// src: RTTI (TESRegionDataObjects : TESRegionData). Constructor: base part, then a new (owning) object list and the
// flag at +0x18 cleared.

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();
};

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state) throw();

class TESRegionObjectList;
TESRegionObjectList* TESRegionObjectList_ctor(TESRegionObjectList* list, bool ownsObjects) throw();

// src: reasoned name (list of TESRegionDataObject entries)
class TESRegionObjectList
{
public:
    TESRegionObjectList(bool ownsObjects) { TESRegionObjectList_ctor(this, ownsObjects); }

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk00[0x20];
};

class TESRegionData;
void TESRegionData_ctor(TESRegionData* data) throw();

// src: RTTI (TESRegionData)
class __declspec(novtable) TESRegionData
{
public:
    TESRegionData() { TESRegionData_ctor(this); }
    virtual ~TESRegionData();

    char unk08[0x10 - 0x08];
};

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects : public TESRegionData
{
public:
    TESRegionDataObjects();
    virtual ~TESRegionDataObjects();

    TESRegionObjectList* objects;   // 10
    bool bGeneratedObjects;                  // 18
};

TESRegionDataObjects::TESRegionDataObjects()
{
    void* block = TESRegionObjectList::operator new(sizeof(TESRegionObjectList));
    objects = block ? TESRegionObjectList_ctor((TESRegionObjectList*)block, true) : 0;
    bGeneratedObjects = false;
}
}   // namespace ns_TESRegionDataObjects_ctor

// @f4 0x14028eb30  shared/regions/TESRegionDataObjects.cpp:33
namespace ns_TESRegionDataObjects_ctor_2 {
extern "C" void TESRegionData_ctor_2(void* self);
extern "C" void* TESRegionObjectList_Copy(void* self, uint32_t flags);
extern "C" void* TESRegionDataObjects_vftable;

class TESRegionObjectList;
struct TESRegionDataObjects {
    void* vtable;
    uint64_t unk08;
    void* pObjects;
    uint8_t bGeneratedObjects;
};

extern "C" TESRegionDataObjects* TESRegionDataObjects_ctor(TESRegionDataObjects* self, const TESRegionDataObjects& aData)
{
    TESRegionData_ctor_2(self);
    self->vtable = &TESRegionDataObjects_vftable;
    self->pObjects = TESRegionObjectList_Copy(aData.pObjects, 0);
    self->bGeneratedObjects = aData.bGeneratedObjects;
    return self;
}
}   // namespace ns_TESRegionDataObjects_ctor_2

// @f4 0x14028eb80  shared/regions/TESRegionDataObjects.cpp:41
namespace ns_TESRegionDataObjects_ctor_TESRegionData {
struct Source {
    virtual int slot0();
    virtual void LoadRegionData();
    virtual void Initialize();
    virtual int kind();
    char pad08[8];
    void* ptr10;
    uint8_t flag18;
};

class TESRegionObjectList;
class TESRegionDataObjects {
public:
    virtual ~TESRegionDataObjects() {}
    char pad08[8];
    void* ptr10;
    uint8_t flag18;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void TESRegionData_ctor_2(TESRegionDataObjects*);
void* TESRegionObjectList_Copy(void*, uint32_t);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, uint32_t, uint32_t, uint32_t);
void* TESRegionObjectList_ctor(void*, uint8_t);

TESRegionDataObjects* TESRegionDataObjects_ctor_TESRegionData(TESRegionDataObjects* self, Source* aData)
{
    TESRegionData_ctor_2(self);
    self->TESRegionDataObjects::TESRegionDataObjects();
    if (aData->kind() == 2) {
        self->ptr10 = TESRegionObjectList_Copy(aData->ptr10, 0);
        self->flag18 = aData->flag18;
        return self;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* ptr = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (ptr)
        ptr = TESRegionObjectList_ctor(ptr, 1);
    self->ptr10 = ptr;
    self->flag18 = 0;
    return self;
}
}   // namespace ns_TESRegionDataObjects_ctor_TESRegionData

// @f4 0x14028ec30  shared/regions/TESRegionDataObjects.cpp:58
namespace ns_TESRegionDataObjects_dtor {
struct TESRegionDataObjects;
class TESRegionObjectList;

struct TESRegionDataObjects
{
	void** pVtable;
	char pad08[0x8];
	TESRegionObjectList* pObjects;
};

class TESRegionObjectList
{

public:
	virtual void V0(unsigned int);
};

extern void* TESRegionDataObjects_vftable[];
void TESRegionData_dtor(TESRegionDataObjects*);

void TESRegionDataObjects_dtor(TESRegionDataObjects* apThis)
{
	apThis->pVtable = TESRegionDataObjects_vftable;
	TESRegionObjectList* p102 = apThis->pObjects;
	if (p102)
	{
	p102->V0(1);
	}
	TESRegionData_dtor(apThis);
}
}   // namespace ns_TESRegionDataObjects_dtor

// @f4 0x14028f1a0  shared/regions/TESRegionDataObjects.cpp:369
namespace ns_TESRegionDataObjects_Copy {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* TESRegionObjectList_Copy(void* source, int flags);

// Stand-in for TESRegionData (src: RTTI); its copy constructor is TESRegionData_ctor_2.
class TESRegionData
{
public:
    TESRegionData(const TESRegionData& other) throw();
    virtual ~TESRegionData();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x10 - 0x8];
};

class TESRegionDataObjects : public TESRegionData
{
public:
    TESRegionDataObjects(const TESRegionDataObjects& other) throw() : TESRegionData(other)
    {
        objects = TESRegionObjectList_Copy(other.objects, 0);
        flag = other.flag;
    }
    virtual ~TESRegionDataObjects();

    TESRegionData* Copy() const;

    void* objects;      // 0x10
    uint8_t flag;       // 0x18
};

TESRegionData* TESRegionDataObjects::Copy() const
{
    TESRegionDataObjects* copy = new TESRegionDataObjects(*this);
    return copy;
}
}   // namespace ns_TESRegionDataObjects_Copy

// @f4 0x14028f240  shared/regions/TESRegionDataObjects.cpp:379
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

extern "C" TESRegionDataGrass_Blend_Object* TESRegionDataObjects_Blend(TESRegionDataGrass_Blend_Object* self, void* param)
{
    TESRegionDataGrass_Blend_Object* result = self->vtable->func20(self);
    TESRegionDataGrass_Blend_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}

// @f4 0x14028f4e0  shared/regions/TESRegionDataObjects.cpp:460


bool TESRegionDataObjects::Validate() const
{
    return true;
}


// @f4 0x14028f4f0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESRegionDataObjects_lambda_16d23c2d_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14028f500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegionDataObjects_lambda_16d23c2d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionDataObjects_lambda_16d23c2d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegionDataObjects_lambda_16d23c2d_operator_call

// @f4 0x14028f590  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionDataObjects_lambda_53a00842_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14028f5b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionDataObjects_lambda_53a00842_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionDataObjects_lambda_53a00842_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionDataObjects_lambda_53a00842_helper_func_cdecl

// @f4 0x14028f5e0
namespace ns_TESRegionDataObjects_scalar_deleting_dtor {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* TESRegionDataObjects_vftable[];

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);


class TESRegionDataObjects;

void TESRegionData_dtor(TESRegionDataObjects* data);

class TESRegionDataObjects
{
public:
    const void* const* vtable;     // 00
    uint64_t unk08;                // 08
    TESRegionObjectList* objects;  // 10

    void* ScalarDeletingDestructor(unsigned int flags);
};

// Deletes the owned object list, runs the TESRegionData base destructor and frees the block when asked to.
void* TESRegionDataObjects::ScalarDeletingDestructor(unsigned int flags)  // src: RTTI
{
    vtable = TESRegionDataObjects_vftable;
    delete objects;
    TESRegionData_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_TESRegionDataObjects_scalar_deleting_dtor

// @f4 0x14028f670  shared/regions/TESRegionDataObjects.h:60
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int TESRegionDataObjects_GetGeneratedObjects(UnkObject* self) {
    return self->unk18;
}

// @f4 0x14028f680  shared/regions/TESRegionDataObjects.h:55
class TESRegionDataObjects;

unsigned int TESRegionDataObjects_GetID(const TESRegionDataObjects*)
{
    return 0x2u;
}

// @f4 0x14028f690  shared/regions/TESRegionDataObjects.h:59
namespace ns_TESRegionDataObjects_GetObjectList {
struct TESRegionDataObjects
{
    uint8_t unk00[0x10];
    uint64_t pObjects; // 0x10
};

// Returns the 64-bit field at offset 0x10.
uint64_t TESRegionDataObjects_GetObjectList(TESRegionDataObjects* object)
{
    return object->pObjects;
}
}   // namespace ns_TESRegionDataObjects_GetObjectList

// @f4 0x14028f6a0  shared/regions/TESRegionDataObjects.h:61
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[24];
    bool value;
};

// Stores the incoming value into the object's field.
void TESRegionDataObjects_SetGeneratedObjects(Owner* p, bool value) { p->value = value; }

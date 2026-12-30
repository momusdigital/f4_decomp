// Functions of shared/regions/TESRegionGrassObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "shared/PolymorphicObject.h"
#include "shared/Form.h"
#include "types/TESRegionGrassObject.h"
#include "types/TESLandTexture.h"
#include "enums/REGION_OBJECT_ID.h"

// @f4 0x140290d70  shared/regions/TESRegionGrassObject.cpp:53
namespace ns_TESRegionGrassObject_ctor {
struct SourceFile;


// Loader of the file currently being read.
class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual SourceFile* GetCurrentFile();
};

// Owner of the loaded data; only the active loader is used here.
struct DataHandler
{
    char unk0000[0x1018];
    TESRegionDataManager* loader;
};

extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void* TESForm_GetFile(SourceFile* file, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formID, void* fileInfo);
Form* TESForm_GetFormByNumericID(uint32_t formID);

// Saved form ids of a region grass object.
struct REGION_GRASS_OBJECT_FILE_DATA
{
    uint32_t iFormID;
    uint32_t iParentFormID;
};

// Grass object of a region: the grass form and, when the grass is valid, its model form.
class TESRegionGrassObject
{
public:
    virtual ~TESRegionGrassObject();

    Form* grass;
    Form* model;

    TESRegionGrassObject() {}
    TESRegionGrassObject* TESRegionGrassObject_ctor(const REGION_GRASS_OBJECT_FILE_DATA* data);

};

// Constructs the grass object in place from its saved form ids.
TESRegionGrassObject* TESRegionGrassObject::TESRegionGrassObject_ctor(const REGION_GRASS_OBJECT_FILE_DATA* apObjectData)
{
    this->TESRegionGrassObject::TESRegionGrassObject(); // installs the vtable
    Form* grassForm;
    Form* modelForm;
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && BSTSingletonSDMBase_pinstanceS_TESDataHandler->loader && BSTSingletonSDMBase_pinstanceS_TESDataHandler->loader->GetCurrentFile())
    {
        SourceFile* file = BSTSingletonSDMBase_pinstanceS_TESDataHandler->loader->GetCurrentFile();
        uint32_t itemp = apObjectData->iFormID;
        void* fileInfo = TESForm_GetFile(file, -1);
        TESForm_AddCompileIndex(&itemp, fileInfo);
        grassForm = TESForm_GetFormByNumericID(itemp);
        itemp = apObjectData->iParentFormID;
        TESForm_AddCompileIndex(&itemp, fileInfo);
        modelForm = TESForm_GetFormByNumericID(itemp);
    }
    else
    {
        grassForm = TESForm_GetFormByNumericID(apObjectData->iFormID);
        modelForm = TESForm_GetFormByNumericID(apObjectData->iParentFormID);
    }
    grass = 0;
    if (grassForm && grassForm->formType == 0x27)
        grass = grassForm;
    else
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->loader->GetCurrentFile(); // only the file lookup of the warning remains
    model = 0;
    if (grass && modelForm && modelForm->formType == 0x17)
        model = modelForm;
    return this;
}
}   // namespace ns_TESRegionGrassObject_ctor

// @f4 0x140290ef0  shared/regions/TESRegionGrassObject.cpp:118
// addr: 0x140290ef0
// src: reasoned from disassembly of region grass object factory

class RegionSource {
public:
    virtual void V00();
    virtual void V01();
    virtual void* GetFirst();
    virtual void* GetSecond();
};

struct GrassObject {
    void* vtable;
    void* first;
    void* second;
};

extern "C" {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* TESRegionGrassObject_vftable[];
void MemoryManager_UpdateInitState(char* name, uint32_t* state);
void* MemoryManager_Allocate(char* manager, uint64_t size, uint32_t alignment, bool aligned);
}

void* TESRegionGrassObject_Copy(RegionSource* source, void* existing)
{
    if (existing)
        return existing;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    GrassObject* obj = (GrassObject*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
    if (obj) {
        void* second = source->GetSecond();
        void* first = source->GetFirst();
        obj->vtable = TESRegionGrassObject_vftable;
        obj->second = second;
        obj->first = first;
        return obj;
    }
    return 0;
}

// @f4 0x1402912b0  shared/regions/TESRegionGrassObject.cpp:315
uint64_t BSFixedString_QLength(uint64_t);

uint32_t TESRegionGrassObject_ValidObject(uint64_t apObject)
{
    if (!(apObject != 0)) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apObject + 0x10);
    if (!((static_cast<uint8_t>((value1 >> 5)) & 1) == 0)) {
        return 2;
    }
    const uint64_t callResult1 = BSFixedString_QLength((apObject + 0x70));
    return (static_cast<uint32_t>(callResult1) == 0) ? 4 : 0;
}

// @f4 0x140291310  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegionGrassObject_lambda_8042af94_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionGrassObject_lambda_8042af94_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegionGrassObject_lambda_8042af94_operator_call

// @f4 0x1402913a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionGrassObject_lambda_ce8513ff_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionGrassObject_lambda_ce8513ff_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionGrassObject_lambda_ce8513ff_operator_call

// @f4 0x1402913c0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionGrassObject_lambda_ce8513ff_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140291450
namespace ns_TESRegionGrassObject_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESRegionObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionGrassObject_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESRegionObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_TESRegionGrassObject_scalar_deleting_dtor

// @f4 0x1402914a0
namespace ns_TESRegionObjectBase_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESRegionObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionObjectBase_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESRegionObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_TESRegionObjectBase_scalar_deleting_dtor

// @f4 0x1402914f0  shared/regions/TESRegionGrassObject.h:80
namespace ns_TESRegionGrassObject_GetID {
class TESRegionGrassObject;

unsigned int TESRegionGrassObject_GetID(const TESRegionGrassObject*)
{
    return REGION_OBJECT_GRASS_ID;
}
}   // namespace ns_TESRegionGrassObject_GetID

// @f4 0x140291500  shared/regions/TESRegionGrassObject.h:86
class TESGrass;

void* TESRegionGrassObject_GetObjectA(const TESRegionGrassObject* self) {
    return self->pObject;
}

// @f4 0x140291510  shared/regions/TESRegionGrassObject.h:90

TESLandTexture* TESRegionGrassObject_GetParentTexture(const TESRegionGrassObject* self) {
    return self->pParent;
}

// @f4 0x140291520  shared/regions/TESRegionGrassObject.h:94

void TESRegionGrassObject_SetParentTexture(TESRegionGrassObject* self, TESLandTexture* value) {
    self->pParent = value;
}

// @f4 0x140291530  shared/regions/TESRegionPoint.h:46
void TESRegionPoint_SetX(float* value, float source)
{
    *value = source;
}

// @f4 0x140291540  shared/regions/TESRegionPoint.h:47
// The object this setter writes: a float at +0x04.
struct FloatValueAt04
{
    uint32_t unk00; // 00
    float value;    // 04
};

void TESRegionPoint_SetY(FloatValueAt04* object, float value)
{
    object->value = value;
}

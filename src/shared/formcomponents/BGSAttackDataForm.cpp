// Functions of shared/formcomponents/BGSAttackDataForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedRef.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BaseFormComponent.h"
#include "types/BGSAttackDataMap.h"

// @f4 0x140138050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAttackDataForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAttackDataForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAttackDataForm_lambda_3917b636_operator_call

// @f4 0x1401380a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAttackDataForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1401380f0  shared/formcomponents/BGSAttackDataForm.cpp:19
namespace ns_BGSAttackDataForm_ctor {
struct BGSAttackDataForm
{
	void** pVtable;
	volatile unsigned __int64 u8;
};
extern void* BGSAttackDataForm_vftable[];

BGSAttackDataForm* BGSAttackDataForm_ctor(BGSAttackDataForm* apThis)
{
	apThis->pVtable = BGSAttackDataForm_vftable;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_BGSAttackDataForm_ctor

// @f4 0x140138110  shared/formcomponents/BGSAttackDataForm.cpp:24
namespace ns_BGSAttackDataForm_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct BGSAttackDataForm
{
	void** pVtable;
	NiRefObject* spAttackDataMap;
};
extern void* BGSAttackDataForm_vftable[];
extern void* BaseFormComponent_vftable[];

void BGSAttackDataForm_dtor(BGSAttackDataForm* apThis)
{
	apThis->pVtable = BGSAttackDataForm_vftable;
	if (NiRefObject* p8 = apThis->spAttackDataMap)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = BaseFormComponent_vftable;
}
}   // namespace ns_BGSAttackDataForm_dtor

// @f4 0x140138150  shared/formcomponents/BGSAttackDataForm.cpp:29
// Does nothing (an empty override or callback).
void BGSAttackDataForm_InitializeDataComponent()
{
}

// @f4 0x140138160  shared/formcomponents/BGSAttackDataForm.cpp:34
namespace ns_BGSAttackDataForm_ClearDataComponent {
// Clears an attack data component's data: releases its attack data map.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (BGSAttackDataForm); attackDataMap after CommonLibF4 FormComponents.h.
class BGSAttackDataForm
{
public:
    virtual ~BGSAttackDataForm();

    void ClearDataComponent();

    NiPointer<BGSAttackDataMap> attackDataMap;
};

void BGSAttackDataForm::ClearDataComponent()
{
    attackDataMap = 0;
}
}   // namespace ns_BGSAttackDataForm_ClearDataComponent

// @f4 0x140138190  shared/formcomponents/BGSAttackDataForm.cpp:41
namespace ns_BGSAttackDataForm_CopyComponent {
class AttackData {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};


class BGSAttackDataForm : public BaseFormComponent {
public:
    AttackData* data;
};

struct AttackHolder {
    void* unk00;
    AttackData* data;
};

void BGSAttackDataForm_CopyComponent(AttackHolder* self, BaseFormComponent* apCopyFC)
{
    BGSAttackDataForm* form = dynamic_cast<BGSAttackDataForm*>(apCopyFC);
    if (form) {
        AttackData* source = form->data;
        AttackData* old = self->data;
        if (source) {
            if (old == source)
                return;
            _InterlockedIncrement((long*)&source->refCount);
            self->data = source;
        } else {
            if (!old)
                return;
            self->data = 0;
        }
        if (old) {
            if (_InterlockedDecrement((long*)&old->refCount) == 0)
                old->DeleteThis();
        }
    }
}
}   // namespace ns_BGSAttackDataForm_CopyComponent

// @f4 0x140138210  shared/formcomponents/BGSAttackDataForm.cpp:64
extern "C" void BGSAttackDataForm_AllocateData(void* self);
extern "C" void BGSAttackDataMap_Load(void* self, void* a, void* b);

extern "C" void BGSAttackDataForm_Load(void* self, void* a, void* b)
{
    if (b == nullptr) {
        return;
    }
    BGSAttackDataForm_AllocateData(self);
    BGSAttackDataMap_Load(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8), a, b);
}

// @f4 0x140138380  shared/formcomponents/BGSAttackDataForm.cpp:105
namespace ns_BGSAttackDataForm_AllocateData {
// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct BGSAttackDataMap {
    virtual void slot0();
    virtual void Release();   // +0x08
    int32_t m_uiRefCount;         // +0x08
};

// The owner holding one reference-counted slot.  src: reasoned name
struct BGSAttackDataForm {
    char pad00[8];
    BGSAttackDataMap* spAttackDataMap;       // +0x08
    void AllocateData();
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* memoryManager, int32_t* state);
extern "C" BGSAttackDataMap* BGSAttackDataMap_ctor(void* memory);

// Creates the owner's object once and stores it with an added reference.
// src: reasoned name
void BGSAttackDataForm::AllocateData()
{
    if (spAttackDataMap != NULL)
        return;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BGSAttackDataMap* object = (BGSAttackDataMap*)((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0x48, 0, false);
    if (object != NULL)
        object = BGSAttackDataMap_ctor(object);

    BGSAttackDataMap* previous = spAttackDataMap;
    if (previous != object) {
        if (object != NULL)
            _InterlockedIncrement((long*)&object->m_uiRefCount);

        spAttackDataMap = object;

        if (previous != NULL && _InterlockedDecrement((long*)&previous->m_uiRefCount) == 0)
            previous->Release();
    }
}
}   // namespace ns_BGSAttackDataForm_AllocateData

// @f4 0x140138410  shared/formcomponents/BGSAttackDataForm.cpp:113
namespace ns_BGSAttackDataForm_SetAttackDataMap {
// A reference-counted object that frees itself.  src: reasoned name
struct BGSAttackDataMap {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct BGSAttackDataForm {
    char unknown000[0x8];
    BGSAttackDataMap* spAttackDataMap;

    void BGSAttackDataForm_SetAttackDataMap(BGSAttackDataMap* other);
};

// Takes a reference to the new object and releases the old one.
void BGSAttackDataForm::BGSAttackDataForm_SetAttackDataMap(BGSAttackDataMap* apAttackDataMap)
{
    BGSAttackDataMap* old = spAttackDataMap;
    if (old != apAttackDataMap) {
        if (apAttackDataMap)
            _InterlockedIncrement(&apAttackDataMap->refCount);
        spAttackDataMap = apAttackDataMap;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BGSAttackDataForm_SetAttackDataMap

// @f4 0x140138450  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSAttackDataForm_lambda_3cae48f0_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140138460  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAttackDataForm_lambda_3cae48f0_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1401384e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAttackDataForm_lambda_e72898a3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAttackDataForm_lambda_e72898a3_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAttackDataForm_lambda_e72898a3_operator_call

// @f4 0x140138570  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAttackDataForm_lambda_cc7662ce_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140138590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAttackDataForm_lambda_cc7662ce_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAttackDataForm_lambda_cc7662ce_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAttackDataForm_lambda_cc7662ce_helper_func_cdecl

// @f4 0x1401385e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAttackDataForm_lambda_f6c4be98_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140138630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAttackDataForm_lambda_f6c4be98_helper_func_cdecl {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool BGSAttackDataForm_lambda_f6c4be98_helper_func_cdecl(Asset* const& aHandle)
{
    NotifyChangedAsset(aHandle, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    return true;
}
}   // namespace ns_BGSAttackDataForm_lambda_f6c4be98_helper_func_cdecl

// @f4 0x140138700  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BGSAttackDataMap_operator_assign_BGSAttackDataForm(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140138740  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BGSAttackDataMap_operator_assign_BGSAttackDataForm_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x1401387a0
namespace ns_BGSAttackDataForm_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct BGSAttackDataMap {
    virtual ~BGSAttackDataMap();
    virtual void DeleteThis();

    volatile long refCount;
};

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() throw() {}
};

// src: RTTI
class BGSAttackDataForm : public BaseFormComponent {
public:
    virtual ~BGSAttackDataForm() throw()
    {
        BGSAttackDataMap* map = attackDataMap;
        if (map && _InterlockedDecrement(&map->refCount) == 0)
            map->DeleteThis();
    }

    BGSAttackDataMap* attackDataMap;
};

// Deleting destructor: drops the attack data map and frees the component when asked to.
BGSAttackDataForm* BGSAttackDataForm_scalar_deleting_dtor(BGSAttackDataForm* form, uint32_t flags)
{
    form->BGSAttackDataForm::~BGSAttackDataForm();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), form, false);
    return form;
}
}   // namespace ns_BGSAttackDataForm_scalar_deleting_dtor

// @f4 0x1429aa6e0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackDataForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackDataForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackDataForm);
}

// @f4 0x1429aa6f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackDataForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackDataForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackDataForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackDataForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackDataForm

// @f4 0x1429aa700  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackDataForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackDataForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackDataForm);
}

// @f4 0x1429aa710  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSAttackDataForm {
extern float DEG_1_BGSAttackDataForm;
extern float DEG_15_BGSAttackDataForm;

// Derives one global setting from another at startup.
void init_DEG_15_BGSAttackDataForm()
{
    DEG_15_BGSAttackDataForm = DEG_1_BGSAttackDataForm * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSAttackDataForm

// @f4 0x1429aa730  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSAttackDataForm;
extern float DEG_1_BGSAttackDataForm;

void init_DEG_1_BGSAttackDataForm()
{
    DEG_1_BGSAttackDataForm = DEG_TO_RAD_BGSAttackDataForm;
}

// @f4 0x1429aa750  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAttackDataForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAttackDataForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAttackDataForm, 0);
}

// @f4 0x1429aa760  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSAttackDataForm;
extern float fMaxAngleToConsiderForwardC_BGSAttackDataForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAttackDataForm()
{
    fMaxAngleToConsiderForwardC_BGSAttackDataForm = DEG_15_BGSAttackDataForm;
}

// @f4 0x1429aa780  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSAttackDataForm {
extern float DEG_1_BGSAttackDataForm;
extern float fSmallAngleS_BGSAttackDataForm;

void init_Movement_Constants_fSmallAngleS_BGSAttackDataForm()
{
    fSmallAngleS_BGSAttackDataForm = DEG_1_BGSAttackDataForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSAttackDataForm

// @f4 0x1429aa7a0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSAttackDataForm;
extern float fSmallAngleSpeedS_BGSAttackDataForm;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAttackDataForm()
{
    fSmallAngleSpeedS_BGSAttackDataForm = DEG_1_BGSAttackDataForm;
}

// @f4 0x142b570e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackDataForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackDataForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAttackDataForm

// @f4 0x142b570f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAttackDataForm()
{
}

// @f4 0x142b57100
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackDataForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackDataForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAttackDataForm

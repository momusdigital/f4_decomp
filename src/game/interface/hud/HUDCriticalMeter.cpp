// Functions of game/interface/hud/HUDCriticalMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/BSGFxDisplayObject.h"

// @f4 0x140a231f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCriticalMeter_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCriticalMeter_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCriticalMeter_lambda_3917b636_operator_call

// @f4 0x140a23240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCriticalMeter_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDCriticalMeter_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HUDCriticalMeter_lambda_4b841932_operator_call

// @f4 0x140a233b0  game/interface/hud/HUDCriticalMeter.cpp:76
// src: reasoned name. An object with a shown flag at +0x32c.
struct ShownFlagOwner {
    char unk000[0x32c];
    bool shown;  // 32C
};

void HUDComponentBase_DisableWidgetDisplay(ShownFlagOwner* owner);  // handles being hidden

// src: reasoned name. Stores the shown flag; when it is cleared, handles being hidden.
void HUDCriticalMeter_SetForceVisible(ShownFlagOwner* owner, bool shown)
{
    owner->shown = shown;
    if (!shown) {
        HUDComponentBase_DisableWidgetDisplay(owner);
    }
}

// @f4 0x140a233d0  game/interface/hud/HUDCriticalMeter.cpp:49
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0xd48];
    float value;  // d48
};

extern Record* pPlayer_2;  // the object that holds the value

// src: reasoned name. Returns the float at +0xd48 of the global object.
float HUDCriticalMeter_CalculatePercent()
{
    return pPlayer_2->value;
}

// @f4 0x140a23520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCriticalMeter_lambda_6bb32b48_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCriticalMeter_lambda_6bb32b48_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCriticalMeter_lambda_6bb32b48_operator_call

// @f4 0x140a235a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCriticalMeter_lambda_cdab1382_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCriticalMeter_lambda_cdab1382_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCriticalMeter_lambda_cdab1382_operator_call

// @f4 0x140a23630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCriticalMeter_lambda_194182d8_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDCriticalMeter_lambda_194182d8_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HUDCriticalMeter_lambda_194182d8_operator_call

// @f4 0x140a23680  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDCriticalMeter_lambda_194182d8_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140a23700  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCriticalMeter_lambda_2fb4387f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDCriticalMeter_lambda_2fb4387f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDCriticalMeter_lambda_2fb4387f_operator_call

// @f4 0x140a23720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCriticalMeter_lambda_2fb4387f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDCriticalMeter_lambda_2fb4387f_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDCriticalMeter_lambda_2fb4387f_helper_func_cdecl

// @f4 0x140a23800
// src: reasoned name. A part embedded at +0x330 that is handled first.
class EmbeddedPart330 {
public:
    void BSGFxShaderFXTarget_dtor();
};

// src: reasoned name. An object that handles its embedded part and then itself.
class PartOwner330 {
public:
    void HUDMeterBase_dtor();  // handles the object itself
    void HUDCriticalMeter_dtor();

    char unk000[0x330];
    EmbeddedPart330 part;  // 330
};

// Handles the part at +0x330, then the object.
void PartOwner330::HUDCriticalMeter_dtor()
{
    part.BSGFxShaderFXTarget_dtor();
    HUDMeterBase_dtor();
}

// @f4 0x140a23824
// src: RTTI for HUDCriticalMeter and its display object and event sink vtables.
struct ApplyColorUpdateEvent;


static_assert(sizeof(BSGFxDisplayObject) == 0x50, "Event sink offset");

class HUDCriticalMeter : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~HUDCriticalMeter();
};

// Instantiate construction so the virtual tables include the event sink destructor thunk.
template class std::allocator<HUDCriticalMeter>;

// @f4 0x140a23830
namespace ns_HUDCriticalMeter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (HUDCriticalMeter), seen only as the member destroyed at +0x330.
struct HUDCriticalMeter {
    char unk000[0x330];
    char member[8];  // 330
};

void BSGFxShaderFXTarget_dtor(void* member);  // the member's destructor
void HUDMeterBase_dtor(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDCriticalMeter's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0x330 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDCriticalMeter_scalar_deleting_dtor(HUDCriticalMeter* object, unsigned int flags)
{
    BSGFxShaderFXTarget_dtor(object->member);
    HUDMeterBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HUDCriticalMeter_scalar_deleting_dtor

// @f4 0x142a794f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDCriticalMeter {
extern float DEG_1_HUDCriticalMeter;
extern float real_41700000;
extern float DEG_15_HUDCriticalMeter;

void init_DEG_15_HUDCriticalMeter()
{
	DEG_15_HUDCriticalMeter = real_41700000 * DEG_1_HUDCriticalMeter;
}
}   // namespace ns_init_DEG_15_HUDCriticalMeter

// @f4 0x142a79510  bscore/bscoremath.h:44
extern float DEG_TO_RAD_HUDCriticalMeter;
extern float DEG_1_HUDCriticalMeter;

void init_DEG_1_HUDCriticalMeter()
{
    DEG_1_HUDCriticalMeter = DEG_TO_RAD_HUDCriticalMeter;
}

// @f4 0x142a79530  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDCriticalMeter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDCriticalMeter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDCriticalMeter, 0);
}

// @f4 0x142a79540  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDCriticalMeter {
extern float fHk2BSScaleSC_HUDCriticalMeter;
extern float fBS2HkScaleSC_HUDCriticalMeter;

float init_bhkConvert_fBS2HkScaleSC_HUDCriticalMeter()
{
    fBS2HkScaleSC_HUDCriticalMeter = 1.0f / fHk2BSScaleSC_HUDCriticalMeter;
    return 1.0f / fHk2BSScaleSC_HUDCriticalMeter;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDCriticalMeter

// @f4 0x142a79560  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCriticalMeter {
extern float DEG_15_HUDCriticalMeter;
extern float fMaxAngleToConsiderForwardC_HUDCriticalMeter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCriticalMeter()
{
    fMaxAngleToConsiderForwardC_HUDCriticalMeter = DEG_15_HUDCriticalMeter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCriticalMeter

// @f4 0x142a79580  bspathfinding/MovementDefines.h:205
extern float DEG_1_HUDCriticalMeter;
extern float fSmallAngleS_HUDCriticalMeter;

void init_Movement_Constants_fSmallAngleS_HUDCriticalMeter()
{
    fSmallAngleS_HUDCriticalMeter = DEG_1_HUDCriticalMeter;
}

// @f4 0x142a795a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDCriticalMeter {
extern float DEG_1_HUDCriticalMeter;
extern float fSmallAngleSpeedS_HUDCriticalMeter;

void init_Movement_Constants_fSmallAngleSpeedS_HUDCriticalMeter()
{
    fSmallAngleSpeedS_HUDCriticalMeter = DEG_1_HUDCriticalMeter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDCriticalMeter

// @f4 0x142a795c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDCriticalMeter {
extern float fBS2HkScaleSC_HUDCriticalMeter;
extern float vBS2HkScaleSC_HUDCriticalMeter;
extern float vBS2HkScaleSC_m128_f32_1_HUDCriticalMeter;
extern float vBS2HkScaleSC_m128_f32_2_HUDCriticalMeter;

void init_bhkConvert_vBS2HkScaleSC_HUDCriticalMeter()
{
	vBS2HkScaleSC_HUDCriticalMeter = fBS2HkScaleSC_HUDCriticalMeter;
	vBS2HkScaleSC_m128_f32_1_HUDCriticalMeter = fBS2HkScaleSC_HUDCriticalMeter;
	vBS2HkScaleSC_m128_f32_2_HUDCriticalMeter = fBS2HkScaleSC_HUDCriticalMeter;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDCriticalMeter

// @f4 0x142a795f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDCriticalMeter {
extern const float fHk2BSScaleSC_HUDCriticalMeter;

extern NiPoint3 vHk2BSScaleSC_HUDCriticalMeter;

// src: reasoned name (static initializer: sets all three components of a global point to one constant)
void InitUniformPointGlobal()
{
    vHk2BSScaleSC_HUDCriticalMeter.x = fHk2BSScaleSC_HUDCriticalMeter;
    vHk2BSScaleSC_HUDCriticalMeter.y = fHk2BSScaleSC_HUDCriticalMeter;
    vHk2BSScaleSC_HUDCriticalMeter.z = fHk2BSScaleSC_HUDCriticalMeter;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDCriticalMeter

// @f4 0x142bc85e0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

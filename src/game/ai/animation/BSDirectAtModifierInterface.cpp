// Functions of game/ai/animation/BSDirectAtModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include "shared/Collector.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/HandleEntry.h"
#include "enums/BSContainer.h"

// @f4 0x140f9ab30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDirectAtModifierInterface_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BSDirectAtModifierInterface_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_3917b636_operator_call

// @f4 0x140f9ab80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDirectAtModifierInterface_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDirectAtModifierInterface_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_4b841932_operator_call

// @f4 0x140f9abd0  game/ai/animation/BSDirectAtModifierInterface.cpp:41
namespace ns_BSDirectAtModifierInterface_ctor {
extern "C" void BSIDirectAtModifierSingleton_ctor(void* self);
extern "C" void* BSDirectAtModifierInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;

struct BSDirectAtModifierInterface {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSDirectAtModifierInterface* BSDirectAtModifierInterface_ctor(BSDirectAtModifierInterface* self)
{
    BSIDirectAtModifierSingleton_ctor(self);
    void* p = &self->unk08;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface = static_cast<uint8_t*>(p) - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface = nullptr;
    }
    self->vtable = &BSDirectAtModifierInterface_vftable;
    return self;
}
}   // namespace ns_BSDirectAtModifierInterface_ctor

// @f4 0x140f9b060  game/ai/animation/BSDirectAtModifierInterface.cpp:162
void BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(void*, void*, void*);

void BSDirectAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl(void* apArg1, void* apArg2, void* apArg3)
{
    BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(apArg2, apArg3, apArg3);
}

// @f4 0x140f9b080  game/ai/AIProcess.h:1380
void* BSDirectAtModifierInterface_lambda_34bd34e5_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140f9b090  game/ai/AIProcess.h:1380
namespace ns_BSDirectAtModifierInterface_lambda_34bd34e5_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSDirectAtModifierInterface_lambda_34bd34e5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_34bd34e5_operator_call

// @f4 0x140f9b0c0  game/ai/AIProcess.h:1395
namespace ns_BSDirectAtModifierInterface_lambda_df370d3e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSDirectAtModifierInterface_lambda_df370d3e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_df370d3e_operator_call

// @f4 0x140f9b0f0  bsmain/BSQueuedResourceCollection.h:216
extern "C" {

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* a1, void* a2, uint32_t a3);

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

}

// Owner of the lookup key used by the handler dispatch.
struct RequestKey {
    uint32_t key;
};

// Holds the value handed to the handler when it is present.
struct RequestValue {
    void* value;
};

// Dispatches a request to the registered handler table when a value is present.
// Always reports that it did not handle the request itself.
bool BSDirectAtModifierInterface_lambda_8db18616_operator_call(RequestKey* self, RequestValue* arg) {
    void* value = arg->value;
    if (value != nullptr) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((uint8_t*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, value, self->key);
    }
    return false;
}

// @f4 0x140f9b170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDirectAtModifierInterface_lambda_8d76c7ae_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BSDirectAtModifierInterface_lambda_8d76c7ae_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_8d76c7ae_operator_call

// @f4 0x140f9b200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDirectAtModifierInterface_lambda_fd84e153_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDirectAtModifierInterface_lambda_fd84e153_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_fd84e153_operator_call

// @f4 0x140f9b250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDirectAtModifierInterface_lambda_fd84e153_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSDirectAtModifierInterface_lambda_fd84e153_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_fd84e153_helper_func_cdecl

// @f4 0x140f9b2d0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSDirectAtModifierInterface_lambda_258f163d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140f9b2f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDirectAtModifierInterface_lambda_258f163d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BSDirectAtModifierInterface_lambda_258f163d_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_258f163d_helper_func_cdecl

// @f4 0x140f9b360  game/ai/AIProcess.h:1441
namespace ns_BSDirectAtModifierInterface_lambda_061922b9_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BSDirectAtModifierInterface_lambda_061922b9_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_061922b9_operator_call

// @f4 0x140f9b3a0  game/ai/AIProcess.h:1453
namespace ns_BSDirectAtModifierInterface_lambda_98b78308_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BSDirectAtModifierInterface_lambda_98b78308_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_98b78308_operator_call

// @f4 0x140f9b3e0  game/ai/AIProcess.h:1441
namespace ns_BSDirectAtModifierInterface_lambda_ed34933f_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BSDirectAtModifierInterface_lambda_ed34933f_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BSDirectAtModifierInterface_lambda_ed34933f_operator_call

// @f4 0x140f9b4b0
namespace ns_BSDirectAtModifierInterface_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;
extern const void* const BSDirectAtModifierInterface_vftable[];
void BSIDirectAtModifierSingleton_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSDirectAtModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSDirectAtModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSDirectAtModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface = nullptr;
    BSIDirectAtModifierSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSDirectAtModifierInterface_scalar_deleting_dtor

// @f4 0x142ab3ef0  bscore/bscoremath.h:47
extern float DEG_1_BSDirectAtModifierInterface;
extern float DEG_15_BSDirectAtModifierInterface;

// Derives one global setting from another at startup.
void init_DEG_15_BSDirectAtModifierInterface()
{
    DEG_15_BSDirectAtModifierInterface = DEG_1_BSDirectAtModifierInterface * 15.0f;
}

// @f4 0x142ab3f10  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSDirectAtModifierInterface {
extern float DEG_TO_RAD_BSDirectAtModifierInterface;
extern float DEG_1_BSDirectAtModifierInterface;

void init_DEG_1_BSDirectAtModifierInterface()
{
    DEG_1_BSDirectAtModifierInterface = DEG_TO_RAD_BSDirectAtModifierInterface;
}
}   // namespace ns_init_DEG_1_BSDirectAtModifierInterface

// @f4 0x142ab3f30  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSDirectAtModifierInterface[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSDirectAtModifierInterface()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSDirectAtModifierInterface, 0);
}

// @f4 0x142ab3f40  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDirectAtModifierInterface {
extern float fHk2BSScaleSC_BSDirectAtModifierInterface;
extern float fBS2HkScaleSC_BSDirectAtModifierInterface;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSDirectAtModifierInterface()
{
    fBS2HkScaleSC_BSDirectAtModifierInterface = 1.0f / fHk2BSScaleSC_BSDirectAtModifierInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDirectAtModifierInterface

// @f4 0x142ab3f60  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSDirectAtModifierInterface;
extern float fMaxAngleToConsiderForwardC_BSDirectAtModifierInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDirectAtModifierInterface()
{
    fMaxAngleToConsiderForwardC_BSDirectAtModifierInterface = DEG_15_BSDirectAtModifierInterface;
}

// @f4 0x142ab3f80  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface {
extern float DEG_15_BSDirectAtModifierInterface;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface = DEG_15_BSDirectAtModifierInterface;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface

// @f4 0x142ab3fa0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSDirectAtModifierInterface {
extern float DEG_1_BSDirectAtModifierInterface;
extern float fSmallAngleS_BSDirectAtModifierInterface;

void init_Movement_Constants_fSmallAngleS_BSDirectAtModifierInterface()
{
    fSmallAngleS_BSDirectAtModifierInterface = DEG_1_BSDirectAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSDirectAtModifierInterface

// @f4 0x142ab3fc0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDirectAtModifierInterface {
extern float DEG_1_BSDirectAtModifierInterface;
extern float fSmallAngleSpeedS_BSDirectAtModifierInterface;

void init_Movement_Constants_fSmallAngleSpeedS_BSDirectAtModifierInterface()
{
    fSmallAngleSpeedS_BSDirectAtModifierInterface = DEG_1_BSDirectAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDirectAtModifierInterface

// @f4 0x142ab3fe0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BSDirectAtModifierInterface;
extern float vBS2HkScaleSC_BSDirectAtModifierInterface;
extern float vBS2HkScaleSC_m128_f32_1_BSDirectAtModifierInterface;
extern float vBS2HkScaleSC_m128_f32_2_BSDirectAtModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSDirectAtModifierInterface()
{
    vBS2HkScaleSC_BSDirectAtModifierInterface = fBS2HkScaleSC_BSDirectAtModifierInterface;
    vBS2HkScaleSC_m128_f32_1_BSDirectAtModifierInterface = fBS2HkScaleSC_BSDirectAtModifierInterface;
    vBS2HkScaleSC_m128_f32_2_BSDirectAtModifierInterface = fBS2HkScaleSC_BSDirectAtModifierInterface;
}

// @f4 0x142ab4010  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDirectAtModifierInterface {
extern float fHk2BSScaleSC_BSDirectAtModifierInterface;
extern float vHk2BSScaleSC_BSDirectAtModifierInterface;
extern float vHk2BSScaleSC_m128_f32_1_BSDirectAtModifierInterface;
extern float vHk2BSScaleSC_m128_f32_2_BSDirectAtModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSDirectAtModifierInterface()
{
    vHk2BSScaleSC_BSDirectAtModifierInterface = fHk2BSScaleSC_BSDirectAtModifierInterface;
    vHk2BSScaleSC_m128_f32_1_BSDirectAtModifierInterface = fHk2BSScaleSC_BSDirectAtModifierInterface;
    vHk2BSScaleSC_m128_f32_2_BSDirectAtModifierInterface = fHk2BSScaleSC_BSDirectAtModifierInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDirectAtModifierInterface

// @f4 0x142be7f70

// A reference-counted object with a virtual "delete this" at vtable slot 1.
struct RefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t refCount;
};

extern HandleEntry BSTSingletonSDMBase_pinstanceS_Pathing[];

// Releases every object still held by the global handle table.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDirectAtModifierInterface()
{
    int i = 0x1FFFFF;
    HandleEntry* slot = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i)
    {
        --slot;
        RefObject* object = (RefObject*)slot->object;
        if (object && ((uint32_t)_InterlockedDecrement((long*)&object->refCount) & 0x3FF) == 0)
            object->DeleteThis();
    }
}

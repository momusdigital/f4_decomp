// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include <utility>
#include "shared/ArrayCount.h"
#include "shared/FunctorObject.h"
#include "shared/InstancePool.h"
#include "shared/PapyrusVariable.h"
#include "shared/PoolState.h"
#include "shared/RefCounted.h"
#include "shared/RefCountedObject.h"
#include "shared/RefObject.h"
#include "shared/RefStub.h"
#include "shared/OwnedObject.h"
#include "MemoryManager.h"
#include "types/BGSKeyword.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"

// @f4 0x141421910  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_ctor {
class BGSLocationRefType;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSLocationRefType*, BSScrapArrayAllocator>
class BGSLocationRefTypePtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSLocationRefTypePtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSLocationRefTypePtrScrapBSTArray* BGSLocationRefTypePtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(BGSLocationRefType*));
    return this;
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_ctor

// @f4 0x141421980  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BGSComponent_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_ctor

// @f4 0x1414219b0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141421c40  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_ctor

// @f4 0x141421c80  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_ctor

// @f4 0x141421cc0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_AddItemFunctor_19_ctor {
// GameScript::ConcreteDelayFunctorFactory<AddItemFunctor, 19>
struct AddItemFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_AddItemFunctor[];  // ConcreteDelayFunctorFactory<AddItemFunctor, 19> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, AddItemFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<AddItemFunctor,19> (constructor: vtable store, then registers the factory)
AddItemFunctorFactory* AddItemFunctorFactory_Construct(AddItemFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_AddItemFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x13, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_AddItemFunctor_19_ctor

// @f4 0x141421cf0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ApplyHavokImpulseFunctor {
// GameScript::ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16>
struct ApplyHavokImpulseFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ApplyHavokImpulseFunctor[];  // ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, ApplyHavokImpulseFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor,16> (constructor: vtable store, then registers the factory)
ApplyHavokImpulseFunctorFactory* ApplyHavokImpulseFunctorFactory_Construct(ApplyHavokImpulseFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ApplyHavokImpulseFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x10, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ApplyHavokImpulseFunctor

// @f4 0x141421d20  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ClearDestructionFunctor {
// GameScript::ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27>
struct ClearDestructionFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ClearDestructionFunctor[];  // ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, ClearDestructionFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ClearDestructionFunctor,27> (constructor: vtable store, then registers the factory)
ClearDestructionFunctorFactory* ClearDestructionFunctorFactory_Construct(ClearDestructionFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ClearDestructionFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x1b, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ClearDestructionFunctor

// @f4 0x141421d50  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_DamageObjectFunctor {
// GameScript::ConcreteDelayFunctorFactory<DamageObjectFunctor, 2>
struct DamageObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DamageObjectFunctor[];  // ConcreteDelayFunctorFactory<DamageObjectFunctor, 2> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, DamageObjectFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<DamageObjectFunctor,2> (constructor: vtable store, then registers the factory)
DamageObjectFunctorFactory* DamageObjectFunctorFactory_Construct(DamageObjectFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DamageObjectFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x2, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_DamageObjectFunctor

// @f4 0x141421d80  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DeleteFunctor_5_ctor {
// GameScript::ConcreteDelayFunctorFactory<DeleteFunctor, 5>
struct DeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DeleteFunctor[];  // ConcreteDelayFunctorFactory<DeleteFunctor, 5> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, DeleteFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<DeleteFunctor,5> (constructor: vtable store, then registers the factory)
DeleteFunctorFactory* DeleteFunctorFactory_Construct(DeleteFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DeleteFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x5, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DeleteFunctor_5_ctor

// @f4 0x141421db0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DisableFunctor_4_ctor {
// GameScript::ConcreteDelayFunctorFactory<DisableFunctor, 4>
struct DisableFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DisableFunctor[];  // ConcreteDelayFunctorFactory<DisableFunctor, 4> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, DisableFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<DisableFunctor,4> (constructor: vtable store, then registers the factory)
DisableFunctorFactory* DisableFunctorFactory_Construct(DisableFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DisableFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x4, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DisableFunctor_4_ctor

// @f4 0x141421de0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_DropObjectFunctor {
extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DropObjectFunctor[];

struct DelayFunctorFactory
{
    const void* const* dispatch;
};

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t type, DelayFunctorFactory* factory);

DelayFunctorFactory* GameScript_ConcreteDelayFunctorFactory_ctor(DelayFunctorFactory* factory)
{
    factory->dispatch = GameScript_ConcreteDelayFunctorFactory_vftable_DropObjectFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(12, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_DropObjectFunctor

// @f4 0x141421e10  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DropRefFunctor_30_ctor {
// GameScript::ConcreteDelayFunctorFactory<DropRefFunctor, 30>
struct DropRefFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DropRefFunctor[];  // ConcreteDelayFunctorFactory<DropRefFunctor, 30> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, DropRefFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<DropRefFunctor,30> (constructor: vtable store, then registers the factory)
DropRefFunctorFactory* DropRefFunctorFactory_Construct(DropRefFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DropRefFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x1e, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DropRefFunctor_30_ctor

// @f4 0x141421e40  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_EnableFunctor_3_ctor {
// GameScript::ConcreteDelayFunctorFactory<EnableFunctor, 3>
struct EnableFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_EnableFunctor[];  // ConcreteDelayFunctorFactory<EnableFunctor, 3> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, EnableFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<EnableFunctor,3> (constructor: vtable store, then registers the factory)
EnableFunctorFactory* EnableFunctorFactory_Construct(EnableFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_EnableFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x3, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_EnableFunctor_3_ctor

// @f4 0x141421e70  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ForceAddRemoveRagdollFunctor {
// GameScript::ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15>
struct ForceAddRemoveRagdollFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ForceAddRemoveRagdollFunctor[];  // ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, ForceAddRemoveRagdollFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor,15> (constructor: vtable store, then registers the factory)
ForceAddRemoveRagdollFunctorFactory* ForceAddRemoveRagdollFunctorFactory_Construct(ForceAddRemoveRagdollFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ForceAddRemoveRagdollFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0xf, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_ForceAddRemoveRagdollFunctor

// @f4 0x141421ea0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_MoveToFunctor_0_ctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToFunctor, 0>
struct MoveToFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToFunctor[];  // ConcreteDelayFunctorFactory<MoveToFunctor, 0> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, MoveToFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<MoveToFunctor,0> (constructor: vtable store, then registers the factory)
MoveToFunctorFactory* MoveToFunctorFactory_Construct(MoveToFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x0, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_MoveToFunctor_0_ctor

// @f4 0x141421ed0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_MoveToNearestNavmeshLocFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26>
struct MoveToNearestNavmeshLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToNearestNavmeshLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, MoveToNearestNavmeshLocFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor,26> (constructor: vtable store, then registers the factory)
MoveToNearestNavmeshLocFunctorFactory* MoveToNearestNavmeshLocFunctorFactory_Construct(MoveToNearestNavmeshLocFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToNearestNavmeshLocFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x1a, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_MoveToNearestNavmeshLocFunctor

// @f4 0x141421f00  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_MoveToOwnEditorLocFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1>
struct MoveToOwnEditorLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToOwnEditorLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, MoveToOwnEditorLocFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor,1> (constructor: vtable store, then registers the factory)
MoveToOwnEditorLocFunctorFactory* MoveToOwnEditorLocFunctorFactory_Construct(MoveToOwnEditorLocFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToOwnEditorLocFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x1, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_MoveToOwnEditorLocFunctor

// @f4 0x141421f30  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_NonLatentDeleteFunctor {
// GameScript::ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9>
struct NonLatentDeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_NonLatentDeleteFunctor[];  // ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, NonLatentDeleteFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<NonLatentDeleteFunctor,9> (constructor: vtable store, then registers the factory)
NonLatentDeleteFunctorFactory* NonLatentDeleteFunctorFactory_Construct(NonLatentDeleteFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_NonLatentDeleteFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x9, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_NonLatentDeleteFunctor

// @f4 0x141421f60  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_RemoveComponentFunctor {
// GameScript::ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29>
struct RemoveComponentFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_RemoveComponentFunctor[];  // ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, RemoveComponentFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<RemoveComponentFunctor,29> (constructor: vtable store, then registers the factory)
RemoveComponentFunctorFactory* RemoveComponentFunctorFactory_Construct(RemoveComponentFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_RemoveComponentFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x1d, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_RemoveComponentFunctor

// @f4 0x141421f90  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_RemoveItemFunctor {
// GameScript::ConcreteDelayFunctorFactory<RemoveItemFunctor, 23>
struct RemoveItemFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_RemoveItemFunctor[];  // ConcreteDelayFunctorFactory<RemoveItemFunctor, 23> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, RemoveItemFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<RemoveItemFunctor,23> (constructor: vtable store, then registers the factory)
RemoveItemFunctorFactory* RemoveItemFunctorFactory_Construct(RemoveItemFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_RemoveItemFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x17, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_RemoveItemFunctor

// @f4 0x141421fc0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_ResetFunctor_17_ctor {
// GameScript::ConcreteDelayFunctorFactory<ResetFunctor, 17>
struct ResetFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ResetFunctor[];  // ConcreteDelayFunctorFactory<ResetFunctor, 17> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, ResetFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ResetFunctor,17> (constructor: vtable store, then registers the factory)
ResetFunctorFactory* ResetFunctorFactory_Construct(ResetFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ResetFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x11, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_ResetFunctor_17_ctor

// @f4 0x141421ff0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_SetAngleFunctor_7_ctor {
// GameScript::ConcreteDelayFunctorFactory<SetAngleFunctor, 7>
struct SetAngleFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetAngleFunctor[];  // ConcreteDelayFunctorFactory<SetAngleFunctor, 7> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, SetAngleFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SetAngleFunctor,7> (constructor: vtable store, then registers the factory)
SetAngleFunctorFactory* SetAngleFunctorFactory_Construct(SetAngleFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetAngleFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x7, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_SetAngleFunctor_7_ctor

// @f4 0x141422020  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_SetMotionTypeFunctor {
// GameScript::ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8>
struct SetMotionTypeFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetMotionTypeFunctor[];  // ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, SetMotionTypeFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SetMotionTypeFunctor,8> (constructor: vtable store, then registers the factory)
SetMotionTypeFunctorFactory* SetMotionTypeFunctorFactory_Construct(SetMotionTypeFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetMotionTypeFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x8, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_SetMotionTypeFunctor

// @f4 0x141422050  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_SetPositionFunctor {
// GameScript::ConcreteDelayFunctorFactory<SetPositionFunctor, 6>
struct SetPositionFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetPositionFunctor[];  // ConcreteDelayFunctorFactory<SetPositionFunctor, 6> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, SetPositionFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SetPositionFunctor,6> (constructor: vtable store, then registers the factory)
SetPositionFunctorFactory* SetPositionFunctorFactory_Construct(SetPositionFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetPositionFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x6, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_SetPositionFunctor

// @f4 0x141422080  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_SetScaleFunctor {
// GameScript::ConcreteDelayFunctorFactory<SetScaleFunctor, 11>
struct SetScaleFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetScaleFunctor[];  // ConcreteDelayFunctorFactory<SetScaleFunctor, 11> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, SetScaleFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SetScaleFunctor,11> (constructor: vtable store, then registers the factory)
SetScaleFunctorFactory* SetScaleFunctorFactory_Construct(SetScaleFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetScaleFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0xb, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_SetScaleFunctor

// @f4 0x1414220b0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_WaitFor3DFunctor {
// GameScript::ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24>
struct WaitFor3DFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_WaitFor3DFunctor[];  // ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, WaitFor3DFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<WaitFor3DFunctor,24> (constructor: vtable store, then registers the factory)
WaitFor3DFunctorFactory* WaitFor3DFunctorFactory_Construct(WaitFor3DFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_WaitFor3DFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x18, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_WaitFor3DFunctor

// @f4 0x1414220e0  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_WaitForResourceRecalcFunctor {
// GameScript::ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28>
struct WaitForResourceRecalcFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_WaitForResourceRecalcFunctor[];  // ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, WaitForResourceRecalcFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor,28> (constructor: vtable store, then registers the factory)
WaitForResourceRecalcFunctorFactory* WaitForResourceRecalcFunctorFactory_Construct(WaitForResourceRecalcFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_WaitForResourceRecalcFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x1c, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_WaitForResourceRecalcFunctor

// @f4 0x1414225f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_void_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_void_ctor

// @f4 0x141422670  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_ctor {
struct RefrOrInventoryObj;
struct NativeReferencePredicate;

typedef bool (*ReferencePredicate)(RefrOrInventoryObj*);

extern void* BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_vftable;
extern __declspec(thread) int32_t etMemContextS;

NativeReferencePredicate* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeReferencePredicate* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct TypeInfo
{
    enum PrimitiveKind { kBoolean = 5 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit TypeInfo(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = etMemContextS; }
    void Leave() { etMemContextS = previous; }
};

struct NativeReferencePredicate
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    TypeInfo returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    ReferencePredicate predicate;

    NativeReferencePredicate* BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_ctor(const char* name, const char* scriptClass, ReferencePredicate callback);
};

NativeReferencePredicate* NativeReferencePredicate::BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_ctor(const char* asName, const char* asObjName,
                                                          ReferencePredicate apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 0);
    predicate = apStub;
    dispatch = &BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_vftable;

    AllocationContextScope scope;
    scope.Enter();
    returnType = TypeInfo(TypeInfo::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_ctor

// @f4 0x1414226f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectREFR_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESObjectREFR_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESObjectREFR_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESObjectREFR_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_int_ctor

// @f4 0x141422770  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectREFR_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESObjectREFR_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESObjectREFR_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESObjectREFR_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_unsigned_int_ctor

// @f4 0x1414227f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectREFR_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESObjectREFR_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESObjectREFR_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESObjectREFR_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_float_ctor

// @f4 0x141422e90  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_ctor_BGSLocationRefType {
extern __declspec(thread) unsigned int etMemContextS;

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* function, void* name, void* className, int a, int b) throw();
void BSScript_ArrayWrapper_BGSLocationRefType_QTypeInfo(void*** out, void* source) throw();

class __declspec(novtable) NativeFunctionBase {
public:
    NativeFunctionBase(void* name, void* className) throw()
    {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, className, 0, 0);
    }

    virtual void Slot0();

    char field08[0x20];
    void* returnType;
    char field30[0x20];
    void* callback;
};

class TESObjectREFR;
class BGSLocationRefType;

namespace BSScript {

template <class T>
class ArrayWrapper {
};

// src: RTTI (BSScript::NativeFunction0<TESObjectREFR, ArrayWrapper<BGSLocationRefType *>> vtable)
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
public:
    NativeFunction0(void* name, void* className, void* callback, void** type) throw();

    virtual void Slot0();
};

template <class Base, class Result>
NativeFunction0<Base, Result>::NativeFunction0(void* name, void* className, void* function, void** type) throw()
    : NativeFunctionBase(name, className)
{
    callback = function;
    unsigned int saved = etMemContextS;
    etMemContextS = 0x12;
    BSScript_ArrayWrapper_BGSLocationRefType_QTypeInfo(&type, *type);
    returnType = type;
    etMemContextS = saved;
}

template NativeFunction0<TESObjectREFR, ArrayWrapper<BGSLocationRefType*> >::NativeFunction0(void*, void*, void*, void**) throw();

}
}   // namespace ns_BSScript_NativeFunction0_ctor_BGSLocationRefType

// @f4 0x141422f20  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectREFR_void_ctor {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

class TESObjectREFR;

namespace BSScript
{
    // A value's type: a small type code, or a pointer to a complex type.
    union TypeInfo
    {
        TypeInfo() {}
        TypeInfo(uint32_t code)
        {
            raw = 0;
            this->code = code;
        }

        uint32_t code;
        uint64_t raw;
    };

    struct Parameter
    {
        const char*        name; // 0x00
        TypeInfo type; // 0x08
    };

    // src: RTTI
    class NativeFunctionBase
    {
    public:
        NativeFunctionBase() {}
        virtual ~NativeFunctionBase() {}

        uint8_t              unk08[0x20];
        TypeInfo   returnType; // 0x28
        Parameter* parameters; // 0x30
        uint8_t              unk38[0x18];
    };

    void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase* function, const char* name, const char* className, bool isStatic, uint32_t parameterCount);

    // src: RTTI
    template <class Base, class Result>
    class NativeFunction0 : public NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* base);

        NativeFunction0() {}
        virtual ~NativeFunction0() {}

        NativeFunction0* BSScript_NativeFunction0_TESObjectREFR_void_ctor(const char* name, const char* className, Callback callback);

        Callback callback; // 0x50
    };

    // Constructor: a native function with no result and no parameters.
    template <>
    NativeFunction0<TESObjectREFR, void>* NativeFunction0<TESObjectREFR, void>::BSScript_NativeFunction0_TESObjectREFR_void_ctor(const char* asName, const char* asObjName, Callback apStub)
    {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 0);
        this->callback = apStub;
        this->NativeFunction0::NativeFunction0();
        MemoryContextScope scope(0x12);
        returnType = TypeInfo(0);
        return this;
    }
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_void_ctor

// @f4 0x141422fa0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESObjectREFR_bool_ctor {
extern char BSScript_NativeFunction0_TESObjectREFR_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeInfo returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_TESObjectREFR_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_TESObjectREFR_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_bool_ctor

// @f4 0x141423020  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction10_ctor_BGSTESObjectREFRBindings {
class TESObjectREFR;
class BGSKeyword;
class BGSMessage;
class BGSLocation;
class BGSListForm;
struct VirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(VirtualMachine*, unsigned, ObjectTypePtr&);
};
struct VirtualMachine {
    VMMethods* methods;
};
enum FormType { Keyword = 4, Message = 108, Location = 107, ListForm = 94 };
enum ScriptType { Object = 1, Integer = 3, Boolean = 5 };

template<FormType Form> inline TypeInfo formType(VirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
    typedef unsigned (*Callback)(VirtualMachine*, unsigned, TESObjectREFR*, BGSKeyword*, BGSMessage*, BGSLocation*, BGSListForm*, BGSListForm*, bool, bool, bool, bool, bool);
    Callback callback;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction10_vftable_uint;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, unsigned) throw();

NativeFunction* BSScript_NativeFunction10_ctor_BGSTESObjectREFRBindings(NativeFunction* function, const char* asName, const char* asObjName,
                        NativeFunction::Callback apStub, VirtualMachine** apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, asName, asObjName, false, 10);
    function->dispatch = &BSScript_NativeFunction10_vftable_uint;
    function->callback = apStub;
    MemoryContext context(18);
    function->result = TypeInfo(Integer);
    function->parameters.entries[0].type = formType<Keyword>(*apVM);
    function->parameters.entries[1].type = formType<Message>(*apVM);
    function->parameters.entries[2].type = formType<Location>(*apVM);
    function->parameters.entries[3].type = formType<ListForm>(*apVM);
    function->parameters.entries[4].type = formType<ListForm>(*apVM);
    function->parameters.entries[5].type = TypeInfo(Boolean);
    function->parameters.entries[6].type = TypeInfo(Boolean);
    function->parameters.entries[7].type = TypeInfo(Boolean);
    function->parameters.entries[8].type = TypeInfo(Boolean);
    function->parameters.entries[9].type = TypeInfo(Boolean);
    context.restore();
    return function;
}
}   // namespace ns_BSScript_NativeFunction10_ctor_BGSTESObjectREFRBindings

// @f4 0x141423320  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction10_ctor_BGSTESObjectREFRBindings_2 {
class TESObjectREFR;
class BGSKeyword;
class BGSMessage;
class BGSLocation;
class BGSListForm;
struct VirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(VirtualMachine*, unsigned, ObjectTypePtr&);
};
struct VirtualMachine {
    VMMethods* methods;
};
enum FormType { Keyword = 4, Message = 108, Location = 107, ListForm = 94 };
enum ScriptType { Object = 1, Integer = 3, Boolean = 5 };

template<FormType Form> inline TypeInfo formType(VirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
    typedef bool (*Callback)(VirtualMachine*, unsigned, TESObjectREFR*, BGSKeyword*, BGSMessage*, BGSLocation*, BGSListForm*, BGSListForm*, bool, bool, bool, bool, bool);
    Callback callback;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction10_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, unsigned) throw();

NativeFunction* BSScript_NativeFunction10_ctor_BGSTESObjectREFRBindings_2(NativeFunction* function, const char* asName, const char* asObjName,
                        NativeFunction::Callback apStub, VirtualMachine** apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, asName, asObjName, false, 10);
    function->dispatch = &BSScript_NativeFunction10_vftable;
    function->callback = apStub;
    MemoryContext context(18);
    function->result = TypeInfo(Boolean);
    function->parameters.entries[0].type = formType<Keyword>(*apVM);
    function->parameters.entries[1].type = formType<Message>(*apVM);
    function->parameters.entries[2].type = formType<Location>(*apVM);
    function->parameters.entries[3].type = formType<ListForm>(*apVM);
    function->parameters.entries[4].type = formType<ListForm>(*apVM);
    function->parameters.entries[5].type = TypeInfo(Boolean);
    function->parameters.entries[6].type = TypeInfo(Boolean);
    function->parameters.entries[7].type = TypeInfo(Boolean);
    function->parameters.entries[8].type = TypeInfo(Boolean);
    function->parameters.entries[9].type = TypeInfo(Boolean);
    context.restore();
    return function;
}
}   // namespace ns_BSScript_NativeFunction10_ctor_BGSTESObjectREFRBindings_2

// @f4 0x141423a10  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_void_bool_ctor {
extern char BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        raw = 0;
        value.type = code;
    }

    ~TypeInfo() { raw = 0; }
    TypeInfo& operator=(const TypeInfo& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeInfo type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_void_bool_vftable;
    object->field_50 = apStub;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeInfo(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_void_bool_ctor

// @f4 0x141423cb0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_ctor {
// Base object constructor taking a name, a doc string and two flags.
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* self, const char* name, const char* docString, int isLatent, int isNative);

// Allocation tag of the calling thread.
extern __declspec(thread) int etMemContextS;

// Vtable of the derived object.
extern char BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_vftable;

namespace Generic {

enum Type {
    kType_None,
    kType_Object,
    kType_String,
    kType_Int,
    kType_Float,
    kType_Bool
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(Type code) {
        raw = 0;
        value.type = code;
    }
};

// Tags the allocations made while the signatures of the new function are built.
struct AllocationTagScope {
    int previous;

    AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

struct TypedObject {
    void* m_vtable;          // +0x00
    void* m_name;            // +0x08
    void* m_docString;       // +0x10
    void* m_parent;          // +0x18
    void* m_extra;           // +0x20
    TypeDesc m_returnType;   // +0x28
    TypeDesc* m_paramTypes;  // +0x30
    void* m_paramCount;      // +0x38
    void* m_flags;           // +0x40
    void* m_frameSize;       // +0x48
    void* m_function;        // +0x50
};

}  // namespace Generic

Generic::TypedObject* BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_ctor(Generic::TypedObject* self, const char* asName, const char* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(self, asName, asObjName, 0, 1);
    self->m_function = apStub;
    self->m_vtable = &BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_vftable;
    Generic::AllocationTagScope tag(0x12);
    Generic::TypeDesc& returnSlot = self->m_returnType;
    returnSlot = Generic::TypeDesc(Generic::kType_Bool);
    Generic::TypeDesc& paramSlot = self->m_paramTypes[1];
    paramSlot = Generic::TypeDesc(Generic::kType_Bool);
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_ctor

// @f4 0x141423d50  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectREFR_int_BSFixedString_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESObjectREFR_int_BSFixedString_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESObjectREFR_int_BSFixedString_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESObjectREFR_int_BSFixedString_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_int_BSFixedString_ctor

// @f4 0x141423df0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectREFR_unsigned_int_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESObjectREFR_unsigned_int_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESObjectREFR_unsigned_int_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESObjectREFR_unsigned_int_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_unsigned_int_unsigned_int_ctor

// @f4 0x141423f90  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectREFR_float_BSFixedString_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESObjectREFR_float_BSFixedString_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESObjectREFR_float_BSFixedString_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESObjectREFR_float_BSFixedString_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_float_BSFixedString_ctor

// @f4 0x1414244b0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_ArrayWrapper_BGSKeyword {
// src: PC_PDB_2019 0x1414244b0
// BSScript::NativeFunction1<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR*>, BGSKeyword*>::NativeFunction1(const char* asName,
//     const char* asObjName, BSScript::ArrayWrapper<TESObjectREFR*> (*)(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR*, BGSKeyword*),
//     const BSTSmartPointer<BSScript::IVirtualMachine>& apVM)
// (BGSTESObjectREFRBindings.cpp): a native reference function taking a keyword and returning an array of references.

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
class TESObjectREFR;
class BGSKeyword;
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() throw()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* pPtr;
};

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    // src: PC_PDB_2019 (BSScript::ArrayWrapper<T>)
    template <class T>
    class ArrayWrapper
    {
    public:
        static TypeInfo QTypeInfo(IVirtualMachine& arVM) throw();

        void* pArray;
    };

    namespace NF_util
    {
        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase() throw();

        protected:
            NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, unsigned int auiParamCount) throw();

        public:
            // one parameter: its name and its type
            struct Parameter
            {
                BSFixedString* name;   // 00
                TypeInfo type;         // 08
            };

            void* unknown08[4];
            TypeInfo returnType;       // 28
            Parameter* pParameters;    // 30
            void* unknown38[3];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        return vm.GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : TypeInfo(TypeInfo::kObject);
    }

    // src: PC_PDB_2019 (BSScript::NativeFunction1<Base, Result, Arg1>)
    template <class Base, class Result, class Arg1>
    class NativeFunction1 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine* apVM, unsigned int auiStackID, Base* apSelf, Arg1 aArg1);

        NativeFunction1(const char* asName, const char* asObjName, Callback aCallback, const BSTSmartPointer<IVirtualMachine>& apVM)
            : NF_util::NativeFunctionBase(asName, asObjName, false, 1), callback(aCallback)
        {
            MemoryContextScope scope(0x12);
            TypeInfo kReturnType = Result::QTypeInfo(*apVM.pPtr);
            returnType = kReturnType;
            pParameters[0].type = GetFormTypeInfo(4, *apVM.pPtr);
        }

        virtual ~NativeFunction1() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction1<TESObjectREFR, ArrayWrapper<TESObjectREFR*>, BGSKeyword*>::NativeFunction1(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
}
}   // namespace ns_BSScript_NativeFunction1_ctor_ArrayWrapper_BGSKeyword

// @f4 0x1414245b0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESObjectREFR_void_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESObjectREFR_void_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESObjectREFR_void_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_unsigned_int_ctor

// @f4 0x141424650  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESObjectREFR_void_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESObjectREFR_void_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESObjectREFR_void_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_float_ctor

// @f4 0x141424bf0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_bool_ctor {
extern char BSScript_NativeFunction1_TESObjectREFR_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }

    ~TypeInfo() { uData = 0; }
    TypeInfo& operator=(const TypeInfo& other) { uData = other.uData; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeInfo type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_TESObjectREFR_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_TESObjectREFR_void_bool_vftable;
    object->field_50 = apStub;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeInfo(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_bool_ctor

// @f4 0x141424c90  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_ctor

// @f4 0x141424d30  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_TESObjectREFR_bool_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_TESObjectREFR_bool_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_TESObjectREFR_bool_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_float_ctor

// @f4 0x1414251d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_bool_ctor {
// Base object constructor taking a name, a doc string and two flags.
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* self, const char* name, const char* docString, int isLatent, int isNative);

// Allocation tag of the calling thread.
extern __declspec(thread) int etMemContextS;

// Vtable of the derived object.
extern char BSScript_NativeFunction1_TESObjectREFR_bool_bool_vftable;

namespace Generic {

enum Type {
    kType_None,
    kType_Object,
    kType_String,
    kType_Int,
    kType_Float,
    kType_Bool
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(Type code) {
        raw = 0;
        value.type = code;
    }
};

// Tags the allocations made while the signatures of the new function are built.
struct AllocationTagScope {
    int previous;

    AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

struct TypedObject {
    void* m_vtable;          // +0x00
    void* m_name;            // +0x08
    void* m_docString;       // +0x10
    void* m_parent;          // +0x18
    void* m_extra;           // +0x20
    TypeDesc m_returnType;   // +0x28
    TypeDesc* m_paramTypes;  // +0x30
    void* m_paramCount;      // +0x38
    void* m_flags;           // +0x40
    void* m_frameSize;       // +0x48
    void* m_function;        // +0x50
};

}  // namespace Generic

Generic::TypedObject* BSScript_NativeFunction1_TESObjectREFR_bool_bool_ctor(Generic::TypedObject* self, const char* asName, const char* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(self, asName, asObjName, 0, 1);
    self->m_function = apStub;
    self->m_vtable = &BSScript_NativeFunction1_TESObjectREFR_bool_bool_vftable;
    Generic::AllocationTagScope tag(0x12);
    Generic::TypeDesc& returnSlot = self->m_returnType;
    returnSlot = Generic::TypeDesc(Generic::kType_Bool);
    Generic::TypeDesc& paramSlot = self->m_paramTypes[1];
    paramSlot = Generic::TypeDesc(Generic::kType_Bool);
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_bool_ctor

// @f4 0x141425d70  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_ArrayWrapper_float {
class TESObjectREFR;

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~MemoryContextScope() { etMemContextS = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2>
    class NativeFunction2 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2);

        NativeFunction2(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x141425d70
    template <>
    NativeFunction2<TESObjectREFR, ArrayWrapper<float>, float, float>::NativeFunction2(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 2)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeArrayType(MakeType(4));
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(4);
        paramType = &params[1].type;
        *paramType = MakeType(4);
    }
}
}   // namespace ns_BSScript_NativeFunction2_ctor_ArrayWrapper_float

// @f4 0x141426500  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_TESObjectREFR_BSFixedString {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_TESObjectREFR_BSFixedString[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_TESObjectREFR_BSFixedString(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_vftable_TESObjectREFR_BSFixedString;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_TESObjectREFR_BSFixedString

// @f4 0x1414265b0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_int_ctor

// @f4 0x141426660  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_float_ctor

// @f4 0x141426710  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_bool_ctor

// @f4 0x1414267c0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_float_float_ctor {
typedef void (*ReferenceCallback)(TESObjectREFR*, float, float);

extern void* BSScript_NativeFunction2_TESObjectREFR_void_float_float_vftable;
extern __declspec(thread) int32_t etMemContextS;

struct NativeReferenceFunction;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeReferenceFunction* function, const char* name,
                    const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct TypeInfo
{
    enum Kind { kNone = 0, kFloat = 4 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    TypeInfo& operator=(const TypeInfo& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit TypeInfo(Kind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct ScriptParameter
{
    const char* name;
    TypeInfo type;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct NativeReferenceFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    TypeInfo returnType;
    ScriptParameter* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    ReferenceCallback callback;

    NativeReferenceFunction* BSScript_NativeFunction2_TESObjectREFR_void_float_float_ctor(const char* name, const char* scriptClass, ReferenceCallback function);
};

NativeReferenceFunction* NativeReferenceFunction::BSScript_NativeFunction2_TESObjectREFR_void_float_float_ctor(const char* asName, const char* asObjName,
                                                            ReferenceCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 2);
    callback = apStub;
    dispatch = &BSScript_NativeFunction2_TESObjectREFR_void_float_float_vftable;

    AllocationContextScope scope;
    scope.Enter(0x12);
    returnType = TypeInfo(TypeInfo::kNone);
    parameters[0].type = TypeInfo(TypeInfo::kFloat);
    parameters[1].type = TypeInfo(TypeInfo::kFloat);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_float_float_ctor

// @f4 0x1414272c0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_bool_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESObjectREFR_void_bool_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESObjectREFR_void_bool_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_TESObjectREFR_void_bool_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_bool_bool_ctor

// @f4 0x141427370  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_TESObjectREFR_bool {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_TESObjectREFR_bool[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_bool_BSFixedString(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_vftable_TESObjectREFR_bool;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_TESObjectREFR_bool

// @f4 0x141427430  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_ctor

// @f4 0x141427a80  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_ctor_GameScript_RefrOrInventoryObj_float {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction3_vftable_GameScript[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor_GameScript_RefrOrInventoryObj_float(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 3);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction3_vftable_GameScript;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction3_ctor_GameScript_RefrOrInventoryObj_float

// @f4 0x141427ca0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_TESObjectREFR_void_float_float_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction3_TESObjectREFR_void_float_float_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_TESObjectREFR_void_float_float_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 3);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction3_TESObjectREFR_void_float_float_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction3_TESObjectREFR_void_float_float_float_ctor

// @f4 0x141427ec0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_ctor_BSFixedString_float {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction3_vftable_TESObjectREFR[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor_BSFixedString_float(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 3);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction3_vftable_TESObjectREFR;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction3_ctor_BSFixedString_float

// @f4 0x141428a40  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction4_TESObjectREFR_bool_float_float_float_float_ctor {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

class TESObjectREFR;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (5 = bool, 4 = float).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2.
    class BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    // src: RTTI (vtable ??_7?$NativeFunction4@VTESObjectREFR@@_NMMMM@BSScript@@6B@)
    template <class Base, class R, class A1, class A2, class A3, class A4>
    class NativeFunction4 : public BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        NativeFunction4(const char* name, const char* className, void* function);
        virtual ~NativeFunction4();

        void* callback;              // 0x50
    };
}

// Registers the parameter and return types (bool (float, float, float, float)) under memory context 0x12.
template <>
BSScript::NativeFunction4<TESObjectREFR, bool, float, float, float, float>::NativeFunction4(const char* name, const char* className, void* function)
    : BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(name, className, false, 4), callback(function)
{
    ScopedMemoryContext context(0x12);
    returnType = TypeInfo(5);
    for (uint32_t i = 0; i < 4; ++i)
        parameters[i].type = TypeInfo(4);
}
}   // namespace ns_BSScript_NativeFunction4_TESObjectREFR_bool_float_float_float_float_ctor

// @f4 0x141428e50  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_TESForm {
class TESForm;
class TESObjectREFR;
namespace GameScript { class RefrOrInventoryObj; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(IVirtualMachine*, unsigned, ObjectTypePtr&);
};
class IVirtualMachine {
public:
    VMMethods* methods;
};
enum FormType { Form = 0, Reference = 64 };
enum ScriptType { Object = 1, Integer = 3, Bool = 5 };

template<FormType Form> inline TypeInfo formType(IVirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction5_vftable_GameScript_RefrOrInventoryObj_TESForm;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141428e50
NativeFunction5<GameScript::RefrOrInventoryObj, TESObjectREFR*, TESForm*, unsigned, bool, bool, bool>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 5);
    dispatch = &BSScript_NativeFunction5_vftable_GameScript_RefrOrInventoryObj_TESForm;
    callback = apStub;
    MemoryContext context(18);
    result = formType<Reference>(apVM.ptr);
    parameters.entries[0].type = formType<Form>(apVM.ptr);
    parameters.entries[1].type = TypeInfo(Integer);
    parameters.entries[2].type = TypeInfo(Bool);
    parameters.entries[3].type = TypeInfo(Bool);
    parameters.entries[4].type = TypeInfo(Bool);
    context.restore();
}
}
}   // namespace ns_BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_TESForm

// @f4 0x141428ff0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_bool {
namespace GameScript { class RefrOrInventoryObj; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(IVirtualMachine*, unsigned, ObjectTypePtr&);
};
class IVirtualMachine {
public:
    VMMethods* methods;
};
enum FormType { Reference = 64 };
enum ScriptType { Object = 1, Float = 4, Bool = 5 };

template<FormType Form> inline TypeInfo formType(IVirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction5_vftable_GameScript_RefrOrInventoryObj_bool;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141428ff0
NativeFunction5<GameScript::RefrOrInventoryObj, bool, GameScript::RefrOrInventoryObj, float, float, float, bool>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 5);
    dispatch = &BSScript_NativeFunction5_vftable_GameScript_RefrOrInventoryObj_bool;
    callback = apStub;
    MemoryContext context(18);
    result = TypeInfo(Bool);
    parameters.entries[0].type = formType<Reference>(apVM.ptr);
    parameters.entries[1].type = TypeInfo(Float);
    parameters.entries[2].type = TypeInfo(Float);
    parameters.entries[3].type = TypeInfo(Float);
    parameters.entries[4].type = TypeInfo(Bool);
    context.restore();
}
}
}   // namespace ns_BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_bool

// @f4 0x141429180  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction5_ctor_BGSSoundOutput {
class TESObjectREFR;
class BGSSoundOutput;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(IVirtualMachine*, unsigned, ObjectTypePtr&);
};
class IVirtualMachine {
public:
    VMMethods* methods;
};
enum FormType { SoundOutput = 0x87 };
enum ScriptType { None = 0, Object = 1, Float = 4, Bool = 5 };

template<FormType Form> inline TypeInfo formType(IVirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction5_vftable_BGSSoundOutput;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141429180
NativeFunction5<TESObjectREFR, void, float, float, BGSSoundOutput*, bool, bool>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 5);
    dispatch = &BSScript_NativeFunction5_vftable_BGSSoundOutput;
    callback = apStub;
    MemoryContext context(18);
    result = TypeInfo(None);
    parameters.entries[0].type = TypeInfo(Float);
    parameters.entries[1].type = TypeInfo(Float);
    parameters.entries[2].type = formType<SoundOutput>(apVM.ptr);
    parameters.entries[3].type = TypeInfo(Bool);
    parameters.entries[4].type = TypeInfo(Bool);
    context.restore();
}
}
}   // namespace ns_BSScript_NativeFunction5_ctor_BGSSoundOutput

// @f4 0x141429300  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction5_ctor_BSFixedString_float {
class TESObjectREFR;
class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(IVirtualMachine*, unsigned, ObjectTypePtr&);
};
class IVirtualMachine {
public:
    VMMethods* methods;
};
enum FormType { Reference = 64 };
enum ScriptType { None = 0, Object = 1, String = 2, Float = 4 };

template<FormType Form> inline TypeInfo formType(IVirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction5_vftable_BSFixedString_float;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141429300
NativeFunction5<TESObjectREFR, void, TESObjectREFR*, const BSFixedString&, float, float, float>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 5);
    dispatch = &BSScript_NativeFunction5_vftable_BSFixedString_float;
    callback = apStub;
    MemoryContext context(18);
    result = TypeInfo(None);
    parameters.entries[0].type = formType<Reference>(apVM.ptr);
    parameters.entries[1].type = TypeInfo(String);
    parameters.entries[2].type = TypeInfo(Float);
    parameters.entries[3].type = TypeInfo(Float);
    parameters.entries[4].type = TypeInfo(Float);
    context.restore();
}
}
}   // namespace ns_BSScript_NativeFunction5_ctor_BSFixedString_float

// @f4 0x141429480  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction5_ctor_bool_BSFixedString {
class TESObjectREFR;
class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(IVirtualMachine*, unsigned, ObjectTypePtr&);
};
class IVirtualMachine {
public:
    VMMethods* methods;
};
enum FormType { Reference = 64 };
enum ScriptType { Object = 1, String = 2, Bool = 5 };

template<FormType Form> inline TypeInfo formType(IVirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction5_vftable_bool_BSFixedString;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, Base*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x141429480
NativeFunction5<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&, TESObjectREFR*, const BSFixedString&, const BSFixedString&>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 5);
    dispatch = &BSScript_NativeFunction5_vftable_bool_BSFixedString;
    callback = apStub;
    MemoryContext context(18);
    result = TypeInfo(Bool);
    parameters.entries[0].type = TypeInfo(String);
    parameters.entries[1].type = TypeInfo(String);
    parameters.entries[2].type = formType<Reference>(apVM.ptr);
    parameters.entries[3].type = TypeInfo(String);
    parameters.entries[4].type = TypeInfo(String);
    context.restore();
}
}
}   // namespace ns_BSScript_NativeFunction5_ctor_bool_BSFixedString

// @f4 0x141429610  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction6_ctor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction6_vftable_TESObjectREFR_BSFixedString_float_2[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction6_ctor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 6);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction6_vftable_TESObjectREFR_BSFixedString_float_2;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
		kArray[3].kType = TypeInfo(4);
		kArray[4].kType = TypeInfo(4);
		kArray[5].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction6_ctor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings

// @f4 0x141429730  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction6_ctor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2 {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction6_vftable_TESObjectREFR_BSFixedString_float[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction6_ctor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 6);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction6_vftable_TESObjectREFR_BSFixedString_float;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
		kArray[3].kType = TypeInfo(4);
		kArray[4].kType = TypeInfo(5);
		kArray[5].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction6_ctor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2

// @f4 0x141429a20  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction8_ctor_BGSTESObjectREFRBindings {
class TESObjectREFR;

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~MemoryContextScope() { etMemContextS = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6, class Arg7, class Arg8>
    class NativeFunction8 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3, Arg4, Arg5, Arg6, Arg7, Arg8);

        NativeFunction8(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x141429a20
    template <>
    NativeFunction8<TESObjectREFR, void, float, float, float, float, float, float, float, float>::NativeFunction8(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 8)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(0);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(4);
        paramType = &params[1].type;
        *paramType = MakeType(4);
        paramType = &params[2].type;
        *paramType = MakeType(4);
        paramType = &params[3].type;
        *paramType = MakeType(4);
        paramType = &params[4].type;
        *paramType = MakeType(4);
        paramType = &params[5].type;
        *paramType = MakeType(4);
        paramType = &params[6].type;
        *paramType = MakeType(4);
        paramType = &params[7].type;
        *paramType = MakeType(4);
    }
}
}   // namespace ns_BSScript_NativeFunction8_ctor_BGSTESObjectREFRBindings

// @f4 0x141429cf0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction9_ctor_TESObjectREFR {
class TESObjectREFR;

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~MemoryContextScope() { etMemContextS = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6, class Arg7, class Arg8, class Arg9>
    class NativeFunction9 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3, Arg4, Arg5, Arg6, Arg7, Arg8, Arg9);

        NativeFunction9(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x141429cf0
    template <>
    NativeFunction9<TESObjectREFR, void, float, float, float, float, float, float, float, float, float>::NativeFunction9(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 9)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(0);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(4);
        paramType = &params[1].type;
        *paramType = MakeType(4);
        paramType = &params[2].type;
        *paramType = MakeType(4);
        paramType = &params[3].type;
        *paramType = MakeType(4);
        paramType = &params[4].type;
        *paramType = MakeType(4);
        paramType = &params[5].type;
        *paramType = MakeType(4);
        paramType = &params[6].type;
        *paramType = MakeType(4);
        paramType = &params[7].type;
        *paramType = MakeType(4);
        paramType = &params[8].type;
        *paramType = MakeType(4);
    }
}
}   // namespace ns_BSScript_NativeFunction9_ctor_TESObjectREFR

// @f4 0x141429e50  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction0_GameScript_RefrOrInventoryObj_void_ctor {
extern const void* const BSScript_NativeLatentFunction0_vftable; // ??_7?$NativeLatentFunction0@VRefrOrInventoryObj@GameScript@@X@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<GameScript::RefrOrInventoryObj, void, ...> (vtable ??_7?$NativeLatentFunction0@VRefrOrInventoryObj@GameScript@@X@BSScript@@6B@): a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction0
{
public:
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_ctor(BSScript::RefrOrInventoryObjLatentNativeFunction0* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<GameScript::RefrOrInventoryObj, void, ...> vtable); void is script type 0
RefrOrInventoryObjLatentNativeFunction0::RefrOrInventoryObjLatentNativeFunction0(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction0_vftable;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction0_GameScript_RefrOrInventoryObj_void_ctor

// @f4 0x141429ea0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction0_GameScript_RefrOrInventoryObj_bool_ctor {
extern const void* const BSScript_NativeLatentFunction0_vftable_bool; // BSScript::NativeLatentFunction0<GameScript::RefrOrInventoryObj, bool> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<GameScript::RefrOrInventoryObj, bool>: a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction0
{
public: // members
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_ctor(BSScript::RefrOrInventoryObjLatentNativeFunction0* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<GameScript::RefrOrInventoryObj, bool> vtable); bool is script type 5
RefrOrInventoryObjLatentNativeFunction0::RefrOrInventoryObjLatentNativeFunction0(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction0_vftable_bool;
    apVM = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction0_GameScript_RefrOrInventoryObj_bool_ctor

// @f4 0x141429ef0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction0_TESObjectREFR_void_ctor {
extern const void* const BSScript_NativeLatentFunction0_TESObjectREFR_void_vftable; // ??_7?$NativeLatentFunction0@VTESObjectREFR@@X@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction0@VTESObjectREFR@@X@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction0
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction0_TESObjectREFR_bool_ctor(BSScript::TESObjectREFRLatentNativeFunction0* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction0::TESObjectREFRLatentNativeFunction0(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction0_TESObjectREFR_bool_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction0_TESObjectREFR_void_vftable;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction0_TESObjectREFR_void_ctor

// @f4 0x141429fe0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_ctor_GameScript {
extern const void* const BSScript_NativeLatentFunction1_vftable_GameScript; // ??_7?$NativeLatentFunction1@VRefrOrInventoryObj@GameScript@@X_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<GameScript::RefrOrInventoryObj, void, ...> (vtable ??_7?$NativeLatentFunction1@VRefrOrInventoryObj@GameScript@@X_N@BSScript@@6B@): a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction1
{
public:
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_ctor(BSScript::RefrOrInventoryObjLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<GameScript::RefrOrInventoryObj, void, ...> vtable); void is script type 0
RefrOrInventoryObjLatentNativeFunction1::RefrOrInventoryObjLatentNativeFunction1(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction1_vftable_GameScript;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_ctor_GameScript

// @f4 0x14142a030  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_TESObjectREFR_bool_ctor {
extern "C" void BSScript_NativeFunction1_TESObjectREFR_bool_bool_ctor(void* self, const char* a, const char* b, void* fn, void* smartPointer);
extern "C" void* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* typeInfo, void* pointer, int flag);
extern "C" char BSScript_NativeLatentFunction1_TESObjectREFR_TESObjectREFR_bool_vftable[];

struct Obj
{
    void* m_vtable;
    char m_pad20[0x20];
    void* m_typeInfo;
    char m_pad12[0x12];
    unsigned char m_flag;
};


struct Guard { Obj* p; unsigned char f; ~Guard() { p->m_flag = f; } };
struct Ref
{
    void** m_vtable;
    unsigned int m_refs;
};

// src: PC_PDB_2019 0x14142a030
Obj* BSScript_NativeLatentFunction1_TESObjectREFR_TESObjectREFR_bool_ctor(Obj* self, const char* asName, const char* asObjName, void* apStub, void* smartPointer)
{
    void** handle = (void**)smartPointer;
    BSScript_NativeFunction1_TESObjectREFR_bool_bool_ctor(self, asName, asObjName, apStub, smartPointer);
    self->m_vtable = BSScript_NativeLatentFunction1_TESObjectREFR_TESObjectREFR_bool_vftable;

    unsigned __int64 zero = 0;
    void* holder = *handle;
    void** vtable = *(void***)holder;
    void* found = (void*)zero;
    bool ok = ((bool (*)(void*, unsigned int, void**))vtable[9])(holder, 0x40, &found) != 0;

    void** infoPtr;
    if (ok)
    {
        char typeInfo[0x10];
        infoPtr = (void**)BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(typeInfo, &found, 0);
    }
    else
    {
        void* dummy = (void*)zero;
        *(int*)&dummy = 1;
        infoPtr = &dummy;
    }

    void* info = *infoPtr;
    Ref* ref = (Ref*)found;
    if (ref)
    {
        if (_InterlockedDecrement((long*)&ref->m_refs) == 0)
        {
            ((void (*)(Ref*, int))ref->m_vtable[0])(ref, 1);
        }
    }
    self->m_typeInfo = info;
    Guard guard; guard.p = self; guard.f = 1;
    return self;
}
}   // namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_TESObjectREFR_bool_ctor

// @f4 0x14142a0d0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_void_float_ctor {
extern const void* const BSScript_NativeLatentFunction1_TESObjectREFR_void_float_vftable; // ??_7?$NativeLatentFunction1@VTESObjectREFR@@XM@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction1@VTESObjectREFR@@XM@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction1
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_TESObjectREFR_bool_float_ctor(BSScript::TESObjectREFRLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction1::TESObjectREFRLatentNativeFunction1(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction1_TESObjectREFR_bool_float_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction1_TESObjectREFR_void_float_vftable;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_void_float_ctor

// @f4 0x14142a120  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_void_TESObjectREFR_ctor {
extern const void* const BSScript_NativeLatentFunction1_TESObjectREFR_void_TESObjectREFR_vftable; // ??_7?$NativeLatentFunction1@VTESObjectREFR@@XPEAV1@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction1@VTESObjectREFR@@XPEAV1@@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction1
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_TESObjectREFR_bool_TESObjectREFR_ctor(BSScript::TESObjectREFRLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction1::TESObjectREFRLatentNativeFunction1(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction1_TESObjectREFR_bool_TESObjectREFR_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction1_TESObjectREFR_void_TESObjectREFR_vftable;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_void_TESObjectREFR_ctor

// @f4 0x14142a170  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_void_bool_ctor {
extern const void* const BSScript_NativeLatentFunction1_TESObjectREFR_void_bool_vftable; // ??_7?$NativeLatentFunction1@VTESObjectREFR@@X_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction1@VTESObjectREFR@@X_N@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction1
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_TESObjectREFR_bool_bool_ctor(BSScript::TESObjectREFRLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction1::TESObjectREFRLatentNativeFunction1(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction1_TESObjectREFR_bool_bool_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction1_TESObjectREFR_void_bool_vftable;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_void_bool_ctor

// @f4 0x14142a1c0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_bool_BSFixedString_ctor {
extern const void* const BSScript_NativeLatentFunction1_TESObjectREFR_bool_BSFixedString_vftable; // BSScript::NativeLatentFunction1<TESObjectREFR, bool, const BSFixedString&> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<TESObjectREFR, bool, const BSFixedString&>: a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction1
{
public: // members
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_ctor(BSScript::TESObjectREFRLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<TESObjectREFR, bool, const BSFixedString&> vtable); bool is script type 5
TESObjectREFRLatentNativeFunction1::TESObjectREFRLatentNativeFunction1(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction1_TESObjectREFR_bool_BSFixedString_vftable;
    apVM = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_TESObjectREFR_bool_BSFixedString_ctor

// @f4 0x14142a210  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction2_ctor_TESForm {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void BSScript_NativeFunction2_TESObjectREFR_bool_TESForm_unsigned_int_ctor(void* self, const char* a, const char* b, void* fn, void* smartPointer);
extern "C" void* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* typeInfo, void* pointer, int flag);
extern "C" char BSScript_NativeLatentFunction2_vftable_TESForm[];

struct Obj
{
    void* m_vtable;
    char m_pad20[0x20];
    void* m_typeInfo;
    char m_pad12[0x12];
    unsigned char m_flag;
};


struct Guard { Obj* p; unsigned char f; ~Guard() { p->m_flag = f; } };
struct Ref
{
    void** m_vtable;
    unsigned int m_refs;
};

// src: PC_PDB_2019 0x14142a030
// BSScript::NativeLatentFunction2<TESObjectREFR,TESObjectREFR * __ptr64,TESForm * __ptr64,unsigned int>::NativeLatentFunction2<TESObjectREFR,TESObjectREFR * __ptr in the 2019 PC symbols; placeholder name kept (template: BSScript::NativeLatentFunction2<TESObjectREFR,TESObjectREFR * __ptr64,TESForm * __ptr64,unsigned int>::NativeL)
Obj* BSScript_NativeLatentFunction2_ctor(Obj* self, const char* asName, const char* asObjName, void* apStub, void* smartPointer)
{
    void** handle = (void**)smartPointer;
    BSScript_NativeFunction2_TESObjectREFR_bool_TESForm_unsigned_int_ctor(self, asName, asObjName, apStub, smartPointer);
    self->m_vtable = BSScript_NativeLatentFunction2_vftable_TESForm;

    unsigned __int64 zero = 0;
    void* holder = *handle;
    void** vtable = *(void***)holder;
    void* found = (void*)zero;
    bool ok = ((bool (*)(void*, unsigned int, void**))vtable[9])(holder, 0x40, &found) != 0;

    void** infoPtr;
    if (ok)
    {
        char typeInfo[0x10];
        infoPtr = (void**)BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(typeInfo, &found, 0);
    }
    else
    {
        void* dummy = (void*)zero;
        *(int*)&dummy = 1;
        infoPtr = &dummy;
    }

    void* info = *infoPtr;
    Ref* ref = (Ref*)found;
    if (ref)
    {
        if (_InterlockedDecrement((long*)&ref->m_refs) == 0)
        {
            ((void (*)(Ref*, int))ref->m_vtable[0])(ref, 1);
        }
    }
    self->m_typeInfo = info;
    Guard guard; guard.p = self; guard.f = 1;
    return self;
}
}   // namespace ns_BSScript_NativeLatentFunction2_ctor_TESForm

// @f4 0x14142a2b0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction2_TESObjectREFR_void_unsigned_int_bool_ctor {
extern const void* const BSScript_NativeLatentFunction2_vftable_uint_bool; // ??_7?$NativeLatentFunction2@VTESObjectREFR@@XI_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction2@VTESObjectREFR@@XI_N@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction2
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_ctor(BSScript::TESObjectREFRLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction2::TESObjectREFRLatentNativeFunction2(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction2_vftable_uint_bool;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction2_TESObjectREFR_void_unsigned_int_bool_ctor

// @f4 0x14142a300  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction2_ctor_TESObjectREFR_BSFixedString {
extern const void* const BSScript_NativeLatentFunction2_vftable_bool_BSFixedString; // BSScript::NativeLatentFunction2<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&>: a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction2
{
public: // members
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor_bool_BSFixedString(BSScript::TESObjectREFRLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&> vtable); bool is script type 5
TESObjectREFRLatentNativeFunction2::TESObjectREFRLatentNativeFunction2(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction2_ctor_bool_BSFixedString(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction2_vftable_bool_BSFixedString;
    apVM = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction2_ctor_TESObjectREFR_BSFixedString

// @f4 0x14142a350  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction3_ctor_float {
extern const void* const BSScript_NativeLatentFunction3_vftable_float; // ??_7?$NativeLatentFunction3@VRefrOrInventoryObj@GameScript@@XMMM@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, ...> (vtable ??_7?$NativeLatentFunction3@VRefrOrInventoryObj@GameScript@@XMMM@BSScript@@6B@): a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction3
{
public:
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction3(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction3_ctor_GameScript_RefrOrInventoryObj_float(BSScript::RefrOrInventoryObjLatentNativeFunction3* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction3::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, ...> vtable); void is script type 0
RefrOrInventoryObjLatentNativeFunction3::RefrOrInventoryObjLatentNativeFunction3(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction3_ctor_GameScript_RefrOrInventoryObj_float(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction3_vftable_float;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction3_ctor_float

// @f4 0x14142a3a0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction3_ctor_RefrOrInventoryObj_BSFixedString {
extern const void* const BSScript_NativeLatentFunction3_vftable_RefrOrInventoryObj_BSFixedString; // ??_7?$NativeLatentFunction3@VRefrOrInventoryObj@GameScript@@XPEAVTESObjectREFR@@AEBVBSFixedString@@AEBV4@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, ...> (vtable ??_7?$NativeLatentFunction3@VRefrOrInventoryObj@GameScript@@XPEAVTESObjectREFR@@AEBVBSFixedString@@AEBV4@@BSScript@@6B@): a latent native member function of GameScript::RefrOrInventoryObj.
class RefrOrInventoryObjLatentNativeFunction3
{
public:
    typedef void* Callback;

    RefrOrInventoryObjLatentNativeFunction3(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction3_ctor_GameScript_RefrOrInventoryObj_BSFixedString(BSScript::RefrOrInventoryObjLatentNativeFunction3* function, const char* name, const char* className,
                   BSScript::RefrOrInventoryObjLatentNativeFunction3::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, ...> vtable); void is script type 0
RefrOrInventoryObjLatentNativeFunction3::RefrOrInventoryObjLatentNativeFunction3(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction3_ctor_GameScript_RefrOrInventoryObj_BSFixedString(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction3_vftable_RefrOrInventoryObj_BSFixedString;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction3_ctor_RefrOrInventoryObj_BSFixedString

// @f4 0x14142a490  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction3_ctor_BGSComponent {
extern const void* const BSScript_NativeLatentFunction3_vftable_BGSComponent; // ??_7?$NativeLatentFunction3@VTESObjectREFR@@XPEAVBGSComponent@@I_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction3@VTESObjectREFR@@XPEAVBGSComponent@@I_N@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction3
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction3(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction3_ctor_BGSComponent(BSScript::TESObjectREFRLatentNativeFunction3* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction3::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction3::TESObjectREFRLatentNativeFunction3(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction3_ctor_BGSComponent(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction3_vftable_BGSComponent;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction3_ctor_BGSComponent

// @f4 0x14142a4e0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction3_ctor_FormOrInventoryObj {
extern const void* const BSScript_NativeLatentFunction3_vftable_FormOrInventoryObj; // ??_7?$NativeLatentFunction3@VTESObjectREFR@@XVFormOrInventoryObj@GameScript@@I_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction3@VTESObjectREFR@@XVFormOrInventoryObj@GameScript@@I_N@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction3
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction3(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction3_ctor_FormOrInventoryObj(BSScript::TESObjectREFRLatentNativeFunction3* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction3::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction3::TESObjectREFRLatentNativeFunction3(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction3_ctor_FormOrInventoryObj(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction3_vftable_FormOrInventoryObj;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction3_ctor_FormOrInventoryObj

// @f4 0x14142a530  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction4_ctor_float {
extern const void* const BSScript_NativeLatentFunction4_vftable_float; // ??_7?$NativeLatentFunction4@VTESObjectREFR@@XMMMM@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction4<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction4@VTESObjectREFR@@XMMMM@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction4
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction4(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

// The NativeFunction4<TESObjectREFR, bool, float, float, float, float> base constructor (named in the map); bound by
// address because the call passes the latent return type as a fifth argument.
void BSScript_NativeFunction4_TESObjectREFR_bool_float_float_float_float_ctor(BSScript::TESObjectREFRLatentNativeFunction4* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction4::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction4<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction4::TESObjectREFRLatentNativeFunction4(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction4_TESObjectREFR_bool_float_float_float_float_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction4_vftable_float;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction4_ctor_float

// @f4 0x14142a580  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction4_ctor_TESForm {
extern const void* const BSScript_NativeLatentFunction4_vftable_TESForm; // ??_7?$NativeLatentFunction4@VTESObjectREFR@@XPEAVTESForm@@I_NPEAV1@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction4<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction4@VTESObjectREFR@@XPEAVTESForm@@I_NPEAV1@@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction4
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction4(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction4_ctor_TESObjectREFR_TESForm(BSScript::TESObjectREFRLatentNativeFunction4* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction4::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction4<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction4::TESObjectREFRLatentNativeFunction4(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction4_ctor_TESObjectREFR_TESForm(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction4_vftable_TESForm;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction4_ctor_TESForm

// @f4 0x14142a5d0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction4_ctor_GameScript {
extern const void* const BSScript_NativeLatentFunction4_vftable_GameScript; // ??_7?$NativeLatentFunction4@VTESObjectREFR@@XVFormOrInventoryObj@GameScript@@H_NPEAV1@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction4<TESObjectREFR, void, ...> (vtable ??_7?$NativeLatentFunction4@VTESObjectREFR@@XVFormOrInventoryObj@GameScript@@H_NPEAV1@@BSScript@@6B@): a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction4
{
public:
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction4(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction4_ctor_GameScript(BSScript::TESObjectREFRLatentNativeFunction4* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction4::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction4<TESObjectREFR, void, ...> vtable); void is script type 0
TESObjectREFRLatentNativeFunction4::TESObjectREFRLatentNativeFunction4(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction4_ctor_GameScript(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction4_vftable_GameScript;
    apVM = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction4_ctor_GameScript

// @f4 0x14142a620  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction5_ctor_GameScript {
namespace GameScript { class RefrOrInventoryObj; }

namespace BSScript
{
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct StaticFunctionTag;

    // Stand-in for the latent-function base class; its constructor is BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_bool.
    class NativeLatentFunctionBase_BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_bool
    {
    public:
        NativeLatentFunctionBase_BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_bool(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunctionBase_BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_bool();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        char pad30[0x10];
        bool flag;                   // 0x40
        char pad41;
        bool latent;                 // 0x42
    };

    // src: RTTI (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@AEBVBSFixedString@@I@BSScript@@6B@)
    template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
    class NativeLatentFunction5 : public NativeLatentFunctionBase_BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_bool
    {
    public:
        NativeLatentFunction5(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunction5();
    };
}

template <>
BSScript::NativeLatentFunction5<GameScript::RefrOrInventoryObj, void, GameScript::RefrOrInventoryObj, float, float, float, bool>::NativeLatentFunction5(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra)
    : NativeLatentFunctionBase_BSScript_NativeFunction5_ctor_GameScript_RefrOrInventoryObj_bool(name, className, parameterCount, extra)
{
    extra = TypeInfo(0);
    returnType = extra;
    bool* l = &latent;
    *l = true;
}
}   // namespace ns_BSScript_NativeLatentFunction5_ctor_GameScript

// @f4 0x14142a670  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction5_ctor_BSFixedString {
extern const void* const BSScript_NativeLatentFunction5_vftable_BSFixedString; // BSScript::NativeLatentFunction5<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&, TESObjectREFR*, const BSFixedString&, const BSFixedString&> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction5<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&, TESObjectREFR*, const BSFixedString&, const BSFixedString&>: a latent native member function of TESObjectREFR.
class TESObjectREFRLatentNativeFunction5
{
public: // members
    typedef void* Callback;

    TESObjectREFRLatentNativeFunction5(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction5_ctor_bool_BSFixedString(BSScript::TESObjectREFRLatentNativeFunction5* function, const char* name, const char* className,
                   BSScript::TESObjectREFRLatentNativeFunction5::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction5<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&, TESObjectREFR*, const BSFixedString&, const BSFixedString&> vtable); bool is script type 5
TESObjectREFRLatentNativeFunction5::TESObjectREFRLatentNativeFunction5(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction5_ctor_bool_BSFixedString(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction5_vftable_BSFixedString;
    apVM = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction5_ctor_BSFixedString

// @f4 0x14142a880  VC/xrefwrap:409
namespace ns_std_Callable_obj_lambda_d82ec403_0_ctor_Callable_obj_BGSTESObjectREFRBindings {
void BSFixedString_ctor_2(void*);
void* std_Callable_obj_lambda_d82ec403_0_ctor_Callable_obj_BGSTESObjectREFRBindings(void* apArg1, void* _Right)
{
    BSFixedString_ctor_2(apArg1);
    void* value = *(void**)((uintptr_t)_Right + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_std_Callable_obj_lambda_d82ec403_0_ctor_Callable_obj_BGSTESObjectREFRBindings

// @f4 0x14142a8b0  VC/xrefwrap:404
namespace ns_std_Callable_obj_lambda_d82ec403_0_ctor_Callable_obj_BGSTESObjectREFRBindings_2 {
void BSFixedString_ctor_2(void*);
void* std_Callable_obj_lambda_d82ec403_0_ctor_Callable_obj_BGSTESObjectREFRBindings_2(void* apArg1, void* _Right)
{
    BSFixedString_ctor_2(apArg1);
    void* value = *(void**)((uintptr_t)_Right + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_std_Callable_obj_lambda_d82ec403_0_ctor_Callable_obj_BGSTESObjectREFRBindings_2

// @f4 0x14142a8f0  VC/functional:661
void std_Func_class_Resetm_ExtraDataList(void* apThis);

void* std_function_void_cdecl_ExtraDataList_ctor_BGSTESObjectREFRBindings(void* apThis)
{
	std_Func_class_Resetm_ExtraDataList(apThis);
	return apThis;
}

// @f4 0x14142ace0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2173
namespace ns_GameScript_EnableFunctor_ctor {
extern uint8_t GameScript_EnableFunctor_vftable[];
extern uint64_t appTimer_uiLastTime;
void TESObjectREFR_GetHandle(uint64_t, uint64_t);
void GameScript_SetFadeStatus(uint64_t, uint64_t);

uint64_t *
GameScript_EnableFunctor_ctor(uint64_t *self,int64_t arRef,char abWaitToFade,char abLatent,int64_t apVM,
             uint32_t auiStackID)

{
  *(uint32_t *)(self + 1) = 0;
  *(uint32_t *)((int64_t)self + 0xc) = auiStackID;
  *self = (uint64_t)GameScript_EnableFunctor_vftable;
  self[2] = apVM;
  if (apVM != 0) {
        _InterlockedIncrement((long *)((int *)(apVM + 8)));
  }
  TESObjectREFR_GetHandle((uint64_t)(arRef),(uint64_t)(self + 4));
  *(uint8_t *)((int64_t)self + 0x24) = 4;
  if (abWaitToFade != '\0') {
    *(uint8_t *)((int64_t)self + 0x24) = 5;
  }
  if (abLatent != '\0') {
    *(uint8_t *)((int64_t)self + 0x24) = *(uint8_t *)((int64_t)self + 0x24) | 2;
  }
  self[3] = appTimer_uiLastTime;
  GameScript_SetFadeStatus((uint64_t)(*(uint32_t *)(arRef + 0x14)),(uint64_t)(1));
  return self;
}
}   // namespace ns_GameScript_EnableFunctor_ctor

// @f4 0x14142b490  game/script/bindings/BGSTESObjectREFRBindings.cpp:3316
namespace ns_GameScript_WaitFor3DFunctor_ctor {

struct WaitFor3DFunctor {
    void* vtable;
    long refCount;
    int uiStackID;
    uint64_t unk10;
    RefCounted* pVM;
    uint8_t bDone;
};

extern char GameScript_WaitFor3DFunctor_vftable;

void TESObjectREFR_GetHandle(void* arg2, void* field, void* arg3);

WaitFor3DFunctor* GameScript_WaitFor3DFunctor_ctor(WaitFor3DFunctor* self, void* arRef, RefCounted* apVM, unsigned int auiStackID)
{
    long* refSlot = &self->refCount;
    *refSlot = 0;
    self->uiStackID = auiStackID;
    self->vtable = &GameScript_WaitFor3DFunctor_vftable;
    TESObjectREFR_GetHandle(arRef, &self->unk10, apVM);
    self->pVM = apVM;
    if (apVM)
        _InterlockedIncrement(&apVM->refCount);
    self->bDone = 0;
    return self;
}
}   // namespace ns_GameScript_WaitFor3DFunctor_ctor

// @f4 0x14142b520  game/script/bindings/BGSTESObjectREFRBindings.cpp:3425
namespace ns_GameScript_WaitForResourceRecalcFunctor_ctor {
// The vtable symbol in the executable names this functor.  src: RTTI
extern "C" {
char GameScript_WaitForResourceRecalcFunctor_vftable[];
void TESObjectREFR_GetHandle(void* source, void* destination);
}

struct RecalcResource {
    int field00;
    int field04;
    long refCount;
};

struct FlagHolder {
    uint32_t flag;
    FlagHolder() : flag(0) {}
};

// src: RTTI
struct WaitForResourceRecalcFunctor {
    void* vtable;
    FlagHolder holder;
    int uiStackID;
    uint32_t RefToCheck_iBits;
    RecalcResource* resource;
    bool Done;

    WaitForResourceRecalcFunctor(void* source, RecalcResource* resource, int value);
};

WaitForResourceRecalcFunctor::WaitForResourceRecalcFunctor(void* arRef, RecalcResource* apVM, int aStackID)
{
    this->uiStackID = aStackID;
    this->vtable = GameScript_WaitForResourceRecalcFunctor_vftable;
    TESObjectREFR_GetHandle(arRef, &this->RefToCheck_iBits);
    this->resource = apVM;
    if (apVM)
        _InterlockedIncrement(&apVM->refCount);
    this->Done = false;
}
}   // namespace ns_GameScript_WaitForResourceRecalcFunctor_ctor

// @f4 0x14142b5f0
namespace ns_BSScrapArray_BGSLocationRefType_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BGSLocationRefType_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BGSLocationRefType_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BGSLocationRefType_dtor

// @f4 0x14142b620
namespace ns_BSScrapArray_BGSComponent_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BGSComponent_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BGSComponent_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BGSComponent_dtor

// @f4 0x14142b650  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSLocationRefType_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSLocationRefType_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_dtor

// @f4 0x14142b680  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSComponent_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSComponent_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_dtor

// @f4 0x14142b6b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_dtor {
struct GameScript_Anonymous_namespace_FadeStatus;  // GameScript::`anonymous_namespace'::FadeStatus
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<GameScript::`anonymous_namespace'::FadeStatus, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_FadeStatusArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GameScript_Anonymous_namespace_FadeStatusArray::BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_dtor

// @f4 0x14142b7f0  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_void_cdecl_ExtraDataList_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_void_cdecl_ExtraDataList_dtor();
};

void ObjectStub::BSTThreadScrapFunction_void_cdecl_ExtraDataList_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_void_cdecl_ExtraDataList_dtor

// @f4 0x14142b8c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_dtor

// @f4 0x14142b8e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_dtor

// @f4 0x14142b900  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_AddItemFunctor_19_dtor {
// GameScript::ConcreteDelayFunctorFactory<AddItemFunctor, 19>
struct AddItemFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_AddItemFunctor[];  // ConcreteDelayFunctorFactory<AddItemFunctor, 19> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(AddItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<AddItemFunctor,19> (destructor: unregisters the type, then the base destructor)
void AddItemFunctorFactory_Destruct(AddItemFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_AddItemFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x13);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_AddItemFunctor_19_dtor

// @f4 0x14142b930  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ApplyHavokImpulseFunctor {
// GameScript::ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16>
struct ApplyHavokImpulseFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ApplyHavokImpulseFunctor[];  // ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ApplyHavokImpulseFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor,16> (destructor: unregisters the type, then the base destructor)
void ApplyHavokImpulseFunctorFactory_Destruct(ApplyHavokImpulseFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ApplyHavokImpulseFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x10);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ApplyHavokImpulseFunctor

// @f4 0x14142b960  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ClearDestructionFunctor {
// GameScript::ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27>
struct ClearDestructionFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ClearDestructionFunctor[];  // ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ClearDestructionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ClearDestructionFunctor,27> (destructor: unregisters the type, then the base destructor)
void ClearDestructionFunctorFactory_Destruct(ClearDestructionFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ClearDestructionFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1b);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ClearDestructionFunctor

// @f4 0x14142b990  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_DamageObjectFunctor {
// GameScript::ConcreteDelayFunctorFactory<DamageObjectFunctor, 2>
struct DamageObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DamageObjectFunctor[];  // ConcreteDelayFunctorFactory<DamageObjectFunctor, 2> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DamageObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DamageObjectFunctor,2> (destructor: unregisters the type, then the base destructor)
void DamageObjectFunctorFactory_Destruct(DamageObjectFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DamageObjectFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x2);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_DamageObjectFunctor

// @f4 0x14142b9c0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DeleteFunctor_5_dtor {
// GameScript::ConcreteDelayFunctorFactory<DeleteFunctor, 5>
struct DeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DeleteFunctor[];  // ConcreteDelayFunctorFactory<DeleteFunctor, 5> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DeleteFunctor,5> (destructor: unregisters the type, then the base destructor)
void DeleteFunctorFactory_Destruct(DeleteFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DeleteFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x5);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DeleteFunctor_5_dtor

// @f4 0x14142b9f0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DisableFunctor_4_dtor {
// GameScript::ConcreteDelayFunctorFactory<DisableFunctor, 4>
struct DisableFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DisableFunctor[];  // ConcreteDelayFunctorFactory<DisableFunctor, 4> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DisableFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DisableFunctor,4> (destructor: unregisters the type, then the base destructor)
void DisableFunctorFactory_Destruct(DisableFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DisableFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x4);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DisableFunctor_4_dtor

// @f4 0x14142ba20  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_DropObjectFunctor {
// GameScript::ConcreteDelayFunctorFactory<DropObjectFunctor, 12>
struct DropObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DropObjectFunctor[];  // ConcreteDelayFunctorFactory<DropObjectFunctor, 12> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DropObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropObjectFunctor,12> (destructor: unregisters the type, then the base destructor)
void DropObjectFunctorFactory_Destruct(DropObjectFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DropObjectFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xc);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_DropObjectFunctor

// @f4 0x14142ba50  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DropRefFunctor_30_dtor {
// GameScript::ConcreteDelayFunctorFactory<DropRefFunctor, 30>
struct DropRefFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DropRefFunctor[];  // ConcreteDelayFunctorFactory<DropRefFunctor, 30> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DropRefFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropRefFunctor,30> (destructor: unregisters the type, then the base destructor)
void DropRefFunctorFactory_Destruct(DropRefFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DropRefFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1e);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DropRefFunctor_30_dtor

// @f4 0x14142ba80  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_EnableFunctor_3_dtor {
// GameScript::ConcreteDelayFunctorFactory<EnableFunctor, 3>
struct EnableFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_EnableFunctor[];  // ConcreteDelayFunctorFactory<EnableFunctor, 3> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(EnableFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<EnableFunctor,3> (destructor: unregisters the type, then the base destructor)
void EnableFunctorFactory_Destruct(EnableFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_EnableFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x3);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_EnableFunctor_3_dtor

// @f4 0x14142bab0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ForceAddRemoveRagdollFunctor {
// GameScript::ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15>
struct ForceAddRemoveRagdollFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ForceAddRemoveRagdollFunctor[];  // ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ForceAddRemoveRagdollFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor,15> (destructor: unregisters the type, then the base destructor)
void ForceAddRemoveRagdollFunctorFactory_Destruct(ForceAddRemoveRagdollFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ForceAddRemoveRagdollFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xf);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_ForceAddRemoveRagdollFunctor

// @f4 0x14142bae0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_MoveToFunctor_0_dtor {
// GameScript::ConcreteDelayFunctorFactory<MoveToFunctor, 0>
struct MoveToFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToFunctor[];  // ConcreteDelayFunctorFactory<MoveToFunctor, 0> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToFunctor,0> (destructor: unregisters the type, then the base destructor)
void MoveToFunctorFactory_Destruct(MoveToFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x0);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_MoveToFunctor_0_dtor

// @f4 0x14142bb10  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_MoveToNearestNavmeshLocFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26>
struct MoveToNearestNavmeshLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToNearestNavmeshLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToNearestNavmeshLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor,26> (destructor: unregisters the type, then the base destructor)
void MoveToNearestNavmeshLocFunctorFactory_Destruct(MoveToNearestNavmeshLocFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToNearestNavmeshLocFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1a);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_MoveToNearestNavmeshLocFunctor

// @f4 0x14142bb40  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_MoveToOwnEditorLocFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1>
struct MoveToOwnEditorLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToOwnEditorLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToOwnEditorLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor,1> (destructor: unregisters the type, then the base destructor)
void MoveToOwnEditorLocFunctorFactory_Destruct(MoveToOwnEditorLocFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToOwnEditorLocFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_MoveToOwnEditorLocFunctor

// @f4 0x14142bb70  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_NonLatentDeleteFunctor {
// GameScript::ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9>
struct NonLatentDeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_NonLatentDeleteFunctor[];  // ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(NonLatentDeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<NonLatentDeleteFunctor,9> (destructor: unregisters the type, then the base destructor)
void NonLatentDeleteFunctorFactory_Destruct(NonLatentDeleteFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_NonLatentDeleteFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x9);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_NonLatentDeleteFunctor

// @f4 0x14142bba0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_RemoveComponentFunctor {
// GameScript::ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29>
struct RemoveComponentFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_RemoveComponentFunctor[];  // ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(RemoveComponentFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveComponentFunctor,29> (destructor: unregisters the type, then the base destructor)
void RemoveComponentFunctorFactory_Destruct(RemoveComponentFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_RemoveComponentFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1d);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_RemoveComponentFunctor

// @f4 0x14142bbd0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_RemoveItemFunctor {
// GameScript::ConcreteDelayFunctorFactory<RemoveItemFunctor, 23>
struct RemoveItemFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_RemoveItemFunctor[];  // ConcreteDelayFunctorFactory<RemoveItemFunctor, 23> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(RemoveItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveItemFunctor,23> (destructor: unregisters the type, then the base destructor)
void RemoveItemFunctorFactory_Destruct(RemoveItemFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_RemoveItemFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x17);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_RemoveItemFunctor

// @f4 0x14142bc00  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_ResetFunctor_17_dtor {
// GameScript::ConcreteDelayFunctorFactory<ResetFunctor, 17>
struct ResetFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ResetFunctor[];  // ConcreteDelayFunctorFactory<ResetFunctor, 17> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ResetFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResetFunctor,17> (destructor: unregisters the type, then the base destructor)
void ResetFunctorFactory_Destruct(ResetFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ResetFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x11);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_ResetFunctor_17_dtor

// @f4 0x14142bc30  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_SetAngleFunctor_7_dtor {
// GameScript::ConcreteDelayFunctorFactory<SetAngleFunctor, 7>
struct SetAngleFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetAngleFunctor[];  // ConcreteDelayFunctorFactory<SetAngleFunctor, 7> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetAngleFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetAngleFunctor,7> (destructor: unregisters the type, then the base destructor)
void SetAngleFunctorFactory_Destruct(SetAngleFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetAngleFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x7);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_SetAngleFunctor_7_dtor

// @f4 0x14142bc60  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_SetMotionTypeFunctor {
// GameScript::ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8>
struct SetMotionTypeFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetMotionTypeFunctor[];  // ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetMotionTypeFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetMotionTypeFunctor,8> (destructor: unregisters the type, then the base destructor)
void SetMotionTypeFunctorFactory_Destruct(SetMotionTypeFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetMotionTypeFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x8);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_SetMotionTypeFunctor

// @f4 0x14142bc90  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_SetPositionFunctor {
// GameScript::ConcreteDelayFunctorFactory<SetPositionFunctor, 6>
struct SetPositionFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetPositionFunctor[];  // ConcreteDelayFunctorFactory<SetPositionFunctor, 6> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetPositionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetPositionFunctor,6> (destructor: unregisters the type, then the base destructor)
void SetPositionFunctorFactory_Destruct(SetPositionFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetPositionFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x6);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_SetPositionFunctor

// @f4 0x14142bcc0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_SetScaleFunctor {
// GameScript::ConcreteDelayFunctorFactory<SetScaleFunctor, 11>
struct SetScaleFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetScaleFunctor[];  // ConcreteDelayFunctorFactory<SetScaleFunctor, 11> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetScaleFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetScaleFunctor,11> (destructor: unregisters the type, then the base destructor)
void SetScaleFunctorFactory_Destruct(SetScaleFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetScaleFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xb);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_SetScaleFunctor

// @f4 0x14142bcf0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_WaitFor3DFunctor {
// GameScript::ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24>
struct WaitFor3DFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_WaitFor3DFunctor[];  // ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(WaitFor3DFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitFor3DFunctor,24> (destructor: unregisters the type, then the base destructor)
void WaitFor3DFunctorFactory_Destruct(WaitFor3DFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_WaitFor3DFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x18);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_WaitFor3DFunctor

// @f4 0x14142bd20  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_WaitForResourceRecalcFunctor {
// GameScript::ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28>
struct WaitForResourceRecalcFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_WaitForResourceRecalcFunctor[];  // ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(WaitForResourceRecalcFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor,28> (destructor: unregisters the type, then the base destructor)
void WaitForResourceRecalcFunctorFactory_Destruct(WaitForResourceRecalcFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_WaitForResourceRecalcFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1c);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_WaitForResourceRecalcFunctor

// @f4 0x14142c650  VC/functional:515
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_ExtraDataList(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}

// @f4 0x14142c6f0  VC/functional:239
namespace ns_std_Func_impl_dtor_ExtraDataList {
// Stand-in for a std::function-style implementation object: the vtable pointer at 0 and the stored
// callable with its allocator at 0x8.
struct FuncImplStandIn {
    void* vtable;
    char storage_0008;
};

extern char std_Func_impl_vftable_lambda_d82ec403;
extern char std_Func_base_vftable_ExtraDataList;
void BSFixedString_dtor(void* storage);

// Destroys the stored callable, then leaves the object with the base vtable.
void std_Func_impl_dtor_ExtraDataList(FuncImplStandIn* object) {
    object->vtable = &std_Func_impl_vftable_lambda_d82ec403;
    BSFixedString_dtor(&object->storage_0008);
    object->vtable = &std_Func_base_vftable_ExtraDataList;
}
}   // namespace ns_std_Func_impl_dtor_ExtraDataList

// @f4 0x14142c720  VC/functional:637
namespace ns_std_function_void_cdecl_ExtraDataList_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_ExtraDataList_dtor();
};

void ObjectStub::std_function_void_cdecl_ExtraDataList_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_ExtraDataList_dtor

// @f4 0x14142c770
namespace ns_GameScript_AddItemFunctor_dtor {
// An object holding a counted pointer at +0x20.  src: reasoned name
struct AddItemFunctor {
    char unknown000[0x20];
    RefObject* pVM;

    void GameScript_AddItemFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(AddItemFunctor* holder);

// Drops the held reference, then finishes the teardown.
void AddItemFunctor::GameScript_AddItemFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_AddItemFunctor_dtor

// @f4 0x14142c7a0
extern "C" {
    void BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks();
    void BSTScatterTableBase_KillTable_AnimationCallbacks(void* param_rcx, void* param_rdx, uint8_t param_r8b);
    extern uint64_t BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
}

void GameScript_AnimCallbackMgr_dtor(void* self)
{
    void* param_rdx = BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks;
    void* param_rcx_adj = (void*)((uint8_t*)self + 0x18);
    uint8_t param_r8b = 1;

    BSTScatterTableBase_KillTable_AnimationCallbacks(param_rcx_adj, param_rdx, param_r8b);
    BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = 0;
}

// @f4 0x14142c7d0
namespace ns_GameScript_ApplyHavokImpulseFunctor_dtor {
// An object holding a counted pointer at +0x28.  src: reasoned name
struct ApplyHavokImpulseFunctor {
    char unknown000[0x28];
    RefObject* pVM;

    void GameScript_ApplyHavokImpulseFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(ApplyHavokImpulseFunctor* holder);

// Drops the held reference, then finishes the teardown.
void ApplyHavokImpulseFunctor::GameScript_ApplyHavokImpulseFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_ApplyHavokImpulseFunctor_dtor

// @f4 0x14142c800
namespace ns_GameScript_ClearDestructionFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct ClearDestructionFunctor {
    char unknown000[0x18];
    RefObject* spVM;

    void GameScript_ClearDestructionFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(ClearDestructionFunctor* holder);

// Drops the held reference, then finishes the teardown.
void ClearDestructionFunctor::GameScript_ClearDestructionFunctor_dtor()
{
    if (RefObject* held = spVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_ClearDestructionFunctor_dtor

// @f4 0x14142c830
namespace ns_GameScript_DamageObjectFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct DamageObjectFunctor {
    char unknown000[0x18];
    RefObject* pVM;

    void GameScript_DamageObjectFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(DamageObjectFunctor* holder);

// Drops the held reference, then finishes the teardown.
void DamageObjectFunctor::GameScript_DamageObjectFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_DamageObjectFunctor_dtor

// @f4 0x14142c860
namespace ns_GameScript_DeleteFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct DeleteFunctor {
    char unknown000[0x18];
    RefObject* pVM;

    void GameScript_DeleteFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(DeleteFunctor* holder);

// Drops the held reference, then finishes the teardown.
void DeleteFunctor::GameScript_DeleteFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_DeleteFunctor_dtor

// @f4 0x14142c890
namespace ns_GameScript_DisableFunctor_dtor {
// An object holding a counted pointer at +0x20.  src: reasoned name
struct DisableFunctor {
    char unknown000[0x20];
    RefObject* pVM;

    void GameScript_DisableFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(DisableFunctor* holder);

// Drops the held reference, then finishes the teardown.
void DisableFunctor::GameScript_DisableFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_DisableFunctor_dtor

// @f4 0x14142c8c0
namespace ns_GameScript_DropObjectFunctor_dtor {
// An object holding a counted pointer at +0x20.  src: reasoned name
struct DropObjectFunctor {
    char unknown000[0x20];
    RefObject* pVM;

    void GameScript_DropObjectFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(DropObjectFunctor* holder);

// Drops the held reference, then finishes the teardown.
void DropObjectFunctor::GameScript_DropObjectFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_DropObjectFunctor_dtor

// @f4 0x14142c8f0
namespace ns_GameScript_DropRefFunctor_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct IVirtualMachine
{
    virtual void unknown000(int value);
    long uiRefCount;
};

struct DropRefFunctor
{
    uint8_t unknown000[0x10];
    IVirtualMachine* spVM;
};

void GameScript_DelayFunctor_dtor(DropRefFunctor* object);

void GameScript_DropRefFunctor_dtor(DropRefFunctor* object)
{
    IVirtualMachine* refCounted = object->spVM;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->uiRefCount) == 0)
        refCounted->unknown000(1);
    GameScript_DelayFunctor_dtor(object);
}
}   // namespace ns_GameScript_DropRefFunctor_dtor

// @f4 0x14142c920
namespace ns_GameScript_EnableFunctor_dtor {
// An object holding a counted pointer at +0x10.  src: reasoned name
struct EnableFunctor {
    char unknown000[0x10];
    RefObject* pVM;

    void GameScript_EnableFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(EnableFunctor* holder);

// Drops the held reference, then finishes the teardown.
void EnableFunctor::GameScript_EnableFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_EnableFunctor_dtor

// @f4 0x14142c950
namespace ns_GameScript_ForceAddRemoveRagdollFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct ForceAddRemoveRagdollFunctor {
    char unknown000[0x18];
    RefObject* pVM;

    void GameScript_ForceAddRemoveRagdollFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(ForceAddRemoveRagdollFunctor* holder);

// Drops the held reference, then finishes the teardown.
void ForceAddRemoveRagdollFunctor::GameScript_ForceAddRemoveRagdollFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_ForceAddRemoveRagdollFunctor_dtor

// @f4 0x14142c980
namespace ns_GameScript_MoveToBaseFunctor_dtor {
// An object holding a counted pointer at +0x10.  src: reasoned name
struct MoveToBaseFunctor {
    char unknown000[0x10];
    RefObject* spVM;

    void GameScript_MoveToBaseFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(MoveToBaseFunctor* holder);

// Drops the held reference, then finishes the teardown.
void MoveToBaseFunctor::GameScript_MoveToBaseFunctor_dtor()
{
    if (RefObject* held = spVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_MoveToBaseFunctor_dtor

// @f4 0x14142c9b0
namespace ns_GameScript_MoveToFunctor_dtor {
extern "C" void GameScript_DelayFunctor_dtor(void* self);

struct IVirtualMachine {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct MoveToFunctor {
    uint8_t unk00[0x10];
    IVirtualMachine* spVM;
    uint8_t unk18[0x8];
    IVirtualMachine* pVM;
};

extern "C" void GameScript_MoveToFunctor_dtor(MoveToFunctor* self)
{
    IVirtualMachine* p = self->pVM;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            p->Release(1);
        }
    }
    IVirtualMachine* q = self->spVM;
    if (q != nullptr) {
        if (_InterlockedDecrement(&q->refCount) == 0) {
            q->Release(1);
        }
    }
    GameScript_DelayFunctor_dtor(self);
}
}   // namespace ns_GameScript_MoveToFunctor_dtor

// @f4 0x14142ca10
namespace ns_GameScript_MoveToNearestNavmeshLocFunctor_dtor {
// An object holding a counted pointer at +0x10.  src: reasoned name
struct MoveToNearestNavmeshLocFunctor {
    char unknown000[0x10];
    RefObject* spVM;

    void GameScript_MoveToNearestNavmeshLocFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(MoveToNearestNavmeshLocFunctor* holder);

// Drops the held reference, then finishes the teardown.
void MoveToNearestNavmeshLocFunctor::GameScript_MoveToNearestNavmeshLocFunctor_dtor()
{
    if (RefObject* held = spVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_MoveToNearestNavmeshLocFunctor_dtor

// @f4 0x14142ca40
namespace ns_GameScript_MoveToOwnEditorLocFunctor_dtor {
// An object holding a counted pointer at +0x10.  src: reasoned name
struct MoveToOwnEditorLocFunctor {
    char unknown000[0x10];
    RefObject* spVM;

    void GameScript_MoveToOwnEditorLocFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(MoveToOwnEditorLocFunctor* holder);

// Drops the held reference, then finishes the teardown.
void MoveToOwnEditorLocFunctor::GameScript_MoveToOwnEditorLocFunctor_dtor()
{
    if (RefObject* held = spVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_MoveToOwnEditorLocFunctor_dtor

// @f4 0x14142ca70
namespace ns_GameScript_NonLatentDeleteFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct NonLatentDeleteFunctor {
    char unknown000[0x18];
    RefObject* pVM;

    void GameScript_NonLatentDeleteFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(NonLatentDeleteFunctor* holder);

// Drops the held reference, then finishes the teardown.
void NonLatentDeleteFunctor::GameScript_NonLatentDeleteFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_NonLatentDeleteFunctor_dtor

// @f4 0x14142caa0
namespace ns_GameScript_RemoveComponentFunctor_dtor {
// An object holding a counted pointer at +0x10.  src: reasoned name
struct RemoveComponentFunctor {
    char unknown000[0x10];
    RefObject* pVM;

    void GameScript_RemoveComponentFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(RemoveComponentFunctor* holder);

// Drops the held reference, then finishes the teardown.
void RemoveComponentFunctor::GameScript_RemoveComponentFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_RemoveComponentFunctor_dtor

// @f4 0x14142cad0
namespace ns_GameScript_RemoveItemFunctor_dtor {
// An object holding a counted pointer at +0x10.  src: reasoned name
struct RemoveItemFunctor {
    char unknown000[0x10];
    RefObject* pVM;

    void GameScript_RemoveItemFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(RemoveItemFunctor* holder);

// Drops the held reference, then finishes the teardown.
void RemoveItemFunctor::GameScript_RemoveItemFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_RemoveItemFunctor_dtor

// @f4 0x14142cb00
namespace ns_GameScript_ResetFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct ResetFunctor {
    char unknown000[0x18];
    RefObject* pVM;

    void GameScript_ResetFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(ResetFunctor* holder);

// Drops the held reference, then finishes the teardown.
void ResetFunctor::GameScript_ResetFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_ResetFunctor_dtor

// @f4 0x14142cb30
namespace ns_GameScript_SetAngleFunctor_dtor {
// An object holding a counted pointer at +0x10.  src: reasoned name
struct SetAngleFunctor {
    char unknown000[0x10];
    RefObject* spVM;

    void GameScript_SetAngleFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(SetAngleFunctor* holder);

// Drops the held reference, then finishes the teardown.
void SetAngleFunctor::GameScript_SetAngleFunctor_dtor()
{
    if (RefObject* held = spVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_SetAngleFunctor_dtor

// @f4 0x14142cb60
namespace ns_GameScript_SetMotionTypeFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct SetMotionTypeFunctor {
    char unknown000[0x18];
    RefObject* pVM;

    void GameScript_SetMotionTypeFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(SetMotionTypeFunctor* holder);

// Drops the held reference, then finishes the teardown.
void SetMotionTypeFunctor::GameScript_SetMotionTypeFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_SetMotionTypeFunctor_dtor

// @f4 0x14142cb90
namespace ns_GameScript_SetPositionFunctor_dtor {
// An object holding a counted pointer at +0x10.  src: reasoned name
struct SetPositionFunctor {
    char unknown000[0x10];
    RefObject* spVM;

    void GameScript_SetPositionFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(SetPositionFunctor* holder);

// Drops the held reference, then finishes the teardown.
void SetPositionFunctor::GameScript_SetPositionFunctor_dtor()
{
    if (RefObject* held = spVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_SetPositionFunctor_dtor

// @f4 0x14142cbc0
namespace ns_GameScript_SetScaleFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct SetScaleFunctor {
    char unknown000[0x18];
    RefObject* spVM;

    void GameScript_SetScaleFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(SetScaleFunctor* holder);

// Drops the held reference, then finishes the teardown.
void SetScaleFunctor::GameScript_SetScaleFunctor_dtor()
{
    if (RefObject* held = spVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_SetScaleFunctor_dtor

// @f4 0x14142cbf0
namespace ns_GameScript_WaitFor3DFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct WaitFor3DFunctor {
    char unknown000[0x18];
    RefObject* pVM;

    void GameScript_WaitFor3DFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(WaitFor3DFunctor* holder);

// Drops the held reference, then finishes the teardown.
void WaitFor3DFunctor::GameScript_WaitFor3DFunctor_dtor()
{
    if (RefObject* held = pVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_WaitFor3DFunctor_dtor

// @f4 0x14142cc20
namespace ns_GameScript_WaitForResourceRecalcFunctor_dtor {
// An object holding a counted pointer at +0x18.  src: reasoned name
struct WaitForResourceRecalcFunctor {
    char unknown000[0x18];
    RefObject* spVM;

    void GameScript_WaitForResourceRecalcFunctor_dtor();
};

void GameScript_DelayFunctor_dtor(WaitForResourceRecalcFunctor* holder);

// Drops the held reference, then finishes the teardown.
void WaitForResourceRecalcFunctor::GameScript_WaitForResourceRecalcFunctor_dtor()
{
    if (RefObject* held = spVM) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    GameScript_DelayFunctor_dtor(this);
}
}   // namespace ns_GameScript_WaitForResourceRecalcFunctor_dtor

// @f4 0x14142cc50
struct WriteStackWrapper {
    uint8_t unk00[0x10];
    uint8_t unk10[0x18];
    void* ScrapFunctor_Functor__Impl;
};

extern "C" void GameScript_WriteStackWrapper_dtor(WriteStackWrapper* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x10;
    void* p = self->ScrapFunctor_Functor__Impl;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vtbl[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(q);
        bool flag = (q != base);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vtbl[4])(q, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}

// @f4 0x14142cd30  game/script/bindings/BGSTESObjectREFRBindings.cpp:3513
namespace ns_GameScript_LinkParentFunctor_lambda_10580ac7_operator_call {

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    TESFileArray* sourceFiles;   // 08
    uint32_t formFlags;  // 10
};

class TESObjectREFR : public TESForm
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);
};

struct RefFilterFunctor
{
    virtual ~RefFilterFunctor();

    void* target;         // 08
    void* owner;          // 10
    BGSKeyword* keyword;  // 18
};

uint32_t BGSTESObjectREFRBindings_lambda_10580ac7_operator_call(void* target, TESObjectREFR* ref);

uint32_t GameScript_LinkParentFunctor_lambda_10580ac7_operator_call(RefFilterFunctor* self, void* apKeyword, TESObjectREFR* apLinkParent)
{
    if (apKeyword == self->owner && apLinkParent && !apLinkParent->IsDisabled() && !apLinkParent->IsDeleted()) {
        if (!self->keyword || !apLinkParent->GetLinkedRef(self->keyword)) {
            return BGSTESObjectREFRBindings_lambda_10580ac7_operator_call(self->target, apLinkParent);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_LinkParentFunctor_lambda_10580ac7_operator_call

// @f4 0x14142cda0  game/script/bindings/BGSTESObjectREFRBindings.cpp:3513
namespace ns_GameScript_LinkParentFunctor_lambda_3bab0297_operator_call {

class TESFileArray;
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    void** vtable;
    TESFileArray* SourceFiles_pArray;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct LinkCounter {
    int32_t* count;
};

struct LinkParentFunctor {
    void* field00;
    LinkCounter* counter;
    void* parent;
    BGSKeyword* keyword;
};

// GameScript_LinkParentFunctor_lambda_3bab0297_operator_call: counts a reference linked to the expected parent that has no linked reference of its own.
int32_t GameScript_LinkParentFunctor_lambda_3bab0297_operator_call(LinkParentFunctor* self, void* apKeyword, TESObjectREFR* apLinkParent)
{
    if (apKeyword == self->parent && apLinkParent) {
        uint32_t flags = apLinkParent->formFlags;
        uint8_t deleted = (uint8_t)(flags >> 11) & 1;
        uint8_t disabled = (uint8_t)(flags >> 5) & 1;
        if (!deleted && !disabled) {
            if (!self->keyword || !apLinkParent->GetLinkedRef(self->keyword)) {
                LinkCounter* counter = self->counter;
                TESObjectREFR* actor = apLinkParent->formType == 0x41 ? apLinkParent : 0;
                if (actor) {
                    uint8_t blocked = ((uint8_t (*)(TESObjectREFR*, int))actor->vtable[0x600 / 8])(actor, 0);
                    if (!blocked)
                        ++*counter->count;
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_LinkParentFunctor_lambda_3bab0297_operator_call

// @f4 0x14142ce20  game/script/bindings/BGSTESObjectREFRBindings.cpp:3513
namespace ns_GameScript_LinkParentFunctor_lambda_c273be97_operator_call {
// src: PC_PDB_2019 0x14142ce20
// Lambda functor used by the GameScript link-parent binding.


class TESObjectREFR {
public:
    char pad_0000[0x10];
    unsigned int uFormFlags;
    char pad_0014[0x14];
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

struct LinkParentRefCounted {
    int refCount;
};

struct LinkParentHolder {
    LinkParentRefCounted* pObj;
};

struct LinkParentFunctor {
    virtual void Reserved0();
    virtual int operator()(BGSKeyword* apKeyword, TESObjectREFR* apLinkParent) const;
    LinkParentHolder* pHolder;
    BGSKeyword* pKeyword;
    BGSKeyword* pLinkedKeyword;
};

int LinkParentFunctor::operator()(BGSKeyword* apKeyword, TESObjectREFR* apLinkParent) const
{
    if (apKeyword == pKeyword && apLinkParent) {
        bool skip = ((apLinkParent->uFormFlags >> 11) & 1) != 0;
        bool skip2 = ((apLinkParent->uFormFlags >> 5) & 1) != 0;
        if (!skip && !skip2) {
            if (!pLinkedKeyword || !apLinkParent->GetLinkedRef(pLinkedKeyword)) {
                pHolder->pObj->refCount++;
            }
        }
    }
    return 1;
}
}   // namespace ns_GameScript_LinkParentFunctor_lambda_c273be97_operator_call

// @f4 0x14142ce80  game/script/bindings/BGSTESObjectREFRBindings.cpp:3513
namespace ns_GameScript_LinkParentFunctor_lambda_e776a429_operator_call {
// GameScript_LinkParentFunctor_lambda_e776a429_operator_call: visitor body. For references reported against the wanted cell that are neither
// flagged deleted (bit 5) nor disabled (bit 11), and that lack the excluded keyword when one is
// set, adds the reference to the result list. Returns 1 to keep visiting otherwise.

class BGSKeyword;

void* TESObjectREFR_GetLinkedRef(TESObjectREFR* a_ref, BGSKeyword* a_keyword);

struct RefList;

int BGSTESObjectREFRBindings_lambda_e776a429_operator_call(RefList* a_list, TESObjectREFR* a_ref);

struct CollectRefsVisitor
{
    int GameScript_LinkParentFunctor_lambda_e776a429_operator_call(void* a_cell, TESObjectREFR* a_ref);

    void* unk00;
    RefList* results;
    void* cell;
    BGSKeyword* excludedKeyword;
};

int CollectRefsVisitor::GameScript_LinkParentFunctor_lambda_e776a429_operator_call(void* apKeyword, TESObjectREFR* apLinkParent)
{
    if (apKeyword == cell && apLinkParent && !(static_cast<unsigned char>(apLinkParent->iFormFlags >> 11) & 1) &&
        !(static_cast<unsigned char>(apLinkParent->iFormFlags >> 5) & 1)) {
        if (!excludedKeyword || !TESObjectREFR_GetLinkedRef(apLinkParent, excludedKeyword)) {
            return BGSTESObjectREFRBindings_lambda_e776a429_operator_call(results, apLinkParent);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_LinkParentFunctor_lambda_e776a429_operator_call

// @f4 0x14142cef0  VC/functional:515
namespace ns_std_Func_class_operator_call_ExtraDataList {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call();
};

void std_Func_class_operator_call_ExtraDataList(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_ExtraDataList

// @f4 0x14142cf10  game/script/bindings/BGSTESObjectREFRBindings.cpp:5659
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool TESObjectREFR_IsAnOwner(void* self, void* a, uint32_t b, bool c);
extern "C" void BSTArray_Add_TESObjectREFR(void* self, void** value);

struct Cls {
    void* unk00;
    void* unk08;
};

struct Inc {
    uint8_t unk00[0x28];
    volatile long count;
};

extern "C" int GameScript_GetWorkshopOwnedObjectsLinkedRefChildVisitor_operator_call(Cls* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arg, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        if (TESObjectREFR_IsAnOwner(rbx, self->unk08, 0, true)) {
            Inc* inc = reinterpret_cast<Inc*>(rbx);
            _InterlockedIncrement(&inc->count);
            rbx = result;
            void** rcx = reinterpret_cast<void**>(self->unk00);
            void* temp = rbx;
            BSTArray_Add_TESObjectREFR(rcx, &temp);
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}

// @f4 0x14142d530
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7e875a23 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7e875a23 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7e875a23* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7e875a23* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7e875a23* CachedErrorMessageImpl_7e875a23::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7e875a23

// @f4 0x14142d5a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9b68ddba {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9b68ddba {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9b68ddba* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_9b68ddba* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9b68ddba* CachedErrorMessageImpl_9b68ddba::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9b68ddba

// @f4 0x14142d610
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_AddItemFunctor {
// GameScript::ConcreteDelayFunctorFactory<AddItemFunctor, 19>
struct AddItemFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_AddItemFunctor[];  // ConcreteDelayFunctorFactory<AddItemFunctor, 19> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(AddItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<AddItemFunctor,19>, virtual slot 0 (scalar deleting destructor)
AddItemFunctorFactory* AddItemFunctorFactory_ScalarDeletingDestructor(AddItemFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_AddItemFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x13);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_AddItemFunctor

// @f4 0x14142d680
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ApplyHavokImpulseFunctor {
// GameScript::ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16>
struct ApplyHavokImpulseFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ApplyHavokImpulseFunctor[];  // ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ApplyHavokImpulseFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor,16>, virtual slot 0 (scalar deleting destructor)
ApplyHavokImpulseFunctorFactory* ApplyHavokImpulseFunctorFactory_ScalarDeletingDestructor(ApplyHavokImpulseFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ApplyHavokImpulseFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x10);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ApplyHavokImpulseFunctor

// @f4 0x14142d6f0
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ClearDestructionFunctor {
// GameScript::ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27>
struct ClearDestructionFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ClearDestructionFunctor[];  // ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ClearDestructionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ClearDestructionFunctor,27>, virtual slot 0 (scalar deleting destructor)
ClearDestructionFunctorFactory* ClearDestructionFunctorFactory_ScalarDeletingDestructor(ClearDestructionFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ClearDestructionFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1b);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ClearDestructionFunctor

// @f4 0x14142d760
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DamageObjectFunctor {
// GameScript::ConcreteDelayFunctorFactory<DamageObjectFunctor, 2>
struct DamageObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DamageObjectFunctor[];  // ConcreteDelayFunctorFactory<DamageObjectFunctor, 2> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DamageObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DamageObjectFunctor,2>, virtual slot 0 (scalar deleting destructor)
DamageObjectFunctorFactory* DamageObjectFunctorFactory_ScalarDeletingDestructor(DamageObjectFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DamageObjectFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x2);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DamageObjectFunctor

// @f4 0x14142d7d0
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DeleteFunctor {
// GameScript::ConcreteDelayFunctorFactory<DeleteFunctor, 5>
struct DeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DeleteFunctor[];  // ConcreteDelayFunctorFactory<DeleteFunctor, 5> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DeleteFunctor,5>, virtual slot 0 (scalar deleting destructor)
DeleteFunctorFactory* DeleteFunctorFactory_ScalarDeletingDestructor(DeleteFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DeleteFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x5);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DeleteFunctor

// @f4 0x14142d840
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DisableFunctor {
// GameScript::ConcreteDelayFunctorFactory<DisableFunctor, 4>
struct DisableFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DisableFunctor[];  // ConcreteDelayFunctorFactory<DisableFunctor, 4> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DisableFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DisableFunctor,4>, virtual slot 0 (scalar deleting destructor)
DisableFunctorFactory* DisableFunctorFactory_ScalarDeletingDestructor(DisableFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DisableFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x4);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DisableFunctor

// @f4 0x14142d8b0
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DropObjectFunctor {
// GameScript::ConcreteDelayFunctorFactory<DropObjectFunctor, 12>
struct DropObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DropObjectFunctor[];  // ConcreteDelayFunctorFactory<DropObjectFunctor, 12> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DropObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropObjectFunctor,12>, virtual slot 0 (scalar deleting destructor)
DropObjectFunctorFactory* DropObjectFunctorFactory_ScalarDeletingDestructor(DropObjectFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DropObjectFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xc);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DropObjectFunctor

// @f4 0x14142d920
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DropRefFunctor {
// GameScript::ConcreteDelayFunctorFactory<DropRefFunctor, 30>
struct DropRefFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_DropRefFunctor[];  // ConcreteDelayFunctorFactory<DropRefFunctor, 30> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(DropRefFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropRefFunctor,30>, virtual slot 0 (scalar deleting destructor)
DropRefFunctorFactory* DropRefFunctorFactory_ScalarDeletingDestructor(DropRefFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_DropRefFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1e);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_DropRefFunctor

// @f4 0x14142d990
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_EnableFunctor {
// GameScript::ConcreteDelayFunctorFactory<EnableFunctor, 3>
struct EnableFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_EnableFunctor[];  // ConcreteDelayFunctorFactory<EnableFunctor, 3> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(EnableFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<EnableFunctor,3>, virtual slot 0 (scalar deleting destructor)
EnableFunctorFactory* EnableFunctorFactory_ScalarDeletingDestructor(EnableFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_EnableFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x3);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_EnableFunctor

// @f4 0x14142da00
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ForceAddRemoveRagdollFunctor {
// GameScript::ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15>
struct ForceAddRemoveRagdollFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_ForceAddRemoveRagdollFunctor[];  // ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(ForceAddRemoveRagdollFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor,15>, virtual slot 0 (scalar deleting destructor)
ForceAddRemoveRagdollFunctorFactory* ForceAddRemoveRagdollFunctorFactory_ScalarDeletingDestructor(ForceAddRemoveRagdollFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_ForceAddRemoveRagdollFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0xf);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ForceAddRemoveRagdollFunctor

// @f4 0x14142da70
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_MoveToFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToFunctor, 0>
struct MoveToFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToFunctor[];  // ConcreteDelayFunctorFactory<MoveToFunctor, 0> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToFunctor,0>, virtual slot 0 (scalar deleting destructor)
MoveToFunctorFactory* MoveToFunctorFactory_ScalarDeletingDestructor(MoveToFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x0);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_MoveToFunctor

// @f4 0x14142dae0
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_MoveToNearestNavmeshLocFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26>
struct MoveToNearestNavmeshLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToNearestNavmeshLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToNearestNavmeshLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor,26>, virtual slot 0 (scalar deleting destructor)
MoveToNearestNavmeshLocFunctorFactory* MoveToNearestNavmeshLocFunctorFactory_ScalarDeletingDestructor(MoveToNearestNavmeshLocFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToNearestNavmeshLocFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1a);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_MoveToNearestNavmeshLocFunctor

// @f4 0x14142db50
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_MoveToOwnEditorLocFunctor {
// GameScript::ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1>
struct MoveToOwnEditorLocFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_MoveToOwnEditorLocFunctor[];  // ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(MoveToOwnEditorLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor,1>, virtual slot 0 (scalar deleting destructor)
MoveToOwnEditorLocFunctorFactory* MoveToOwnEditorLocFunctorFactory_ScalarDeletingDestructor(MoveToOwnEditorLocFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_MoveToOwnEditorLocFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_MoveToOwnEditorLocFunctor

// @f4 0x14142dbc0
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_NonLatentDeleteFunctor {
// GameScript::ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9>
struct NonLatentDeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_NonLatentDeleteFunctor[];  // ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(NonLatentDeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<NonLatentDeleteFunctor,9>, virtual slot 0 (scalar deleting destructor)
NonLatentDeleteFunctorFactory* NonLatentDeleteFunctorFactory_ScalarDeletingDestructor(NonLatentDeleteFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_NonLatentDeleteFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x9);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_NonLatentDeleteFunctor

// @f4 0x14142dc30
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_RemoveComponentFunctor {
// GameScript::ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29>
struct RemoveComponentFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_RemoveComponentFunctor[];  // ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(RemoveComponentFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveComponentFunctor,29>, virtual slot 0 (scalar deleting destructor)
RemoveComponentFunctorFactory* RemoveComponentFunctorFactory_ScalarDeletingDestructor(RemoveComponentFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_RemoveComponentFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1d);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_RemoveComponentFunctor

// @f4 0x14142dca0
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_RemoveItemFunctor {
// GameScript::ConcreteDelayFunctorFactory<RemoveItemFunctor, 23>
struct RemoveItemFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_RemoveItemFunctor[];  // ConcreteDelayFunctorFactory<RemoveItemFunctor, 23> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(RemoveItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveItemFunctor,23>, virtual slot 0 (scalar deleting destructor)
RemoveItemFunctorFactory* RemoveItemFunctorFactory_ScalarDeletingDestructor(RemoveItemFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_RemoveItemFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x17);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_RemoveItemFunctor

// @f4 0x14142dd10
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ResetFunctor {
struct MemoryManager;

struct DelayFunctorFactory
{
    const void* vtable;

    DelayFunctorFactory* GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ResetFunctor(uint32_t flags);
};

extern const char GameScript_ConcreteDelayFunctorFactory_vftable_ResetFunctor;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void GameScript_DelayFunctorFactory_UnregisterFactory(int32_t functorType);
void GameScript_DelayFunctorFactory_dtor(DelayFunctorFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

DelayFunctorFactory* DelayFunctorFactory::GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ResetFunctor(uint32_t flags)
{
    const int32_t resetFunctor = 0x11;
    vtable = &GameScript_ConcreteDelayFunctorFactory_vftable_ResetFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(resetFunctor);
    GameScript_DelayFunctorFactory_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_ResetFunctor

// @f4 0x14142dd80
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetAngleFunctor {
// GameScript::ConcreteDelayFunctorFactory<SetAngleFunctor, 7>
struct SetAngleFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetAngleFunctor[];  // ConcreteDelayFunctorFactory<SetAngleFunctor, 7> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetAngleFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetAngleFunctor,7>, virtual slot 0 (scalar deleting destructor)
SetAngleFunctorFactory* SetAngleFunctorFactory_ScalarDeletingDestructor(SetAngleFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetAngleFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x7);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetAngleFunctor

// @f4 0x14142ddf0
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetMotionTypeFunctor {
// GameScript::ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8>
struct SetMotionTypeFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetMotionTypeFunctor[];  // ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetMotionTypeFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetMotionTypeFunctor,8>, virtual slot 0 (scalar deleting destructor)
SetMotionTypeFunctorFactory* SetMotionTypeFunctorFactory_ScalarDeletingDestructor(SetMotionTypeFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetMotionTypeFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x8);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetMotionTypeFunctor

// @f4 0x14142de60
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetPositionFunctor {
// GameScript::ConcreteDelayFunctorFactory<SetPositionFunctor, 6>
struct SetPositionFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_SetPositionFunctor[];  // ConcreteDelayFunctorFactory<SetPositionFunctor, 6> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(SetPositionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetPositionFunctor,6>, virtual slot 0 (scalar deleting destructor)
SetPositionFunctorFactory* SetPositionFunctorFactory_ScalarDeletingDestructor(SetPositionFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetPositionFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x6);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetPositionFunctor

// @f4 0x14142ded0
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetScaleFunctor {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* GameScript_ConcreteDelayFunctorFactory_vftable_SetScaleFunctor[];

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

// ConcreteDelayFunctorFactory<SetScaleFunctor, 11> (src: RTTI)
struct SetScaleFunctorFactory
{
    const void* const* vtable;

    void* GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetScaleFunctor(uint32_t flags);
};

void GameScript_DelayFunctorFactory_UnregisterFactory(int functorType);
void GameScript_DelayFunctorFactory_dtor(SetScaleFunctorFactory* factory);

void* SetScaleFunctorFactory::GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetScaleFunctor(uint32_t flags)
{
    vtable = GameScript_ConcreteDelayFunctorFactory_vftable_SetScaleFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(11);
    GameScript_DelayFunctorFactory_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_SetScaleFunctor

// @f4 0x14142df40
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_WaitFor3DFunctor {
// GameScript::ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24>
struct WaitFor3DFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_WaitFor3DFunctor[];  // ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(WaitFor3DFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitFor3DFunctor,24>, virtual slot 0 (scalar deleting destructor)
WaitFor3DFunctorFactory* WaitFor3DFunctorFactory_ScalarDeletingDestructor(WaitFor3DFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_WaitFor3DFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x18);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_WaitFor3DFunctor

// @f4 0x14142dfb0
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_WaitForResourceRecalcFunctor {
// GameScript::ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28>
struct WaitForResourceRecalcFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_WaitForResourceRecalcFunctor[];  // ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(WaitForResourceRecalcFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor,28>, virtual slot 0 (scalar deleting destructor)
WaitForResourceRecalcFunctorFactory* WaitForResourceRecalcFunctorFactory_ScalarDeletingDestructor(WaitForResourceRecalcFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_WaitForResourceRecalcFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x1c);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_WaitForResourceRecalcFunctor

// @f4 0x14142e020
namespace ns_GameScript_LinkParentFunctor_lambda_10580ac7_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t TESObjectREFRDef_ILinkedReferenceFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_LinkParentFunctor_lambda_10580ac7_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = TESObjectREFRDef_ILinkedReferenceFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_LinkParentFunctor_lambda_10580ac7_scalar_deleting_dtor

// @f4 0x14142e070
namespace ns_GameScript_LinkParentFunctor_lambda_3bab0297_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t TESObjectREFRDef_ILinkedReferenceFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_LinkParentFunctor_lambda_3bab0297_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = TESObjectREFRDef_ILinkedReferenceFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_LinkParentFunctor_lambda_3bab0297_scalar_deleting_dtor

// @f4 0x14142e0c0
namespace ns_GameScript_LinkParentFunctor_lambda_c273be97_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t TESObjectREFRDef_ILinkedReferenceFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_LinkParentFunctor_lambda_c273be97_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = TESObjectREFRDef_ILinkedReferenceFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_LinkParentFunctor_lambda_c273be97_scalar_deleting_dtor

// @f4 0x14142e110
namespace ns_GameScript_LinkParentFunctor_lambda_e776a429_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t TESObjectREFRDef_ILinkedReferenceFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_LinkParentFunctor_lambda_e776a429_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = TESObjectREFRDef_ILinkedReferenceFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_LinkParentFunctor_lambda_e776a429_scalar_deleting_dtor

// @f4 0x14142e160
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_Actor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_Actor

// @f4 0x14142e1c0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESFaction {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_TESFaction(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESFaction

// @f4 0x14142e220
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESForm

// @f4 0x14142e280
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESNPC {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_TESNPC(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESNPC

// @f4 0x14142e2e0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_TESObjectREFR(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_TESObjectREFR

// @f4 0x14142e340
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_RefrOrInventoryObj {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_RefrOrInventoryObj(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_RefrOrInventoryObj

// @f4 0x14142e3a0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_GameScript_bool

// @f4 0x14142e400
namespace ns_BSScript_NativeFunction0_TESObjectREFR_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectREFR_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_int_scalar_deleting_dtor

// @f4 0x14142e460
namespace ns_BSScript_NativeFunction0_TESObjectREFR_unsigned_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectREFR_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_unsigned_int_scalar_deleting_dtor

// @f4 0x14142e4c0
namespace ns_BSScript_NativeFunction0_TESObjectREFR_float_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectREFR_float_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_float_scalar_deleting_dtor

// @f4 0x14142e520
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSEncounterZone {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_BGSEncounterZone(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSEncounterZone

// @f4 0x14142e580
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSLocation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectREFR_BGSLocation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSLocation_scalar_deleting_dtor

// @f4 0x14142e5e0
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSScene_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectREFR_BGSScene_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSScene_scalar_deleting_dtor

// @f4 0x14142e640
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSVoiceType_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


void BSScript_NF_util_NativeFunctionBase_dtor(OwnedObject* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSScript_NativeFunction0_TESObjectREFR_BGSVoiceType_scalar_deleting_dtor(OwnedObject* object, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSVoiceType_scalar_deleting_dtor

// @f4 0x14142e6a0
namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESKey_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectREFR_TESKey_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESKey_scalar_deleting_dtor

// @f4 0x14142e700
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESObjectCELL {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_TESObjectCELL(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESObjectCELL

// @f4 0x14142e760
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESWorldSpace {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_TESWorldSpace(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_TESWorldSpace

// @f4 0x14142e7c0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSLocationRefType {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_BGSLocationRefType(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSLocationRefType

// @f4 0x14142e820
namespace ns_BSScript_NativeFunction0_TESObjectREFR_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectREFR_void_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_void_scalar_deleting_dtor

// @f4 0x14142e880
namespace ns_BSScript_NativeFunction0_TESObjectREFR_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESObjectREFR_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_bool_scalar_deleting_dtor

// @f4 0x14142e8e0
namespace ns_BSScript_NativeFunction10_scalar_deleting_dtor_BGSTESObjectREFRBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction10_scalar_deleting_dtor_BGSTESObjectREFRBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction10_scalar_deleting_dtor_BGSTESObjectREFRBindings

// @f4 0x14142e940
namespace ns_BSScript_NativeFunction10_scalar_deleting_dtor_BGSTESObjectREFRBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction10_scalar_deleting_dtor_BGSTESObjectREFRBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction10_scalar_deleting_dtor_BGSTESObjectREFRBindings_2

// @f4 0x14142e9a0
namespace ns_BSScript_NativeFunction11_scalar_deleting_dtor_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction11_scalar_deleting_dtor_TESObjectREFR(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction11_scalar_deleting_dtor_TESObjectREFR

// @f4 0x14142ea00
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSMod {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSMod(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSMod

// @f4 0x14142ea60
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_BGSKeyword

// @f4 0x14142eac0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings

// @f4 0x14142eb20
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool_BGSKeyword

// @f4 0x14142eb80
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_BGSListForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_BGSListForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_BGSListForm

// @f4 0x14142ebe0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings_2

// @f4 0x14142ec40
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_int_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_int_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_int_BSFixedString

// @f4 0x14142eca0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings

// @f4 0x14142ed00
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_TESForm

// @f4 0x14142ed60
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_float_BSFixedString {
struct MemoryManager;
struct NativeReferenceStringFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);
void BSScript_NF_util_NativeFunctionBase_dtor(NativeReferenceStringFunction* function);

struct NativeReferenceStringFunction
{
    NativeReferenceStringFunction* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_float_BSFixedString(uint32_t deleteFlags);
};

NativeReferenceStringFunction* NativeReferenceStringFunction::BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_float_BSFixedString(uint32_t deleteFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_float_BSFixedString

// @f4 0x14142edc0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_float

// @f4 0x14142ee20
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_ActorValueInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_ActorValueInfo(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_ActorValueInfo

// @f4 0x14142ee80
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSKeyword

// @f4 0x14142eee0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_ArrayWrapper_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_ArrayWrapper_Actor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_ArrayWrapper_Actor

// @f4 0x14142ef40
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_ArrayWrapper_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_ArrayWrapper_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_ArrayWrapper_BGSKeyword

// @f4 0x14142efa0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings_2

// @f4 0x14142f000
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_float_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectREFR_void_float_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_float_scalar_deleting_dtor

// @f4 0x14142f060
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings_3(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings_3

// @f4 0x14142f0c0
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_Actor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectREFR_void_Actor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_Actor_scalar_deleting_dtor

// @f4 0x14142f120
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSLocation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSLocation(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_BGSLocation

// @f4 0x14142f180
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSMessage {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSMessage(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSMessage

// @f4 0x14142f1e0
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_TESForm_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectREFR_void_TESForm_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_TESForm_scalar_deleting_dtor

// @f4 0x14142f240
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectREFR_void_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_bool_scalar_deleting_dtor

// @f4 0x14142f2a0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString

// @f4 0x14142f300
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_float_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectREFR_bool_float_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_float_scalar_deleting_dtor

// @f4 0x14142f360
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESObjectREFR_bool

// @f4 0x14142f3c0
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_Actor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectREFR_bool_Actor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_Actor_scalar_deleting_dtor

// @f4 0x14142f420
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_bool_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_bool_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_bool_BGSKeyword

// @f4 0x14142f480
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_bool_BGSLocationRefType {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_bool_BGSLocationRefType(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_bool_BGSLocationRefType

// @f4 0x14142f4e0
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESObjectREFR_bool_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_bool_scalar_deleting_dtor

// @f4 0x14142f540
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_TESForm

// @f4 0x14142f5a0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_Actor_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_Actor_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_Actor_float

// @f4 0x14142f600
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_Actor_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_Actor_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_Actor_bool

// @f4 0x14142f660
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESFaction {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESFaction(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESFaction

// @f4 0x14142f6c0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESNPC {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESNPC(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESNPC

// @f4 0x14142f720
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_BGSMod_Attachment_Mod {
struct MemoryManager;
struct AttachmentNativeFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(AttachmentNativeFunction* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AttachmentNativeFunction
{
    AttachmentNativeFunction* BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_BGSMod_Attachment_Mod(uint32_t deleteFlags);
};

AttachmentNativeFunction* AttachmentNativeFunction::BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_BGSMod_Attachment_Mod(uint32_t deleteFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_GameScript_BGSMod_Attachment_Mod

// @f4 0x14142f780
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_int_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_int_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_int_BGSKeyword

// @f4 0x14142f7e0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings

// @f4 0x14142f840
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_2

// @f4 0x14142f8a0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_float {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool alignedBlock);

struct Object {
    void BSScript_NF_util_NativeFunctionBase_dtor();
    Object* BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_float(uint32_t flags);
};

// Scalar deleting destructor: runs the destructor, then frees the block when bit 0 is set.
Object* Object::BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_float(uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_float

// @f4 0x14142f900
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_Actor_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_Actor_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_Actor_BGSKeyword

// @f4 0x14142f960
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings

// @f4 0x14142f9c0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings_2

// @f4 0x14142fa20
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_TESForm

// @f4 0x14142fa80
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_ActorValueInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_ActorValueInfo(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ArrayWrapper_ActorValueInfo

// @f4 0x14142fae0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BSFixedString

// @f4 0x14142fb40
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BSFixedString_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BSFixedString_int(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BSFixedString_int

// @f4 0x14142fba0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BSFixedString_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BSFixedString_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BSFixedString_float

// @f4 0x14142fc00
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BSFixedString_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BSFixedString_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BSFixedString_bool

// @f4 0x14142fc60
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_float

// @f4 0x14142fcc0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_3(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_3

// @f4 0x14142fd20
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings

// @f4 0x14142fd80
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_Actor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_Actor

// @f4 0x14142fde0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSKeyword_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSKeyword_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSKeyword_bool

// @f4 0x14142fe40
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocationRefType {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocationRefType(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocationRefType

// @f4 0x14142fea0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_TESForm_BGSMod {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_TESForm_BGSMod(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_TESForm_BGSMod

// @f4 0x14142ff00
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ActorValueInfo_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_ActorValueInfo_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_ActorValueInfo_float

// @f4 0x14142ff60
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_TESForm

// @f4 0x14142ffc0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_2

// @f4 0x141430020
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_bool_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_bool_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_bool_BSFixedString

// @f4 0x141430080
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_3(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_3

// @f4 0x1414300e0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_4(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_4

// @f4 0x141430140
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_bool_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_bool_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_bool_TESForm

// @f4 0x1414301a0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_TESForm {
struct NativeFunction;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

NativeFunction* BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_TESForm(NativeFunction* object, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_TESObjectREFR_bool_TESForm

// @f4 0x141430200
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESNPC {
struct MemoryManager;
struct NativeScriptFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(NativeScriptFunction* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

NativeScriptFunction* BSScript_NativeFunction3_scalar_deleting_dtor_TESNPC(NativeScriptFunction* function, uint32_t destructionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(function);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, function, false);
    }
    return function;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESNPC

// @f4 0x141430260
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_float

// @f4 0x1414302c0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_BSFixedString

// @f4 0x141430320
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_float

// @f4 0x141430380
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings {
struct MemoryManager;
struct NativeScriptFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(NativeScriptFunction* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct NativeScriptFunction
{
    NativeScriptFunction* BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings(uint32_t destructionFlags);
};

NativeScriptFunction* NativeScriptFunction::BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings(uint32_t destructionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings

// @f4 0x1414303e0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BSFixedString_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_BSFixedString_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BSFixedString_float

// @f4 0x141430440
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2

// @f4 0x1414304a0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSComponent {
struct NativeFunction;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

NativeFunction* BSScript_NativeFunction3_scalar_deleting_dtor_BGSComponent(NativeFunction* function, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(function);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, function, false);
    }
    return function;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSComponent

// @f4 0x141430500
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_BGSKeyword

// @f4 0x141430560
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_FormOrInventoryObj {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_FormOrInventoryObj(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_FormOrInventoryObj

// @f4 0x1414305c0
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_TESObjectREFR_float_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_dtor_TESObjectREFR_float_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_TESObjectREFR_float_bool

// @f4 0x141430620
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_BGSKeyword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_dtor_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_BGSKeyword

// @f4 0x141430680
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_TESTopic {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_dtor_TESTopic(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_TESTopic

// @f4 0x1414306e0
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_TESObjectREFR_bool_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_dtor_TESObjectREFR_bool_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_TESObjectREFR_bool_float

// @f4 0x141430740
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_TESObjectREFR_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_dtor_TESObjectREFR_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_TESObjectREFR_TESForm

// @f4 0x1414307a0
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_GameScript {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_dtor_GameScript(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_GameScript

// @f4 0x141430800
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_TESForm

// @f4 0x141430860
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_GameScript_RefrOrInventoryObj_bool

// @f4 0x1414308c0
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BGSSoundOutput {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_dtor_BGSSoundOutput(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BGSSoundOutput

// @f4 0x141430920
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BSFixedString_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_dtor_BSFixedString_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BSFixedString_float

// @f4 0x141430980
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_bool_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_dtor_bool_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_bool_BSFixedString

// @f4 0x1414309e0
namespace ns_BSScript_NativeFunction6_scalar_deleting_dtor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction6_scalar_deleting_dtor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction6_scalar_deleting_dtor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings

// @f4 0x141430a40
namespace ns_BSScript_NativeFunction6_scalar_deleting_dtor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction6_scalar_deleting_dtor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction6_scalar_deleting_dtor_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2

// @f4 0x141430aa0
namespace ns_BSScript_NativeFunction7_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction7_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction7_scalar_deleting_dtor

// @f4 0x141430b00
namespace ns_BSScript_NativeFunction8_scalar_deleting_dtor_BGSTESObjectREFRBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction8_scalar_deleting_dtor_BGSTESObjectREFRBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction8_scalar_deleting_dtor_BGSTESObjectREFRBindings

// @f4 0x141430b60
namespace ns_BSScript_NativeFunction8_scalar_deleting_dtor_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction8_scalar_deleting_dtor_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction8_scalar_deleting_dtor_bool

// @f4 0x141430bc0
namespace ns_BSScript_NativeFunction9_scalar_deleting_dtor_TESObjectREFR {
struct NativeFunction;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

extern void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NativeFunction* BSScript_NativeFunction9_scalar_deleting_dtor_TESObjectREFR(NativeFunction* function, uint32_t deletionFlags) {
    BSScript_NF_util_NativeFunctionBase_dtor(function);
    if (deletionFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, function, false);
    }
    return function;
}
}   // namespace ns_BSScript_NativeFunction9_scalar_deleting_dtor_TESObjectREFR

// @f4 0x141430c20
namespace ns_BSScript_NativeLatentFunction0_scalar_deleting_dtor_GameScript_RefrOrInventoryObj {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction0_scalar_deleting_dtor_GameScript_RefrOrInventoryObj(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction0_scalar_deleting_dtor_GameScript_RefrOrInventoryObj

// @f4 0x141430c80
namespace ns_BSScript_NativeLatentFunction0_scalar_deleting_dtor_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction0_scalar_deleting_dtor_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction0_scalar_deleting_dtor_bool

// @f4 0x141430ce0
namespace ns_BSScript_NativeLatentFunction0_TESObjectREFR_void_scalar_deleting_dtor {
struct MemoryManager;
struct NativeLatentFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(NativeLatentFunction* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NativeLatentFunction* BSScript_NativeLatentFunction0_TESObjectREFR_void_scalar_deleting_dtor(NativeLatentFunction* function, uint32_t deleteFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(function);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, function, false);
    }
    return function;
}
}   // namespace ns_BSScript_NativeLatentFunction0_TESObjectREFR_void_scalar_deleting_dtor

// @f4 0x141430d40
namespace ns_BSScript_NativeLatentFunction10_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction10_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction10_scalar_deleting_dtor

// @f4 0x141430da0
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_GameScript {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_dtor_GameScript(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_GameScript

// @f4 0x141430e00
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings

// @f4 0x141430e60
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_float

// @f4 0x141430ec0
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings {
struct MemoryManager;

// BSScript::NativeLatentFunction1<TESObjectREFR, ...> (RTTI name); its body is not needed here.
struct LatentNativeFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSScript_NF_util_NativeFunctionBase_dtor(LatentNativeFunction* function);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Deleting destructor: destroys the function object and frees it when asked to.
LatentNativeFunction* BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings(LatentNativeFunction* function, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(function);
    if (flags & 1)
        GameHeapFree(function);
    return function;
}
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_BGSTESObjectREFRBindings

// @f4 0x141430f20
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_TESObjectREFR_bool_BGSTESObjectREFRBindings_2

// @f4 0x141430f80
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_bool_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_dtor_bool_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_bool_BSFixedString

// @f4 0x141430fe0
namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESForm {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESForm(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESForm(uint32_t deletionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESForm

// @f4 0x141431040
namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESObjectREFR_bool {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct NativeFunction
{
    NativeFunction* BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESObjectREFR_bool(uint32_t flags);
};

void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);

NativeFunction* NativeFunction::BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESObjectREFR_bool(uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_TESObjectREFR_bool

// @f4 0x1414310a0
namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_bool_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_dtor_bool_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_bool_BSFixedString

// @f4 0x141431100
namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction3_scalar_deleting_dtor_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_float

// @f4 0x141431160
namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_RefrOrInventoryObj_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction3_scalar_deleting_dtor_RefrOrInventoryObj_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_RefrOrInventoryObj_BSFixedString

// @f4 0x1414311c0
namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_BGSLocation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction3_scalar_deleting_dtor_BGSLocation(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_BGSLocation

// @f4 0x141431220
namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_BGSComponent {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction3_scalar_deleting_dtor_BGSComponent(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_BGSComponent

// @f4 0x141431280
namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_FormOrInventoryObj {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction3_scalar_deleting_dtor_FormOrInventoryObj(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_FormOrInventoryObj

// @f4 0x1414312e0
namespace ns_BSScript_NativeLatentFunction4_scalar_deleting_dtor_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction4_scalar_deleting_dtor_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction4_scalar_deleting_dtor_float

// @f4 0x141431340
namespace ns_BSScript_NativeLatentFunction4_scalar_deleting_dtor_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction4_scalar_deleting_dtor_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction4_scalar_deleting_dtor_TESForm

// @f4 0x1414313a0
namespace ns_BSScript_NativeLatentFunction4_scalar_deleting_dtor_GameScript {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction4_scalar_deleting_dtor_GameScript(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction4_scalar_deleting_dtor_GameScript

// @f4 0x141431400
namespace ns_BSScript_NativeLatentFunction5_scalar_deleting_dtor_GameScript {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction5_scalar_deleting_dtor_GameScript(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction5_scalar_deleting_dtor_GameScript

// @f4 0x141431460
namespace ns_BSScript_NativeLatentFunction5_scalar_deleting_dtor_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction5_scalar_deleting_dtor_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction5_scalar_deleting_dtor_BSFixedString

// @f4 0x1414314c0
namespace ns_std_Func_base_scalar_deleting_dtor_ExtraDataList {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_ExtraDataList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_ExtraDataList(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_ExtraDataList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_ExtraDataList

// @f4 0x141431510
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_08aeb2b6 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_ExtraDataList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_08aeb2b6(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_ExtraDataList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_08aeb2b6

// @f4 0x141431560
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2836ae45 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_ExtraDataList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_2836ae45(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_ExtraDataList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2836ae45

// @f4 0x1414315b0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_454aa4e7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_ExtraDataList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_454aa4e7(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_ExtraDataList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_454aa4e7

// @f4 0x141431600
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_95c29fd7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_ExtraDataList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_95c29fd7(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_ExtraDataList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_95c29fd7

// @f4 0x141431650
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ad0c2d3e {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_ExtraDataList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_ad0c2d3e(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_ExtraDataList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ad0c2d3e

// @f4 0x1414316a0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c385c76f {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_ExtraDataList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_c385c76f(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_ExtraDataList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c385c76f

// @f4 0x1414316f0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_cb557151 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_ExtraDataList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_cb557151(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_ExtraDataList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_cb557151

// @f4 0x141431740
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d82ec403 {
extern "C" uint8_t std_Func_impl_vftable_lambda_d82ec403[];
extern "C" uint8_t std_Func_base_vftable_ExtraDataList[];
extern "C" void BSFixedString_dtor(void* string);
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

// One std::function implementation object.  src: reasoned name
struct FuncImpl
{
    void* m_pVtable;       // 0x00
    uint8_t m_string[0x8]; // 0x08
};

// src: reasoned name — the deleting destructor for the implementation object.
void* std_Func_impl_scalar_deleting_dtor_lambda_d82ec403(FuncImpl* self, uint32_t flags)
{
    uint8_t* string = self->m_string;
    self->m_pVtable = std_Func_impl_vftable_lambda_d82ec403;
    BSFixedString_dtor(string);
    self->m_pVtable = std_Func_base_vftable_ExtraDataList;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d82ec403

// @f4 0x1414317b0
namespace ns_GameScript_AddItemFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_AddItemFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_AddItemFunctor_scalar_deleting_dtor

// @f4 0x141431830
namespace ns_GameScript_AnimCallbackMgr_scalar_deleting_dtor {
extern "C" void BSTScatterTableBase_KillTable_AnimationCallbacks(void* self, void* func, uint8_t flag);
extern "C" void BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks(void);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;

extern "C" void* GameScript_AnimCallbackMgr_scalar_deleting_dtor(void* self, uint32_t flags)
{
    BSTScatterTableBase_KillTable_AnimationCallbacks((uint8_t*)self + 0x18, BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks, 1);
    BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_GameScript_AnimCallbackMgr_scalar_deleting_dtor

// @f4 0x1414318a0
namespace ns_GameScript_ApplyHavokImpulseFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_ApplyHavokImpulseFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[5]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_ApplyHavokImpulseFunctor_scalar_deleting_dtor

// @f4 0x141431920
namespace ns_GameScript_ClearDestructionFunctor_scalar_deleting_dtor {
struct IVirtualMachine
{
    void** vtable;
    long   uiRefCount;
};

struct ClearDestructionFunctor
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    IVirtualMachine* spVM;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);
void GameScript_DelayFunctor_dtor(ClearDestructionFunctor*);

ClearDestructionFunctor* GameScript_ClearDestructionFunctor_scalar_deleting_dtor(ClearDestructionFunctor* object, uint32_t flags)
{
    IVirtualMachine* ref = object->spVM;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0)
            ((void (*)(IVirtualMachine*, int))ref->vtable[0])(ref, 1);
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_GameScript_ClearDestructionFunctor_scalar_deleting_dtor

// @f4 0x1414319a0
namespace ns_GameScript_DamageObjectFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_DamageObjectFunctor_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_DamageObjectFunctor_scalar_deleting_dtor

// @f4 0x141431a20
namespace ns_GameScript_DeleteFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_DeleteFunctor_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_DeleteFunctor_scalar_deleting_dtor

// @f4 0x141431aa0
namespace ns_GameScript_DisableFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_DisableFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_DisableFunctor_scalar_deleting_dtor

// @f4 0x141431b20
namespace ns_GameScript_DropObjectFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_DropObjectFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_DropObjectFunctor_scalar_deleting_dtor

// @f4 0x141431ba0
namespace ns_GameScript_DropRefFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_DropRefFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_DropRefFunctor_scalar_deleting_dtor

// @f4 0x141431c20
namespace ns_GameScript_EnableFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_EnableFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_EnableFunctor_scalar_deleting_dtor

// @f4 0x141431ca0
namespace ns_GameScript_ForceAddRemoveRagdollFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_ForceAddRemoveRagdollFunctor_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_ForceAddRemoveRagdollFunctor_scalar_deleting_dtor

// @f4 0x141431d20
namespace ns_GameScript_MoveToBaseFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_MoveToBaseFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_MoveToBaseFunctor_scalar_deleting_dtor

// @f4 0x141431da0
namespace ns_GameScript_MoveToFunctor_scalar_deleting_dtor {
struct MoveToFunctor;
struct IVirtualMachine;
struct Object3;

struct MoveToFunctor
{
    uint8_t pad0[0x10];
    Object3* spVM; // +0x10
    uint8_t pad18[0x8];
    IVirtualMachine* pVM; // +0x20
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* GameScript_DelayFunctor_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_MoveToFunctor_scalar_deleting_dtor(MoveToFunctor* apArg1, int apArg2)
{
    if (apArg1->pVM != 0)
    {
        IVirtualMachine* value = apArg1->pVM;
        if (_InterlockedDecrement((long*)&apArg1->pVM->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->spVM != 0)
    {
        Object3* value3 = apArg1->spVM;
        if (_InterlockedDecrement((long*)&apArg1->spVM->uiRefCount) == 0)
        {
            value3->vf0(1);
        }
    }
    GameScript_DelayFunctor_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_MoveToFunctor_scalar_deleting_dtor

// @f4 0x141431e40
namespace ns_GameScript_MoveToNearestNavmeshLocFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_MoveToNearestNavmeshLocFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_MoveToNearestNavmeshLocFunctor_scalar_deleting_dtor

// @f4 0x141431ec0
namespace ns_GameScript_MoveToOwnEditorLocFunctor_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Base of reference-counted engine objects (NiRefObject).
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 0x08
};

// Script latent functor that moves a reference back to its editor location.
struct MoveToOwnEditorLocFunctor
{
    uint8_t base[0x10];
    NiRefObject* target;  // 0x10

    MoveToOwnEditorLocFunctor* GameScript_MoveToOwnEditorLocFunctor_scalar_deleting_dtor(uint32_t flags);
};

void GameScript_DelayFunctor_dtor(MoveToOwnEditorLocFunctor* functor);

// Deleting destructor: drops the target reference, destroys the base, and frees the object when asked to.
MoveToOwnEditorLocFunctor* MoveToOwnEditorLocFunctor::GameScript_MoveToOwnEditorLocFunctor_scalar_deleting_dtor(uint32_t flags)
{
    NiRefObject* object = target;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
    GameScript_DelayFunctor_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_GameScript_MoveToOwnEditorLocFunctor_scalar_deleting_dtor

// @f4 0x141431f40
namespace ns_GameScript_NonLatentDeleteFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_NonLatentDeleteFunctor_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_NonLatentDeleteFunctor_scalar_deleting_dtor

// @f4 0x141431fc0
namespace ns_GameScript_RemoveComponentFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_RemoveComponentFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_RemoveComponentFunctor_scalar_deleting_dtor

// @f4 0x141432040
namespace ns_GameScript_RemoveItemFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_RemoveItemFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_RemoveItemFunctor_scalar_deleting_dtor

// @f4 0x1414320c0
namespace ns_GameScript_ResetFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_ResetFunctor_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_ResetFunctor_scalar_deleting_dtor

// @f4 0x141432140
namespace ns_GameScript_SetAngleFunctor_scalar_deleting_dtor {
// GameScript_SetAngleFunctor_scalar_deleting_dtor: GameScript SetAngleFunctor, virtual function slot 0 (deleting destructor):
// drops the held reference, runs the base functor teardown and returns the object to the
// small-block pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct IVirtualMachine
{
    virtual void DeleteThis(unsigned int a_flags);

    long uiRefCount;
};

struct SetAngleFunctor
{
    SetAngleFunctor* GameScript_SetAngleFunctor_scalar_deleting_dtor(unsigned int a_flags);
    void GameScript_DelayFunctor_dtor();

    unsigned char pad00[0x10];
    IVirtualMachine* target;
};

SetAngleFunctor* SetAngleFunctor::GameScript_SetAngleFunctor_scalar_deleting_dtor(unsigned int a_flags)
{
    IVirtualMachine* ref = target;
    if (ref && _InterlockedDecrement(&ref->uiRefCount) == 0) {
        ref->DeleteThis(1);
    }
    GameScript_DelayFunctor_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_GameScript_SetAngleFunctor_scalar_deleting_dtor

// @f4 0x1414321c0
namespace ns_GameScript_SetMotionTypeFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_SetMotionTypeFunctor_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_SetMotionTypeFunctor_scalar_deleting_dtor

// @f4 0x141432240
namespace ns_GameScript_SetPositionFunctor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_DelayFunctor_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* GameScript_SetPositionFunctor_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    GameScript_DelayFunctor_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_GameScript_SetPositionFunctor_scalar_deleting_dtor

// @f4 0x1414322c0
namespace ns_GameScript_SetScaleFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_SetScaleFunctor_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_SetScaleFunctor_scalar_deleting_dtor

// @f4 0x141432340
namespace ns_GameScript_WaitFor3DFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

void GameScript_DelayFunctor_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_WaitFor3DFunctor_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_WaitFor3DFunctor_scalar_deleting_dtor

// @f4 0x1414323c0
namespace ns_GameScript_WaitForResourceRecalcFunctor_scalar_deleting_dtor {
// The state the engine's heap free consults.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// The pending-recalculation functor.  src: RTTI (class key)
struct WaitForResourceRecalcFunctor
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void GameScript_DelayFunctor_dtor(WaitForResourceRecalcFunctor* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// GameScript_WaitForResourceRecalcFunctor_scalar_deleting_dtor: deleting destructor of WaitForResourceRecalcFunctor.
void* GameScript_WaitForResourceRecalcFunctor_scalar_deleting_dtor(WaitForResourceRecalcFunctor* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    GameScript_DelayFunctor_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_GameScript_WaitForResourceRecalcFunctor_scalar_deleting_dtor

// @f4 0x1414325b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BGSLocationRefType_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_Add

// @f4 0x141432610  bscore/BSTArray.inl:602
namespace ns_BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

struct Functor {
    void* vftable;
    void* m_o08;
};

struct AnimEvent {
    uint32_t uiFormID;
    uint32_t m_o04;
    void* sEventName;
};

struct Array {
    AnimEvent* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[1];
};

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, Functor* a2, uint32_t a3, uint32_t a4);
extern void BSFixedString_ctor_2(void* a1, const void* a2);

uint32_t BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings(Array* self, const AnimEvent* amValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o08 = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o10, &functor, self->m_o08, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    AnimEvent* dst = self->m_o00 + idx;
    if (dst) {
        dst->uiFormID = amValue->uiFormID;
        BSFixedString_ctor_2(&dst->sEventName, &amValue->sEventName);
    }
    return idx;
}
}   // namespace ns_BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings

// @f4 0x141432690  bscore/BSTArray.inl:602
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings(KeywordPointerArray* array, Keyword* const& amValue)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(amValue);
    return index;
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings

// @f4 0x1414326f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings_2 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings_2(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings_2(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Add_BGSTESObjectREFRBindings_2

// @f4 0x141432750  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_AddUninitialized {
struct BGSLocationRefType;  // BGSLocationRefType
class ScrapHeap;

// BSTArray<BGSLocationRefType*, BSScrapArrayAllocator>
struct BGSLocationRefTypePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationRefTypePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSLocationRefType*));
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141432790  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_AddUninitialized {
struct BGSComponent;  // BGSComponent
class ScrapHeap;

// BSTArray<BGSComponent*, BSScrapArrayAllocator>
struct BGSComponentPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSComponentPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSComponent*));
}
}   // namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1414327d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_AddUninitialized {
struct GameScript_Anonymous_namespace_FadeStatus;  // GameScript::`anonymous_namespace'::FadeStatus

// BSTArray<GameScript::`anonymous_namespace'::FadeStatus, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_FadeStatusArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_FadeStatusArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(GameScript::`anonymous_namespace'::FadeStatus) */);
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141432810  game/script/bindings/BGSTESObjectREFRBindings.cpp:1570
namespace ns_GameScript_MoveToBaseFunctor_BaseDataLoaded {
struct IVirtualMachine;
struct RefVtbl;

// A reference-counted object.  src: reasoned name
struct IVirtualMachine
{
    RefVtbl* m_pVtable;      // 0x00
    volatile long m_uRefCount;  // 0x08
};

// The release slot of a reference-counted object.  src: reasoned name
struct RefVtbl
{
    void (*DeleteThis)(IVirtualMachine* self, uint32_t flag);
};

// The global store the reference comes from.  src: reasoned name
struct RefStore
{
    uint8_t m_auGap00[0xb0];
    IVirtualMachine* m_pRef;             // 0xb0
};
extern "C" RefStore* BSTSingletonSDMBase_pinstanceS_GameVM;

// The object that holds the reference.  src: reasoned name
struct MoveToBaseFunctor
{
    uint8_t m_auGap00[0x10];
    IVirtualMachine* spVM;             // 0x10
    uint32_t RefOrContainer;        // 0x18
    uint16_t UniqueID;       // 0x1c
    uint8_t DoneRunning;      // 0x1e
    void BaseDataLoaded(uint32_t type, uint16_t flags);
};

// src: reasoned name — assigns the shared reference and clears the dirty byte.
void MoveToBaseFunctor::BaseDataLoaded(uint32_t aRefOrContainer, uint16_t aUniqueID)
{
    RefOrContainer = aRefOrContainer;
    UniqueID = aUniqueID;

    IVirtualMachine* old = spVM;
    IVirtualMachine* next = BSTSingletonSDMBase_pinstanceS_GameVM->m_pRef;
    if (next != old)
    {
        if (next)
            _InterlockedIncrement(&next->m_uRefCount);
        spVM = next;
        if (old)
        {
            if (_InterlockedDecrement(&old->m_uRefCount) == 0)
                old->m_pVtable->DeleteThis(old, 1);
        }
    }

    DoneRunning = 0;
}
}   // namespace ns_GameScript_MoveToBaseFunctor_BaseDataLoaded

// @f4 0x141434af0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_0 {
struct Variable {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInventoryObj {
    void* pRef;
    void* pContainer;
    uint64_t f10;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
    void GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInventoryObj* self);
    uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
    void** BSScript_Variable_AsObjectReference(const Variable* var);
    uint64_t BSScript_Object_GetHandle(void* obj);
    RefrOrInventoryObj* GameScript_RefrOrInventoryObj_ctor_uint64(RefrOrInventoryObj* out, uint64_t handle);
    bool GameScript_IsInContainer_RefrOrInventoryObj(const RefrOrInventoryObj* self);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141434af0
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, RefrOrInventoryObj*),
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    RefrOrInventoryObj self;
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(&self);
    bool valid = (BSScript_TypeInfo_GetRawType(&arSelf) == 1);
    if (valid) {
        void* ptr = *BSScript_Variable_AsObjectReference(&arSelf);
        valid = ptr && BSScript_Object_pHandlePolicy->IsValidHandle(0x40, BSScript_Object_GetHandle(ptr));
    }
    if (valid) {
        void* ptr2 = *BSScript_Variable_AsObjectReference(&arSelf);
        if (ptr2) {
            RefrOrInventoryObj tmp;
            self = *GameScript_RefrOrInventoryObj_ctor_uint64(&tmp, BSScript_Object_GetHandle(ptr2));
        }
    }
    if (self.pRef || GameScript_IsInContainer_RefrOrInventoryObj(&self)) {
        apStub(apVM, auiStackID, &self);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_0

// @f4 0x141434c80  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_2 {
extern "C" int atexit_atonexit(void (__cdecl* function)(void));
extern "C" char atexit_BSScript_Variable_QNoneValue_noneVar_address;
extern "C" uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* a, void* b, void* c, uint32_t d);
struct BSScriptVariable;
extern "C" void BSScript_Variable_Cleanup(BSScriptVariable* value);

struct BSScriptVariable {
    union {
        uint64_t typeAndFlags;
        struct { uint32_t type; uint32_t pad; };
    };
    void* value;
    BSScriptVariable() { typeAndFlags = 0; type = 0; value = 0; }
    ~BSScriptVariable() { BSScript_Variable_Cleanup(this); }
};

extern "C" void BSScript_Variable_Assign(BSScriptVariable* target, const BSScriptVariable* source);
extern "C" BSScriptVariable BSScript_Variable_QNoneValue_noneVar;

bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_2(void* arSelf,
                   void (__cdecl* apStub)(void*, uint32_t, void*),
                   void* apVM, uint32_t auiStackID,
                   BSScriptVariable* arRetValue)
{
    bool found = true;
    void* target = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM, apVM, auiStackID);
    if (target != 0)
        apStub(apVM, auiStackID, target);
    else
        found = false;

    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.typeAndFlags = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(reinterpret_cast<void (__cdecl*)(void)>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }

    BSScriptVariable empty;
    BSScript_Variable_Assign(&empty, &BSScript_Variable_QNoneValue_noneVar);

    uint64_t tag = empty.typeAndFlags;
    uint64_t oldTag = arRetValue->typeAndFlags;
    arRetValue->typeAndFlags = tag;
    void* oldVal = arRetValue->value;
    empty.typeAndFlags = oldTag;
    void* val = empty.value;
    empty.value = oldVal;
    arRetValue->value = val;
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_2

// @f4 0x141434d60  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BSFixedString {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BSFixedString(ItemSource* arSelf, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BSFixedString

// @f4 0x141434e60  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_int {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, uint32_t secondExtra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_int(ItemSource* arSelf, ItemCallback apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_int

// @f4 0x141434f60  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_float {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BSFixedString_float: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
// the script result is reset to a copy of the empty value (a static built on first use). Returns false when no item is
// found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, float secondExtra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BSFixedString_float(ItemSource* arSelf, ItemCallback apStub, void* p1, float p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_float

// @f4 0x141435060  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings {
struct Variable {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const void* var, void* vm);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141435060
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, void*, const void*, float, float, float, float, bool),
    const void* p1,
    float p2,
    float p3,
    float p4,
    float p5,
    bool p6,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    void* obj = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arSelf, apVM);
    if (obj) {
        apStub(apVM, auiStackID, obj, p1, p2, p3, p4, p5, p6);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings

// @f4 0x1414351a0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2 {
struct Variable {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const void* var, void* vm);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1414351a0
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, void*, const void*, float, float, float, bool, bool),
    const void* p1,
    float p2,
    float p3,
    float p4,
    bool p5,
    bool p6,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    void* obj = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arSelf, apVM);
    if (obj) {
        apStub(apVM, auiStackID, obj, p1, p2, p3, p4, p5, p6);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2

// @f4 0x1414352e0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_TESForm {
struct Variable {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInventoryObj {
    void* pRef;
    void* pContainer;
    uint64_t f10;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
    void GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInventoryObj* self);
    uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
    void** BSScript_Variable_AsObjectReference(const Variable* var);
    uint64_t BSScript_Object_GetHandle(void* obj);
    RefrOrInventoryObj* GameScript_RefrOrInventoryObj_ctor_uint64(RefrOrInventoryObj* out, uint64_t handle);
    bool GameScript_IsInContainer_RefrOrInventoryObj(const RefrOrInventoryObj* self);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1414352e0
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, RefrOrInventoryObj*, const void*, void*),
    const void* p1,
    void* p2,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    RefrOrInventoryObj self;
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(&self);
    bool valid = (BSScript_TypeInfo_GetRawType(&arSelf) == 1);
    if (valid) {
        void* ptr = *BSScript_Variable_AsObjectReference(&arSelf);
        valid = ptr && BSScript_Object_pHandlePolicy->IsValidHandle(0x40, BSScript_Object_GetHandle(ptr));
    }
    if (valid) {
        void* ptr2 = *BSScript_Variable_AsObjectReference(&arSelf);
        if (ptr2) {
            RefrOrInventoryObj tmp;
            self = *GameScript_RefrOrInventoryObj_ctor_uint64(&tmp, BSScript_Object_GetHandle(ptr2));
        }
    }
    if (self.pRef || GameScript_IsInContainer_RefrOrInventoryObj(&self)) {
        apStub(apVM, auiStackID, &self, p1, p2);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_TESForm

// @f4 0x141435480  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_bool {
// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeInfo type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(Context* context, void* target);
void BSScript_Variable_Assign(Variable* variable, Variable* source);
void BSScript_Variable_Cleanup(Variable* variable);
void atexit_atonexit(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_bool(Context* arSelf, Callback apStub, void* p1, bool p2, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.uData = 0;
        BSScript_Variable_QNoneValue_noneVar.type.value.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    Variable value;
    BSScript_Variable_Assign(&value, &BSScript_Variable_QNoneValue_noneVar);
    Swap(value.type, arRetValue->type);
    Swap(value.data, arRetValue->data);
    BSScript_Variable_Cleanup(&value);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_bool

// @f4 0x141435580  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, uint32_t value);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, uint32_t p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_2

// @f4 0x141435660  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_0_BGSTESObjectREFRBindings_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_0_BGSTESObjectREFRBindings_2: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_0_BGSTESObjectREFRBindings_2(ItemSource* arSelf, ItemCallback apStub, float p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_0_BGSTESObjectREFRBindings_2

// @f4 0x141435740  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_float {
// A two-word value: a type word whose low half is the kind, and the payload.
struct TypedValue {
    union {
        uint64_t raw;
        uint32_t kind;
    } type;
    void* payload;
};

typedef void (*TypedValueHandler)(void* context, uint32_t arg, void* entry, float x, float y);

extern TypedValue BSScript_Variable_QNoneValue_noneVar;   // the shared empty value
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;     // its initialization guard
void atexit_BSScript_Variable_QNoneValue_noneVar_address();              // destroys the empty value at exit
void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* owner, void* context);
int atexit_atonexit(void (*func)());
void BSScript_Variable_Assign(TypedValue* dest, const TypedValue* source);   // assigns a value
void BSScript_Variable_Cleanup(TypedValue* value);                            // releases a value

// src: reasoned name (looks up the entry for a context, runs the handler on it, then resets the result to the empty value)
bool InvokeEntryHandlerAndResetResult(void* arSelf, TypedValueHandler apStub, float p1, float p2, void* apVM, uint32_t auiStackID, TypedValue* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type.kind = 0;
        BSScript_Variable_QNoneValue_noneVar.payload = nullptr;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    TypedValue empty;
    empty.type.raw = 0;
    empty.type.kind = 0;
    empty.payload = nullptr;
    BSScript_Variable_Assign(&empty, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t previousType = arRetValue->type.raw;
    arRetValue->type.raw = empty.type.raw;
    empty.type.raw = previousType;
    void* emptyPayload = empty.payload;
    empty.payload = arRetValue->payload;
    arRetValue->payload = emptyPayload;
    BSScript_Variable_Cleanup(&empty);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_float

// @f4 0x141435840  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_TESObjectREFR_float {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, float first, float second, float third);

// src: reasoned name (unpacks the object, calls the native function pointer with 3 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, float p1, float p2, float p3, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_TESObjectREFR_float

// @f4 0x141435950  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction8_StubHandler_CallStub_BGSTESObjectREFRBindings {
struct Variable {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const void* var, void* vm);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141435950
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, void*, float, float, float, float, float, float, float, float),
    float p1,
    float p2,
    float p3,
    float p4,
    float p5,
    float p6,
    float p7,
    float p8,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    void* obj = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arSelf, apVM);
    if (obj) {
        apStub(apVM, auiStackID, obj, p1, p2, p3, p4, p5, p6, p7, p8);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction8_StubHandler_CallStub_BGSTESObjectREFRBindings

// @f4 0x141435ab0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction9_StubHandler_CallStub_TESObjectREFR {
extern "C" unsigned __int64 BSScript_Variable_QNoneValue_noneVar;
extern "C" unsigned __int64 noneVar_uiValue;
extern "C" unsigned BSScript_Variable_QNoneValue_local_static_guard;

struct ScriptVariable {
    unsigned __int64 uData;
    unsigned __int64 uiValue;
};

typedef void (__fastcall *StubFn)(void*, unsigned int, void*,
    float, float, float, float, float, float, float, float, float);

extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void*, void*);
extern "C" void BSScript_Variable_Assign(void*, void*);
extern "C" void BSScript_Variable_Cleanup(void*);
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar(void);
extern "C" __int64 atexit_atonexit(void (*)(void));

bool BSScript_NativeFunction9_StubHandler_CallStub_TESObjectREFR(
    ScriptVariable* arSelf, StubFn apStub,
    float p1, float p2, float p3, float p4, float p5,
    float p6, float p7, float p8, float p9,
    void* apVM, unsigned int auiStackID, ScriptVariable* arRetValue)
{
    bool ok = true;
    void* object = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (object != nullptr)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4, p5, p6, p7, p8, p9);
    else
        ok = false;

    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_noneVar = 0;
        *(unsigned*)&BSScript_Variable_QNoneValue_noneVar = 0;
        noneVar_uiValue = 0;
        BSScript_Variable_QNoneValue_local_static_guard = BSScript_Variable_QNoneValue_local_static_guard | 1;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    ScriptVariable tmp;
    tmp.uData = 0;
    *(unsigned*)&tmp.uData = 0;
    tmp.uiValue = 0;
    BSScript_Variable_Assign(&tmp, &BSScript_Variable_QNoneValue_noneVar);

    unsigned __int64 savedUData = arRetValue->uData;
    arRetValue->uData = tmp.uData;
    unsigned __int64 savedValue = arRetValue->uiValue;
    tmp.uData = savedUData;
    unsigned __int64 oldValue = tmp.uiValue;
    tmp.uiValue = savedValue;
    arRetValue->uiValue = oldValue;
    BSScript_Variable_Cleanup(&tmp);

    return ok;
}
}   // namespace ns_BSScript_NativeFunction9_StubHandler_CallStub_TESObjectREFR

// @f4 0x141435c20  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_BGSSoundOutput {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, float first, float second, void* third, bool fourth, bool fifth);

// src: reasoned name (unpacks the object, calls the native function pointer with 5 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, float p1, float p2, void* p3, bool p4, bool p5, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4, p5);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_BGSSoundOutput

// @f4 0x141435d50  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_Actor_0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_Actor_0: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_Actor_0(ItemSource* arSelf, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_Actor_0

// @f4 0x141435e30  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_Actor {
// The exit handler that registers a static value's destructor.
extern "C" int atexit_atonexit(void (__cdecl* function)(void));

// The destructor thunk and one-time guard that belong to the shared default value.
extern "C" char atexit_BSScript_Variable_QNoneValue_noneVar_address;
extern "C" uint32_t BSScript_Variable_QNoneValue_local_static_guard;

// A 16-byte script value: an 8-byte type tag and an 8-byte payload holding an
// object, an array, a number or a string.  src: reasoned name (BSScript value)
struct Variable {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t VarType_uData_eRawType;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };
    void* value;   // +0x08  the payload

    // An unset value.
    Variable() {
        typeAndFlags = 0;
        VarType_uData_eRawType = 0;
        value = 0;
    }

    // Copies the two words without touching the payload's reference count.
    Variable(const Variable& other) : typeAndFlags(other.typeAndFlags), value(other.value) {}

    Variable& operator=(const Variable& other) {
        typeAndFlags = other.typeAndFlags;
        value = other.value;
        return *this;
    }
};

// The process-wide empty value the VM hands out when nothing else applies.
extern "C" Variable BSScript_Variable_QNoneValue_noneVar;

// Copies one script value, with the reference counting its type needs.
extern "C" void BSScript_Variable_Assign(Variable* target, const Variable* source);

// Releases the payload of one script value.
extern "C" void BSScript_Variable_Cleanup(Variable* self);

// Looks a handle up in the owner's tables and returns the object behind it.
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* owner, void* handle);

// The callback the owner runs once the handle resolves.
typedef void (__cdecl* ScriptCallback)(void* handle, int32_t index, void* object, void* context, uint32_t flags);

// Resolves a handle and lets the owner run its callback on the object.  The
// result receives the shared empty value either way; the return value says
// whether the handle resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_Actor(void* arSelf, ScriptCallback apStub, void* p1, uint32_t p2,
                   void* apVM, int32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    void* object = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (object != 0) {
        apStub(apVM, auiStackID, object, p1, p2);
    } else {
        found = false;
    }

    // The shared empty value has a destructor, so it is built and registered
    // with the exit handler the first time any caller needs it.
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.typeAndFlags = 0;
        BSScript_Variable_QNoneValue_noneVar.VarType_uData_eRawType = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(reinterpret_cast<void (__cdecl*)(void)>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }

    // Start from the empty value and exchange it with the caller's result, so
    // the caller's previous contents are released below.
    Variable value;
    BSScript_Variable_Assign(&value, &BSScript_Variable_QNoneValue_noneVar);
    std::swap(arRetValue->typeAndFlags, value.typeAndFlags);
    std::swap(value.value, arRetValue->value);
    BSScript_Variable_Cleanup(&value);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_Actor

// @f4 0x141435f30  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_float {
struct Variable {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInventoryObj {
    void* pRef;
    void* pContainer;
    uint64_t f10;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
    void GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInventoryObj* self);
    uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
    void** BSScript_Variable_AsObjectReference(const Variable* var);
    uint64_t BSScript_Object_GetHandle(void* obj);
    RefrOrInventoryObj* GameScript_RefrOrInventoryObj_ctor_uint64(RefrOrInventoryObj* out, uint64_t handle);
    bool GameScript_IsInContainer_RefrOrInventoryObj(const RefrOrInventoryObj* self);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141435f30
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, RefrOrInventoryObj*, void*, float),
    void* p1,
    float p2,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    RefrOrInventoryObj self;
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(&self);
    bool valid = (BSScript_TypeInfo_GetRawType(&arSelf) == 1);
    if (valid) {
        void* ptr = *BSScript_Variable_AsObjectReference(&arSelf);
        valid = ptr && BSScript_Object_pHandlePolicy->IsValidHandle(0x40, BSScript_Object_GetHandle(ptr));
    }
    if (valid) {
        void* ptr2 = *BSScript_Variable_AsObjectReference(&arSelf);
        if (ptr2) {
            RefrOrInventoryObj tmp;
            self = *GameScript_RefrOrInventoryObj_ctor_uint64(&tmp, BSScript_Object_GetHandle(ptr2));
        }
    }
    if (self.pRef || GameScript_IsInContainer_RefrOrInventoryObj(&self)) {
        apStub(apVM, auiStackID, &self, p1, p2);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_float

// @f4 0x1414360e0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_Actor {
struct Variable {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy* BSScript_Object_pHandlePolicy;
    void GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInv* self);
    uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
    void** BSScript_Variable_AsObjectReference(const Variable* var);
    uint64_t BSScript_Object_GetHandle(void* obj);
    RefrOrInv* GameScript_RefrOrInventoryObj_ctor_uint64(RefrOrInv* out, uint64_t handle);
    bool GameScript_IsInContainer_RefrOrInventoryObj(const RefrOrInv* self);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1414360e0
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, RefrOrInv*, void*, bool),
    void* p1,
    bool p2,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    RefrOrInv self;
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(&self);
    bool valid = (BSScript_TypeInfo_GetRawType(&arSelf) == 1);
    if (valid) {
        void* ptr = *BSScript_Variable_AsObjectReference(&arSelf);
        valid = ptr && BSScript_Object_pHandlePolicy->IsValidHandle(0x40, BSScript_Object_GetHandle(ptr));
    }
    if (valid) {
        void* ptr2 = *BSScript_Variable_AsObjectReference(&arSelf);
        if (ptr2) {
            RefrOrInv tmp;
            self = *GameScript_RefrOrInventoryObj_ctor_uint64(&tmp, BSScript_Object_GetHandle(ptr2));
        }
    }
    if (self.refr || GameScript_IsInContainer_RefrOrInventoryObj(&self)) {
        apStub(apVM, auiStackID, &self, p1, p2);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_Actor

// @f4 0x141436280  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_BGSKeyword {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, void* second, bool third, void* fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* p2, bool p3, void* p4, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_BGSKeyword

// @f4 0x1414363a0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSKeyword_bool {
// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeInfo type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(Context* context, void* target);
void BSScript_Variable_Assign(Variable* variable, Variable* source);
void BSScript_Variable_Cleanup(Variable* variable);
void atexit_atonexit(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSKeyword_bool(Context* arSelf, Callback apStub, void* p1, bool p2, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.uData = 0;
        BSScript_Variable_QNoneValue_noneVar.type.value.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    Variable value;
    BSScript_Variable_Assign(&value, &BSScript_Variable_QNoneValue_noneVar);
    Swap(value.type, arRetValue->type);
    Swap(value.data, arRetValue->data);
    BSScript_Variable_Cleanup(&value);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSKeyword_bool

// @f4 0x1414364a0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocation {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocation: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocation(ItemSource* arSelf, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocation

// @f4 0x141436580  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocationRefType {
extern "C" {
void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* a, void* b);
void atexit_atonexit(void* a);
void BSScript_Variable_Assign(void* a, void* b);
void BSScript_Variable_Cleanup(void* a);
}

extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

struct Variable {
    union {
        void* VarType;
        uint32_t VarType_uData_eRawType;
    };
    void* uiValue;
};

extern Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

typedef void (*Callback)(void*, uint32_t, void*, void*, void*);

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocationRefType(void* arSelf, Callback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool ok = true;
    void* p = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (p)
        apStub(apVM, auiStackID, p, p1, p2);
    else
        ok = false;

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.VarType = nullptr;
        BSScript_Variable_QNoneValue_noneVar.VarType_uData_eRawType = 0;
        BSScript_Variable_QNoneValue_noneVar.uiValue = nullptr;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }

    Variable local;
    local.VarType = nullptr;
    local.VarType_uData_eRawType = 0;
    local.uiValue = nullptr;
    BSScript_Variable_Assign(&local, &BSScript_Variable_QNoneValue_noneVar);

    void* h = local.VarType;
    void* o = arRetValue->VarType;
    void* o2 = arRetValue->uiValue;
    arRetValue->VarType = h;
    local.VarType = o;
    void* t = local.uiValue;
    local.uiValue = o2;
    arRetValue->uiValue = t;
    BSScript_Variable_Cleanup(&local);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocationRefType

// @f4 0x141436680  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSMessage {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSMessage: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSMessage(ItemSource* arSelf, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSMessage

// @f4 0x141436760  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSMod {
struct Variable {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInventoryObj {
    void* pRef;
    void* pContainer;
    uint64_t f10;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
    void GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInventoryObj* self);
    uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
    void** BSScript_Variable_AsObjectReference(const Variable* var);
    uint64_t BSScript_Object_GetHandle(void* obj);
    RefrOrInventoryObj* GameScript_RefrOrInventoryObj_ctor_uint64(RefrOrInventoryObj* out, uint64_t handle);
    bool GameScript_IsInContainer_RefrOrInventoryObj(const RefrOrInventoryObj* self);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141436760
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, RefrOrInventoryObj*, void*),
    void* p1,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    RefrOrInventoryObj self;
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(&self);
    bool valid = (BSScript_TypeInfo_GetRawType(&arSelf) == 1);
    if (valid) {
        void* ptr = *BSScript_Variable_AsObjectReference(&arSelf);
        valid = ptr && BSScript_Object_pHandlePolicy->IsValidHandle(0x40, BSScript_Object_GetHandle(ptr));
    }
    if (valid) {
        void* ptr2 = *BSScript_Variable_AsObjectReference(&arSelf);
        if (ptr2) {
            RefrOrInventoryObj tmp;
            self = *GameScript_RefrOrInventoryObj_ctor_uint64(&tmp, BSScript_Object_GetHandle(ptr2));
        }
    }
    if (self.pRef || GameScript_IsInContainer_RefrOrInventoryObj(&self)) {
        apStub(apVM, auiStackID, &self, p1);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSMod

// @f4 0x1414368f0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_TESFaction {
struct Variable {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy* BSScript_Object_pHandlePolicy;
    void GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInv* self);
    uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
    void** BSScript_Variable_AsObjectReference(const Variable* var);
    uint64_t BSScript_Object_GetHandle(void* obj);
    RefrOrInv* GameScript_RefrOrInventoryObj_ctor_uint64(RefrOrInv* out, uint64_t handle);
    bool GameScript_IsInContainer_RefrOrInventoryObj(const RefrOrInv* self);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1414368f0
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, RefrOrInv*, void*, bool),
    void* p1,
    bool p2,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    RefrOrInv self;
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(&self);
    bool valid = (BSScript_TypeInfo_GetRawType(&arSelf) == 1);
    if (valid) {
        void* ptr = *BSScript_Variable_AsObjectReference(&arSelf);
        valid = ptr && BSScript_Object_pHandlePolicy->IsValidHandle(0x40, BSScript_Object_GetHandle(ptr));
    }
    if (valid) {
        void* ptr2 = *BSScript_Variable_AsObjectReference(&arSelf);
        if (ptr2) {
            RefrOrInv tmp;
            self = *GameScript_RefrOrInventoryObj_ctor_uint64(&tmp, BSScript_Object_GetHandle(ptr2));
        }
    }
    if (self.refr || GameScript_IsInContainer_RefrOrInventoryObj(&self)) {
        apStub(apVM, auiStackID, &self, p1, p2);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_TESFaction

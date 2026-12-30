// Functions of game/ai/combat/FlameProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <new>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140fb6d60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FlameProjectile_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool FlameProjectile_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_FlameProjectile_lambda_3917b636_operator_call

// @f4 0x140fb6db0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FlameProjectile_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FlameProjectile_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_FlameProjectile_lambda_4b841932_operator_call

// @f4 0x140fb6e00  game/ai/combat/FlameProjectile.cpp:52
// addr: 0x140fb6e00
// src: public symbol name, PC_PDB_2019 0x140fb6e00
// FlameProjectile::FlameProjectile()
extern void* FlameProjectile_vftable_TESForm;
extern void* FlameProjectile_vftable_BSHandleRefObject;
extern void* FlameProjectile_vftable_BSActiveGraphIfInactiveEvent;
extern void* FlameProjectile_vftable_BSAnimationGraphEvent;
extern void* FlameProjectile_vftable_BGSInventoryListEvent;
extern void* FlameProjectile_vftable_IAnimationGraphManagerHolder;
extern void* FlameProjectile_vftable_IKeywordFormBase;
extern void* FlameProjectile_vftable_ActorValueOwner;
void Projectile_ctor(void* self);

struct LocalFlameProjectile
{
    void* vtblTESForm;
    char pad08[0x12];
    unsigned char formType;
    char pad1b[5];
    void* vtblHandleRefObject;
    char pad28[8];
    void* vtblActiveGraphSink;
    void* vtblAnimationGraphSink;
    void* vtblInventoryListSink;
    void* vtblAnimationGraphManagerHolder;
    void* vtblKeywordFormBase;
    void* vtblActorValueOwner;
    char pad60[0x210];
    float fExpirationTimer;
    float fConeAngle;
};

LocalFlameProjectile* FlameProjectile_ctor(LocalFlameProjectile* self)
{
    Projectile_ctor(self);
    self->vtblTESForm = &FlameProjectile_vftable_TESForm;
    self->vtblHandleRefObject = &FlameProjectile_vftable_BSHandleRefObject;
    self->vtblActiveGraphSink = &FlameProjectile_vftable_BSActiveGraphIfInactiveEvent;
    self->vtblAnimationGraphSink = &FlameProjectile_vftable_BSAnimationGraphEvent;
    self->vtblInventoryListSink = &FlameProjectile_vftable_BGSInventoryListEvent;
    self->vtblAnimationGraphManagerHolder = &FlameProjectile_vftable_IAnimationGraphManagerHolder;
    self->vtblKeywordFormBase = &FlameProjectile_vftable_IKeywordFormBase;
    self->vtblActorValueOwner = &FlameProjectile_vftable_ActorValueOwner;
    self->formType = 0x46;
    self->fExpirationTimer = 0.0f;
    self->fConeAngle = 0.0f;
    return self;
}

// @f4 0x140fb6e90  game/ai/combat/FlameProjectile.cpp:58
namespace ns_FlameProjectile_ctor_ProjectileLaunchData {
// src: RTTI (FlameProjectile vtables: TESForm, BSHandleRefObject, event sinks, IAnimationGraphManagerHolder,
// IKeywordFormBase, ActorValueOwner)
struct BSActiveGraphIfInactiveEvent;
struct BGSInventoryListEvent { struct Event; };

class TESForm
{
public:
    virtual void FormSlot0() = 0;
    char pad08[0x1a - 8];
    uint8_t formType;                   // 0x1a
    char pad1b[0x20 - 0x1b];
};





class Projectile_ctor_ProjectileLaunchData_ : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    Projectile_ctor_ProjectileLaunchData_() throw();
    char pad60[0x270 - 0x60];
    uint32_t field270[2];               // 0x270
};

class FlameProjectile : public Projectile_ctor_ProjectileLaunchData_
{
public:
    FlameProjectile() throw();
};

FlameProjectile::FlameProjectile() throw()
{
    formType = 0x46;
    field270[0] = field270[1] = 0;
}
}   // namespace ns_FlameProjectile_ctor_ProjectileLaunchData

// @f4 0x140fb6f20  game/ai/combat/FlameProjectile.cpp:105
namespace ns_FlameProjectile_ResetExpirationTimer {
// src: PC_PDB_2019 0x140fb6f20
class FlameProjectile {
public:
    void ResetExpirationTimer();
    char pad00[0x260];
    unsigned __int64 flags260;
    char pad268[0x8];
    unsigned int fExpirationTimer;
};
void FlameProjectile::ResetExpirationTimer()
{
    unsigned __int64 mask = 0x8000000000ull;
    unsigned __int64 v = flags260;
    fExpirationTimer = 0;
    v ^= (v ^ 0) & (1ull << 22);
    flags260 = v | mask;
}
}   // namespace ns_FlameProjectile_ResetExpirationTimer

// @f4 0x140fb70b0  game/ai/combat/FlameProjectile.cpp:65
namespace ns_FlameProjectile_IsFlameProjectile {
class FlameProjectile;

bool FlameProjectile_IsFlameProjectile(const FlameProjectile*)
{
    return true;
}
}   // namespace ns_FlameProjectile_IsFlameProjectile

// @f4 0x140fb80c0  game/ai/combat/FlameProjectile.cpp:69
// Reasoned: sets mode 8 in the flags at 0x260 (clearing bits 0, 1, 4 and 5).
struct FlameProjectile_Handle3DLoaded_Object
{
    void FlameProjectile_Handle3DLoaded();

    uint8_t  unk000[0x260];
    volatile uint64_t flags; // 0x260, updated by other threads
};

void FlameProjectile_Handle3DLoaded_Object::FlameProjectile_Handle3DLoaded()
{
    flags = (flags & ~(uint64_t)0x33) | 8;
}

// @f4 0x140fb80e0  game/ai/combat/FlameProjectile.cpp:416
namespace ns_FlameProjectile_ShouldUseDesiredTarget {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct FlameShooterReference {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct FlameShooterPointer {
    FlameShooterReference* object;

    FlameShooterPointer() : object(0) {}
    ~FlameShooterPointer()
    {
        if (object) {
            NiRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct FlameRefHandle {
    uint32_t value;

    FlameRefHandle(const FlameRefHandle& other) : value(other.value) {}
};

extern FlameShooterReference* TESObjectREFR_pPlayerRefr;  // the player's reference

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const FlameRefHandle& handle, FlameShooterPointer& reference) throw();  // LookupREFRByHandle

// src: reasoned layout from this function: a global holding two projectiles while its mode (+0x40) is 1
struct FlameProjectileTracker {
    uint8_t unk00[0x40];
    int mode;           // 40
    uint8_t unk44[0x14];
    void* projectileA;  // 58
    void* projectileB;  // 60
};

extern FlameProjectileTracker* BSTSingletonSDMBase_pinstanceS_VATS;

// src: RTTI (.?AVFlameProjectile@@, a Projectile); fields from this function
struct FlameProjectile {
    uint8_t unk000[0x1a8];
    FlameRefHandle shooter;  // 1A8
};

// src: RTTI (slot 233 of FlameProjectile's vtable); the function's name is not known. True when the tracker holds
// this projectile (in mode 1) and the projectile's shooter is the player.
bool FlameProjectile_ShouldUseDesiredTarget(FlameProjectile* projectile)
{
    bool result = false;
    FlameProjectileTracker* tracker = BSTSingletonSDMBase_pinstanceS_VATS;
    if (tracker->mode == 1 && (projectile == tracker->projectileA || projectile == tracker->projectileB)) {
        FlameShooterPointer spshooter;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(FlameRefHandle(projectile->shooter), spshooter);
        result = spshooter.object && spshooter.object == TESObjectREFR_pPlayerRefr;
    }
    return result;
}
}   // namespace ns_FlameProjectile_ShouldUseDesiredTarget

// @f4 0x140fb8180  game/ai/combat/FlameProjectile.cpp:372
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct FlameProjectileSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(FlameProjectileSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void FlameProjectileWrite(FlameProjectileSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVFlameProjectile@@, a Projectile); fields from this function
struct FlameProjectileSaveView {
    uint8_t unk000[0x270];
    float unk270;  // 270
    float unk274;  // 274
};

void Projectile_SaveGame(FlameProjectileSaveView* projectile, FlameProjectileSaveBuffer* buffer);  // the base projectile's save

// src: RTTI (slot 17 of FlameProjectile's vtable); the function's name is not known. Saves the base projectile, then
// its two floats at +0x270 and +0x274.
void FlameProjectile_SaveGame(FlameProjectileSaveView* projectile, FlameProjectileSaveBuffer* buffer)
{
    Projectile_SaveGame(projectile, buffer);
    FlameProjectileWrite(buffer, projectile->unk270);
    FlameProjectileWrite(buffer, projectile->unk274);
}

// @f4 0x140fb8210  game/ai/combat/FlameProjectile.cpp:382
namespace ns_FlameProjectile_LoadGame {
// Loads a flame projectile from a save: the projectile's own state, then its expiration timer and cone angle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);   // Projectile::LoadGame, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (FlameProjectile); fields after CommonLibF4 Projectiles.h.
class FlameProjectile : public Projectile
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);

    float expirationTimer;
    float coneAngle;
};

void FlameProjectile::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Projectile::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&expirationTimer, sizeof(expirationTimer), sizeof(expirationTimer));
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&coneAngle, sizeof(coneAngle), sizeof(coneAngle));
}
}   // namespace ns_FlameProjectile_LoadGame

// @f4 0x140fb8270  game/ai/combat/FlameProjectile.cpp:392
void Projectile_InitLoadGame();

void FlameProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}

// @f4 0x140fb8280  game/ai/combat/FlameProjectile.cpp:399
void Projectile_FinishLoadGame();

void FlameProjectile_FinishLoadGame(void)
{
    Projectile_FinishLoadGame();
    return;
}

// @f4 0x140fb8290  game/ai/combat/FlameProjectile.cpp:406
namespace ns_FlameProjectile_Revert {
// Reverts a flame projectile: the projectile's own revert, then its expiration timer and cone angle go back to
// zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;

// Private stand-ins until include/ has the types.
// src: RTTI (Projectile)
class Projectile
{
public:
    void Revert(BGSLoadFormBuffer* buffer);   // Projectile::Revert, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (FlameProjectile); fields after CommonLibF4 Projectiles.h.
class FlameProjectile : public Projectile
{
public:
    void Revert(BGSLoadFormBuffer* buffer);

    float expirationTimer;
    float coneAngle;
};

void FlameProjectile::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Projectile::Revert(apLoadGameBuffer);
    expirationTimer = 0.0f;
    coneAngle = 0.0f;
}
}   // namespace ns_FlameProjectile_Revert

// @f4 0x140fb82d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FlameProjectile_lambda_6516ef64_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool FlameProjectile_lambda_6516ef64_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_FlameProjectile_lambda_6516ef64_operator_call

// @f4 0x140fb8350  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FlameProjectile_lambda_05606a4b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool FlameProjectile_lambda_05606a4b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_FlameProjectile_lambda_05606a4b_operator_call

// @f4 0x140fb83e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FlameProjectile_lambda_7da2b396_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FlameProjectile_lambda_7da2b396_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_FlameProjectile_lambda_7da2b396_operator_call

// @f4 0x140fb8430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FlameProjectile_lambda_7da2b396_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FlameProjectile_lambda_7da2b396_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_FlameProjectile_lambda_7da2b396_helper_func_cdecl

// @f4 0x140fb84b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FlameProjectile_lambda_74c48a2e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool FlameProjectile_lambda_74c48a2e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FlameProjectile_lambda_74c48a2e_operator_call

// @f4 0x140fb84d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FlameProjectile_lambda_74c48a2e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool FlameProjectile_lambda_74c48a2e_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FlameProjectile_lambda_74c48a2e_helper_func_cdecl

// @f4 0x140fb8548
// src: RTTI FlameProjectile, TESForm and BSHandleRefObject subobjects
// Only the two bases involved in the destructor adjustment are shown.
class FlameProjectile : public TESForm, public BSHandleRefObject
{
public:
    FlameProjectile();
    virtual ~FlameProjectile();
};

// src: PC_PDB_2019 0x140fb8548
// The secondary table uses the adjusting entry for the virtual destructor.
FlameProjectile::FlameProjectile()
{
}

// @f4 0x140fb8554
namespace ns_FlameProjectile_vector_deleting_dtor_2 {
struct FlameProjectilePrimaryBase {
    virtual ~FlameProjectilePrimaryBase();
    char pad[0x28];
};

struct FlameProjectileSecondaryBase {
    virtual ~FlameProjectileSecondaryBase();
};

class FlameProjectile : public FlameProjectilePrimaryBase, public FlameProjectileSecondaryBase {
public:
    // src: RTTI 0x140fb8554
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<FlameProjectile>();
}   // namespace ns_FlameProjectile_vector_deleting_dtor_2

// @f4 0x140fb8560
namespace ns_FlameProjectile_vector_deleting_dtor_3 {
struct FlameProjectilePrimaryBase {
    virtual ~FlameProjectilePrimaryBase();
    char pad[0x30];
};

struct FlameProjectileSecondaryBase {
    virtual ~FlameProjectileSecondaryBase();
};

class FlameProjectile : public FlameProjectilePrimaryBase, public FlameProjectileSecondaryBase {
public:
    // src: RTTI 0x140fb8560
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<FlameProjectile>();
}   // namespace ns_FlameProjectile_vector_deleting_dtor_3

// @f4 0x140fb856c
namespace ns_FlameProjectile_vector_deleting_dtor_4 {
struct FlameProjectilePrimaryBase {
    virtual ~FlameProjectilePrimaryBase();
    char pad[0x38];
};

struct FlameProjectileSecondaryBase {
    virtual ~FlameProjectileSecondaryBase();
};

class FlameProjectile : public FlameProjectilePrimaryBase, public FlameProjectileSecondaryBase {
public:
    // src: RTTI 0x140fb856c
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<FlameProjectile>();
}   // namespace ns_FlameProjectile_vector_deleting_dtor_4

// @f4 0x140fb8578
namespace ns_FlameProjectile_vector_deleting_dtor_5 {
struct FlameProjectilePrimaryBase {
    virtual ~FlameProjectilePrimaryBase();
    char pad[0x40];
};

struct FlameProjectileSecondaryBase {
    virtual ~FlameProjectileSecondaryBase();
};

class FlameProjectile : public FlameProjectilePrimaryBase, public FlameProjectileSecondaryBase {
public:
    // src: RTTI 0x140fb8578
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<FlameProjectile>();
}   // namespace ns_FlameProjectile_vector_deleting_dtor_5

// @f4 0x140fb8584
namespace ns_FlameProjectile_vector_deleting_dtor_6 {
struct FlameProjectilePrimaryBase {
    virtual ~FlameProjectilePrimaryBase();
    char pad[0x48];
};

struct FlameProjectileSecondaryBase {
    virtual ~FlameProjectileSecondaryBase();
};

class FlameProjectile : public FlameProjectilePrimaryBase, public FlameProjectileSecondaryBase {
public:
    // src: RTTI 0x140fb8584
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<FlameProjectile>();
}   // namespace ns_FlameProjectile_vector_deleting_dtor_6

// @f4 0x140fb8590
namespace ns_FlameProjectile_vector_deleting_dtor_7 {
struct FlameProjectilePrimaryBase {
    virtual ~FlameProjectilePrimaryBase();
    char pad[0x50];
};

struct FlameProjectileSecondaryBase {
    virtual ~FlameProjectileSecondaryBase();
};

class FlameProjectile : public FlameProjectilePrimaryBase, public FlameProjectileSecondaryBase {
public:
    // src: RTTI 0x140fb8590
    virtual ~FlameProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<FlameProjectile>();
}   // namespace ns_FlameProjectile_vector_deleting_dtor_7

// @f4 0x140fb85a0
namespace ns_FlameProjectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class FlameProjectile;

void Projectile_dtor(FlameProjectile* object);  // FlameProjectile's destructor

// src: RTTI (slot 0 of FlameProjectile's vtable, .?AVFlameProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlameProjectile* object, unsigned int flags)
{
    Projectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_FlameProjectile_scalar_deleting_dtor

// @f4 0x142ab5000  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FlameProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FlameProjectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FlameProjectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FlameProjectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FlameProjectile

// @f4 0x142ab5030  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FlameProjectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab5040  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FlameProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FlameProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FlameProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FlameProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FlameProjectile

// @f4 0x142ab5050  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FlameProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FlameProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FlameProjectile);
}

// @f4 0x142ab5060  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FlameProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FlameProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FlameProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FlameProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FlameProjectile

// @f4 0x142ab5070  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FlameProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FlameProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FlameProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FlameProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FlameProjectile

// @f4 0x142ab5080  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FlameProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FlameProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FlameProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FlameProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FlameProjectile

// @f4 0x142ab5090  bscore/bscoremath.h:47
namespace ns_init_DEG_15_FlameProjectile {
extern float DEG_1_FlameProjectile;
extern float DEG_15_FlameProjectile;

// Derives one global setting from another at startup.
void init_DEG_15_FlameProjectile()
{
    DEG_15_FlameProjectile = DEG_1_FlameProjectile * 15.0f;
}
}   // namespace ns_init_DEG_15_FlameProjectile

// @f4 0x142ab50b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_FlameProjectile {
extern float DEG_TO_RAD_FlameProjectile;
extern float DEG_1_FlameProjectile;

void init_DEG_1_FlameProjectile()
{
    DEG_1_FlameProjectile = DEG_TO_RAD_FlameProjectile;
}
}   // namespace ns_init_DEG_1_FlameProjectile

// @f4 0x142ab50d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_FlameProjectile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FlameProjectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FlameProjectile, 0);
}

// @f4 0x142ab50e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_FlameProjectile {
extern float fHk2BSScaleSC_FlameProjectile;
extern float fBS2HkScaleSC_FlameProjectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_FlameProjectile()
{
    fBS2HkScaleSC_FlameProjectile = 1.0f / fHk2BSScaleSC_FlameProjectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_FlameProjectile

// @f4 0x142ab5100  bspathfinding/MovementDefines.h:247
extern float DEG_15_FlameProjectile;
extern float fMaxAngleToConsiderForwardC_FlameProjectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FlameProjectile()
{
    fMaxAngleToConsiderForwardC_FlameProjectile = DEG_15_FlameProjectile;
}

// @f4 0x142ab5120  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_FlameProjectile {
extern float DEG_1_FlameProjectile;
extern float fSmallAngleS_FlameProjectile;

void init_Movement_Constants_fSmallAngleS_FlameProjectile()
{
    fSmallAngleS_FlameProjectile = DEG_1_FlameProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FlameProjectile

// @f4 0x142ab5140  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FlameProjectile {
extern float DEG_1_FlameProjectile;
extern float fSmallAngleSpeedS_FlameProjectile;

void init_Movement_Constants_fSmallAngleSpeedS_FlameProjectile()
{
    fSmallAngleSpeedS_FlameProjectile = DEG_1_FlameProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FlameProjectile

// @f4 0x142ab5160  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_FlameProjectile {
extern float fBS2HkScaleSC_FlameProjectile;
extern float vBS2HkScaleSC_FlameProjectile;
extern float vBS2HkScaleSC_m128_f32_1_FlameProjectile;
extern float vBS2HkScaleSC_m128_f32_2_FlameProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_FlameProjectile()
{
    vBS2HkScaleSC_FlameProjectile = fBS2HkScaleSC_FlameProjectile;
    vBS2HkScaleSC_m128_f32_1_FlameProjectile = fBS2HkScaleSC_FlameProjectile;
    vBS2HkScaleSC_m128_f32_2_FlameProjectile = fBS2HkScaleSC_FlameProjectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_FlameProjectile

// @f4 0x142ab5190  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_FlameProjectile {
extern float fHk2BSScaleSC_FlameProjectile;
extern float vHk2BSScaleSC_FlameProjectile;
extern float vHk2BSScaleSC_m128_f32_1_FlameProjectile;
extern float vHk2BSScaleSC_m128_f32_2_FlameProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_FlameProjectile()
{
    vHk2BSScaleSC_FlameProjectile = fHk2BSScaleSC_FlameProjectile;
    vHk2BSScaleSC_m128_f32_1_FlameProjectile = fHk2BSScaleSC_FlameProjectile;
    vHk2BSScaleSC_m128_f32_2_FlameProjectile = fHk2BSScaleSC_FlameProjectile;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FlameProjectile

// @f4 0x142be8730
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

// @f4 0x142be8790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FlameProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FlameProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FlameProjectile

// @f4 0x142be87a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FlameProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FlameProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_FlameProjectile

// @f4 0x142be87b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FlameProjectile()
{
}

// @f4 0x142be87c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FlameProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FlameProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_FlameProjectile

// @f4 0x142be87d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FlameProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FlameProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_FlameProjectile

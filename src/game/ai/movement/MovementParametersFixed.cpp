// Functions of game/ai/movement/MovementParametersFixed in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefCounted.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "enums/BSCRC32.h"

// @f4 0x1409c3bb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementParametersFixed_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool MovementParametersFixed_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_MovementParametersFixed_lambda_3917b636_operator_call

// @f4 0x1409c3c00  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementParametersFixed_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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

// @f4 0x1409c3c50  game/ai/movement/MovementParametersFixed.cpp:29
namespace ns_MovementParametersFixed_ctor {
// src: PC_PDB_2019 0x1409c3c50 (class layout from the same build)
extern char MovementParametersFixed_vftable[];   // MovementParametersFixed's vtable

class MovementParametersFixed
{
public:
    MovementParametersFixed();

    void* vtable;                    // 00 (IMovementParameters)
    uint32_t uiRefCount;                  // 08 (IMovementParameters)
    uint32_t pad0C;                  // 0C
    NiPoint3 MaxRotationSpeedMult;   // 10
    float fMaxSpeed;                 // 1C
    float fAcceleration;             // 20
    float fDeceleration;             // 24
    float fAngleAcceleration;        // 28
    uint32_t hActor;                 // 2C
};

MovementParametersFixed::MovementParametersFixed()
{
    uiRefCount = 0;
    ((void**)this)[0] = MovementParametersFixed_vftable;
    MaxRotationSpeedMult.x = -1.0f;
    MaxRotationSpeedMult.y = -1.0f;
    MaxRotationSpeedMult.z = -1.0f;
    fMaxSpeed = -1.0f;
    fAcceleration = -1.0f;
    fDeceleration = -1.0f;
    fAngleAcceleration = -1.0f;
    hActor = 0;
}
}   // namespace ns_MovementParametersFixed_ctor

// @f4 0x1409c3ca0  game/ai/movement/MovementParametersFixed.cpp:34
// The destructor of IMovementParameters: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMovementParameters {
public:
    virtual ~IMovementParameters();
};

IMovementParameters::~IMovementParameters()
{
}

// @f4 0x1409c3cc0  game/ai/movement/MovementParametersFixed.cpp:51
namespace ns_MovementParametersFixed_ctor_BSPointerHandle {

struct MovementLimits
{
    float speed;
    float acceleration;
    float turnSpeed;
    float tolerance;
};

struct MovementParameters
{
    const void* const* vtable;
    uint32_t references;
};

struct MovementParametersFixed : MovementParameters
{
    NiPoint3 destination;
    MovementLimits limits;
    uint32_t movementFlags;
};

extern const void* const MovementParametersFixed_vftable[];

MovementParametersFixed* MovementParametersFixed_ctor_BSPointerHandle(MovementParametersFixed* parameters,
                                      const uint32_t& ahActor, float afMaxSpeedC, float afAccelerationC,
                                      float afDecelerationC, const NiPoint3& arMaxRotationSpeedMultC, float afAngleAccelerationC)
{
    parameters->references = 0;
    parameters->vtable = MovementParametersFixed_vftable;
    parameters->destination = arMaxRotationSpeedMultC;
    parameters->limits.speed = afMaxSpeedC;
    parameters->limits.acceleration = afAccelerationC;
    parameters->limits.turnSpeed = afDecelerationC;
    parameters->limits.tolerance = afAngleAccelerationC;
    parameters->movementFlags = ahActor;
    return parameters;
}
}   // namespace ns_MovementParametersFixed_ctor_BSPointerHandle

// @f4 0x1409c3d20  game/ai/movement/MovementParametersFixed.cpp:64
namespace ns_MovementParametersFixed_GetMaxSpeed {
// Looks the form up by its id and stores it in the out pointer.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(uint32_t* key, void** object);

// Measures the target sub-object at the given parameter.  src: reasoned name
extern "C" float IMovementState_NormalizeSpeed(void* target, float parameter);

// The value reported when the form is missing.  src: reasoned name
extern "C" const float real_3f800000;

// The reference header every form carries at +0x20: the deleting virtual and the
// reference count.  src: reasoned name (shared release code)
struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();
    long m_uiRefCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A form as the handle resolver returns it.  src: reasoned name
struct FormRef {
    char pad00[0x20];
    NiRefObject header;  // +0x20
    char pad30[0x128 - 0x30];
    char target;              // +0x128
};

// The holder: the lookup key and the parameter handed to the measurement.
struct MovementParametersFixed {
    char pad1c[0x1c];
    float fMaxSpeed;  // +0x1c
    char pad20[0x2c - 0x20];
    uint32_t hActor;     // +0x2c
};

// Measures the found form and drops the temporary reference.
float MovementParametersFixed_GetMaxSpeed(MovementParametersFixed* self)
{
    FormRef* resolved = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&self->hActor, (void**)&resolved);

    FormRef* form = resolved;

    if (form != 0) {
        float value = IMovementState_NormalizeSpeed(&form->target, self->fMaxSpeed);
        form->header.Release();
        return value;
    }

    return real_3f800000;
}
}   // namespace ns_MovementParametersFixed_GetMaxSpeed

// @f4 0x1409c3db0  game/ai/movement/MovementParametersFixed.cpp:75
namespace ns_MovementParametersFixed_GetAcceleration {
extern float real_40000000;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float MovementParametersFixed_GetAcceleration()
{
    return real_40000000;
}
}   // namespace ns_MovementParametersFixed_GetAcceleration

// @f4 0x1409c3dc0  game/ai/movement/MovementParametersFixed.cpp:80
extern float real_40000000;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float MovementParametersFixed_GetDeceleration()
{
    return real_40000000;
}

// @f4 0x1409c3dd0  game/ai/movement/MovementParametersFixed.cpp:85
// src: REASONED copies the observed fields in order.
void CopyDword10To0And14To4And18To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[4];
    dest[1] = src[5];
    dest[2] = src[6];
}

// @f4 0x1409c3df0  game/ai/movement/MovementParametersFixed.cpp:90
namespace ns_MovementParametersFixed_GetAngleAcceleration {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* self, void** out);
extern "C" float IMovementState_NormalizeAngleAcceleration(void* self, float a);
extern "C" float real_3f800000;

struct MovementParametersFixed {
    uint8_t unk00[0x28];
    float fAngleAcceleration;
    uint8_t unk2c[0x4];
};

extern "C" float MovementParametersFixed_GetAngleAcceleration(MovementParametersFixed* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&self->unk2c, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        float r = IMovementState_NormalizeAngleAcceleration(reinterpret_cast<uint8_t*>(ptr) + 0x128, self->fAngleAcceleration);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return real_3f800000;
}
}   // namespace ns_MovementParametersFixed_GetAngleAcceleration

// @f4 0x1409c3e90  game/ai/movement/MovementParametersFixed.cpp:109
extern int MovementParametersFixed_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementParametersFixed_GetType()
{
    if (MovementParametersFixed_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementParametersFixed_GetClassType_icrc, "MovementParametersFixed", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementParametersFixed_GetClassType_icrc;
}

// @f4 0x1409c3ed0  game/ai/movement/MovementParametersFixed.cpp:115
namespace ns_MovementParametersFixed_Write {
// The fixed movement parameters written out to a stream.  src: RTTI
struct MovementParametersFixed {
    char pad00[0x10];
    float MaxRotationSpeedMult_x;   // +0x10
    float MaxRotationSpeedMult_y;   // +0x14
    float MaxRotationSpeedMult_z;   // +0x18
    float fMaxSpeed;   // +0x1c
    float fAcceleration;   // +0x20
    float fDeceleration;   // +0x24
    float fAngleAcceleration;   // +0x28
};

// The stream the parameters are written to.  src: reasoned name
class BSPathingStreamWrite {
public:
    virtual void Unused();
    virtual void Write(float value);
};

// Writes the movement parameters in their on-disk order.  src: reasoned name
void MovementParametersFixed_Write(const MovementParametersFixed* self, BSPathingStreamWrite& arStream)
{
    arStream.Write(self->fMaxSpeed);
    arStream.Write(self->fAcceleration);
    arStream.Write(self->fDeceleration);
    arStream.Write(self->MaxRotationSpeedMult_x);
    arStream.Write(self->MaxRotationSpeedMult_y);
    arStream.Write(self->MaxRotationSpeedMult_z);
    arStream.Write(self->fAngleAcceleration);
}
}   // namespace ns_MovementParametersFixed_Write

// @f4 0x1409c4070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementParametersFixed_lambda_28812ad4_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool MovementParametersFixed_lambda_28812ad4_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_MovementParametersFixed_lambda_28812ad4_operator_call

// @f4 0x1409c40f0  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool MovementParametersFixed_lambda_ff5bd5f3_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x1409c4180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementParametersFixed_lambda_b2c37769_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MovementParametersFixed_lambda_b2c37769_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementParametersFixed_lambda_b2c37769_operator_call

// @f4 0x1409c41a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool MovementParametersFixed_lambda_b2c37769_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}

// @f4 0x1409c41f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementParametersFixed_lambda_6ddd36ca_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MovementParametersFixed_lambda_6ddd36ca_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_MovementParametersFixed_lambda_6ddd36ca_operator_call

// @f4 0x1409c4240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementParametersFixed_lambda_6ddd36ca_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementParametersFixed_lambda_6ddd36ca_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MovementParametersFixed_lambda_6ddd36ca_helper_func_cdecl

// @f4 0x1409c42a0
namespace ns_MovementParametersFixed_scalar_deleting_dtor {
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
    IMovementParameters* MovementParametersFixed_scalar_deleting_dtor(uint32_t deleteFlags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

IMovementParameters* IMovementParameters::MovementParametersFixed_scalar_deleting_dtor(uint32_t deleteFlags)
{
    IMovementParameters::~IMovementParameters();
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_MovementParametersFixed_scalar_deleting_dtor

// @f4 0x1409c42f0  game/ai/movement/MovementParametersFixed.h:109
extern int MovementParametersFixed_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementParametersFixed_GetClassType()
{
    if (MovementParametersFixed_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementParametersFixed_GetClassType_icrc, "MovementParametersFixed", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementParametersFixed_GetClassType_icrc;
}

// @f4 0x142a73be0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementParametersFixed {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementParametersFixed();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementParametersFixed() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementParametersFixed);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementParametersFixed

// @f4 0x142a73c10  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementParametersFixed()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a73c20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementParametersFixed {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementParametersFixed;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementParametersFixed()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementParametersFixed);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementParametersFixed

// @f4 0x142a73c30  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementParametersFixed;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementParametersFixed()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementParametersFixed);
}

// @f4 0x142a73c40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementParametersFixed {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementParametersFixed;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementParametersFixed()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementParametersFixed);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementParametersFixed

// @f4 0x142a73c50  bscore/bscoremath.h:47
extern float DEG_1_MovementParametersFixed;
extern float real_41700000;
extern float DEG_15_MovementParametersFixed;

void init_DEG_15_MovementParametersFixed()
{
	DEG_15_MovementParametersFixed = real_41700000 * DEG_1_MovementParametersFixed;
}

// @f4 0x142a73c70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementParametersFixed {
extern float DEG_TO_RAD_MovementParametersFixed;
extern float DEG_1_MovementParametersFixed;

void init_DEG_1_MovementParametersFixed()
{
    DEG_1_MovementParametersFixed = DEG_TO_RAD_MovementParametersFixed;
}
}   // namespace ns_init_DEG_1_MovementParametersFixed

// @f4 0x142a73c90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MovementParametersFixed[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementParametersFixed()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MovementParametersFixed, 0);
}

// @f4 0x142a73ca0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementParametersFixed {
extern float fHk2BSScaleSC_MovementParametersFixed;
extern float fBS2HkScaleSC_MovementParametersFixed;

float init_bhkConvert_fBS2HkScaleSC_MovementParametersFixed()
{
    fBS2HkScaleSC_MovementParametersFixed = 1.0f / fHk2BSScaleSC_MovementParametersFixed;
    return 1.0f / fHk2BSScaleSC_MovementParametersFixed;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementParametersFixed

// @f4 0x142a73cc0  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementParametersFixed;
extern float fMaxAngleToConsiderForwardC_MovementParametersFixed;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementParametersFixed()
{
    fMaxAngleToConsiderForwardC_MovementParametersFixed = DEG_15_MovementParametersFixed;
}

// @f4 0x142a73ce0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementParametersFixed {
extern float DEG_1_MovementParametersFixed;
extern float fSmallAngleS_MovementParametersFixed;

void init_Movement_Constants_fSmallAngleS_MovementParametersFixed()
{
    fSmallAngleS_MovementParametersFixed = DEG_1_MovementParametersFixed;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementParametersFixed

// @f4 0x142a73d00  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementParametersFixed;
extern float fSmallAngleSpeedS_MovementParametersFixed;

void init_Movement_Constants_fSmallAngleSpeedS_MovementParametersFixed()
{
    fSmallAngleSpeedS_MovementParametersFixed = DEG_1_MovementParametersFixed;
}

// @f4 0x142a73d20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementParametersFixed {
extern float fBS2HkScaleSC_MovementParametersFixed;
extern float vBS2HkScaleSC_MovementParametersFixed;
extern float vBS2HkScaleSC_m128_f32_1_MovementParametersFixed;
extern float vBS2HkScaleSC_m128_f32_2_MovementParametersFixed;

void init_bhkConvert_vBS2HkScaleSC_MovementParametersFixed()
{
	vBS2HkScaleSC_MovementParametersFixed = fBS2HkScaleSC_MovementParametersFixed;
	vBS2HkScaleSC_m128_f32_1_MovementParametersFixed = fBS2HkScaleSC_MovementParametersFixed;
	vBS2HkScaleSC_m128_f32_2_MovementParametersFixed = fBS2HkScaleSC_MovementParametersFixed;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementParametersFixed

// @f4 0x142a73d50  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_MovementParametersFixed;
extern float vHk2BSScaleSC_MovementParametersFixed;
extern float vHk2BSScaleSC_m128_f32_1_MovementParametersFixed;
extern float vHk2BSScaleSC_m128_f32_2_MovementParametersFixed;

void init_bhkConvert_vHk2BSScaleSC_MovementParametersFixed()
{
	vHk2BSScaleSC_MovementParametersFixed = fHk2BSScaleSC_MovementParametersFixed;
	vHk2BSScaleSC_m128_f32_1_MovementParametersFixed = fHk2BSScaleSC_MovementParametersFixed;
	vHk2BSScaleSC_m128_f32_2_MovementParametersFixed = fHk2BSScaleSC_MovementParametersFixed;
}

// @f4 0x142bc61c0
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

// @f4 0x142bc6220
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementParametersFixed()
{
}

// @f4 0x142bc6230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementParametersFixed {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementParametersFixed()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementParametersFixed

// @f4 0x142bc6240
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementParametersFixed()
{
}

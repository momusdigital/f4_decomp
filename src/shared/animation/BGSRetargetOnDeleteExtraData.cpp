// Functions of shared/animation/BGSRetargetOnDeleteExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "shared/ManagedObject.h"
#include "fields/BGSRetargetOnDeleteExtraData.h"

// @f4 0x1400371b0  shared/animation/BGSRetargetOnDeleteExtraData.cpp:17
namespace ns_BGSRetargetOnDeleteExtraData_ctor {
extern "C" void NiExtraData_ctor(void* a);

class BGSRetargetOnDeleteExtraData {
public:
    virtual void dummy() {}
    char pad[0x1d];
};

BGSRetargetOnDeleteExtraData* BGSRetargetOnDeleteExtraData_ctor(BGSRetargetOnDeleteExtraData* self, uint32_t* arhObjectToRetarget)
{
    NiExtraData_ctor(self);
    self->BGSRetargetOnDeleteExtraData::BGSRetargetOnDeleteExtraData();
    ((fields::BGSRetargetOnDeleteExtraData *)self)->hObjectToRetarget_iBits = *arhObjectToRetarget;
    *(uint8_t *)&((fields::BGSRetargetOnDeleteExtraData *)self)->bShouldRetarget = 1;
    return self;
}
}   // namespace ns_BGSRetargetOnDeleteExtraData_ctor

// @f4 0x140037270  shared/animation/BGSRetargetOnDeleteExtraData.cpp:33
// Always false (a trivial override).
bool BGSRetargetOnDeleteExtraData_IsStreamable()
{
    return false;
}

// @f4 0x140037280  shared/animation/BGSRetargetOnDeleteExtraData.cpp:39
// Always false (a trivial override).
bool BGSRetargetOnDeleteExtraData_IsCloneable()
{
    return false;
}

// @f4 0x140037290  shared/animation/BGSRetargetOnDeleteExtraData.cpp:44
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1C;
};

void BGSRetargetOnDeleteExtraData_SkipRetarget(UnkObject* self) {
    self->unk1C = 0;
}

// @f4 0x1400372a0  bsmain/BSQueuedResourceCollection.h:216
// Copies one 32-bit value into another and hands back the destination.
uint32_t* BGSRetargetOnDeleteExtraData_lambda_2e980f48_ctor(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}

// @f4 0x1400372b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRetargetOnDeleteExtraData_lambda_2e980f48_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSRetargetOnDeleteExtraData_lambda_2e980f48_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSRetargetOnDeleteExtraData_lambda_2e980f48_operator_call

// @f4 0x140037330  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRetargetOnDeleteExtraData_lambda_82cea1b7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSRetargetOnDeleteExtraData_lambda_82cea1b7_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSRetargetOnDeleteExtraData_lambda_82cea1b7_operator_call

// @f4 0x1400373c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRetargetOnDeleteExtraData_lambda_592140a0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSRetargetOnDeleteExtraData_lambda_592140a0_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSRetargetOnDeleteExtraData_lambda_592140a0_operator_call

// @f4 0x140037410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRetargetOnDeleteExtraData_lambda_592140a0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSRetargetOnDeleteExtraData_lambda_592140a0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSRetargetOnDeleteExtraData_lambda_592140a0_helper_func_cdecl

// @f4 0x140037490  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRetargetOnDeleteExtraData_lambda_f082f16a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSRetargetOnDeleteExtraData_lambda_f082f16a_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSRetargetOnDeleteExtraData_lambda_f082f16a_operator_call

// @f4 0x1400374b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRetargetOnDeleteExtraData_lambda_f082f16a_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSRetargetOnDeleteExtraData_lambda_f082f16a_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSRetargetOnDeleteExtraData_lambda_f082f16a_helper_func_cdecl

// @f4 0x1400374e0
namespace ns_BGSRetargetOnDeleteExtraData_scalar_deleting_dtor {
class BGSRetargetOnDeleteExtraData {
public:
    void* BGSRetargetOnDeleteExtraData_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSRetargetOnDeleteExtraData_dtor(void* object);

void* BGSRetargetOnDeleteExtraData::BGSRetargetOnDeleteExtraData_scalar_deleting_dtor(unsigned int flags)
{
    BGSRetargetOnDeleteExtraData_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSRetargetOnDeleteExtraData_scalar_deleting_dtor

// @f4 0x140037540  gamebryo/corelibs/nimain/NiExtraData.h:36
extern uint8_t NiExtraData_ms_RTTI[];

// Returns the address of a static object.
void* NiExtraData_GetRTTI()
{
    return NiExtraData_ms_RTTI;
}

// @f4 0x140037550  gamebryo/corelibs/nimain/NiObject.h:152
// Default for slot 22 of the NiObject vtable (shared by many Ni classes that do not override it):
// returns a null result.
// Real name unknown: the slot's name is not confirmed, so the address name is kept.
void* NiObject_IsBhkBlendCollisionObject()
{
    return 0;
}

// @f4 0x140037560  gamebryo/corelibs/nimain/NiObject.h:152
// Default for slot 24 of the NiObject vtable (shared by many Ni classes that do not override it):
// returns a null result.
// Real name unknown: the slot's name is not confirmed, so the address name is kept.
void* NiObject_IsBhkLimitedHingeConstraint()
{
    return 0;
}

// @f4 0x140037570  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsBhkNiCollisionObject {
// BGSRetargetOnDeleteExtraData virtual slot 21: returns zero. // src: RTTI (owner in pack.json)

int ReturnZero()
{
    return 0;
}
}   // namespace ns_NiObject_IsBhkNiCollisionObject

// @f4 0x140037580  gamebryo/corelibs/nimain/NiObject.h:152
// BGSRetargetOnDeleteExtraData virtual slot 23: returns zero. // src: RTTI (owner in pack.json)

int ReturnZero()
{
    return 0;
}

// @f4 0x140037590  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsDynamicTriShape {
// BGSRetargetOnDeleteExtraData virtual slot 11: returns zero. // src: RTTI (owner in pack.json)

int ReturnZero()
{
    return 0;
}
}   // namespace ns_NiObject_IsDynamicTriShape

// @f4 0x1400375a0  gamebryo/corelibs/nimain/NiObject.h:152
// Reports no inherited value for the retarget-on-delete extra data.
int NiObject_IsFadeNode() { return 0; }

// @f4 0x1400375b0  gamebryo/corelibs/nimain/NiObject.h:152
// Returns zero.
int NiObject_IsGeometry() { return 0; }

// @f4 0x1400375c0  gamebryo/corelibs/nimain/NiObject.h:152
// Returns zero.
int NiObject_IsLight() { return 0; }

// @f4 0x1400375d0  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsLinesGeom {
// src: RTTI. BGSRetargetOnDeleteExtraData is not in the shared headers yet;
// declare only the virtual this unit defines.
class BGSRetargetOnDeleteExtraData {
public:
    virtual int NiObject_IsLinesGeom();
};

// Default stub: returns zero.
int BGSRetargetOnDeleteExtraData::NiObject_IsLinesGeom()
{
    return 0;
}
}   // namespace ns_NiObject_IsLinesGeom

// @f4 0x1400375e0  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsMultiBoundNode {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot 7 of BGSRetargetOnDeleteExtraData: the data has nothing to release
// when it is deleted.
uint32_t NiObject_IsMultiBoundNode(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace ns_NiObject_IsMultiBoundNode

// @f4 0x1400375f0  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsNiGeometry {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot 14 of BGSRetargetOnDeleteExtraData: no extra data is attached to
// this object.
uint32_t NiObject_IsNiGeometry(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace ns_NiObject_IsNiGeometry

// @f4 0x140037600  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsNiTriBasedGeom {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsNiTriBasedGeom(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace ns_NiObject_IsNiTriBasedGeom

// @f4 0x140037610  gamebryo/corelibs/nimain/NiObject.h:152
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsNiTriShape(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}

// @f4 0x140037620  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsNode_BGSRetargetOnDeleteExtraData {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsNode_BGSRetargetOnDeleteExtraData(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace ns_NiObject_IsNode_BGSRetargetOnDeleteExtraData

// @f4 0x140037630  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsNode_BGSRetargetOnDeleteExtraData_2 {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsNode_BGSRetargetOnDeleteExtraData_2(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace ns_NiObject_IsNode_BGSRetargetOnDeleteExtraData_2

// @f4 0x140037640  gamebryo/corelibs/nimain/NiObject.h:152
namespace ns_NiObject_IsParticleSystem {
// Extra data that re-runs a retarget operation when it is removed.  src: RTTI (class key)
struct BGSRetargetOnDeleteExtraData;

// Virtual function slot of BGSRetargetOnDeleteExtraData: the object carries no extra data
// of this kind.
uint32_t NiObject_IsParticleSystem(BGSRetargetOnDeleteExtraData* extraData)
{
    return 0;
}
}   // namespace ns_NiObject_IsParticleSystem

// @f4 0x140037650  gamebryo/corelibs/nimain/NiObject.h:152
// Returns zero.
int NiObject_IsParticlesGeom() { return 0; }

// @f4 0x140037660  gamebryo/corelibs/nimain/NiObject.h:152
// Returns zero.
int NiObject_IsSegmentedTriShape() { return 0; }

// @f4 0x140037670  gamebryo/corelibs/nimain/NiObject.h:152
// Returns zero.
int NiObject_IsSubIndexTriShape() { return 0; }

// @f4 0x140037680  gamebryo/corelibs/nimain/NiObject.h:152
// Returns zero.
int NiObject_IsSwitchNode() { return 0; }

// @f4 0x140037690  gamebryo/corelibs/nimain/NiObject.h:152
// Returns zero.
int NiObject_IsTriShape() { return 0; }

// @f4 0x1400376a0  gamebryo/corelibs/nimain/NiObject.h:152
// Returns zero.
int NiObject_IsTriStrips() { return 0; }

// @f4 0x1400376b0  gamebryo/corelibs/nimain/NiObject.h:152
// Returns zero.
int NiObject_IsbhkNPCollisionObject() { return 0; }

// @f4 0x1400376c0  gamebryo/corelibs/nimain/NiExtraData.h:56
// Always false (a trivial override).
bool NiExtraData_KeepForExport()
{
    return false;
}

// @f4 0x1400376d0  gamebryo/corelibs/nimain/NiExtraData.h:62
class NiExtraData;

// src: RTTI and CommonLibF4 declaration order, NiExtraData::KeepForExporterOnly, slot 0x29.
extern "C" bool NiExtraData_KeepForExporterOnly(const NiExtraData*)
{
    return false;
}

// @f4 0x1429a2290  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData

// @f4 0x1429a22c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRetargetOnDeleteExtraData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRetargetOnDeleteExtraData();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRetargetOnDeleteExtraData()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRetargetOnDeleteExtraData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRetargetOnDeleteExtraData

// @f4 0x1429a22d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRetargetOnDeleteExtraData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRetargetOnDeleteExtraData();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRetargetOnDeleteExtraData()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRetargetOnDeleteExtraData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRetargetOnDeleteExtraData

// @f4 0x1429a22e0  shared/animation/BGSRetargetOnDeleteExtraData.cpp:13
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BSFixedString_ctor_char(void* object, const char* name);
int atexit_atonexit(void* destructor);

extern unsigned char BGSRetargetOnDeleteExtraData_RetargetExtraName[];
extern unsigned char atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName[];

void init_BGSRetargetOnDeleteExtraData_RetargetExtraName()
{
    BSFixedString_ctor_char(BGSRetargetOnDeleteExtraData_RetargetExtraName, "BGSRetargetOnDeleteExtra");
    atexit_atonexit(atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName);
}

// @f4 0x1429a2310  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSRetargetOnDeleteExtraData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSRetargetOnDeleteExtraData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSRetargetOnDeleteExtraData, 0);
}

// @f4 0x142b52510
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData {
// The destructor of a static array of handle entries, written out as the function the compiler generates,
// because the checker binds only placeholders: it releases the entries from the last to the first.


class BSHandleRefObject  // src: RTTI
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;  // low 10 bits: references; bit 10: a handle is active
};

class HandleEntry
{
public:
    ~HandleEntry()
    {
        BSHandleRefObject* released = object;
        if (released && (_InterlockedDecrement(&released->refCount) & 0x3FF) == 0)
            released->DeleteThis();
    }

    unsigned int bits;
    unsigned char unknown004[4];
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData()
{
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries + 0x200000;
    for (int count = 0x1FFFFF; count >= 0; --count)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRetargetOnDeleteExtraData

// @f4 0x142b52570
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRetargetOnDeleteExtraData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRetargetOnDeleteExtraData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRetargetOnDeleteExtraData

// @f4 0x142b52580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRetargetOnDeleteExtraData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRetargetOnDeleteExtraData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRetargetOnDeleteExtraData

// @f4 0x142b52590
namespace ns_atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRetargetOnDeleteExtraData_RetargetExtraName;
void BSFixedString_dtor(void *object);

void atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName() { BSFixedString_dtor(&BGSRetargetOnDeleteExtraData_RetargetExtraName); }
}   // namespace ns_atexit_BGSRetargetOnDeleteExtraData_RetargetExtraName

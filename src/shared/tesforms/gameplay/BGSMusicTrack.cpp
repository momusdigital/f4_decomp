// Functions of shared/tesforms/gameplay/BGSMusicTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PolymorphicObject.h"
#include "TESObjectREFR.h"

// @f4 0x1404ba100  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMusicTrack_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMusicTrack_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMusicTrack_lambda_3917b636_operator_call

// @f4 0x1404ba150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMusicTrack_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSMusicTrack_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSMusicTrack_lambda_4b841932_operator_call

// @f4 0x1404ba1a0  shared/tesforms/gameplay/BGSMusicTrack.cpp:45
namespace ns_BGSMusicTrack_TestCanPlay {
// Tells whether the music track may play: true without conditions; else its conditions evaluated on the player,
// false when there is no player.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;   // PlayerCharacter::singleton (src: CommonLibF4 PlayerCharacter.h, id 303410)

class PlayerCharacter
{
public:
    static PlayerCharacter* GetSingleton() { return pPlayer_2; }   // src: CommonLibF4 PlayerCharacter.h
};

class TESCondition
{
public:
    bool IsTrue(PlayerCharacter* actionRef, PlayerCharacter* targetRef);   // TESCondition::IsTrue (src: CommonLibF4 id 1275731)
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack
{
public:
    bool TestCanPlay();

    unsigned char unknown000[0x10];
    TESCondition* conditions;
};

bool BGSMusicTrack::TestCanPlay()
{
    if (conditions)
    {
        PlayerCharacter* player = PlayerCharacter::GetSingleton();
        if (player)
            return conditions->IsTrue(player, player);
        return false;
    }
    return true;
}
}   // namespace ns_BGSMusicTrack_TestCanPlay

// @f4 0x1404ba1d0  shared/tesforms/gameplay/BGSMusicTrack.cpp:33
struct RC { virtual ~RC(); unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct BGSMusicTrack : RC { virtual ~BGSMusicTrack(); void* m10; BGSMusicTrack(); };
// src: RTTI
BGSMusicTrack::BGSMusicTrack() : m10(0) {}

// @f4 0x1404ba1f0  shared/tesforms/gameplay/BGSMusicTrack.cpp:38
namespace ns_BGSMusicTrack_dtor {
struct BGSMusicTrack;

struct BGSMusicTrack
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 pConditions;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSMusicTrack_vftable[];
extern void* BSIMusicTrack_vftable[];
void TESCondition_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

void BGSMusicTrack_dtor(BGSMusicTrack* apThis)
{
	unsigned __int64 u102 = apThis->pConditions;
	apThis->pVtable = BGSMusicTrack_vftable;
	if (u102)
	{
	TESCondition_dtor(u102);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u102, false);
	apThis->pVtable = BSIMusicTrack_vftable;
	return;
	}
	apThis->pVtable = BSIMusicTrack_vftable;
}
}   // namespace ns_BGSMusicTrack_dtor

// @f4 0x1404ba280  shared/tesforms/gameplay/BGSMusicTrack.cpp:64
struct Part;
void TESCondition_InitItem(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSMusicTrack_InitItem();
};

// Hands the part on when there is one.
void Owner::BGSMusicTrack_InitItem()
{
    if (part)
        TESCondition_InitItem(part);
}

// @f4 0x1404ba2a0  shared/tesforms/gameplay/BGSMusicTrack.cpp:73
bool BGSMusicTrack_IsConditionChunk(void*, uint32_t value2)
{
    return value2 == 0x43544943;
}

// @f4 0x1404ba2b0  shared/tesforms/gameplay/BGSMusicTrack.cpp:80
namespace ns_BGSMusicTrack_LoadConditions {
struct BGSMusicTrack;

struct BGSMusicTrack
{
	char pad00[0x10];
	unsigned __int64 pConditions;
    void LoadConditions(unsigned __int64 auiArg1);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void TESCondition_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 TESCondition_ctor(unsigned __int64);
void TESCondition_LoadCompact(unsigned __int64, unsigned __int64);

void BGSMusicTrack::LoadConditions(unsigned __int64 apFile)
{
	unsigned __int64 u102 = pConditions;
	if (u102)
	{
	TESCondition_dtor(u102);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u102, false);
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r4 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(8, 0, false);
	unsigned __int64 v1;
	v1 = r4;
	if (r4)
	{
	unsigned __int64 r5 = TESCondition_ctor(r4);
	v1 = r5;
	}
	pConditions = v1;
	TESCondition_LoadCompact(v1, apFile);
}
}   // namespace ns_BGSMusicTrack_LoadConditions

// @f4 0x1404ba380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMusicTrack_lambda_766b035d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMusicTrack_lambda_766b035d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMusicTrack_lambda_766b035d_operator_call

// @f4 0x1404ba400  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMusicTrack_lambda_7f5159c2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1404ba490  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMusicTrack_lambda_a4c23fed_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSMusicTrack_lambda_a4c23fed_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMusicTrack_lambda_a4c23fed_operator_call

// @f4 0x1404ba4b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMusicTrack_lambda_a4c23fed_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSMusicTrack_lambda_a4c23fed_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMusicTrack_lambda_a4c23fed_helper_func_cdecl

// @f4 0x1404ba500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMusicTrack_lambda_fed41dad_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSMusicTrack_lambda_fed41dad_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSMusicTrack_lambda_fed41dad_operator_call

// @f4 0x1404ba550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMusicTrack_lambda_fed41dad_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMusicTrack_lambda_fed41dad_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSMusicTrack_lambda_fed41dad_helper_func_cdecl

// @f4 0x1404ba5e0
namespace ns_BGSMusicTrack_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMusicTrack_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMusicTrack_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMusicTrack_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSMusicTrack_scalar_deleting_dtor

// @f4 0x1404ba640
namespace ns_BSIMusicTrack_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSIMusicTrack_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSIMusicTrack_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSIMusicTrack_vftable;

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
}   // namespace ns_BSIMusicTrack_scalar_deleting_dtor

// @f4 0x1404ba690  bsmusic/BSIMusicTrack.h:77
class BSIMusicTrack;

bool BSIMusicTrack_TestCanPlay(const BSIMusicTrack*)
{
    return true;
}

// @f4 0x1429d0500  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSMusicTrack {
extern float DEG_1_BGSMusicTrack;
extern float real_41700000;
extern float DEG_15_BGSMusicTrack;

void init_DEG_15_BGSMusicTrack()
{
	DEG_15_BGSMusicTrack = real_41700000 * DEG_1_BGSMusicTrack;
}
}   // namespace ns_init_DEG_15_BGSMusicTrack

// @f4 0x1429d0520  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSMusicTrack {
extern float DEG_TO_RAD_BGSMusicTrack;
extern float DEG_1_BGSMusicTrack;

void init_DEG_1_BGSMusicTrack()
{
    DEG_1_BGSMusicTrack = DEG_TO_RAD_BGSMusicTrack;
}
}   // namespace ns_init_DEG_1_BGSMusicTrack

// @f4 0x1429d0540  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSMusicTrack[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSMusicTrack()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSMusicTrack, 0);
}

// @f4 0x1429d0550  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSMusicTrack;
extern float fBS2HkScaleSC_BGSMusicTrack;

float init_bhkConvert_fBS2HkScaleSC_BGSMusicTrack()
{
    fBS2HkScaleSC_BGSMusicTrack = 1.0f / fHk2BSScaleSC_BGSMusicTrack;
    return 1.0f / fHk2BSScaleSC_BGSMusicTrack;
}

// @f4 0x1429d0570  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSMusicTrack {
extern float DEG_15_BGSMusicTrack;
extern float fMaxAngleToConsiderForwardC_BGSMusicTrack;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSMusicTrack()
{
    fMaxAngleToConsiderForwardC_BGSMusicTrack = DEG_15_BGSMusicTrack;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSMusicTrack

// @f4 0x1429d0590  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSMusicTrack {
extern float DEG_1_BGSMusicTrack;
extern float fSmallAngleS_BGSMusicTrack;

void init_Movement_Constants_fSmallAngleS_BGSMusicTrack()
{
    fSmallAngleS_BGSMusicTrack = DEG_1_BGSMusicTrack;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSMusicTrack

// @f4 0x1429d05b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSMusicTrack {
extern float DEG_1_BGSMusicTrack;
extern float fSmallAngleSpeedS_BGSMusicTrack;

void init_Movement_Constants_fSmallAngleSpeedS_BGSMusicTrack()
{
    fSmallAngleSpeedS_BGSMusicTrack = DEG_1_BGSMusicTrack;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSMusicTrack

// @f4 0x1429d05d0  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_BGSMusicTrack;
extern "C" float vBS2HkScaleSC_BGSMusicTrack;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSMusicTrack;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSMusicTrack;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSMusicTrack()
{
    float v = fBS2HkScaleSC_BGSMusicTrack;
    vBS2HkScaleSC_BGSMusicTrack = v;
    vBS2HkScaleSC_m128_f32_1_BGSMusicTrack = v;
    vBS2HkScaleSC_m128_f32_2_BGSMusicTrack = v;
}

// @f4 0x1429d0600  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSMusicTrack {
extern "C" float fHk2BSScaleSC_BGSMusicTrack;
extern "C" float vHk2BSScaleSC_BGSMusicTrack;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSMusicTrack;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSMusicTrack;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSMusicTrack()
{
    float v = fHk2BSScaleSC_BGSMusicTrack;
    vHk2BSScaleSC_BGSMusicTrack = v;
    vHk2BSScaleSC_m128_f32_1_BGSMusicTrack = v;
    vHk2BSScaleSC_m128_f32_2_BGSMusicTrack = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSMusicTrack

// @f4 0x142b6bd90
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

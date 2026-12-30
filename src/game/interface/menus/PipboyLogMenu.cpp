// Functions of game/interface/menus/PipboyLogMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/VtableObject.h"

// @f4 0x140b84c90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyLogMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyLogMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyLogMenu_lambda_3917b636_operator_call

// @f4 0x140b84ce0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyLogMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyLogMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyLogMenu_lambda_4b841932_operator_call

// @f4 0x140b84d30  game/interface/menus/PipboyLogMenu.cpp:30
extern char PipboyLogMenu_vftable;

void PipboySubMenu_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PipboyLogMenu_ctor(VtableObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &PipboyLogMenu_vftable;
    return object;
}

// @f4 0x140b853c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyLogMenu_lambda_01b6d189_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyLogMenu_lambda_01b6d189_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyLogMenu_lambda_01b6d189_operator_call

// @f4 0x140b85440  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyLogMenu_lambda_16c482ca_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyLogMenu_lambda_16c482ca_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyLogMenu_lambda_16c482ca_operator_call

// @f4 0x140b854d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyLogMenu_lambda_cc9d5988_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyLogMenu_lambda_cc9d5988_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyLogMenu_lambda_cc9d5988_operator_call

// @f4 0x140b854f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyLogMenu_lambda_cc9d5988_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyLogMenu_lambda_cc9d5988_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyLogMenu_lambda_cc9d5988_helper_func_cdecl

// @f4 0x140b85540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyLogMenu_lambda_fb4a753c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyLogMenu_lambda_fb4a753c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyLogMenu_lambda_fb4a753c_operator_call

// @f4 0x140b85590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyLogMenu_lambda_fb4a753c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyLogMenu_lambda_fb4a753c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyLogMenu_lambda_fb4a753c_helper_func_cdecl

// @f4 0x140b85640  game/interface/PipboyObject.h:114
namespace ns_PipboyObject_GetMember_PipboyArray_PipboyLogMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyArray_PipboyLogMenu

// @f4 0x140b856d0  game/interface/PipboyObject.h:138
namespace ns_PipboyObject_GetPrimitiveMember_int_PipboyLogMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_int_PipboyLogMenu

// @f4 0x140b85760  game/interface/PipboyObject.h:138
namespace ns_PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyLogMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyLogMenu

// @f4 0x140b85840  game/interface/PipboyPrimitiveValue.h:111
void BSFixedStringCS_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_BSFixedStringCS_operator_cast_BSFixedStringCS(char* arg0, char* arg1)
{
    BSFixedStringCS_ctor_2(arg1, (arg0 + 0x18));
    return arg1;
}

// @f4 0x140b85860
namespace ns_BSTEventSink_PipboyValueChangedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PipboyValueChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PipboyValueChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PipboyValueChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PipboyValueChangedEvent_scalar_deleting_dtor

// @f4 0x140b858b0
namespace ns_PipboyLogMenu_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyLogMenu@@)
class PipboyLogMenu : public PipboySubMenu {
public:
    virtual ~PipboyLogMenu() {}
};

// src: RTTI (slot 0 of PipboyLogMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyLogMenu* object, unsigned int flags)
{
    object->PipboyLogMenu::~PipboyLogMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyLogMenu_scalar_deleting_dtor

// @f4 0x142a86f00  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyLogMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyLogMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyLogMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyLogMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyLogMenu

// @f4 0x142a86f30  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyLogMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a86f40  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a86f90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogMenu

// @f4 0x142a86fa0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogMenu

// @f4 0x142a86fb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyLogMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyLogMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyLogMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyLogMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyLogMenu

// @f4 0x142a86fc0  bscore/bscoremath.h:47
extern float DEG_1_PipboyLogMenu;
extern float DEG_15_PipboyLogMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyLogMenu()
{
    DEG_15_PipboyLogMenu = DEG_1_PipboyLogMenu * 15.0f;
}

// @f4 0x142a86fe0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyLogMenu {
extern float DEG_TO_RAD_PipboyLogMenu;
extern float DEG_1_PipboyLogMenu;

void init_DEG_1_PipboyLogMenu()
{
    DEG_1_PipboyLogMenu = DEG_TO_RAD_PipboyLogMenu;
}
}   // namespace ns_init_DEG_1_PipboyLogMenu

// @f4 0x142a87000  bsanimation/BSSubGraphDataTypes.h:71
extern char EmptyIdentifierSC_PipboyLogMenu;
void SubgraphIdentifier_ctor_uint64(void *object, int value);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyLogMenu() { SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_PipboyLogMenu, 0); }

// @f4 0x142a87010  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyLogMenu {
extern float fHk2BSScaleSC_PipboyLogMenu;
extern float fBS2HkScaleSC_PipboyLogMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyLogMenu()
{
    fBS2HkScaleSC_PipboyLogMenu = 1.0f / fHk2BSScaleSC_PipboyLogMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyLogMenu

// @f4 0x142a87030  bspathfinding/MovementDefines.h:247
extern float DEG_15_PipboyLogMenu;
extern float fMaxAngleToConsiderForwardC_PipboyLogMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyLogMenu()
{
    fMaxAngleToConsiderForwardC_PipboyLogMenu = DEG_15_PipboyLogMenu;
}

// @f4 0x142a87050  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyLogMenu {
extern float DEG_1_PipboyLogMenu;
extern float fSmallAngleS_PipboyLogMenu;

void init_Movement_Constants_fSmallAngleS_PipboyLogMenu()
{
    fSmallAngleS_PipboyLogMenu = DEG_1_PipboyLogMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyLogMenu

// @f4 0x142a87070  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyLogMenu {
extern float DEG_1_PipboyLogMenu;
extern float fSmallAngleSpeedS_PipboyLogMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyLogMenu()
{
    fSmallAngleSpeedS_PipboyLogMenu = DEG_1_PipboyLogMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyLogMenu

// @f4 0x142a87090  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyLogMenu {
extern float fBS2HkScaleSC_PipboyLogMenu;
extern float vBS2HkScaleSC_PipboyLogMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboyLogMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboyLogMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyLogMenu()
{
    vBS2HkScaleSC_PipboyLogMenu = fBS2HkScaleSC_PipboyLogMenu;
    vBS2HkScaleSC_m128_f32_1_PipboyLogMenu = fBS2HkScaleSC_PipboyLogMenu;
    vBS2HkScaleSC_m128_f32_2_PipboyLogMenu = fBS2HkScaleSC_PipboyLogMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyLogMenu

// @f4 0x142a870c0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_PipboyLogMenu;
extern float vHk2BSScaleSC_PipboyLogMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyLogMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyLogMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyLogMenu()
{
    vHk2BSScaleSC_PipboyLogMenu = fHk2BSScaleSC_PipboyLogMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyLogMenu = fHk2BSScaleSC_PipboyLogMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyLogMenu = fHk2BSScaleSC_PipboyLogMenu;
}

// @f4 0x142bce610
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

// @f4 0x142bce670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyLogMenu

// @f4 0x142bce680
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyLogMenu

// @f4 0x142bce690
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyLogMenu()
{
}

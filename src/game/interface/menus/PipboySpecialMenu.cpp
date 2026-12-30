// Functions of game/interface/menus/PipboySpecialMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ConstructedObject.h"
#include "shared/ManagedObject.h"

// @f4 0x140b9daf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboySpecialMenu_lambda_3917b636_operator_call {
struct ResourceEntry;
struct ResourceQueue;

struct ResourceCache
{
    ResourceQueue* Queue()
    {
        return reinterpret_cast<ResourceQueue*>(reinterpret_cast<unsigned char*>(this) + 0x200);
    }
};

extern ResourceCache* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(ResourceQueue* queue, ResourceEntry* entry, uint32_t priority);

struct ResourceVisitor
{
    uint32_t priority;

    bool PipboySpecialMenu_lambda_3917b636_operator_call(ResourceEntry* const& entry) const;
};

bool ResourceVisitor::PipboySpecialMenu_lambda_3917b636_operator_call(ResourceEntry* const& aHandle) const
{
    if (aHandle)
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->Queue(), aHandle, priority);
    return false;
}
}   // namespace ns_PipboySpecialMenu_lambda_3917b636_operator_call

// @f4 0x140b9db40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySpecialMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboySpecialMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboySpecialMenu_lambda_4b841932_operator_call

// @f4 0x140b9db90  game/interface/menus/PipboySpecialMenu.cpp:29
// Base constructor of the object.
void PipboySubMenu_ctor(ConstructedObject* object);

extern const char PipboySpecialMenu_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* PipboySpecialMenu_ctor(ConstructedObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &PipboySpecialMenu_vftable;
    return object;
}

// @f4 0x140b9e150  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboySpecialMenu_lambda_a14ac271_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboySpecialMenu_lambda_a14ac271_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboySpecialMenu_lambda_a14ac271_operator_call

// @f4 0x140b9e1d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboySpecialMenu_lambda_532d518a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboySpecialMenu_lambda_532d518a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboySpecialMenu_lambda_532d518a_operator_call

// @f4 0x140b9e260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySpecialMenu_lambda_1cca686d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboySpecialMenu_lambda_1cca686d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboySpecialMenu_lambda_1cca686d_operator_call

// @f4 0x140b9e280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySpecialMenu_lambda_1cca686d_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboySpecialMenu_lambda_1cca686d_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboySpecialMenu_lambda_1cca686d_helper_func_cdecl

// @f4 0x140b9e2d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySpecialMenu_lambda_1b68f48c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboySpecialMenu_lambda_1b68f48c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboySpecialMenu_lambda_1b68f48c_operator_call

// @f4 0x140b9e320  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboySpecialMenu_lambda_1b68f48c_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140b9e380  game/interface/PipboySpecialData.h:76
extern "C" uint32_t PipboyArray_GetSize(const void* obj);
extern "C" void PipboySpecialMenu_lambda_6d65ffce_operator_call(void* self, void* item);

struct ObjectWithValue28 {
    uint64_t unk00[20];
    void* unkA0;
};

struct SubObject {
    uint64_t unk00[3];
    void** unk18;
};

extern "C" void PipboySpecialData_ForEachSpecial_lambda_6d65ffce(ObjectWithValue28* self, void* arFunc)
{
    uint32_t count = PipboyArray_GetSize(self->unkA0);
    uint32_t i = 0;
    if (count != 0) {
        do {
            SubObject* obj = static_cast<SubObject*>(self->unkA0);
            void* item = obj->unk18[i];
            PipboySpecialMenu_lambda_6d65ffce_operator_call(arFunc, item);
            ++i;
        } while (i < PipboyArray_GetSize(self->unkA0));
    }
}

// @f4 0x140b9e3f0  game/interface/PipboyObject.h:126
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
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}

// @f4 0x140b9e480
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

// src: RTTI (.?AVPipboySpecialMenu@@)
class PipboySpecialMenu : public PipboySubMenu {
public:
    virtual ~PipboySpecialMenu() {}
};

// src: RTTI (slot 0 of PipboySpecialMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboySpecialMenu* object, unsigned int flags)
{
    object->PipboySpecialMenu::~PipboySpecialMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x142a89400  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialMenu

// @f4 0x142a89430  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboySpecialMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a89440  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a89490  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialMenu

// @f4 0x142a894a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialMenu

// @f4 0x142a894b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialMenu

// @f4 0x142a894c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboySpecialMenu {
extern float DEG_1_PipboySpecialMenu;
extern float DEG_15_PipboySpecialMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboySpecialMenu()
{
    DEG_15_PipboySpecialMenu = DEG_1_PipboySpecialMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboySpecialMenu

// @f4 0x142a894e0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PipboySpecialMenu;
extern float DEG_1_PipboySpecialMenu;

void init_DEG_1_PipboySpecialMenu()
{
    DEG_1_PipboySpecialMenu = DEG_TO_RAD_PipboySpecialMenu;
}

// @f4 0x142a89500  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboySpecialMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboySpecialMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboySpecialMenu, 0);
}

// @f4 0x142a89510  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboySpecialMenu {
extern float fHk2BSScaleSC_PipboySpecialMenu;
extern float fBS2HkScaleSC_PipboySpecialMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboySpecialMenu()
{
    fBS2HkScaleSC_PipboySpecialMenu = 1.0f / fHk2BSScaleSC_PipboySpecialMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboySpecialMenu

// @f4 0x142a89530  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboySpecialMenu {
extern float DEG_15_PipboySpecialMenu;
extern float fMaxAngleToConsiderForwardC_PipboySpecialMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboySpecialMenu()
{
    fMaxAngleToConsiderForwardC_PipboySpecialMenu = DEG_15_PipboySpecialMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboySpecialMenu

// @f4 0x142a89550  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboySpecialMenu {
extern float DEG_1_PipboySpecialMenu;
extern float fSmallAngleS_PipboySpecialMenu;

void init_Movement_Constants_fSmallAngleS_PipboySpecialMenu()
{
    fSmallAngleS_PipboySpecialMenu = DEG_1_PipboySpecialMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboySpecialMenu

// @f4 0x142a89570  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboySpecialMenu {
extern float DEG_1_PipboySpecialMenu;
extern float fSmallAngleSpeedS_PipboySpecialMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboySpecialMenu()
{
    fSmallAngleSpeedS_PipboySpecialMenu = DEG_1_PipboySpecialMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboySpecialMenu

// @f4 0x142a89590  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboySpecialMenu {
extern float fBS2HkScaleSC_PipboySpecialMenu;
extern float vBS2HkScaleSC_PipboySpecialMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboySpecialMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboySpecialMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboySpecialMenu()
{
    vBS2HkScaleSC_PipboySpecialMenu = fBS2HkScaleSC_PipboySpecialMenu;
    vBS2HkScaleSC_m128_f32_1_PipboySpecialMenu = fBS2HkScaleSC_PipboySpecialMenu;
    vBS2HkScaleSC_m128_f32_2_PipboySpecialMenu = fBS2HkScaleSC_PipboySpecialMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboySpecialMenu

// @f4 0x142a895c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboySpecialMenu {
extern float fHk2BSScaleSC_PipboySpecialMenu;
extern float vHk2BSScaleSC_PipboySpecialMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboySpecialMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboySpecialMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboySpecialMenu()
{
    vHk2BSScaleSC_PipboySpecialMenu = fHk2BSScaleSC_PipboySpecialMenu;
    vHk2BSScaleSC_m128_f32_1_PipboySpecialMenu = fHk2BSScaleSC_PipboySpecialMenu;
    vHk2BSScaleSC_m128_f32_2_PipboySpecialMenu = fHk2BSScaleSC_PipboySpecialMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboySpecialMenu

// @f4 0x142bcf7a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialMenu {
extern unsigned char BSTSingletonSDMBase_pinstanceS_Pathing[];

typedef void (*CleanupFn)(int*);
typedef int* EntryPair[2];

// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries' // src: PDB 1.10.155
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialMenu()
{
    int count = 0x1FFFFF;
    EntryPair* entry = (EntryPair*)BSTSingletonSDMBase_pinstanceS_Pathing;
    do
    {
        int* object = (*--entry)[0];
        if (object != nullptr && (_InterlockedDecrement((long*)(object + 2)) & 0x3FF) == 0)
        {
            CleanupFn* vtable = *(CleanupFn**)object;
            vtable[1](object);
        }
    } while (--count >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialMenu

// @f4 0x142bcf800
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialMenu()
{
}

// @f4 0x142bcf810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialMenu

// @f4 0x142bcf820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialMenu

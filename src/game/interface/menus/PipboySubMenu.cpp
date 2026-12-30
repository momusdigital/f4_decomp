// Functions of game/interface/menus/PipboySubMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140b9fef0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboySubMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboySubMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboySubMenu_lambda_3917b636_operator_call

// @f4 0x140b9ff40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySubMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboySubMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PipboySubMenu_lambda_4b841932_operator_call

// @f4 0x140b9ff90  game/interface/menus/PipboySubMenu.cpp:33
namespace ns_PipboySubMenu_ctor {
struct PipboySubMenu
{
    virtual ~PipboySubMenu();

    void* rDataObj;
    void* rMenuObj;

    PipboySubMenu(void* a, void* b) throw();
};

PipboySubMenu::PipboySubMenu(void* arDataObj, void* arMenuObj) throw()
{
    rDataObj = arDataObj;
    rMenuObj = arMenuObj;
}
}   // namespace ns_PipboySubMenu_ctor

// @f4 0x140b9ffb0  game/interface/menus/PipboySubMenu.cpp:39
namespace ns_PipboySubMenu_InvalidateData {
void Scaleform_GFx_Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboySubMenu_InvalidateData(char* self)
{
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x44;
    char* value2 = *reinterpret_cast<char**>((self + 0x10));
    uint32_t value3 = *reinterpret_cast<uint32_t*>((value2 + 0x8));
    char* value4 = *reinterpret_cast<char**>((value2 + 0x10));
    char* value5 = *reinterpret_cast<char**>(value2);
    uint32_t value6 = value3 & 0x8f;
    bool value7 = value6 == 0xA;
    Scaleform_GFx_Value_ObjectInterface_Invoke(value5, value4, 0, "InvalidateData", 0, 0, value7);
    etMemContextS = value1;
}
}   // namespace ns_PipboySubMenu_InvalidateData

// @f4 0x140ba0030  game/interface/menus/PipboySubMenu.cpp:46
namespace ns_PipboySubMenu_ProcessEvent {
struct ActivationState;
extern ActivationState* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
bool PipboyDataManager_IsDataAvailable(ActivationState* state);

struct PipboySubMenu
{
    virtual ~PipboySubMenu();
    virtual void Reset();
    virtual void OnActivate();
};

void PipboySubMenu_InvalidateData(PipboySubMenu* object);

uint32_t PipboySubMenu_ProcessEvent(PipboySubMenu* object)
{
    if (PipboyDataManager_IsDataAvailable(BSTSingletonSDMBase_pinstanceS_PipboyDataManager))
    {
        object->OnActivate();
        PipboySubMenu_InvalidateData(object);
    }
    return Continue;
}
}   // namespace ns_PipboySubMenu_ProcessEvent

// @f4 0x140ba0080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboySubMenu_lambda_c9b00539_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PipboySubMenu_lambda_c9b00539_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PipboySubMenu_lambda_c9b00539_operator_call

// @f4 0x140ba0100  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboySubMenu_lambda_b41d1c5d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboySubMenu_lambda_b41d1c5d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboySubMenu_lambda_b41d1c5d_operator_call

// @f4 0x140ba0190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySubMenu_lambda_aa712e06_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboySubMenu_lambda_aa712e06_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboySubMenu_lambda_aa712e06_operator_call

// @f4 0x140ba01b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySubMenu_lambda_aa712e06_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboySubMenu_lambda_aa712e06_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboySubMenu_lambda_aa712e06_helper_func_cdecl

// @f4 0x140ba0200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySubMenu_lambda_cbac42bb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboySubMenu_lambda_cbac42bb_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboySubMenu_lambda_cbac42bb_operator_call

// @f4 0x140ba0250  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboySubMenu_lambda_cbac42bb_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140ba02c0
namespace ns_PipboySubMenu_scalar_deleting_dtor {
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

// src: RTTI (slot 0 of PipboySubMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboySubMenu* object, unsigned int flags)
{
    object->PipboySubMenu::~PipboySubMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboySubMenu_scalar_deleting_dtor

// @f4 0x142a897e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySubMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySubMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySubMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySubMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySubMenu

// @f4 0x142a89810  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboySubMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a89820  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a89870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySubMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySubMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySubMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySubMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySubMenu

// @f4 0x142a89880  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySubMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySubMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySubMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySubMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySubMenu

// @f4 0x142a89890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySubMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySubMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySubMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySubMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySubMenu

// @f4 0x142a898a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboySubMenu {
extern float DEG_1_PipboySubMenu;
extern float DEG_15_PipboySubMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboySubMenu()
{
    DEG_15_PipboySubMenu = DEG_1_PipboySubMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboySubMenu

// @f4 0x142a898c0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PipboySubMenu;
extern float DEG_1_PipboySubMenu;

void init_DEG_1_PipboySubMenu()
{
    DEG_1_PipboySubMenu = DEG_TO_RAD_PipboySubMenu;
}

// @f4 0x142a898e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboySubMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboySubMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboySubMenu, 0);
}

// @f4 0x142a898f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboySubMenu {
extern float fHk2BSScaleSC_PipboySubMenu;
extern float fBS2HkScaleSC_PipboySubMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboySubMenu()
{
    fBS2HkScaleSC_PipboySubMenu = 1.0f / fHk2BSScaleSC_PipboySubMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboySubMenu

// @f4 0x142a89910  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboySubMenu {
extern float DEG_15_PipboySubMenu;
extern float fMaxAngleToConsiderForwardC_PipboySubMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboySubMenu()
{
    fMaxAngleToConsiderForwardC_PipboySubMenu = DEG_15_PipboySubMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboySubMenu

// @f4 0x142a89930  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboySubMenu {
extern float DEG_1_PipboySubMenu;
extern float fSmallAngleS_PipboySubMenu;

void init_Movement_Constants_fSmallAngleS_PipboySubMenu()
{
    fSmallAngleS_PipboySubMenu = DEG_1_PipboySubMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboySubMenu

// @f4 0x142a89950  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboySubMenu {
extern float DEG_1_PipboySubMenu;
extern float fSmallAngleSpeedS_PipboySubMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboySubMenu()
{
    fSmallAngleSpeedS_PipboySubMenu = DEG_1_PipboySubMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboySubMenu

// @f4 0x142a89970  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboySubMenu {
extern float fBS2HkScaleSC_PipboySubMenu;
extern float vBS2HkScaleSC_PipboySubMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboySubMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboySubMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboySubMenu()
{
    vBS2HkScaleSC_PipboySubMenu = fBS2HkScaleSC_PipboySubMenu;
    vBS2HkScaleSC_m128_f32_1_PipboySubMenu = fBS2HkScaleSC_PipboySubMenu;
    vBS2HkScaleSC_m128_f32_2_PipboySubMenu = fBS2HkScaleSC_PipboySubMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboySubMenu

// @f4 0x142a899a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboySubMenu {
extern float fHk2BSScaleSC_PipboySubMenu;
extern float vHk2BSScaleSC_PipboySubMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboySubMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboySubMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboySubMenu()
{
    vHk2BSScaleSC_PipboySubMenu = fHk2BSScaleSC_PipboySubMenu;
    vHk2BSScaleSC_m128_f32_1_PipboySubMenu = fHk2BSScaleSC_PipboySubMenu;
    vHk2BSScaleSC_m128_f32_2_PipboySubMenu = fHk2BSScaleSC_PipboySubMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboySubMenu

// @f4 0x142bcf8c0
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

// @f4 0x142bcf920
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySubMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySubMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySubMenu

// @f4 0x142bcf930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySubMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySubMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySubMenu

// @f4 0x142bcf940
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySubMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySubMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySubMenu

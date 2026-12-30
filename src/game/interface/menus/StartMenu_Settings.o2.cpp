// Functions of game/interface/menus/StartMenu_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"

// @f4 0x140bc10d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StartMenu_Settings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool StartMenu_Settings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StartMenu_Settings_lambda_3917b636_operator_call

// @f4 0x140bc1120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenu_Settings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StartMenu_Settings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_StartMenu_Settings_lambda_4b841932_operator_call

// @f4 0x140bc41e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StartMenu_Settings_lambda_88faa18a_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool StartMenu_Settings_lambda_88faa18a_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_StartMenu_Settings_lambda_88faa18a_operator_call

// @f4 0x140bc4260  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StartMenu_Settings_lambda_75af4ba4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool StartMenu_Settings_lambda_75af4ba4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StartMenu_Settings_lambda_75af4ba4_operator_call

// @f4 0x140bc42f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenu_Settings_lambda_b1befb81_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool StartMenu_Settings_lambda_b1befb81_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StartMenu_Settings_lambda_b1befb81_operator_call

// @f4 0x140bc4310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenu_Settings_lambda_b1befb81_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool StartMenu_Settings_lambda_b1befb81_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StartMenu_Settings_lambda_b1befb81_helper_func_cdecl

// @f4 0x140bc4360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenu_Settings_lambda_2ded6589_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StartMenu_Settings_lambda_2ded6589_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_StartMenu_Settings_lambda_2ded6589_operator_call

// @f4 0x140bc43b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StartMenu_Settings_lambda_2ded6589_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140bc4430  shared/fileio/TESDataHandler.h:384
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int nsStartMenu_Settings_MarkAsShownFunctor_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_nsStartMenu_Settings_MarkAsShownFunctor(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && nsStartMenu_Settings_MarkAsShownFunctor_operator_call(context, item) == 0) {
            break;
        }
    }
}

// @f4 0x142a8afa0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings

// @f4 0x142a8afd0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StartMenu_Settings()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8afe0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a8b030  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_Settings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_Settings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_Settings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_Settings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_Settings

// @f4 0x142a8b040  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_Settings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_Settings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_Settings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_Settings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_Settings

// @f4 0x142a8b050  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenu_Settings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenu_Settings();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenu_Settings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenu_Settings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenu_Settings

// @f4 0x142a8b060  bscore/bscoremath.h:47
namespace ns_init_DEG_15_StartMenu_Settings {
extern float DEG_1_StartMenu_Settings;
extern float DEG_15_StartMenu_Settings;

// Derives one global setting from another at startup.
void init_DEG_15_StartMenu_Settings()
{
    DEG_15_StartMenu_Settings = DEG_1_StartMenu_Settings * 15.0f;
}
}   // namespace ns_init_DEG_15_StartMenu_Settings

// @f4 0x142a8b080  bscore/bscoremath.h:44
extern float DEG_TO_RAD_StartMenu_Settings;
extern float DEG_1_StartMenu_Settings;

void init_DEG_1_StartMenu_Settings()
{
    DEG_1_StartMenu_Settings = DEG_TO_RAD_StartMenu_Settings;
}

// @f4 0x142a8b0a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_StartMenu_Settings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_StartMenu_Settings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_StartMenu_Settings, 0);
}

// @f4 0x142a8b0b0  game/interface/menus/StartMenu_Settings.cpp:104
namespace ns_init_bCrosshairEnabled {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting bCrosshairEnabled;   // INIPrefSetting "bCrosshairEnabled"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_bCrosshairEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bCrosshairEnabled": registers it with the INIPrefSettingCollection.
// src: STRING "bCrosshairEnabled" (the key of the setting at bCrosshairEnabled)
void InitINIPrefSetting_bCrosshairEnabled()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&bCrosshairEnabled);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bCrosshairEnabled);
}
}   // namespace ns_init_bCrosshairEnabled

// @f4 0x142a8b490  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_StartMenu_Settings {
extern float fHk2BSScaleSC_StartMenu_Settings;
extern float fBS2HkScaleSC_StartMenu_Settings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_StartMenu_Settings()
{
    fBS2HkScaleSC_StartMenu_Settings = 1.0f / fHk2BSScaleSC_StartMenu_Settings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_StartMenu_Settings

// @f4 0x142a8b7c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StartMenu_Settings {
extern float DEG_15_StartMenu_Settings;
extern float fMaxAngleToConsiderForwardC_StartMenu_Settings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_StartMenu_Settings()
{
    fMaxAngleToConsiderForwardC_StartMenu_Settings = DEG_15_StartMenu_Settings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StartMenu_Settings

// @f4 0x142a8ba80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_StartMenu_Settings {
extern float DEG_1_StartMenu_Settings;
extern float fSmallAngleS_StartMenu_Settings;

void init_Movement_Constants_fSmallAngleS_StartMenu_Settings()
{
    fSmallAngleS_StartMenu_Settings = DEG_1_StartMenu_Settings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_StartMenu_Settings

// @f4 0x142a8baa0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StartMenu_Settings {
extern float DEG_1_StartMenu_Settings;
extern float fSmallAngleSpeedS_StartMenu_Settings;

void init_Movement_Constants_fSmallAngleSpeedS_StartMenu_Settings()
{
    fSmallAngleSpeedS_StartMenu_Settings = DEG_1_StartMenu_Settings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StartMenu_Settings

// @f4 0x142a8bba0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_StartMenu_Settings {
extern float fBS2HkScaleSC_StartMenu_Settings;
extern float vBS2HkScaleSC_StartMenu_Settings;
extern float vBS2HkScaleSC_m128_f32_1_StartMenu_Settings;
extern float vBS2HkScaleSC_m128_f32_2_StartMenu_Settings;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_StartMenu_Settings()
{
    vBS2HkScaleSC_StartMenu_Settings = fBS2HkScaleSC_StartMenu_Settings;
    vBS2HkScaleSC_m128_f32_1_StartMenu_Settings = fBS2HkScaleSC_StartMenu_Settings;
    vBS2HkScaleSC_m128_f32_2_StartMenu_Settings = fBS2HkScaleSC_StartMenu_Settings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_StartMenu_Settings

// @f4 0x142a8bbd0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_StartMenu_Settings;
extern float vHk2BSScaleSC_StartMenu_Settings;
extern float vHk2BSScaleSC_m128_f32_1_StartMenu_Settings;
extern float vHk2BSScaleSC_m128_f32_2_StartMenu_Settings;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_StartMenu_Settings()
{
    vHk2BSScaleSC_StartMenu_Settings = fHk2BSScaleSC_StartMenu_Settings;
    vHk2BSScaleSC_m128_f32_1_StartMenu_Settings = fHk2BSScaleSC_StartMenu_Settings;
    vHk2BSScaleSC_m128_f32_2_StartMenu_Settings = fHk2BSScaleSC_StartMenu_Settings;
}

// @f4 0x142bd03e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings

// @f4 0x142bd0440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_Settings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_Settings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_Settings

// @f4 0x142bd0450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_Settings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_Settings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_Settings

// @f4 0x142bd0460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenu_Settings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenu_Settings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenu_Settings

// @f4 0x142bd0470
namespace ns_atexit_bCrosshairEnabled {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "bCrosshairEnabled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bCrosshairEnabled;

void SettingDestructor_bCrosshairEnabled()
{
    bCrosshairEnabled = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&bCrosshairEnabled);

    Setting_dtor(&bCrosshairEnabled);
}
}   // namespace ns_atexit_bCrosshairEnabled

// @f4 0x142bd0770
namespace ns_atexit_fHUDOpacity {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "fHUDOpacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fHUDOpacity;

void SettingDestructor_fHUDOpacity()
{
    fHUDOpacity = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&fHUDOpacity);

    Setting_dtor(&fHUDOpacity);
}
}   // namespace ns_atexit_fHUDOpacity

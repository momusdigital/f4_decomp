// Functions of game/interface/menus/PipboyWorkshopMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/ConstructedObject.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"

// @f4 0x140ba0380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyWorkshopMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyWorkshopMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyWorkshopMenu_lambda_3917b636_operator_call

// @f4 0x140ba03d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyWorkshopMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PipboyWorkshopMenu_lambda_4b841932_operator_call

// @f4 0x140ba0420  game/interface/menus/PipboyWorkshopMenu.cpp:16
// Base constructor of the object.
void PipboySubMenu_ctor(ConstructedObject* object);

extern const char PipboyWorkshopMenu_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* PipboyWorkshopMenu_ctor(ConstructedObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &PipboyWorkshopMenu_vftable;
    return object;
}

// @f4 0x140ba0450  game/interface/menus/PipboyWorkshopMenu.cpp:22
namespace ns_PipboyWorkshopMenu_UpdateData {
struct ObjectInterface {
    uint64_t unk00;
    void* pMovieRoot;
};

struct MovieValue {
    void* objectInterface;
    uint32_t type;
    const char* string;
};

struct Value {
    ObjectInterface* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    void* mValue;
};

struct PipboyWorkshopMenu {
    uint64_t unk00;
    Value* menu;
};

struct PipboyArray {
    uint8_t unk000[0x18];
    void** Elements_pBuffer;
};

struct Manager {
    uint8_t unk000[0x680];
    PipboyArray* values;
};

extern uint8_t PipboyWorkshopMenu_ScaleformRootObjKeySC;
extern Manager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

const char* BSFixedStringCS_QString(void* data);
void Scaleform_GFx_Value_ObjectInterface_GetMember(void* movie, void* root, const char* name, MovieValue* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* objectInterface, const char* data, int a, int b);
uint32_t PipboyArray_GetSize(PipboyArray* object);
void PipboyWorkshopMenu_lambda_8ab4c576_operator_call(void** array, void* entry);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue* value, const char* data);

void PipboyWorkshopMenu_UpdateData(PipboyWorkshopMenu* closure)
{
    MovieValue workshopEntryList;
    workshopEntryList.objectInterface = 0;
    workshopEntryList.type = 0;

    const char* name = BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRootObjKeySC);

    Scaleform_GFx_Value_ObjectInterface_GetMember(closure->menu->pObjectInterface, closure->menu->mValue, name, &workshopEntryList, (closure->menu->Type & 0x8F) == 0xA);

    void* field08 = closure->menu->pObjectInterface->pMovieRoot;
    Scaleform_GFx_Value_ObjectInterface_RemoveElements(workshopEntryList.objectInterface, workshopEntryList.string, 0, -1);

    Manager* manager = BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
    PipboyArray* values = manager->values;

    void* array[2];
    array[0] = &field08;
    array[1] = &workshopEntryList;

    uint32_t count = PipboyArray_GetSize(values);
    for (uint32_t index = 0; index < count; ++index) {
        PipboyWorkshopMenu_lambda_8ab4c576_operator_call(array, manager->values->Elements_pBuffer[index]);
        count = PipboyArray_GetSize(manager->values);
    }

    if ((uint8_t)(workshopEntryList.type >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(workshopEntryList.objectInterface, &workshopEntryList, workshopEntryList.string);
}
}   // namespace ns_PipboyWorkshopMenu_UpdateData

// @f4 0x140ba0e40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyWorkshopMenu_lambda_1dfd3c97_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyWorkshopMenu_lambda_1dfd3c97_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyWorkshopMenu_lambda_1dfd3c97_operator_call

// @f4 0x140ba0ec0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyWorkshopMenu_lambda_d882f014_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyWorkshopMenu_lambda_d882f014_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyWorkshopMenu_lambda_d882f014_operator_call

// @f4 0x140ba0f50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopMenu_lambda_75a74415_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyWorkshopMenu_lambda_75a74415_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyWorkshopMenu_lambda_75a74415_operator_call

// @f4 0x140ba0f70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopMenu_lambda_75a74415_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyWorkshopMenu_lambda_75a74415_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyWorkshopMenu_lambda_75a74415_helper_func_cdecl

// @f4 0x140ba0fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopMenu_lambda_551ad6aa_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyWorkshopMenu_lambda_551ad6aa_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PipboyWorkshopMenu_lambda_551ad6aa_operator_call

// @f4 0x140ba1010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyWorkshopMenu_lambda_551ad6aa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyWorkshopMenu_lambda_551ad6aa_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyWorkshopMenu_lambda_551ad6aa_helper_func_cdecl

// @f4 0x140ba1070  game/interface/PipboyWorkshopData.h:95
namespace ns_PipboyWorkshopData_ForEachWorkshopEntry_lambda_8ab4c576 {
// Hands every item of the owner's list (+0xa8: items at +0x18, count read by ReadValue28) to PipboyWorkshopMenu_lambda_8ab4c576_operator_call with
// the given target; the count is re-read each step. Real names unknown.

// src: symbol map (ReadValue28 is bound; it reads the item count)
struct ObjectWithValue28
{
    char unk00[0x18];
    void** items;   // 18
};

unsigned int ReadValue28(const ObjectWithValue28* object);

struct Target;
void PipboyWorkshopMenu_lambda_8ab4c576_operator_call(Target* target, void* item);

struct Owner
{
    void ForEachItem(Target* target);

    char unk00[0xa8];
    ObjectWithValue28* list;   // a8
};

void Owner::ForEachItem(Target* arFunc)
{
    for (unsigned int i = 0; i < ReadValue28(list); ++i)
        PipboyWorkshopMenu_lambda_8ab4c576_operator_call(arFunc, list->items[i]);
}
}   // namespace ns_PipboyWorkshopData_ForEachWorkshopEntry_lambda_8ab4c576

// @f4 0x140ba10e0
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

// src: RTTI (.?AVPipboyWorkshopMenu@@)
class PipboyWorkshopMenu : public PipboySubMenu {
public:
    virtual ~PipboyWorkshopMenu() {}
};

// src: RTTI (slot 0 of PipboyWorkshopMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyWorkshopMenu* object, unsigned int flags)
{
    object->PipboyWorkshopMenu::~PipboyWorkshopMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x142a899d0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyWorkshopMenu);
}

// @f4 0x142a89a00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyWorkshopMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a89a10  bsresource/BSResourceEntryDB.h:534
union TransformPair
{
    uint64_t packed;
    float component[2];
};

struct TransformRow
{
    TransformPair xy, zTranslation;
};

struct IdentityTransform
{
    TransformRow xRow;
    TransformRow yRow;
    TransformRow zRow;
};

extern IdentityTransform Scaleform_Render_Matrix3x4_float_Identity;

void init_Scaleform_Render_Matrix3x4_float_Identity_PipboyWorkshopMenu()
{
    IdentityTransform& transform = Scaleform_Render_Matrix3x4_float_Identity;
    transform.xRow.xy.packed = 0;
    transform.yRow.xy.packed = 0;
    transform.zRow.zTranslation.packed = 0;
    transform.xRow.xy.component[0] = 1.0f;
    transform.yRow.xy.component[1] = 1.0f;
    transform.zRow.zTranslation.component[0] = 1.0f;
    transform.xRow.zTranslation.packed = 0;
    transform.yRow.zTranslation.packed = 0;
    transform.zRow.xy.packed = 0;
}

// @f4 0x142a89a60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyWorkshopMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyWorkshopMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyWorkshopMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyWorkshopMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyWorkshopMenu

// @f4 0x142a89a70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyWorkshopMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyWorkshopMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyWorkshopMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyWorkshopMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyWorkshopMenu

// @f4 0x142a89a80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyWorkshopMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyWorkshopMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyWorkshopMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyWorkshopMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyWorkshopMenu

// @f4 0x142a89a90  game/interface/menus/PipboyWorkshopMenu.cpp:12
namespace ns_init_PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "mapMarkerID" string and schedules its release.  src: STRING "mapMarkerID"
int init_PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC, "mapMarkerID");
    return atexit_atonexit(atexit_PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC);
}
}   // namespace ns_init_PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC

// @f4 0x142a89ac0  game/interface/menus/PipboyWorkshopMenu.cpp:11
namespace ns_init_PipboyWorkshopMenu_ScaleformRaiderKeySC {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformRaiderKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyWorkshopMenu_ScaleformRaiderKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "raider" string and schedules its release.  src: STRING "raider"
int init_PipboyWorkshopMenu_ScaleformRaiderKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyWorkshopMenu_ScaleformRaiderKeySC, "raider");
    return atexit_atonexit(atexit_PipboyWorkshopMenu_ScaleformRaiderKeySC);
}
}   // namespace ns_init_PipboyWorkshopMenu_ScaleformRaiderKeySC

// @f4 0x142a89af0  game/interface/menus/PipboyWorkshopMenu.cpp:10
namespace ns_init_PipboyWorkshopMenu_ScaleformRatingKeySC {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformRatingKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyWorkshopMenu_ScaleformRatingKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "rating" string and schedules its release.  src: STRING "rating"
int init_PipboyWorkshopMenu_ScaleformRatingKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyWorkshopMenu_ScaleformRatingKeySC, "rating");
    return atexit_atonexit(atexit_PipboyWorkshopMenu_ScaleformRatingKeySC);
}
}   // namespace ns_init_PipboyWorkshopMenu_ScaleformRatingKeySC

// @f4 0x142a89b20  game/interface/menus/PipboyWorkshopMenu.cpp:6
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformRootObjKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyWorkshopMenu_ScaleformRootObjKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "WorkshopsList" string and schedules its release.  src: STRING "WorkshopsList"
int init_PipboyWorkshopMenu_ScaleformRootObjKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyWorkshopMenu_ScaleformRootObjKeySC, "WorkshopsList");
    return atexit_atonexit(atexit_PipboyWorkshopMenu_ScaleformRootObjKeySC);
}

// @f4 0x142a89b50  game/interface/menus/PipboyWorkshopMenu.cpp:9
namespace ns_init_PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "workshopData" string and schedules its release.  src: STRING "workshopData"
int init_PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC, "workshopData");
    return atexit_atonexit(atexit_PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC);
}
}   // namespace ns_init_PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC

// @f4 0x142a89b80  game/interface/menus/PipboyWorkshopMenu.cpp:7
namespace ns_init_PipboyWorkshopMenu_ScaleformTextKeySC {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformTextKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyWorkshopMenu_ScaleformTextKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_PipboyWorkshopMenu_ScaleformTextKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyWorkshopMenu_ScaleformTextKeySC, "text");
    return atexit_atonexit(atexit_PipboyWorkshopMenu_ScaleformTextKeySC);
}
}   // namespace ns_init_PipboyWorkshopMenu_ScaleformTextKeySC

// @f4 0x142a89bb0  game/interface/menus/PipboyWorkshopMenu.cpp:8
namespace ns_init_PipboyWorkshopMenu_ScaleformValueKeySC {
struct BSFixedString;
extern BSFixedString PipboyWorkshopMenu_ScaleformValueKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyWorkshopMenu_ScaleformValueKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_PipboyWorkshopMenu_ScaleformValueKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyWorkshopMenu_ScaleformValueKeySC, "value");
    return atexit_atonexit(atexit_PipboyWorkshopMenu_ScaleformValueKeySC);
}
}   // namespace ns_init_PipboyWorkshopMenu_ScaleformValueKeySC

// @f4 0x142a89be0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyWorkshopMenu {
extern float DEG_1_PipboyWorkshopMenu;
extern float DEG_15_PipboyWorkshopMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyWorkshopMenu()
{
    DEG_15_PipboyWorkshopMenu = DEG_1_PipboyWorkshopMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyWorkshopMenu

// @f4 0x142a89c00  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyWorkshopMenu {
extern float DEG_TO_RAD_PipboyWorkshopMenu;
extern float DEG_1_PipboyWorkshopMenu;

void init_DEG_1_PipboyWorkshopMenu()
{
    DEG_1_PipboyWorkshopMenu = DEG_TO_RAD_PipboyWorkshopMenu;
}
}   // namespace ns_init_DEG_1_PipboyWorkshopMenu

// @f4 0x142a89c20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyWorkshopMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyWorkshopMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyWorkshopMenu, 0);
}

// @f4 0x142a89c30  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyWorkshopMenu {
extern float fHk2BSScaleSC_PipboyWorkshopMenu;
extern float fBS2HkScaleSC_PipboyWorkshopMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyWorkshopMenu()
{
    fBS2HkScaleSC_PipboyWorkshopMenu = 1.0f / fHk2BSScaleSC_PipboyWorkshopMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyWorkshopMenu

// @f4 0x142a89c50  bspathfinding/MovementDefines.h:247
extern float DEG_15_PipboyWorkshopMenu;
extern float fMaxAngleToConsiderForwardC_PipboyWorkshopMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyWorkshopMenu()
{
    fMaxAngleToConsiderForwardC_PipboyWorkshopMenu = DEG_15_PipboyWorkshopMenu;
}

// @f4 0x142a89c70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyWorkshopMenu {
extern float DEG_1_PipboyWorkshopMenu;
extern float fSmallAngleS_PipboyWorkshopMenu;

void init_Movement_Constants_fSmallAngleS_PipboyWorkshopMenu()
{
    fSmallAngleS_PipboyWorkshopMenu = DEG_1_PipboyWorkshopMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyWorkshopMenu

// @f4 0x142a89c90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyWorkshopMenu {
extern float DEG_1_PipboyWorkshopMenu;
extern float fSmallAngleSpeedS_PipboyWorkshopMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyWorkshopMenu()
{
    fSmallAngleSpeedS_PipboyWorkshopMenu = DEG_1_PipboyWorkshopMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyWorkshopMenu

// @f4 0x142a89cb0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyWorkshopMenu {
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC'' // src: PDB 1.10.155

extern float fBS2HkScaleSC_PipboyWorkshopMenu;
extern float vBS2HkScaleSC_PipboyWorkshopMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboyWorkshopMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboyWorkshopMenu;

void init_bhkConvert_vBS2HkScaleSC_PipboyWorkshopMenu()
{
    float scale = fBS2HkScaleSC_PipboyWorkshopMenu;
    vBS2HkScaleSC_PipboyWorkshopMenu = scale;
    vBS2HkScaleSC_m128_f32_1_PipboyWorkshopMenu = scale;
    vBS2HkScaleSC_m128_f32_2_PipboyWorkshopMenu = scale;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyWorkshopMenu

// @f4 0x142a89ce0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyWorkshopMenu {
extern float fHk2BSScaleSC_PipboyWorkshopMenu;
extern float vHk2BSScaleSC_PipboyWorkshopMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyWorkshopMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyWorkshopMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyWorkshopMenu()
{
    vHk2BSScaleSC_PipboyWorkshopMenu = fHk2BSScaleSC_PipboyWorkshopMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyWorkshopMenu = fHk2BSScaleSC_PipboyWorkshopMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyWorkshopMenu = fHk2BSScaleSC_PipboyWorkshopMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyWorkshopMenu

// @f4 0x142bcf950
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

// @f4 0x142bcf9b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyWorkshopMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyWorkshopMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyWorkshopMenu

// @f4 0x142bcf9c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyWorkshopMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyWorkshopMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyWorkshopMenu

// @f4 0x142bcf9d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyWorkshopMenu()
{
}

// @f4 0x142bcf9e0
namespace ns_atexit_PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC); }
}   // namespace ns_atexit_PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC

// @f4 0x142bcf9f0
namespace ns_atexit_PipboyWorkshopMenu_ScaleformRaiderKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformRaiderKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyWorkshopMenu_ScaleformRaiderKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformRaiderKeySC); }
}   // namespace ns_atexit_PipboyWorkshopMenu_ScaleformRaiderKeySC

// @f4 0x142bcfa00
namespace ns_atexit_PipboyWorkshopMenu_ScaleformRatingKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformRatingKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyWorkshopMenu_ScaleformRatingKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformRatingKeySC); }
}   // namespace ns_atexit_PipboyWorkshopMenu_ScaleformRatingKeySC

// @f4 0x142bcfa10
namespace ns_atexit_PipboyWorkshopMenu_ScaleformRootObjKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformRootObjKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyWorkshopMenu_ScaleformRootObjKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformRootObjKeySC); }
}   // namespace ns_atexit_PipboyWorkshopMenu_ScaleformRootObjKeySC

// @f4 0x142bcfa20
namespace ns_atexit_PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC); }
}   // namespace ns_atexit_PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC

// @f4 0x142bcfa30
namespace ns_atexit_PipboyWorkshopMenu_ScaleformTextKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformTextKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyWorkshopMenu_ScaleformTextKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformTextKeySC); }
}   // namespace ns_atexit_PipboyWorkshopMenu_ScaleformTextKeySC

// @f4 0x142bcfa40
namespace ns_atexit_PipboyWorkshopMenu_ScaleformValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopMenu_ScaleformValueKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyWorkshopMenu_ScaleformValueKeySC() { BSFixedStringCS_dtor(&PipboyWorkshopMenu_ScaleformValueKeySC); }
}   // namespace ns_atexit_PipboyWorkshopMenu_ScaleformValueKeySC

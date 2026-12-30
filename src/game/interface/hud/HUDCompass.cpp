// Functions of game/interface/hud/HUDCompass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <type_traits>
#include "shared/ArrayCount.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueState.h"
#include "shared/EntryManager.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/PointerEntry.h"
#include "shared/RegisteredObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/ShowingLongSubtitleEvent.h"
#include "Setting.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/ScrapHeap.h"
#include "types/HUDMarkerData.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a1b6c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCompass_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCompass_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCompass_lambda_3917b636_operator_call

// @f4 0x140a1b710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCompass_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDCompass_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDCompass_lambda_4b841932_operator_call

// @f4 0x140a1bcf0  game/interface/hud/HUDCompass.cpp:251
void HUDCompassBase_ProcessCompassMarkerFunctor(void*);
void HUDComponentBase_UpdateDisplayObject(void*);

void HUDCompassBase_UpdateDisplayObject(void* apArg1)
{
    HUDCompassBase_ProcessCompassMarkerFunctor(apArg1);
    HUDComponentBase_UpdateDisplayObject(apArg1);
}

// @f4 0x140a1bd20  game/interface/hud/HUDCompass.cpp:91
namespace ns_HUDCompassBase_SetColor {
struct Widget;
void HUDCompassMarkerBase_SetCompassMarkerColor(Widget* widget);

struct WidgetArray
{
    Widget** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Widget** begin() { return size == 0 ? 0 : data; }
    Widget** end() { return size == 0 ? 0 : data + size; }
};

struct HUDCompassBase
{
    uint8_t pad000[0x3b8];
    WidgetArray markers;      // 0x3b8
    uint8_t pad3d0[0x530 - 0x3d0];
    WidgetArray locations;    // 0x530
    WidgetArray quests;       // 0x548

    void HUDCompassBase_SetColor();
};

void HUDCompassBase::HUDCompassBase_SetColor()
{
    Widget** it = markers.begin();
    Widget** last = markers.end();
    for (; it != last; ++it)
        HUDCompassMarkerBase_SetCompassMarkerColor(*it);
    it = locations.begin();
    last = locations.end();
    for (; it != last; ++it)
        HUDCompassMarkerBase_SetCompassMarkerColor(*it);
    it = quests.begin();
    last = quests.end();
    for (; it != last; ++it)
        HUDCompassMarkerBase_SetCompassMarkerColor(*it);
}
}   // namespace ns_HUDCompassBase_SetColor

// @f4 0x140a1c8e0  game/interface/hud/HUDCompass.cpp:232
namespace ns_HUDCompassBase_UpdateCompassDirection {
struct Settings
{
    char pad00[0x194];
    float value;                // 0x194
};

struct Manager
{
    char pad00[0xb8];
    void* object;               // 0xb8
};

struct Child;

extern Settings* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Manager* pPlayer_2;
extern float HUDCompassBase_CompassViewAngle_SC;

float TESObjectCELL_GetNorthRotation(void* object) throw();
void HUDCompassMarkerBase_UpdateCompassMarkerDisplay(Child* child, float a, float b, float c) throw();

class HUDCompassBase
{
public:
    void HUDCompassBase_UpdateCompassDirection();

    char pad00[0x548];
    Child** DirectionMarkersA_pBuffer;     // 0x548
    uint32_t DirectionMarkersA_iAllocSize;              // 0x550
    uint32_t pad554;
    uint32_t DirectionMarkersA_iSize;                 // 0x558
    uint32_t pad55c;
    float fCompassRadius;                    // 0x560
    float fCompassDirection;                  // 0x564

    Child** begin() { return DirectionMarkersA_iSize == 0 ? 0 : DirectionMarkersA_pBuffer; }
    Child** end() { return DirectionMarkersA_iSize == 0 ? 0 : DirectionMarkersA_pBuffer + DirectionMarkersA_iSize; }
};

void HUDCompassBase::HUDCompassBase_UpdateCompassDirection()
{
    fCompassDirection = BSTSingletonSDMBase_pinstanceS_PlayerCamera->value;
    void* object = pPlayer_2->object;
    if (object)
        fCompassDirection += TESObjectCELL_GetNorthRotation(object);
    Child** it = begin();
    Child** last = end();
    for (; it != last; ++it)
        HUDCompassMarkerBase_UpdateCompassMarkerDisplay(*it, fCompassRadius, fCompassDirection, HUDCompassBase_CompassViewAngle_SC);
}
}   // namespace ns_HUDCompassBase_UpdateCompassDirection

// @f4 0x140a1cad0  game/interface/hud/HUDCompass.cpp:226
// addr: 0x140a1cad0
// src: public symbol name, PC_PDB_2019 0x140a1cad0
// HUDCompass::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

extern bool bShowCompass_uValue_str;             // compass display setting
class LocalUI
{
public:
    bool UI_IsMenuVisible(const void* menuName); // UI::IsMenuVisible
};

extern LocalUI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; // UI singleton instance

class LocalHUDCompass
{
public:
    bool HUDCompass_CanBeVisible();

    char base[0x570];
    bool showingLongSubtitle;           // optional value payload
    bool showingLongSubtitleSet;        // optional value presence flag
    char pad[2];
    BSSpinLock dataLock;
    char pad2[4];
    bool testWhetherSitWaitIsVisible;
};

bool HUDComponentBase_CanBeVisible(LocalHUDCompass* self);     // HUDComponentBase::Impl_IsVisible
const void* InterfaceStrings_QSitWaitMenu();                        // InterfaceStrings::QSitWaitMenu

// Reads the long subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByLongSubtitle(LocalHUDCompass* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->showingLongSubtitleSet)
    {
        hidden = self->showingLongSubtitle == true;
    }
    return hidden;
}

// Asks the UI whether the sit and wait menu is open; expanded in place in the caller.
static inline bool IsSitWaitMenuVisible()
{
    LocalUI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    return ui->UI_IsMenuVisible(InterfaceStrings_QSitWaitMenu());
}

bool LocalHUDCompass::HUDCompass_CanBeVisible()
{
    return HUDComponentBase_CanBeVisible(this) && bShowCompass_uValue_str && !IsHiddenByLongSubtitle(this)
        && (!testWhetherSitWaitIsVisible || !IsSitWaitMenuVisible());
}

// @f4 0x140a1cba0  game/interface/hud/HUDCompass.cpp:85
namespace ns_HUDCompass_SetColor {
// src: reasoned name. The fields this function touches.
struct HUDCompass {
    char unk0[0xf8];
    void* part;  // f8
};

extern float real_3f800000;  // the value passed

void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* part, uint32_t mode, float value);  // sets the part
void HUDCompassBase_SetColor(HUDCompass* record);  // the follow-up

// src: reasoned name. Sets the part at +0xf8 (mode 2, real_3f800000), then runs 0x140a1bd20.
void HUDCompass_SetColor(HUDCompass* record)
{
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(&record->part, 2, real_3f800000);
    HUDCompassBase_SetColor(record);
}
}   // namespace ns_HUDCompass_SetColor

// @f4 0x140a1cbe0  game/interface/hud/HUDCompass.cpp:220
struct CompassMarkerList {
    BSTArrayHeapAllocator entries;
    BSTArrayBase count;
};

struct CompassMarker {
    void* identity;
};

struct CompassView {
    char base[0x580];
    bool hasCurrentMarker;
};

extern void HUDComponentBase_UpdateHUDMode(CompassView*, CompassMarkerList*);
extern const CompassMarker* HUDMode_QSitWaitMode();

void HUDCompass_UpdateHUDMode(CompassView* compass, CompassMarkerList* markers)
{
    HUDComponentBase_UpdateHUDMode(compass, markers);
    const CompassMarker* current = HUDMode_QSitWaitMode();

    const uint32_t missing = UINT32_MAX;
    uint32_t found = missing;
    for (uint32_t index = 0; index < markers->count.size && found == missing; ++index) {
        void* const* entries = static_cast<void* const*>(markers->entries.data);
        if (entries[index] == current->identity)
            found = index;
    }

    compass->hasCurrentMarker = found != missing;
}

// @f4 0x140a1cc50  game/interface/hud/HUDCompass.cpp:53
extern uint8_t PowerArmorHUDCompass_vftable_BSGFxDisplayObject[];
extern uint8_t PowerArmorHUDCompass_vftable_BSTEventSink[];
uint64_t nsHUDModes_QPowerArmorGeometryModesA();
void HUDCompassBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSGFxDisplayObjectScopedUpdate_ctor(uint64_t, uint64_t);
void BSGFxDisplayObjectScopedUpdate_SetVisible(uint64_t, uint64_t);
void BSGFxDisplayObjectScopedUpdate_dtor(uint64_t);

uint64_t * PowerArmorHUDCompass_ctor(uint64_t *self,uint64_t arFlashObject,uint64_t apMemberName)

{
  uint64_t value1;
  uint8_t value2 [464];

  value1 = nsHUDModes_QPowerArmorGeometryModesA();
  HUDCompassBase_ctor((uint64_t)(self),(uint64_t)(arFlashObject),(uint64_t)(apMemberName),(uint64_t)(value1));
  *self = (uint64_t)PowerArmorHUDCompass_vftable_BSGFxDisplayObject;
  self[10] = (uint64_t)PowerArmorHUDCompass_vftable_BSTEventSink;
  value1 = BSGFxDisplayObjectScopedUpdate_ctor((uint64_t)(value2),(uint64_t)(self + 0x1f));
  BSGFxDisplayObjectScopedUpdate_SetVisible((uint64_t)(value1),(uint64_t)(0));
  BSGFxDisplayObjectScopedUpdate_dtor((uint64_t)(value2));
  value1 = BSGFxDisplayObjectScopedUpdate_ctor((uint64_t)(value2),(uint64_t)(self + 0x35));
  BSGFxDisplayObjectScopedUpdate_SetVisible((uint64_t)(value1),(uint64_t)(0));
  BSGFxDisplayObjectScopedUpdate_dtor((uint64_t)(value2));
  return self;
}

// @f4 0x140a1cd10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCompass_lambda_212e8c87_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCompass_lambda_212e8c87_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCompass_lambda_212e8c87_operator_call

// @f4 0x140a1cd90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCompass_lambda_ff1036ee_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCompass_lambda_ff1036ee_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCompass_lambda_ff1036ee_operator_call

// @f4 0x140a1ce20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCompass_lambda_7227d769_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDCompass_lambda_7227d769_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDCompass_lambda_7227d769_operator_call

// @f4 0x140a1ce70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCompass_lambda_7227d769_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDCompass_lambda_7227d769_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDCompass_lambda_7227d769_helper_func_cdecl

// @f4 0x140a1cef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCompass_lambda_df9ed1e2_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDCompass_lambda_df9ed1e2_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDCompass_lambda_df9ed1e2_operator_call

// @f4 0x140a1cf10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCompass_lambda_df9ed1e2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDCompass_lambda_df9ed1e2_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDCompass_lambda_df9ed1e2_helper_func_cdecl

// @f4 0x140a1cfa0  game/interface/hud/HUDCompass.cpp:109
namespace ns_HUDCompass_lambda_5a2c7178_operator_call {
// src: engine handle-resolution pattern (resolve a subobject handle, cache pointer, report result)
bool HUDMarkerData_IsMatchFor(char* object, void* value);

struct HUDCompass_lambda_5a2c7178_operator_call_Context {
    void*   target;    // +0x00
    char**  outPtr;    // +0x08
    bool*   outFlag;   // +0x10
};

bool HUDCompass_lambda_5a2c7178_operator_call(HUDCompass_lambda_5a2c7178_operator_call_Context* ctx, char** arLHS, bool* abRemove)
{
    if (HUDMarkerData_IsMatchFor(*arLHS + 0xb8, ctx->target))
    {
        *ctx->outPtr = *arLHS;
        *abRemove = true;
        *ctx->outFlag = true;
    }
    return !*abRemove;
}
}   // namespace ns_HUDCompass_lambda_5a2c7178_operator_call

// @f4 0x140a1d000  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSGFxShaderFXTarget_HUDCompassDirectionMarker {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSGFxShaderFXTarget_HUDCompassDirectionMarker(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSGFxShaderFXTarget_HUDCompassDirectionMarker

// @f4 0x140a1d060  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_unique_ptr_HUDCompassDirectionMarker {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_unique_ptr_HUDCompassDirectionMarker(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_unique_ptr_HUDCompassDirectionMarker

// @f4 0x140a1d0c0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_HUDCompassMarker {
struct ArrayEntry;
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct EntryArray;
struct ArrayAllocatorCall
{
    const void* const* vtable;
    EntryArray* array;
};


uint32_t BSTArrayBase_AddUninitialized(ArrayCount* count, ArrayAllocatorCall* allocator, uint32_t capacity, uint32_t stride);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    ArrayCount count;

    uint32_t BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_HUDCompassMarker(ArrayEntry* entry);
};

uint32_t EntryArray::BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_HUDCompassMarker(ArrayEntry* aP0)
{
    ArrayAllocatorCall allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, capacity, sizeof(*entries));
    if (index != uint32_t(-1))
    {
        ArrayEntry** slot = entries + index;
        if (slot)
            *slot = aP0;
    }
    return index;
}
}   // namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_HUDCompassMarker

// @f4 0x140a1d120  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_HUDCompassMarker {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_HUDCompassMarker(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_HUDCompassMarker

// @f4 0x140a1d180  bscore/BSTArray.inl:629
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_Add_HUDMarkerData {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_HUDMarkerData_BSScrapArrayAllocator_Add_HUDMarkerData(ScrapArray<void*>* array, void* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_Add_HUDMarkerData

// @f4 0x140a1d2a0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_HUDCompassMarker {
extern "C" {
bool __fastcall HUDMarkerData_IsMatchFor(void* fieldB8, void* target);
}

struct Item {
    uint8_t pad00[0xb8];
    uint8_t fieldB8[8];
};

struct Ctx {
    void* target;
    Item** foundPtrOut;
    bool* foundBoolOut;
};

struct Array {
    uint64_t pad00;
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    Item** Data() const { return static_cast<Item**>(alloc.data); }

    Item** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = base.size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        base.MoveItems(alloc.data, idx, base.size - count, count, sizeof(Item*));
        if (--base.size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Item** RemoveOrderedAt(uint32_t idx) {
        if (base.size == 1) {
            if (alloc.data) {
                base.size = 0;
                return 0;
            }
        } else {
            base.MoveItems(alloc.data, idx, idx + 1, base.size - idx - 1, sizeof(Item*));
            --base.size;
        }
        if (base.size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx* ctx, bool fastRemove);
};

struct EndIter {
    Item** ptr;
    EndIter(const Array* arr)
        : ptr(!arr->base.size ? 0 : (arr->Data() + arr->base.size)) {}
    ~EndIter() {}
};

// Iterates array elements, outputs and removes the first matching entry.
// src: PC_PDB_2019 0x140a1d2a0
void Array::ForEachRemovable(Ctx* aFunctor, bool abRemoveFast) {
    Item** it;
    if (base.size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        bool removeItem = false;
        if (HUDMarkerData_IsMatchFor((*it)->fieldB8, aFunctor->target)) {
            *aFunctor->foundPtrOut = *it;
            removeItem = true;
            *aFunctor->foundBoolOut = true;
        }
        result = !removeItem;
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_HUDCompassMarker

// @f4 0x140a1d5a0  game/interface/hud/HUDDataModel.h:175
namespace ns_HUDDataModel_CopyOutHUDMarkerData {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a spin lock at +0x1398 and the part worked on under it at +0x1340.
struct HUDDataModel {
    char unk000[0x1340];
    char part[8];  // 1340
    char unk1348[0x50];
    BSSpinLock lock;  // 1398
    void CopyOutHUDMarkerData(void* argument);
};

void BSTObjectArena_CopyTo_HUDMarkerData(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x140a1d620 on the part at +0x1340 with the argument while
// holding the object's lock.
void HUDDataModel::CopyOutHUDMarkerData(void* arOutContainer)
{
    BSAutoSpinLock locker(&lock);
    BSTObjectArena_CopyTo_HUDMarkerData(part, arOutContainer);
}
}   // namespace ns_HUDDataModel_CopyOutHUDMarkerData

// @f4 0x140a1d620  bscore/BSTObjectArena.h:299
namespace ns_BSTObjectArena_CopyTo_HUDMarkerData {
struct CompassEntry {
  unsigned id;
  float position[3];
  void *reference;
  float values[3];
  unsigned kind;
  unsigned attributes[3];
  unsigned char flags[2];

  CompassEntry(const CompassEntry &other) {
    id = other.id;
    position[0] = other.position[0];
    position[1] = other.position[1];
    position[2] = other.position[2];
    reference = other.reference;
    values[0] = other.values[0];
    values[1] = other.values[1];
    values[2] = other.values[2];
    kind = other.kind;
    attributes[0] = other.attributes[0];
    attributes[1] = other.attributes[1];
    attributes[2] = other.attributes[2];
    flags[0] = other.flags[0];
    flags[1] = other.flags[1];
  }
};

struct MarkerBlock {
  CompassEntry entries[48];
  MarkerBlock *next;
};

struct MarkerIterator {
  CompassEntry *entry;
  MarkerBlock *block;
  MarkerIterator(CompassEntry *p, MarkerBlock *b) : entry(p), block(b) {}
  void advance() {
    if (++entry >= block->entries + 48) {
      block = block->next;
      if (block)
        entry = block->entries;
    }
  }
};

struct MarkerAllocator {
  void *heap;
};
struct EmptyAllocator {};
template <class Allocator> struct BlockQueue : Allocator {
  MarkerBlock *head, **tailLink, *tail, *freeBlocks;
  CompassEntry *write, *read;
  unsigned count;

  void recycle() {
    MarkerBlock *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = next->entries;
    }
    head->next = freeBlocks;
    MarkerBlock *old = head;
    head = next;
    freeBlocks = old;
  }

  MarkerIterator end() const {
    CompassEntry *limit = write;
    if (tail && limit >= tail->entries + 48 && tail->next)
      limit = tail->next->entries;
    return MarkerIterator(limit, 0);
  }

  MarkerIterator begin() const {
    return read == write ? end() : MarkerIterator(head ? read : 0, head);
  }
};

extern MarkerBlock *BSTObjectArenaScrapAlloc_Allocate(MarkerAllocator *, unsigned);
typedef BlockQueue<MarkerAllocator> MarkerBuffer;
typedef BlockQueue<EmptyAllocator> MarkerQueue;

void BSTObjectArena_CopyTo_HUDMarkerData(const MarkerQueue &source, MarkerBuffer &arDestObjectArena) {
  while (arDestObjectArena.count) {
    if (++arDestObjectArena.read >= arDestObjectArena.head->entries + 48)
      arDestObjectArena.recycle();
    --arDestObjectArena.count;
  }
  while (arDestObjectArena.head)
    arDestObjectArena.recycle();
  arDestObjectArena.tailLink = &arDestObjectArena.head;
  arDestObjectArena.tail = 0;
  arDestObjectArena.write = 0;
  arDestObjectArena.read = 0;
  MarkerIterator it = source.begin();
  MarkerIterator end = source.end();
  for (; it.entry != end.entry; it.advance()) {
    if (!arDestObjectArena.tail ||
        arDestObjectArena.write == arDestObjectArena.tail->entries + 48) {
      MarkerBlock *block = arDestObjectArena.freeBlocks;
      if (block)
        arDestObjectArena.freeBlocks = block->next;
      else
        block = BSTObjectArenaScrapAlloc_Allocate(&arDestObjectArena, sizeof(MarkerBlock));
      if (block) {
        block->next = 0;
        *arDestObjectArena.tailLink = block;
        arDestObjectArena.tailLink = &block->next;
      } else {
        block = 0;
      }
      arDestObjectArena.tail = block;
      arDestObjectArena.write = reinterpret_cast<CompassEntry *>(block);
      if (!arDestObjectArena.read)
        arDestObjectArena.read = arDestObjectArena.write;
    }
    ++arDestObjectArena.count;
    new (arDestObjectArena.write++) CompassEntry(*it.entry);
  }
}
}   // namespace ns_BSTObjectArena_CopyTo_HUDMarkerData

// @f4 0x140a1d8c0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ShowingLongSubtitleEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_ShowingLongSubtitleEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ShowingLongSubtitleEvent_ArrayEqualFunctor

// @f4 0x140a1d910  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingLongSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_ShowingLongSubtitleEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a1d960  bscore/bstarrayalg.h:197
namespace ns_Find_ShowingLongSubtitleEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_ShowingLongSubtitleEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowingLongSubtitleEvent_ArrayEqualFunctor

// @f4 0x140a1d9b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ShowingLongSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_ShowingLongSubtitleEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowingLongSubtitleEvent

// @f4 0x140a1da00  bscore/bstarrayalg.h:197
struct HandleArray
{
    uint64_t* entries;
    uint8_t unk08[8];
    uint32_t count;

    int32_t Find_HUDModeType(const uint64_t* value, uint32_t start);
};

// Returns the first index at or after start holding the value, or -1.
int32_t HandleArray::Find_HUDModeType(const uint64_t* value, uint32_t start)
{
    int32_t result = -1;
    for (uint32_t index = start; index < count && result == -1; ++index)
    {
        if (entries[index] == *value)
        {
            result = index;
        }
    }
    return result;
}

// @f4 0x140a1da50  bscore/bstarrayalg.h:220
namespace ns_Find_HUDModeType_BSTArrayHeapAllocator_HUDModeType {
struct PointerArray
{
    void** entries;
    size_t capacity;
    uint32_t count;

    int32_t Find_HUDModeType_BSTArrayHeapAllocator_HUDModeType(void* const& value) const;
};

int32_t PointerArray::Find_HUDModeType_BSTArrayHeapAllocator_HUDModeType(void* const& arValue) const
{
    const uint32_t entryCount = count;
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (entryCount)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == arValue)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < entryCount);
    }
    return foundIndex;
}
}   // namespace ns_Find_HUDModeType_BSTArrayHeapAllocator_HUDModeType

// @f4 0x140a1daa0  game/interface/hud/HUDCompass.cpp:106
// src: reasoned name. What the walk is given: two values and where to record a find.
struct FindContext {
    void* first;   // 00
    void* second;  // 08
    bool* found;   // 10
};

void BSTArray_ConditionalRemove_HUDCompassMarker(void* owner, FindContext* context, bool deep);  // the walk

// src: reasoned name. Whether the walk finds a match for the two values.
bool nsFlashCompass_FindFirstMatchAndRemove(void* owner, void* first, void* second)
{
    bool found = false;
    FindContext context = {first, second, &found};
    BSTArray_ConditionalRemove_HUDCompassMarker(owner, &context, true);
    return found;
}

// @f4 0x140a1dae0  bscore/bstsingleton.h:186
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingLongSubtitleEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent = BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent, argument);
    }
}

// @f4 0x140a1db10  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingLongSubtitleEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingLongSubtitleEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingLongSubtitleEvent

// @f4 0x140a1db40  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingLongSubtitleEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingLongSubtitleEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent = BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a1db70  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingLongSubtitleEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_ShowingLongSubtitleEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingLongSubtitleEvent

// @f4 0x140a1dba0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ShowingLongSubtitleEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_ShowingLongSubtitleEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ShowingLongSubtitleEvent_ArrayEqualFunctor

// @f4 0x140a1dc00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingLongSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingLongSubtitleEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a1dc60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ShowingLongSubtitleEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_ShowingLongSubtitleEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ShowingLongSubtitleEvent_ArrayEqualFunctor

// @f4 0x140a1dcc0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ShowingLongSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_ShowingLongSubtitleEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowingLongSubtitleEvent

// @f4 0x140a1dd20  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingLongSubtitleEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingLongSubtitleEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a1ddf0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_HUDCompassMarker_ctor {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_HUDCompassMarker_ctor(ScrapArray8* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_HUDCompassMarker_ctor

// @f4 0x140a1de60  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_HUDMarkerData_ctor_HUDCompass {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_HUDMarkerData_ctor_HUDCompass(ScrapArray8* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_HUDMarkerData_ctor_HUDCompass

// @f4 0x140a1ded0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingLongSubtitleEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_ShowingLongSubtitleEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a1def0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_ShowingLongSubtitleEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_ShowingLongSubtitleEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_ShowingLongSubtitleEvent

// @f4 0x140a1df10  bscore/BSTArray.inl:56
namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_ctor {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_HUDCompassMarker_BSScrapArrayAllocator_ctor(ScrapArray8* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_ctor

// @f4 0x140a1df80  bscore/BSTArray.inl:56
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_ctor_HUDCompass {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_HUDMarkerData_BSScrapArrayAllocator_ctor_HUDCompass(ScrapArray8* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_ctor_HUDCompass

// @f4 0x140a1dff0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_HUDCompassDirectionMarker {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor8ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x8);
    return fields;
}
}   // namespace ns_BSTArray_ctor_HUDCompassDirectionMarker

// @f4 0x140a1e050  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_HUDCompassMarker {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_HUDCompassMarker(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_HUDCompassMarker

// @f4 0x140a1e180  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A1E180 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A1E180();
};

// Starts unlocked with empty lists.
LockedLists140A1E180::LockedLists140A1E180() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_ctor

// @f4 0x140a1e1f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ShowingLongSubtitleEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A1E1F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A1E1F0();
};

// Starts unlocked with empty lists.
LockedLists140A1E1F0::LockedLists140A1E1F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ShowingLongSubtitleEvent_ctor

// @f4 0x140a1e260  bscore/BSTObjectArena.h:145
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}

// @f4 0x140a1e380  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_ctor {

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(void* buffer, void* manager);
void BSTEventSource_ShowingLongSubtitleEvent_RegisterSink(void* source, BSTEventSink<ShowingLongSubtitleEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_Notify(void* source, BSTValueRequestEvent<ShowingLongSubtitleEvent>* event);

template <>
BSTValueEventSink<ShowingLongSubtitleEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = holder;
    }
    BSTEventSource_ShowingLongSubtitleEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingLongSubtitleEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_ctor

// @f4 0x140a1e6f0
namespace ns_BSScrapArray_HUDCompassMarker_dtor {
struct HUDCompassMarker;  // HUDCompassMarker
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<HUDCompassMarker*, BSScrapArrayAllocator>
struct HUDCompassMarkerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_HUDCompassMarker_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDCompassMarkerPtrArrayScrap::BSScrapArray_HUDCompassMarker_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_HUDCompassMarker_dtor

// @f4 0x140a1e720
namespace ns_BSScrapArray_HUDMarkerData_dtor_HUDCompass {
struct HUDMarkerData;  // HUDMarkerData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<HUDMarkerData*, BSScrapArrayAllocator>
struct HUDMarkerDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_HUDMarkerData_dtor_HUDCompass();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDMarkerDataPtrArrayScrap::BSScrapArray_HUDMarkerData_dtor_HUDCompass()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_HUDMarkerData_dtor_HUDCompass

// @f4 0x140a1e750  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingLongSubtitleEvent {
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_ShowingLongSubtitleEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_ShowingLongSubtitleEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a1e790  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_ShowingLongSubtitleEvent {
struct BSTEventSinkShowingLongSubtitleEvent;  // BSTEventSink<ShowingLongSubtitleEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingLongSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_ShowingLongSubtitleEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingLongSubtitleEventPtrArray::BSTArray_dtor_BSTEventSink_ShowingLongSubtitleEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_ShowingLongSubtitleEvent

// @f4 0x140a1e7d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_HUDCompassMarker_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_HUDCompassMarker_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_dtor

// @f4 0x140a1e800  bscore/BSTArray.inl:155
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_dtor_HUDCompass {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_HUDMarkerData_BSScrapArrayAllocator_dtor_HUDCompass();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_HUDMarkerData_BSScrapArrayAllocator_dtor_HUDCompass()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_dtor_HUDCompass

// @f4 0x140a1e830  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDCompassDirectionMarker {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class HUDCompassDirectionMarker {
public:
    virtual ~HUDCompassDirectionMarker();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void BSTArray_dtor_HUDCompassDirectionMarker(OwnedItemArray* array)
{
    HUDCompassDirectionMarker** items = static_cast<HUDCompassDirectionMarker**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_dtor_HUDCompassDirectionMarker

// @f4 0x140a1e8a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDCompassMarker {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class HUDCompassMarker {
public:
    virtual ~HUDCompassMarker();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void BSTArray_dtor_HUDCompassMarker(OwnedItemArray* array)
{
    HUDCompassMarker** items = static_cast<HUDCompassMarker**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_dtor_HUDCompassMarker

// @f4 0x140a1e9c0
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_dtor

// @f4 0x140a1ea60
namespace ns_BSTEventSource_ShowingLongSubtitleEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_ShowingLongSubtitleEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_ShowingLongSubtitleEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_ShowingLongSubtitleEvent_dtor

// @f4 0x140a1eb00  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint8_t data[0x38];
};

struct Page {
    Item items[48];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining 56-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[48]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_dtor

// @f4 0x140a1ec80  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_dtor {
// BSTValueEventSink<ShowingLongSubtitleEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingLongSubtitleEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingLongSubtitleEvent> and of its base BSTEventSink<ShowingLongSubtitleEvent> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingLongSubtitleEvent_vftable[];
extern const void* const BSTEventSink_ShowingLongSubtitleEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;
// BSTEventSource<ShowingLongSubtitleEvent>::UnregisterSink
void BSTEventSource_ShowingLongSubtitleEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingLongSubtitleEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingLongSubtitleEvent(BSTValueEventSink_ShowingLongSubtitleEvent* sink)
{
    sink->vtable = BSTValueEventSink_ShowingLongSubtitleEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent) {
        BSTEventSource_ShowingLongSubtitleEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingLongSubtitleEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_dtor

// @f4 0x140a1ecd0
namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingLongSubtitleEvent {
void BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;

void BSTGlobalEvent_EventSource_dtor_ShowingLongSubtitleEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingLongSubtitleEvent

// @f4 0x140a1ed00
void BSTEventSource_ShowingLongSubtitleEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;

void BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_ShowingLongSubtitleEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = nullptr;
}

// @f4 0x140a1ed80
namespace ns_HUDCompass_dtor {
// Destructor of a record holding a value event sink for ShowingLongSubtitleEvent (+0x568) after another part (+0, destroyed by
// HUDCompassBase_dtor). The sink unregisters from the global ShowingLongSubtitleEvent source (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent, sink list at +0x10,
// BSTEventSource_ShowingLongSubtitleEvent_UnregisterSink) and drops its stored value. Record name unknown.
// src: RTTI (BSTEventSink<ShowingLongSubtitleEvent>, BSTValueEventSink<ShowingLongSubtitleEvent>)


struct EventSource
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;   // the ShowingLongSubtitleEvent source
void BSTEventSource_ShowingLongSubtitleEvent_UnregisterSink(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue)
            hasValue = false;
    }

    T value;
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource* source = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;
        if (source)
            BSTEventSource_ShowingLongSubtitleEvent_UnregisterSink(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart
{
    ~FirstPart() throw() { HUDCompassBase_dtor(); }
    void HUDCompassBase_dtor() throw();

    char unk00[0x568];
};

struct LocalRecord
{
    ~LocalRecord();

    FirstPart first;                        // 00
    BSTValueEventSink<ShowingLongSubtitleEvent> subtitleSink;   // 568
};

LocalRecord::~LocalRecord()
{
}
}   // namespace ns_HUDCompass_dtor

// @f4 0x140a1edf0
namespace ns_HUDCompassBase_dtor {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct HUDCompassBase {
    char unk0[0xf8];  // 0
    char partf8[8];    // f8
    char unk100[0xa8];  // 100
    char part1a8[8];    // 1a8
    char unk1b0[0xa8];  // 1b0
    char part258[8];    // 258
    char unk260[0xa8];  // 260
    char part308[8];    // 308
    char unk310[0xa8];  // 310
    char part3b8[8];    // 3b8
    char unk3c0[0x10];  // 3c0
    char part3d0[8];    // 3d0
    char unk3d8[0xa8];  // 3d8
    char part480[8];    // 480
    char unk488[0xa8];  // 488
    char part530[8];    // 530
    char unk538[0x10];  // 538
    char part548[8];    // 548
};

void BSTArray_dtor_HUDCompassDirectionMarker(void* part);  // destroys one member
void BSTArray_dtor_HUDCompassMarker(void* part);  // destroys one member
void BSGFxShaderFXTarget_dtor(void* part);  // destroys one member
void HUDComponentBase_dtor(HUDCompassBase* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void HUDCompassBase_dtor(HUDCompassBase* object)
{
    BSTArray_dtor_HUDCompassDirectionMarker(object->part548);
    BSTArray_dtor_HUDCompassMarker(object->part530);
    BSGFxShaderFXTarget_dtor(object->part480);
    BSGFxShaderFXTarget_dtor(object->part3d0);
    BSTArray_dtor_HUDCompassMarker(object->part3b8);
    BSGFxShaderFXTarget_dtor(object->part308);
    BSGFxShaderFXTarget_dtor(object->part258);
    BSGFxShaderFXTarget_dtor(object->part1a8);
    BSGFxShaderFXTarget_dtor(object->partf8);
    HUDComponentBase_dtor(object);
}
}   // namespace ns_HUDCompassBase_dtor

// @f4 0x140a1f140
namespace ns_BSTEventSink_ShowingLongSubtitleEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (BSTEventSink<ShowingLongSubtitleEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingLongSubtitleEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingLongSubtitleEvent>::BSTEventSink_ShowingLongSubtitleEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingLongSubtitleEvent_scalar_deleting_dtor

// @f4 0x140a1f190
namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

extern BSTValueEventSourceSingleton<ShowingLongSubtitleEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;  // the event's value source

void BSTEventSource_ShowingLongSubtitleEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingLongSubtitleEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent) {
        BSTEventSource_ShowingLongSubtitleEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingLongSubtitleEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingLongSubtitleEvent>* BSTValueEventSink_ShowingLongSubtitleEvent_scalar_deleting_dtor(BSTValueEventSink<ShowingLongSubtitleEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingLongSubtitleEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_scalar_deleting_dtor

// @f4 0x140a1f220
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingLongSubtitleEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingLongSubtitleEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingLongSubtitleEvent(uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingLongSubtitleEvent

// @f4 0x140a1f290
namespace ns_BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ShowingLongSubtitleEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingLongSubtitleEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingLongSubtitleEvent(void* object, uint32_t flags) {
    BSTEventSource_ShowingLongSubtitleEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_scalar_deleting_dtor

// @f4 0x140a1f300
namespace ns_std_unique_ptr_scalar_deleting_dtor_HUDCompassDirectionMarker {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class HUDCompassDirectionMarker {
public:
    virtual ~HUDCompassDirectionMarker();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    HUDCompassDirectionMarker* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_dtor_HUDCompassDirectionMarker(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_HUDCompassDirectionMarker

// @f4 0x140a1f370
namespace ns_std_unique_ptr_scalar_deleting_dtor_HUDCompassMarker {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class HUDCompassMarker {
public:
    virtual ~HUDCompassMarker();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    HUDCompassMarker* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_dtor_HUDCompassMarker(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_HUDCompassMarker

// @f4 0x140a1f3e0
namespace ns_HUDCompass_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDCompass_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDCompass_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDCompass_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDCompass_scalar_deleting_dtor

// @f4 0x140a1f440
namespace ns_HUDCompassBase_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDCompassBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDCompassBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDCompassBase_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDCompassBase_scalar_deleting_dtor

// @f4 0x140a1f4a0
struct Node;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void HUDCompassBase_dtor(Node* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Node* PowerArmorHUDCompass_scalar_deleting_dtor(Node* node, uint32_t deletionFlags)
{
    HUDCompassBase_dtor(node);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return node;
}

// @f4 0x140a1f500  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ShowingLongSubtitleEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_ShowingLongSubtitleEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ShowingLongSubtitleEvent

// @f4 0x140a1f560  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ShowingLongSubtitleEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ShowingLongSubtitleEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingLongSubtitleEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a1f5c0  bscore/BSTArray.inl:602
namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Add {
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
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& amValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->elements + index) void*(amValue);
    return index;
}
}   // namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Add

// @f4 0x140a1f620  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Add {
struct Head {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct HUDMarkerData {
    Head hMarkerTarget;
    uint64_t MovieCoords;
    uint32_t fHeading;
    uint32_t fDistanceToPlayerSqr;
    uint32_t fMarkerDisplayDistance;
    uint32_t eMarkerIconType;
    uint32_t eRelativeMarkerHeight;
    uint32_t eMapMarkerSubCategories;
    uint32_t eMapMarkerType;
    uint8_t bShowFloatingQuestMarker;
    uint8_t bHostile;
};

struct Container {
    uint8_t data[0x38];
    int32_t count;
};

HUDMarkerData* BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Reserve(Container* c);

int BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Add(Container* self, HUDMarkerData* arElem)
{
    HUDMarkerData* dst = BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Reserve(self);
    if (dst) {
        dst->hMarkerTarget = arElem->hMarkerTarget;
        dst->MovieCoords = arElem->MovieCoords;
        dst->fHeading = arElem->fHeading;
        dst->fDistanceToPlayerSqr = arElem->fDistanceToPlayerSqr;
        dst->fMarkerDisplayDistance = arElem->fMarkerDisplayDistance;
        dst->eMarkerIconType = arElem->eMarkerIconType;
        dst->eRelativeMarkerHeight = arElem->eRelativeMarkerHeight;
        dst->eMapMarkerSubCategories = arElem->eMapMarkerSubCategories;
        dst->eMapMarkerType = arElem->eMapMarkerType;
        dst->bShowFloatingQuestMarker = arElem->bShowFloatingQuestMarker;
        dst->bHostile = arElem->bHostile;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Add

// @f4 0x140a1f6b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingLongSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingLongSubtitleEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a1f6f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingLongSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_ShowingLongSubtitleEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingLongSubtitleEvent

// @f4 0x140a1f730  bscore/BSTArray.inl:731
namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_HUDCompassMarker_BSScrapArrayAllocator_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140a1f770  bscore/BSTArray.inl:731
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_AddUninitialized_HUDCompass {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_HUDMarkerData_BSScrapArrayAllocator_AddUninitialized_HUDCompass(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_AddUninitialized_HUDCompass

// @f4 0x140a1f7b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDCompassDirectionMarker {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_HUDCompassDirectionMarker(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDCompassDirectionMarker

// @f4 0x140a1f7f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDCompassMarker {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_HUDCompassMarker(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDCompassMarker

// @f4 0x140a1f830  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Begin {
struct Page
{
    uint8_t unknown000[0xa80];
    void* next;
};

struct BufferRange
{
    BufferRange(void* first, void* second) : first(first), second(second) {}

    void* first;
    void* second;
};

struct File
{
    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    void* position;
    void* end;
};

BufferRange* BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Begin(File* file, BufferRange* range)
{
    void* end = file->end;
    void* position = file->position;

    *range = end == position
        ? BufferRange(
            file->page
                ? (position >= (void*)&file->page->next
                    ? (file->page->next ? file->page->next : position)
                    : position)
                : position,
            0)
        : BufferRange(file->owner ? end : 0, file->owner);

    return range;
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_Begin

// @f4 0x140a1f8a0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Begin {
struct Page
{
    void* firstEntry;
};

struct PagePool
{
    std::aligned_storage<0xa80, 8>::type poolState;
    Page endPage;
};

struct EntryIterator
{
    void* entry;
    void* owner;
};

struct EntryRange
{
    void* poolAllocator;
    void* owner;
    void* poolControl;
    PagePool* pool;
    Page* firstPage;
    Page* begin;
    Page* end;

    EntryIterator BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Begin() const;
};

EntryIterator EntryRange::BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Begin() const
{
    Page* endEntry = end;
    Page* beginEntry = begin;
    EntryIterator empty;
    EntryIterator nonempty;
    const EntryIterator* selected;
    if (endEntry == beginEntry)
    {
        void* entry = beginEntry;
        if (pool && beginEntry >= &pool->endPage)
        {
            void* firstEntry = pool->endPage.firstEntry;
            if (firstEntry)
                entry = firstEntry;
        }

        empty.entry = entry;
        empty.owner = 0;
        selected = &empty;
    }
    else
    {
        nonempty.owner = owner;
        nonempty.entry = nonempty.owner ? endEntry : 0;
        selected = &nonempty;
    }
    return *selected;
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Begin

// @f4 0x140a1f910  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingLongSubtitleEvent {
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a1f940  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_ShowingLongSubtitleEvent {
struct BSTEventSinkShowingLongSubtitleEvent;  // BSTEventSink<ShowingLongSubtitleEvent>

// BSTArray<BSTEventSink<ShowingLongSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingLongSubtitleEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_ShowingLongSubtitleEvent

// @f4 0x140a1f970  bscore/BSTArray.inl:1188
namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Clear

// @f4 0x140a1f9a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_Clear_HUDCompass {
struct ScrapBuffer {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(ScrapBuffer* buffer);

// Empties the buffer when it holds data; frees the block too when release is set.
void BSTArray_HUDMarkerData_BSScrapArrayAllocator_Clear_HUDCompass(ScrapBuffer* buffer, bool abFreeMemory) {
    if (buffer->data) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(buffer);
        }
        buffer->count = 0;
    }
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_Clear_HUDCompass

// @f4 0x140a1f9d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDCompassDirectionMarker {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class HUDCompassDirectionMarker {
public:
    virtual ~HUDCompassDirectionMarker();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void BSTArray_Clear_HUDCompassDirectionMarker(OwnedItemArray* array, bool abFreeMemory)
{
    HUDCompassDirectionMarker** items = static_cast<HUDCompassDirectionMarker**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDCompassDirectionMarker

// @f4 0x140a1fa50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDCompassMarker {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class HUDCompassMarker {
public:
    virtual ~HUDCompassMarker();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void BSTArray_Clear_HUDCompassMarker(OwnedItemArray* array, bool abFreeMemory)
{
    HUDCompassMarker** items = static_cast<HUDCompassMarker**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDCompassMarker

// @f4 0x140a1fad0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[56];
    };

    struct Page {
        Elem items[48];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void Clear(bool freePages);
};

void BSTObjectArena::Clear(bool abFreeMemory) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 48) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (abFreeMemory) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (abFreeMemory) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Clear

// @f4 0x140a1fc20  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_ClearFront {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    ScrapHeap* heap;  // src: reasoned (8 bytes before the arena's fields)
};


// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::ClearFront(bool abFreeMemory)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<HUDMarkerData*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_ClearFront

// @f4 0x140a1fd10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_HUDCompassDirectionMarker {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class HUDCompassDirectionMarker {
public:
    virtual ~HUDCompassDirectionMarker();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    HUDCompassDirectionMarker** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void BSTArray_DestructItems_HUDCompassDirectionMarker(OwnedSlotArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    HUDCompassDirectionMarker** slot = array->data + aiStartIndex;
    if (aiCount) {
        uint64_t i = aiCount;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_DestructItems_HUDCompassDirectionMarker

// @f4 0x140a1fd60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_HUDCompassMarker {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class HUDCompassMarker {
public:
    virtual ~HUDCompassMarker();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    HUDCompassMarker** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void BSTArray_DestructItems_HUDCompassMarker(OwnedSlotArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    HUDCompassMarker** slot = array->data + aiStartIndex;
    if (aiCount) {
        uint64_t i = aiCount;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_DestructItems_HUDCompassMarker

// @f4 0x140a1fe60  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_HasValueAndValueIs {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_ShowingLongSubtitleEvent_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_HasValueAndValueIs

// @f4 0x140a1fee0  bscore/BSTArray.inl:1486
extern "C" {
void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
}


// BSTArray_HUDCompassMarker_BSScrapArrayAllocator_InitialReserve: grow a BSTArray using a scrap-array allocator functor.
void BSTArray_HUDCompassMarker_BSScrapArrayAllocator_InitialReserve(BSScrapArrayAllocator* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    BSTArrayBase_InitialReserve((char*)self + 0x18, &functor, count, 8);
}

// @f4 0x140a1ff20  bscore/BSTArray.inl:1486
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_InitialReserve_HUDCompass {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_HUDMarkerData_BSScrapArrayAllocator_InitialReserve_HUDCompass(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_HUDMarkerData_BSScrapArrayAllocator_InitialReserve_HUDCompass(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_InitialReserve_HUDCompass

// @f4 0x140a1ff60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_HUDCompassDirectionMarker {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve_HUDCompassDirectionMarker(HeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), aiReserveSize, 0x8);
}
}   // namespace ns_BSTArray_InitialReserve_HUDCompassDirectionMarker

// @f4 0x140a1ffa0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_HUDCompassMarker {
class HeapArray : public BSTArrayHeapAllocator
{
public:
    void BSTArray_InitialReserve_HUDCompassMarker(uint32_t count);

    BSTArrayBase base;      // 0x10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

void HeapArray::BSTArray_InitialReserve_HUDCompassMarker(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_HUDCompassMarker

// @f4 0x140a1fff0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingLongSubtitleEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a20020  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingLongSubtitleEvent {
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingLongSubtitleEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingLongSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingLongSubtitleEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent->~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingLongSubtitleEvent

// @f4 0x140a20050  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingLongSubtitleEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a20080  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingLongSubtitleEvent {
// BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingLongSubtitleEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent>>>>
struct BSTGlobalEvent_EventSourceShowingLongSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingLongSubtitleEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent->~BSTGlobalEvent_EventSourceShowingLongSubtitleEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingLongSubtitleEvent

// @f4 0x140a200b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingLongSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTValueRequestEvent_ShowingLongSubtitleEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingLongSubtitleEvent

// @f4 0x140a200e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingLongSubtitleEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BSTEventSink_ShowingLongSubtitleEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingLongSubtitleEvent

// @f4 0x140a20110  bscore/BSTArray.inl:1478
// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name (BSTArray<T>::MoveItems for 8-byte items, one instance of the template). Moves count items
// within the array's block.
void BSTArray_HUDCompassMarker_BSScrapArrayAllocator_MoveItems(ScrapArrayParts* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->base.MoveItems(array->allocator.data, destIndex, srcIndex, count, 8);
}

// @f4 0x140a20140  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingLongSubtitleEvent_Notify

// @f4 0x140a20440  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (BSTValueEventSink<ShowingLongSubtitleEvent>, called from its ProcessEvent at 0x140a20520). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingLongSubtitleEvent_OnEventReceived(ValueEventSinkFields<ShowingLongSubtitleEvent>* sink, const OptionalEventValue<ShowingLongSubtitleEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_OnEventReceived

// @f4 0x140a20520  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_ProcessEvent {
void BSTValueEventSink_ShowingLongSubtitleEvent_OnEventReceived();

int BSTValueEventSink_ShowingLongSubtitleEvent_ProcessEvent()
{
    BSTValueEventSink_ShowingLongSubtitleEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ShowingLongSubtitleEvent_ProcessEvent

// @f4 0x140a20530  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingLongSubtitleEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent_ShowingLongSubtitleEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingLongSubtitleEvent

// @f4 0x140a20570  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};




namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingLongSubtitleEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ProcessEvent

// @f4 0x140a206b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowingLongSubtitleEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ShowingLongSubtitleEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ShowingLongSubtitleEvent_RegisterSink

// @f4 0x140a20860  bscore/BSTArray.inl:1040
namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Remove {
// A dynamic array of pointers: the heap block followed by the element count.
struct PointerArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

// An object whose array of pointers starts after one word.
struct ArrayOwner
{
    void* unk00;
    PointerArray array;
};

// Removes count elements starting at first, shifting the rest down.
void BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Remove(ArrayOwner* owner, uint32_t aiIndex, uint32_t aiHowMany)
{
    PointerArray* array = &owner->array;
    if (aiHowMany == array->base.size)
    {
        if (array->data != 0)
            array->base.size = 0;
    }
    else
    {
        array->base.MoveItems(array->data, aiIndex, aiIndex + aiHowMany,
                              array->base.size - aiIndex - aiHowMany, 8);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_Remove

// @f4 0x140a208d0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_RemoveAt {
class HUDCompassMarker;

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140a208d0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<HUDCompassMarker*> BSTArray<HUDCompassMarker*, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<HUDCompassMarker*>);
}   // namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_RemoveAt

// @f4 0x140a20970  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingLongSubtitleEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140a209d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingLongSubtitleEvent {
void BSTArray_RemoveFast_BSTEventSink_ShowingLongSubtitleEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingLongSubtitleEvent

// @f4 0x140a20a30  bscore/BSTArray.inl:1121
namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator {
class ScrapHeap;
class HUDCompassMarker;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<HUDCompassMarker*, BSScrapArrayAllocator> MarkerArray;
typedef BSTArrayIterator<HUDCompassMarker*> MarkerIterator;

template<>
// src: PC_PDB_2019 0x140a20a30
MarkerIterator MarkerArray::RemoveFast(MarkerIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(HUDCompassMarker*));
    --size;
    return MarkerIterator(*this, index);
}
}   // namespace ns_BSTArray_HUDCompassMarker_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140a20ac0  bscore/BSTArray.inl:1146
struct BSTArray_HUDCompassMarker_BSScrapArrayAllocator_RemoveFast_Array {
    void* unknown0;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_HUDCompassMarker_BSScrapArrayAllocator_RemoveFast(uint32_t index, uint32_t count);
};

// Removes a range of eight-byte items by moving the trailing items down over it.
void BSTArray_HUDCompassMarker_BSScrapArrayAllocator_RemoveFast_Array::BSTArray_HUDCompassMarker_BSScrapArrayAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t moved = count;
    uint32_t size = base.size;
    uint32_t tail = size - index - count;
    if (tail < count) {
        moved = tail;
    }
    base.MoveItems(allocator.data, index, size - moved, moved, 8);
    base.size -= count;
}

// @f4 0x140a20b20  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_RemoveHeadPage {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0xa80];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool abFreeMemory) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_RemoveHeadPage

// @f4 0x140a20bb0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Reserve {
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0xa80];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x10];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0xa80)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0xa88);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x38;
    return result;
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_Reserve

// @f4 0x140a20c40  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowingLongSubtitleEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingLongSubtitleEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_ShowingLongSubtitleEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ShowingLongSubtitleEvent_UnregisterSink

// @f4 0x140a20ec0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_begin {
struct Page
{
    uint8_t unknown000[0xa80];
    void* next;
};

struct BufferRange
{
    BufferRange(void* first, void* second) : first(first), second(second) {}

    void* first;
    void* second;
};

struct File
{
    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    void* position;
    void* end;
};

BufferRange* BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_begin(File* file, BufferRange* range)
{
    void* end = file->end;
    void* position = file->position;

    *range = end == position
        ? BufferRange(
            file->page
                ? (position >= (void*)&file->page->next
                    ? (file->page->next ? file->page->next : position)
                    : position)
                : position,
            0)
        : BufferRange(file->owner ? end : 0, file->owner);

    return range;
}
}   // namespace ns_BSTObjectArena_HUDMarkerData_BSTObjectArenaHeapAlloc_48_begin

// @f4 0x140a20f30  bscore/BSTObjectArena.h:555
// src: reasoned name. A block of a chunked queue: 0xa80 bytes of items, then the link to the next block.
struct QueueBlockA80 {
    char items[0xa80];    // 000
    QueueBlockA80* next;  // a80
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePositionA80 {
    QueuePositionA80(char* item, QueueBlockA80* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlockA80* block;  // 08
};

// src: reasoned name. A chunked queue of 0xa80-byte blocks.
struct ChunkedQueueA80 {
    void* unk00;           // 00
    QueueBlockA80* first;  // 08
    void* unk10;           // 10
    QueueBlockA80* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueA80Reader : public ChunkedQueueA80 {
public:
    QueuePositionA80 BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePositionA80 ChunkedQueueA80Reader::BSTObjectArena_HUDMarkerData_BSTObjectArenaScrapAlloc_48_begin()
{
    return writePosition == readPosition ? QueuePositionA80(ReadStart(), 0)
                                         : QueuePositionA80(first ? writePosition : 0, first);
}

// @f4 0x142a787e0  game/interface/hud/HUDCompass.cpp:32
namespace ns_init_HUDCompassBase_CompassViewAngle_SC {
extern float DEG_1_HUDCompass;
extern float real_42480000;
extern float HUDCompassBase_CompassViewAngle_SC;

void init_HUDCompassBase_CompassViewAngle_SC()
{
	HUDCompassBase_CompassViewAngle_SC = real_42480000 * DEG_1_HUDCompass;
}
}   // namespace ns_init_HUDCompassBase_CompassViewAngle_SC

// @f4 0x142a78800  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCompass {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCompass();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCompass() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCompass);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCompass

// @f4 0x142a78830  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDCompass()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a78840  bscore/bstsingleton.h:138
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

// @f4 0x142a78890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompass {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompass;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompass()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompass);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompass

// @f4 0x142a788a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDCompass {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDCompass;

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDCompass()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDCompass);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDCompass

// @f4 0x142a788b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompass {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompass;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompass()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompass);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompass

// @f4 0x142a788c0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDCompass;

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDCompass()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDCompass);
}

// @f4 0x142a788d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompass {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompass;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompass()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompass);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompass

// @f4 0x142a788e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDCompass {
extern float DEG_1_HUDCompass;
extern float real_41700000;
extern float DEG_15_HUDCompass;

void init_DEG_15_HUDCompass()
{
	DEG_15_HUDCompass = real_41700000 * DEG_1_HUDCompass;
}
}   // namespace ns_init_DEG_15_HUDCompass

// @f4 0x142a78900  bscore/bscoremath.h:56
namespace ns_init_DEG_180_HUDCompass {
extern float DEG_1_HUDCompass;
extern float real_43340000;
extern float DEG_180_HUDCompass;

void init_DEG_180_HUDCompass()
{
	DEG_180_HUDCompass = real_43340000 * DEG_1_HUDCompass;
}
}   // namespace ns_init_DEG_180_HUDCompass

// @f4 0x142a78920  bscore/bscoremath.h:44
extern float DEG_TO_RAD_HUDCompass;
extern float DEG_1_HUDCompass;

void init_DEG_1_HUDCompass()
{
    DEG_1_HUDCompass = DEG_TO_RAD_HUDCompass;
}

// @f4 0x142a78940  bscore/bscoremath.h:57
namespace ns_init_DEG_270_HUDCompass {
extern float DEG_1_HUDCompass;
extern float real_43870000;
extern float DEG_270_HUDCompass;

void init_DEG_270_HUDCompass()
{
	DEG_270_HUDCompass = real_43870000 * DEG_1_HUDCompass;
}
}   // namespace ns_init_DEG_270_HUDCompass

// @f4 0x142a78960  bscore/bscoremath.h:52
namespace ns_init_DEG_90_HUDCompass {
extern float DEG_1_HUDCompass;
extern float real_42b40000;
extern float DEG_90_HUDCompass;

void init_DEG_90_HUDCompass()
{
	DEG_90_HUDCompass = real_42b40000 * DEG_1_HUDCompass;
}
}   // namespace ns_init_DEG_90_HUDCompass

// @f4 0x142a78980  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDCompass[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDCompass()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDCompass, 0);
}

// @f4 0x142a78990  game/interface/hud/HUDCompass.cpp:36


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bCompMarkerLog;   // INISetting "bCompMarkerLog:Interface"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bCompMarkerLog();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCompMarkerLog:Interface": registers it with the INISettingCollection.
// src: STRING "bCompMarkerLog:Interface" (the key of the setting at bCompMarkerLog)
void InitINISetting_bCompMarkerLog_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bCompMarkerLog);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bCompMarkerLog);
}

// @f4 0x142a78a50  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDCompass {
extern float fHk2BSScaleSC_HUDCompass;
extern float fBS2HkScaleSC_HUDCompass;

float init_bhkConvert_fBS2HkScaleSC_HUDCompass()
{
    fBS2HkScaleSC_HUDCompass = 1.0f / fHk2BSScaleSC_HUDCompass;
    return 1.0f / fHk2BSScaleSC_HUDCompass;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDCompass

// @f4 0x142a78a70  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCompass {
extern float DEG_15_HUDCompass;
extern float fMaxAngleToConsiderForwardC_HUDCompass;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCompass()
{
    fMaxAngleToConsiderForwardC_HUDCompass = DEG_15_HUDCompass;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCompass

// @f4 0x142a78a90  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDCompass {
extern float DEG_1_HUDCompass;
extern float fSmallAngleS_HUDCompass;

void init_Movement_Constants_fSmallAngleS_HUDCompass()
{
    fSmallAngleS_HUDCompass = DEG_1_HUDCompass;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDCompass

// @f4 0x142a78ab0  bspathfinding/MovementDefines.h:208
extern float DEG_1_HUDCompass;
extern float fSmallAngleSpeedS_HUDCompass;

void init_Movement_Constants_fSmallAngleSpeedS_HUDCompass()
{
    fSmallAngleSpeedS_HUDCompass = DEG_1_HUDCompass;
}

// @f4 0x142a78ad0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDCompass {
extern float fBS2HkScaleSC_HUDCompass;
extern float vBS2HkScaleSC_HUDCompass;
extern float vBS2HkScaleSC_m128_f32_1_HUDCompass;
extern float vBS2HkScaleSC_m128_f32_2_HUDCompass;

void init_bhkConvert_vBS2HkScaleSC_HUDCompass()
{
	vBS2HkScaleSC_HUDCompass = fBS2HkScaleSC_HUDCompass;
	vBS2HkScaleSC_m128_f32_1_HUDCompass = fBS2HkScaleSC_HUDCompass;
	vBS2HkScaleSC_m128_f32_2_HUDCompass = fBS2HkScaleSC_HUDCompass;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDCompass

// @f4 0x142a78b00  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDCompass {
extern float fHk2BSScaleSC_HUDCompass;
extern float vHk2BSScaleSC_HUDCompass;
extern float vHk2BSScaleSC_m128_f32_1_HUDCompass;
extern float vHk2BSScaleSC_m128_f32_2_HUDCompass;

void init_bhkConvert_vHk2BSScaleSC_HUDCompass()
{
	vHk2BSScaleSC_HUDCompass = fHk2BSScaleSC_HUDCompass;
	vHk2BSScaleSC_m128_f32_1_HUDCompass = fHk2BSScaleSC_HUDCompass;
	vHk2BSScaleSC_m128_f32_2_HUDCompass = fHk2BSScaleSC_HUDCompass;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDCompass

// @f4 0x142bc8190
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

// @f4 0x142bc81f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompass()
{
}

// @f4 0x142bc8200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDCompass {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDCompass()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HUDCompass

// @f4 0x142bc8210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompass {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompass()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompass

// @f4 0x142bc8220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDCompass {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDCompass()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HUDCompass

// @f4 0x142bc8230
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompass()
{
}

// @f4 0x142bc8240
namespace ns_atexit_bCompMarkerLog {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bCompMarkerLog:Interface".
extern SettingT<INISettingCollection> bCompMarkerLog;

// Exit-time destructor of the INI setting "bCompMarkerLog:Interface".  src: STRING "bCompMarkerLog:Interface" (the setting's key)
void DestroyINISetting_bCompMarkerLog_Interface()
{
    bCompMarkerLog.~SettingT();
}
}   // namespace ns_atexit_bCompMarkerLog

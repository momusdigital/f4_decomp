// Functions of game/interface/menus/PipboyPlayerInfoMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"

// @f4 0x140b9c0e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPlayerInfoMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPlayerInfoMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyPlayerInfoMenu_lambda_3917b636_operator_call

// @f4 0x140b9c130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPlayerInfoMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyPlayerInfoMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PipboyPlayerInfoMenu_lambda_4b841932_operator_call

// @f4 0x140b9c180  game/interface/menus/PipboyPlayerInfoMenu.cpp:53
// The base sub-menu constructor (PipboySubMenu).  src: vtable/RTTI in the executable
extern "C" void PipboySubMenu_ctor(void* self, void* arg1, void* arg2);

// PipboyPlayerInfoMenu's vftable.  src: RTTI vtable ??_7PipboyPlayerInfoMenu@@6B@
extern "C" unsigned char PipboyPlayerInfoMenu_vftable;

// Constructs a PipboyPlayerInfoMenu over its PipboySubMenu base and installs the
// derived vftable, returning the object.  src: RTTI (class key), reasoned name
void* ConstructPipboyPlayerInfoMenu(void* self, void* arDataObj, void* arMenuObj) {
    PipboySubMenu_ctor(self, arDataObj, arMenuObj);
    *(void**)self = &PipboyPlayerInfoMenu_vftable;
    return self;
}

// @f4 0x140b9c1b0  game/interface/menus/PipboyPlayerInfoMenu.cpp:59
namespace ns_PipboyPlayerInfoMenu_UpdateData {
struct FixedString { const char* text; };
struct MovieValue;
struct MovieInterface { void* dispatch; void* movie; };
struct MovieValue {
    MovieInterface* objectInterface;
    enum Kind { Undefined, UInt = 4, Number = 5, Display = 10, Managed = 0x40, Mask = 0x8f } type;
    union { void* object; double number; uint32_t integer; } data;
    void* auxiliary;
    MovieValue() : objectInterface(0), type(Undefined) {}
    MovieValue(double number) : objectInterface(0), type(Number) { data.number = number; }
    MovieValue(uint32_t number) : objectInterface(0), type(UInt) { data.integer = number; }
    bool IsManaged() const { return (type & Managed) != 0; }
    bool IsDisplay() const { return (type & Mask) == Display; }
    void Release();
    void Set(FixedString& name, MovieValue& input);
    void Read(const char* name, MovieValue& output);
    void ClearElements();
    void Append(MovieValue& item);
    void CreateObject(MovieValue& item);
};
const char* BSFixedStringCS_QString(FixedString*);
const char* BSFixedString_QString(FixedString*);
void Scaleform_GFx_Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, MovieValue*, bool);
void Scaleform_GFx_Value_ObjectInterface_GetMember(MovieInterface*, void*, const char*, MovieValue*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieInterface*, MovieValue*, void*);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(MovieInterface*, void*, unsigned, int);
void Scaleform_GFx_Value_ObjectInterface_PushBack(MovieInterface*, void*, MovieValue*);
void Scaleform_GFx_Movie_CreateObject(void*, MovieValue*, const char*, MovieValue*, unsigned);
void Scaleform_GFx_Movie_CreateArray(void*, MovieValue*);

inline void MovieValue::Release() {
    if (IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
        objectInterface = 0;
    }
    type = Undefined;
}
inline void MovieValue::Set(FixedString& name, MovieValue& input) {
    const char* text = BSFixedStringCS_QString(&name);
    Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, text, &input, IsDisplay());
}
inline void MovieValue::Read(const char* name, MovieValue& output) {
    Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data.object, name, &output, IsDisplay());
}
inline void MovieValue::ClearElements() { Scaleform_GFx_Value_ObjectInterface_RemoveElements(objectInterface, data.object, 0, -1); }
inline void MovieValue::Append(MovieValue& item) { Scaleform_GFx_Value_ObjectInterface_PushBack(objectInterface, data.object, &item); }
inline void MovieValue::CreateObject(MovieValue& item) { Scaleform_GFx_Movie_CreateObject(objectInterface->movie, &item, 0, 0, 0); }

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; int8_t day; } data;
};
struct PipCollection;
struct PipObject;
struct HashEntry { FixedString key; PipValue* value; HashEntry* next; };
void BSCRC32_GenerateCRC_uint64(uint32_t*, const char*, unsigned);
struct PipObject {
    PipValue base;
    uint32_t freeCount, capacity;
    uint32_t count, freeIndex;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;

    HashEntry* Find(const FixedString& key) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.text, 0);
        HashEntry* found = 0;
        if (entries) {
            HashEntry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.text == key.text) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry) break;
                } while (entry != sentinel);
            }
        }
        return found;
    }
    PipValue* Get(const FixedString& key) const {
        PipValue* value = 0;
        HashEntry* entry = Find(key);
        if (entry) value = entry->value;
        return value;
    }
};
struct PipCollection {
    void* dispatch;
    uint64_t id, owner;
    union { PipObject** objects; PipCollection** groups; } children;
};
struct PlayerInfoGroup;
struct PipboyManager {
    PlayerInfoGroup* PlayerInfo() { return reinterpret_cast<PlayerInfoGroup*>(reinterpret_cast<char*>(this) + 0xad8); }
};
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern __declspec(thread) int32_t etMemContextS;
struct AllocationContext {
    int32_t previous;
    void Enter(int32_t id) { previous = etMemContextS; etMemContextS = id; }
    void Leave() { etMemContextS = previous; }
};
PipObject* PipboyPlayerInfoData_QDataObject(PlayerInfoGroup*);
void PipboySubMenu_UpdateCSStringDataEntry(PipObject*, FixedString*, FixedString*, MovieValue*);
PipCollection* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipObject*, FixedString*);
PipValue* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(PipObject*, FixedString*);
PipValue* PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(PipObject*, FixedString*);
uint32_t PipboyArray_GetSize(PipCollection*);

extern FixedString PipboyPlayerInfoData_CurrentHealthKeySC, PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC; // CurrHP
extern FixedString PipboyPlayerInfoData_MaxHealthKeySC, PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC; // MaxHP
extern FixedString PipboyPlayerInfoData_ActionPointKeySC, PipboyPlayerInfoMenu_ScaleformActionPointKeySC; // CurrAP
extern FixedString PipboyPlayerInfoData_MaxActionPointKeySC, PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC; // MaxAP
extern FixedString PipboyPlayerInfoData_InventoryEncumbranceKeySC, PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC; // CurrWeight
extern FixedString PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC, PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC; // MaxWeight
extern FixedString PipboyPlayerInfoData_GoldKeySC, PipboyPlayerInfoMenu_ScaleformGoldKeySC; // Caps
extern FixedString PipboyPlayerInfoData_PerkPointsKeySC, PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC; // PerkPoints
extern FixedString PipboyPlayerInfoData_LevelKeySC, PipboyPlayerInfoMenu_ScaleformLevelKeySC; // XPLevel
extern FixedString PipboyPlayerInfoData_ExperiencePercentKeySC, PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC; // XPProgressPct
extern FixedString PipboyPlayerInfoData_DateMonthKeySC, PipboyPlayerInfoMenu_ScaleformDateMonthKeySC; // DateMonth
extern FixedString PipboyPlayerInfoData_DateDayKeySC, PipboyPlayerInfoMenu_ScaleformDateDayKeySC; // DateDay
extern FixedString PipboyPlayerInfoData_DateYearKeySC, PipboyPlayerInfoMenu_ScaleformDateYearKeySC; // DateYear
extern FixedString PipboyPlayerInfoData_TimeHourKeySC, PipboyPlayerInfoMenu_ScaleformTimeHourKeySC; // TimeHour
extern FixedString PipboyPlayerInfoData_CurrentHPGainKeySC, PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC; // CurrentHPGain
extern FixedString PipboyPlayerInfoData_PlayerNameKeySC, PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC; // PlayerName
extern FixedString PipboyPlayerInfoData_TotalDamageKeySC; // TotalDamages
extern FixedString PipboyPlayerInfoData_TotalResistKeySC; // TotalResists
extern FixedString PipboyPlayerInfoData_SlotResistKeySC; // SlotResists
extern FixedString PipboyPlayerInfoData_TypeKeySC, PipboyPlayerInfoMenu_ScaleformTypeKeySC; // type
extern FixedString PipboyPlayerInfoData_ValueKeySC, PipboyPlayerInfoMenu_ScaleformValueKeySC; // value

inline void SetUInt(MovieValue& item, FixedString& name, const PipValue* source) {
    MovieValue value(source->data.integer);
    item.Set(name, value);
    value.Release();
}
inline void SetFloat(MovieValue& item, FixedString& name, const PipValue* source) {
    MovieValue value(static_cast<double>(source->data.floating));
    item.Set(name, value);
    value.Release();
}

struct PipboyPlayerInfoMenu { void* dispatch; MovieValue* root; };

// Copies player statistics, damage totals and per-slot resistances into the Pip-Boy movie.
void PipboyPlayerInfoMenu_UpdateData(PipboyPlayerInfoMenu* view)
{
    AllocationContext context;
    context.Enter(0x44);
    PipObject* player = PipboyPlayerInfoData_QDataObject(BSTSingletonSDMBase_pinstanceS_PipboyDataManager->PlayerInfo());
    PipboySubMenu_UpdateCSStringDataEntry(player, &PipboyPlayerInfoData_PlayerNameKeySC, &PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC, view->root);
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_CurrentHealthKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_MaxHealthKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_ActionPointKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformActionPointKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_MaxActionPointKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_InventoryEncumbranceKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_GoldKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformGoldKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_PerkPointsKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_LevelKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformLevelKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_ExperiencePercentKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_DateMonthKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformDateMonthKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_DateDayKeySC)->data.day));
        root->Set(PipboyPlayerInfoMenu_ScaleformDateDayKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<uint32_t>(player->Get(PipboyPlayerInfoData_DateYearKeySC)->data.integer));
        root->Set(PipboyPlayerInfoMenu_ScaleformDateYearKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_TimeHourKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformTimeHourKeySC, value);
        value.Release();
    }
    {
        MovieValue* root = view->root;
        MovieValue value(static_cast<double>(player->Get(PipboyPlayerInfoData_CurrentHPGainKeySC)->data.floating));
        root->Set(PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC, value);
        value.Release();
    }
    MovieValue rScaleformTotalDamageData;
    view->root->Read(BSFixedString_QString(&PipboyPlayerInfoData_TotalDamageKeySC), rScaleformTotalDamageData);
    rScaleformTotalDamageData.ClearElements();
    PipCollection* damageData = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(player, &PipboyPlayerInfoData_TotalDamageKeySC);
    for (uint32_t i = 0; i < PipboyArray_GetSize(damageData); ++i) {
        MovieValue scaleformEntry;
        PipObject* record = damageData->children.objects[i];
        rScaleformTotalDamageData.CreateObject(scaleformEntry);
        SetUInt(scaleformEntry, PipboyPlayerInfoMenu_ScaleformTypeKeySC, PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(record, &PipboyPlayerInfoData_TypeKeySC));
        SetFloat(scaleformEntry, PipboyPlayerInfoMenu_ScaleformValueKeySC, PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(record, &PipboyPlayerInfoData_ValueKeySC));
        rScaleformTotalDamageData.Append(scaleformEntry);
        scaleformEntry.Release();
    }
    MovieValue rScaleformTotalResistData;
    MovieValue rScaleformTotalSlotData;
    view->root->Read(BSFixedString_QString(&PipboyPlayerInfoData_TotalResistKeySC), rScaleformTotalResistData);
    view->root->Read(BSFixedString_QString(&PipboyPlayerInfoData_SlotResistKeySC), rScaleformTotalSlotData);
    rScaleformTotalResistData.ClearElements();
    rScaleformTotalSlotData.ClearElements();
    PipCollection* resistanceData = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(player, &PipboyPlayerInfoData_TotalResistKeySC);
    PipCollection* slotData = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(player, &PipboyPlayerInfoData_SlotResistKeySC);
    for (uint32_t i = 0; i < PipboyArray_GetSize(resistanceData); ++i) {
        PipObject* record = resistanceData->children.objects[i];
        MovieValue scaleformEntry;
        rScaleformTotalResistData.CreateObject(scaleformEntry);
        SetUInt(scaleformEntry, PipboyPlayerInfoMenu_ScaleformTypeKeySC, PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(record, &PipboyPlayerInfoData_TypeKeySC));
        SetFloat(scaleformEntry, PipboyPlayerInfoMenu_ScaleformValueKeySC, PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(record, &PipboyPlayerInfoData_ValueKeySC));
        rScaleformTotalResistData.Append(scaleformEntry);
        scaleformEntry.Release();
    }
    MovieValue scaleformArray, scaleformEntry;
    for (uint32_t i = 0; i < PipboyArray_GetSize(slotData); ++i) {
        PipCollection* members = slotData->children.groups[i];
        Scaleform_GFx_Movie_CreateArray(rScaleformTotalSlotData.objectInterface->movie, &scaleformArray);
        for (uint32_t j = 0; j < PipboyArray_GetSize(members); ++j) {
            PipObject* record = members->children.objects[j];
            rScaleformTotalSlotData.CreateObject(scaleformEntry);
            SetUInt(scaleformEntry, PipboyPlayerInfoMenu_ScaleformTypeKeySC, PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(record, &PipboyPlayerInfoData_TypeKeySC));
            SetFloat(scaleformEntry, PipboyPlayerInfoMenu_ScaleformValueKeySC, PipboyObject_GetPrimitiveMember_float_ToggleRadioStationCommand(record, &PipboyPlayerInfoData_ValueKeySC));
            scaleformArray.Append(scaleformEntry);
        }
        rScaleformTotalSlotData.Append(scaleformArray);
    }
    scaleformEntry.Release();
    scaleformArray.Release();
    rScaleformTotalSlotData.Release();
    rScaleformTotalResistData.Release();
    rScaleformTotalDamageData.Release();
    context.Leave();
}
}   // namespace ns_PipboyPlayerInfoMenu_UpdateData

// @f4 0x140b9d580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPlayerInfoMenu_lambda_85331dbf_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPlayerInfoMenu_lambda_85331dbf_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyPlayerInfoMenu_lambda_85331dbf_operator_call

// @f4 0x140b9d600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPlayerInfoMenu_lambda_99b39168_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPlayerInfoMenu_lambda_99b39168_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyPlayerInfoMenu_lambda_99b39168_operator_call

// @f4 0x140b9d690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPlayerInfoMenu_lambda_9d2f138e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyPlayerInfoMenu_lambda_9d2f138e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyPlayerInfoMenu_lambda_9d2f138e_operator_call

// @f4 0x140b9d6b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPlayerInfoMenu_lambda_9d2f138e_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyPlayerInfoMenu_lambda_9d2f138e_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyPlayerInfoMenu_lambda_9d2f138e_helper_func_cdecl

// @f4 0x140b9d700  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPlayerInfoMenu_lambda_6b9f353a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPlayerInfoMenu_lambda_6b9f353a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyPlayerInfoMenu_lambda_6b9f353a_operator_call

// @f4 0x140b9d750  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPlayerInfoMenu_lambda_6b9f353a_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140b9d7d0  game/interface/PipboyObject.h:138
namespace ns_PipboyObject_GetPrimitiveMember_char {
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
}   // namespace ns_PipboyObject_GetPrimitiveMember_char

// @f4 0x140b9da20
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

// src: RTTI (.?AVPipboyPlayerInfoMenu@@)
class PipboyPlayerInfoMenu : public PipboySubMenu {
public:
    virtual ~PipboyPlayerInfoMenu() {}
};

// src: RTTI (slot 0 of PipboyPlayerInfoMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPlayerInfoMenu* object, unsigned int flags)
{
    object->PipboyPlayerInfoMenu::~PipboyPlayerInfoMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x142a88d90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPlayerInfoMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPlayerInfoMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPlayerInfoMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPlayerInfoMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPlayerInfoMenu

// @f4 0x142a88dc0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyPlayerInfoMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a88dd0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a88e20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPlayerInfoMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPlayerInfoMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPlayerInfoMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPlayerInfoMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPlayerInfoMenu

// @f4 0x142a88e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPlayerInfoMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPlayerInfoMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPlayerInfoMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPlayerInfoMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPlayerInfoMenu

// @f4 0x142a88e40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPlayerInfoMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPlayerInfoMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPlayerInfoMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPlayerInfoMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPlayerInfoMenu

// @f4 0x142a88e50  game/interface/menus/PipboyPlayerInfoMenu.cpp:34
namespace ns_init_PipboyPlayerInfoMenu_ScaleformActionPointKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformActionPointKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformActionPointKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "CurrAP" string and schedules its release.  src: STRING "CurrAP"
int init_PipboyPlayerInfoMenu_ScaleformActionPointKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformActionPointKeySC, "CurrAP");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformActionPointKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformActionPointKeySC

// @f4 0x142a88e80  game/interface/menus/PipboyPlayerInfoMenu.cpp:49
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "CurrentHPGain" string and schedules its release.  src: STRING "CurrentHPGain"
int init_PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC, "CurrentHPGain");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC);
}

// @f4 0x142a88eb0  game/interface/menus/PipboyPlayerInfoMenu.cpp:26
namespace ns_init_PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "CurrHP" string and schedules its release.  src: STRING "CurrHP"
int init_PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC, "CurrHP");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC

// @f4 0x142a88ee0  game/interface/menus/PipboyPlayerInfoMenu.cpp:41
namespace ns_init_PipboyPlayerInfoMenu_ScaleformDateDayKeySC {
extern char PipboyPlayerInfoMenu_ScaleformDateDayKeySC;
extern char atexit_PipboyPlayerInfoMenu_ScaleformDateDayKeySC;
extern void BSFixedStringCS_ctor_char(char*, const char*);
extern void atexit_atonexit(char*);

void init_PipboyPlayerInfoMenu_ScaleformDateDayKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformDateDayKeySC, "DateDay");
    atexit_atonexit(&atexit_PipboyPlayerInfoMenu_ScaleformDateDayKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformDateDayKeySC

// @f4 0x142a88f10  game/interface/menus/PipboyPlayerInfoMenu.cpp:40
namespace ns_init_PipboyPlayerInfoMenu_ScaleformDateMonthKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformDateMonthKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformDateMonthKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "DateMonth" string and schedules its release.  src: STRING "DateMonth"
int init_PipboyPlayerInfoMenu_ScaleformDateMonthKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformDateMonthKeySC, "DateMonth");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformDateMonthKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformDateMonthKeySC

// @f4 0x142a88f40  game/interface/menus/PipboyPlayerInfoMenu.cpp:42
namespace ns_init_PipboyPlayerInfoMenu_ScaleformDateYearKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformDateYearKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformDateYearKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "DateYear" string and schedules its release.  src: STRING "DateYear"
int init_PipboyPlayerInfoMenu_ScaleformDateYearKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformDateYearKeySC, "DateYear");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformDateYearKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformDateYearKeySC

// @f4 0x142a88f70  game/interface/menus/PipboyPlayerInfoMenu.cpp:37
namespace ns_init_PipboyPlayerInfoMenu_ScaleformExperienceKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformExperienceKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformExperienceKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "experience" string and schedules its release.  src: STRING "experience"
int init_PipboyPlayerInfoMenu_ScaleformExperienceKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformExperienceKeySC, "experience");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformExperienceKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformExperienceKeySC

// @f4 0x142a88fa0  game/interface/menus/PipboyPlayerInfoMenu.cpp:38
namespace ns_init_PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "XPProgressPct" string and schedules its release.  src: STRING "XPProgressPct"
int init_PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC, "XPProgressPct");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC

// @f4 0x142a88fd0  game/interface/menus/PipboyPlayerInfoMenu.cpp:30
namespace ns_init_PipboyPlayerInfoMenu_ScaleformGoldKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformGoldKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformGoldKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "Caps" string and schedules its release.  src: STRING "Caps"
int init_PipboyPlayerInfoMenu_ScaleformGoldKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformGoldKeySC, "Caps");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformGoldKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformGoldKeySC

// @f4 0x142a89000  game/interface/menus/PipboyPlayerInfoMenu.cpp:28
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "CurrWeight" string and schedules its release.  src: STRING "CurrWeight"
int init_PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC, "CurrWeight");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC);
}

// @f4 0x142a89030  game/interface/menus/PipboyPlayerInfoMenu.cpp:36
namespace ns_init_PipboyPlayerInfoMenu_ScaleformLevelKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformLevelKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformLevelKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "XPLevel" string and schedules its release.  src: STRING "XPLevel"
int init_PipboyPlayerInfoMenu_ScaleformLevelKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformLevelKeySC, "XPLevel");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformLevelKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformLevelKeySC

// @f4 0x142a89060  game/interface/menus/PipboyPlayerInfoMenu.cpp:35
namespace ns_init_PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "MaxAP" string and schedules its release.  src: STRING "MaxAP"
int init_PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC, "MaxAP");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC

// @f4 0x142a89090  game/interface/menus/PipboyPlayerInfoMenu.cpp:27
namespace ns_init_PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "MaxHP" string and schedules its release.  src: STRING "MaxHP"
int init_PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC, "MaxHP");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC

// @f4 0x142a890c0  game/interface/menus/PipboyPlayerInfoMenu.cpp:29
namespace ns_init_PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "MaxWeight" string and schedules its release.  src: STRING "MaxWeight"
int init_PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC, "MaxWeight");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC

// @f4 0x142a890f0  game/interface/menus/PipboyPlayerInfoMenu.cpp:33
namespace ns_init_PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "maxStamina" string and schedules its release.  src: STRING "maxStamina"
int init_PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC, "maxStamina");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC

// @f4 0x142a89120  game/interface/menus/PipboyPlayerInfoMenu.cpp:31
namespace ns_init_PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "PerkPoints" string and schedules its release.  src: STRING "PerkPoints"
int init_PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC, "PerkPoints");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC

// @f4 0x142a89150  game/interface/menus/PipboyPlayerInfoMenu.cpp:39
namespace ns_init_PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "PlayerName" string and schedules its release.  src: STRING "PlayerName"
int init_PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC, "PlayerName");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC

// @f4 0x142a89180  game/interface/menus/PipboyPlayerInfoMenu.cpp:46
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformSlotResistKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformSlotResistKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "SlotResists" string and schedules its release.  src: STRING "SlotResists"
int init_PipboyPlayerInfoMenu_ScaleformSlotResistKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformSlotResistKeySC, "SlotResists");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformSlotResistKeySC);
}

// @f4 0x142a891b0  game/interface/menus/PipboyPlayerInfoMenu.cpp:32
namespace ns_init_PipboyPlayerInfoMenu_ScaleformStaminaKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformStaminaKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformStaminaKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "stamina" string and schedules its release.  src: STRING "stamina"
int init_PipboyPlayerInfoMenu_ScaleformStaminaKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformStaminaKeySC, "stamina");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformStaminaKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformStaminaKeySC

// @f4 0x142a891e0  game/interface/menus/PipboyPlayerInfoMenu.cpp:43
namespace ns_init_PipboyPlayerInfoMenu_ScaleformTimeHourKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformTimeHourKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformTimeHourKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "TimeHour" string and schedules its release.  src: STRING "TimeHour"
int init_PipboyPlayerInfoMenu_ScaleformTimeHourKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformTimeHourKeySC, "TimeHour");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformTimeHourKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformTimeHourKeySC

// @f4 0x142a89210  game/interface/menus/PipboyPlayerInfoMenu.cpp:44
namespace ns_init_PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "TotalDamages" string and schedules its release.  src: STRING "TotalDamages"
int init_PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC, "TotalDamages");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC

// @f4 0x142a89240  game/interface/menus/PipboyPlayerInfoMenu.cpp:45
namespace ns_init_PipboyPlayerInfoMenu_ScaleformTotalResistKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformTotalResistKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformTotalResistKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "TotalResists" string and schedules its release.  src: STRING "TotalResists"
int init_PipboyPlayerInfoMenu_ScaleformTotalResistKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformTotalResistKeySC, "TotalResists");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformTotalResistKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformTotalResistKeySC

// @f4 0x142a89270  game/interface/menus/PipboyPlayerInfoMenu.cpp:47
namespace ns_init_PipboyPlayerInfoMenu_ScaleformTypeKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformTypeKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformTypeKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "type" string and schedules its release.  src: STRING "type"
int init_PipboyPlayerInfoMenu_ScaleformTypeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformTypeKeySC, "type");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformTypeKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformTypeKeySC

// @f4 0x142a892a0  game/interface/menus/PipboyPlayerInfoMenu.cpp:48
namespace ns_init_PipboyPlayerInfoMenu_ScaleformValueKeySC {
struct BSFixedString;
extern BSFixedString PipboyPlayerInfoMenu_ScaleformValueKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyPlayerInfoMenu_ScaleformValueKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_PipboyPlayerInfoMenu_ScaleformValueKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyPlayerInfoMenu_ScaleformValueKeySC, "value");
    return atexit_atonexit(atexit_PipboyPlayerInfoMenu_ScaleformValueKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoMenu_ScaleformValueKeySC

// @f4 0x142a892d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyPlayerInfoMenu {
extern float DEG_1_PipboyPlayerInfoMenu;
extern float DEG_15_PipboyPlayerInfoMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyPlayerInfoMenu()
{
    DEG_15_PipboyPlayerInfoMenu = DEG_1_PipboyPlayerInfoMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyPlayerInfoMenu

// @f4 0x142a892f0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PipboyPlayerInfoMenu;
extern float DEG_1_PipboyPlayerInfoMenu;

void init_DEG_1_PipboyPlayerInfoMenu()
{
    DEG_1_PipboyPlayerInfoMenu = DEG_TO_RAD_PipboyPlayerInfoMenu;
}

// @f4 0x142a89310  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyPlayerInfoMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyPlayerInfoMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyPlayerInfoMenu, 0);
}

// @f4 0x142a89320  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyPlayerInfoMenu {
extern float fHk2BSScaleSC_PipboyPlayerInfoMenu;
extern float fBS2HkScaleSC_PipboyPlayerInfoMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyPlayerInfoMenu()
{
    fBS2HkScaleSC_PipboyPlayerInfoMenu = 1.0f / fHk2BSScaleSC_PipboyPlayerInfoMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyPlayerInfoMenu

// @f4 0x142a89340  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPlayerInfoMenu {
extern float DEG_15_PipboyPlayerInfoMenu;
extern float fMaxAngleToConsiderForwardC_PipboyPlayerInfoMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPlayerInfoMenu()
{
    fMaxAngleToConsiderForwardC_PipboyPlayerInfoMenu = DEG_15_PipboyPlayerInfoMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPlayerInfoMenu

// @f4 0x142a89360  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPlayerInfoMenu {
extern float DEG_1_PipboyPlayerInfoMenu;
extern float fSmallAngleS_PipboyPlayerInfoMenu;

void init_Movement_Constants_fSmallAngleS_PipboyPlayerInfoMenu()
{
    fSmallAngleS_PipboyPlayerInfoMenu = DEG_1_PipboyPlayerInfoMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPlayerInfoMenu

// @f4 0x142a89380  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPlayerInfoMenu {
extern float DEG_1_PipboyPlayerInfoMenu;
extern float fSmallAngleSpeedS_PipboyPlayerInfoMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyPlayerInfoMenu()
{
    fSmallAngleSpeedS_PipboyPlayerInfoMenu = DEG_1_PipboyPlayerInfoMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPlayerInfoMenu

// @f4 0x142a893a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyPlayerInfoMenu {
extern float fBS2HkScaleSC_PipboyPlayerInfoMenu;
extern float vBS2HkScaleSC_PipboyPlayerInfoMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboyPlayerInfoMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboyPlayerInfoMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyPlayerInfoMenu()
{
    vBS2HkScaleSC_PipboyPlayerInfoMenu = fBS2HkScaleSC_PipboyPlayerInfoMenu;
    vBS2HkScaleSC_m128_f32_1_PipboyPlayerInfoMenu = fBS2HkScaleSC_PipboyPlayerInfoMenu;
    vBS2HkScaleSC_m128_f32_2_PipboyPlayerInfoMenu = fBS2HkScaleSC_PipboyPlayerInfoMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyPlayerInfoMenu

// @f4 0x142a893d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyPlayerInfoMenu {
extern float fHk2BSScaleSC_PipboyPlayerInfoMenu;
extern float vHk2BSScaleSC_PipboyPlayerInfoMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyPlayerInfoMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyPlayerInfoMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyPlayerInfoMenu()
{
    vHk2BSScaleSC_PipboyPlayerInfoMenu = fHk2BSScaleSC_PipboyPlayerInfoMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyPlayerInfoMenu = fHk2BSScaleSC_PipboyPlayerInfoMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyPlayerInfoMenu = fHk2BSScaleSC_PipboyPlayerInfoMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyPlayerInfoMenu

// @f4 0x142bcf590
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPlayerInfoMenu()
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

// @f4 0x142bcf5f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPlayerInfoMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPlayerInfoMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPlayerInfoMenu

// @f4 0x142bcf600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPlayerInfoMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPlayerInfoMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPlayerInfoMenu

// @f4 0x142bcf610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPlayerInfoMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPlayerInfoMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPlayerInfoMenu

// @f4 0x142bcf620
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformActionPointKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformActionPointKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformActionPointKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformActionPointKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformActionPointKeySC

// @f4 0x142bcf630
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformCurrentHPGainKeySC

// @f4 0x142bcf640
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformCurrentHealthKeySC

// @f4 0x142bcf650
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformDateDayKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformDateDayKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformDateDayKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformDateDayKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformDateDayKeySC

// @f4 0x142bcf660
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformDateMonthKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformDateMonthKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformDateMonthKeySC); }

// @f4 0x142bcf670
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformDateYearKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformDateYearKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformDateYearKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformDateYearKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformDateYearKeySC

// @f4 0x142bcf680
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformExperienceKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformExperienceKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformExperienceKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformExperienceKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformExperienceKeySC

// @f4 0x142bcf690
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformExperiencePercentKeySC

// @f4 0x142bcf6a0
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformGoldKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformGoldKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformGoldKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformGoldKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformGoldKeySC

// @f4 0x142bcf6b0
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformInventoryEncumbranceKeySC

// @f4 0x142bcf6c0
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformLevelKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformLevelKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformLevelKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformLevelKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformLevelKeySC

// @f4 0x142bcf6d0
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformMaxActionPointKeySC

// @f4 0x142bcf6e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformMaxHealthKeySC); }

// @f4 0x142bcf6f0
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformMaxInventoryEncumbranceKeySC

// @f4 0x142bcf700
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformMaxStaminaKeySC

// @f4 0x142bcf710
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformPerkPointsKeySC

// @f4 0x142bcf720
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformPlayerNameKeySC

// @f4 0x142bcf730
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformSlotResistKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformSlotResistKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformSlotResistKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformSlotResistKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformSlotResistKeySC

// @f4 0x142bcf740
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformStaminaKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformStaminaKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformStaminaKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformStaminaKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformStaminaKeySC

// @f4 0x142bcf750
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformTimeHourKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformTimeHourKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformTimeHourKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformTimeHourKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformTimeHourKeySC

// @f4 0x142bcf760
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformTotalDamageKeySC); }

// @f4 0x142bcf770
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformTotalResistKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformTotalResistKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformTotalResistKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformTotalResistKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformTotalResistKeySC

// @f4 0x142bcf780
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformTypeKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformTypeKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformTypeKeySC

// @f4 0x142bcf790
namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoMenu_ScaleformValueKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyPlayerInfoMenu_ScaleformValueKeySC() { BSFixedStringCS_dtor(&PipboyPlayerInfoMenu_ScaleformValueKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoMenu_ScaleformValueKeySC

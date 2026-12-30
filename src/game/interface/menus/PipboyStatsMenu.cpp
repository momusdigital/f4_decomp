// Functions of game/interface/menus/PipboyStatsMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/BSISoundDescriptor.h"
#include "types/BGSEquipSlot.h"

// @f4 0x140b9e550  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatsMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatsMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatsMenu_lambda_3917b636_operator_call

// @f4 0x140b9e5a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyStatsMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PipboyStatsMenu_lambda_4b841932_operator_call

// @f4 0x140b9e5f0  game/interface/menus/PipboyStatsMenu.cpp:42
namespace ns_PipboyStatsMenu_ctor {
struct PipboyStatsMenuVTable;

// src: RTTI for the menu name. The inherited state is opaque here.
struct PipboyStatsMenu
{
    const PipboyStatsMenuVTable* vtable;
    uintptr_t submenuState;
    uintptr_t submenuContext;
    int32_t selectedEntry;  // src: reasoned name for the signed selection sentinel.
    bool selectionChanged;  // src: reasoned name for the cleared selection state.
    bool refreshPending;    // src: reasoned name for the cleared refresh state.
};

extern const PipboyStatsMenuVTable PipboyStatsMenu_vftable;
void PipboySubMenu_ctor(PipboyStatsMenu* menu);

// src: RTTI for the menu name and the initialization of a new instance.
PipboyStatsMenu* ConstructPipboyStatsMenu(PipboyStatsMenu* menu)
{
    PipboySubMenu_ctor(menu);
    menu->vtable = &PipboyStatsMenu_vftable;
    menu->selectedEntry = -1;
    menu->selectionChanged = false;
    menu->refreshPending = false;
    return menu;
}
}   // namespace ns_PipboyStatsMenu_ctor

// @f4 0x140b9e630  game/interface/menus/PipboyStatsMenu.cpp:47
namespace ns_PipboyStatsMenu_UpdateData {
struct FixedString { const char* text; };
struct MovieInterface;
struct Value;
void Scaleform_GFx_Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, const Value*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieInterface*, Value*, void*);
struct Value {
    MovieInterface* objectInterface;
    enum Type { UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; } data;
    void* DataAux;
    explicit Value(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit Value(float value) : objectInterface(0), type(Number) { data.floating = value; }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Set(const char* name, Value& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; bool boolean; int32_t signedInteger; FixedString string; } data;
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
            HashEntry* entry = entries + (static_cast<size_t>(capacity - 1) & hash);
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

struct PipDataManager { unsigned char dataGroups[0x168]; PipObject* stats; };
extern PipDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern FixedString PipboyStatsData_StimpakCountKeySC;
extern FixedString PipboyStatsData_RadawayCountKeySC;
extern FixedString PipboyStatsData_HeadConditionKeySC;
extern FixedString PipboyStatsData_TorsoConditionKeySC;
extern FixedString PipboyStatsData_LArmConditionKeySC;
extern FixedString PipboyStatsData_RArmConditionKeySC;
extern FixedString PipboyStatsData_LLegConditionKeySC;
extern FixedString PipboyStatsData_RLegConditionKeySC;
extern FixedString PipboyStatsData_HeadFlagKeySC;
extern FixedString PipboyStatsData_BodyFlagKeySC;
struct PipboyStatsMenu {
    void* methods;
    Value* display;
    void Set(const char* name, Value& value) {
        display->Set(name, value);
        value.Release();
    }
};
void PipboyStatsMenu_UpdateActiveEffects(PipboyStatsMenu*);
void PipboyStatsMenu_UpdateData(PipboyStatsMenu* menu) {
    PipObject* stats = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->stats;
    {
        Value value(stats->Get(PipboyStatsData_StimpakCountKeySC)->data.integer);
        menu->Set("StimpakCount", value);
    }
    {
        Value value(stats->Get(PipboyStatsData_RadawayCountKeySC)->data.integer);
        menu->Set("RadawayCount", value);
    }
    {
        Value value(stats->Get(PipboyStatsData_HeadConditionKeySC)->data.floating);
        menu->Set("HeadCondition", value);
    }
    {
        Value value(stats->Get(PipboyStatsData_TorsoConditionKeySC)->data.floating);
        menu->Set("TorsoCondition", value);
    }
    {
        Value value(stats->Get(PipboyStatsData_LArmConditionKeySC)->data.floating);
        menu->Set("LArmCondition", value);
    }
    {
        Value value(stats->Get(PipboyStatsData_RArmConditionKeySC)->data.floating);
        menu->Set("RArmCondition", value);
    }
    {
        Value value(stats->Get(PipboyStatsData_LLegConditionKeySC)->data.floating);
        menu->Set("LLegCondition", value);
    }
    {
        Value value(stats->Get(PipboyStatsData_RLegConditionKeySC)->data.floating);
        menu->Set("RLegCondition", value);
    }
    {
        Value value(stats->Get(PipboyStatsData_HeadFlagKeySC)->data.integer);
        menu->Set("HeadFlags", value);
    }
    {
        Value value(stats->Get(PipboyStatsData_BodyFlagKeySC)->data.integer);
        menu->Set("BodyFlags", value);
    }
    PipboyStatsMenu_UpdateActiveEffects(menu);
}
}   // namespace ns_PipboyStatsMenu_UpdateData

// @f4 0x140b9ee10  game/interface/menus/PipboyStatsMenu.cpp:68
namespace ns_PipboyStatsMenu_UpdateActiveEffects {
struct FixedString { const char* text; };
struct MovieInterface {void* methods; void* movie;};
struct MovieValue;
void Scaleform_GFx_Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, const MovieValue*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieInterface*, MovieValue*, void*);
struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, String = 6, Array = 9, UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; } data;
    void* movieState;
    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue(const char* v) : objectInterface(0), type(String) { data.text = v; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit MovieValue(float value) : objectInterface(0), type(Number) { data.floating = value; }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }
    void Clear() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void Set(const char* name, MovieValue& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; bool boolean; int32_t signedInteger; FixedString string; } data;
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
            HashEntry* entry = entries + (static_cast<size_t>(capacity - 1) & hash);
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


struct PipCollection { void* methods; uint64_t id, owner; PipObject** objects; };
struct PipDataManager { unsigned char otherGroups[0x170]; PipCollection* activeEffects; };
extern PipDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
    struct PipboyStatsMenu { void* methods; MovieValue* display;
    void UpdateActiveEffects();
};
struct BSString {
    char* text;
    uint16_t length, capacity;
    BSString() : text(0), length(0), capacity(0) {}
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*,uint32_t*);
void MemoryManager_Deallocate(MemoryManager*,void*,bool);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString*,const char*,uint32_t);
bool Scaleform_GFx_Value_ObjectInterface_GetMember(MovieInterface*, void*, const char*, MovieValue*, bool);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(MovieInterface*, void*, uint32_t, int32_t);
void Scaleform_GFx_Movie_CreateObject(void*, MovieValue*, const char*, MovieValue*, uint32_t);
void Scaleform_GFx_Movie_CreateArray(void*, MovieValue*);
void Scaleform_GFx_Value_ObjectInterface_PushBack(MovieInterface*, void*, MovieValue*);
uint32_t PipboyArray_GetSize(PipCollection*);
extern __declspec(thread) int32_t etMemContextS;
extern FixedString PipboyStatsData_ActiveEffectSourceNameKeySC, PipboyStatsData_ActiveEffectTypeKeySC, PipboyStatsData_ActiveEffectsArrayKeySC, PipboyStatsData_ActiveEffectEntryNameKeySC, PipboyStatsData_ActiveEffectEntryValueKeySC, PipboyStatsData_ActiveEffectEntryDurationKeySC, PipboyStatsData_ActiveEffectEntryActiveKeySC, PipboyStatsData_ActiveEffectEntryCustomDescKeySC, PipboyStatsData_ActiveEffectEntryShowPercentKeySC;
template<class T> inline void SetProperty(MovieValue& object, const char* name, T input) {
    MovieValue value(input);
    object.Set(name, value);
    value.Release();
}
inline char* TakeText(BSString& text) {
    char* data = text.text;
    text.text = 0;
    text.length = text.capacity = 0;
    return data;
}
inline void FreeText(char* data) {
    if (data) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
    }
}
struct AllocationContext {
    int32_t previous;
    void Enter(int32_t context) { previous = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = previous; }
};
void PipboyStatsMenu::UpdateActiveEffects() {
    AllocationContext allocation;
    allocation.Enter(0x44);
    MovieValue sfEffectsArrayObj;
    MovieValue* display = this->display;
    Scaleform_GFx_Value_ObjectInterface_GetMember(display->objectInterface, display->data.object, "ActiveEffects", &sfEffectsArrayObj, (display->type & MovieValue::Mask) == MovieValue::Display);
    if ((sfEffectsArrayObj.type & MovieValue::Mask) == MovieValue::Array) {
        Scaleform_GFx_Value_ObjectInterface_RemoveElements(sfEffectsArrayObj.objectInterface, sfEffectsArrayObj.data.object, 0, -1);
        void* movie = sfEffectsArrayObj.objectInterface->movie;
        PipCollection* groups = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->activeEffects;
        MovieValue sfActiveEffectObj;
        for (uint32_t i=0; i<PipboyArray_GetSize(groups); ++i) {
            PipObject* record = groups->objects[i];
            uint32_t type = record->Get(PipboyStatsData_ActiveEffectTypeKeySC)->data.integer;
            if (type == 59) continue;
            PipCollection* children = reinterpret_cast<PipCollection*>(record->Get(PipboyStatsData_ActiveEffectsArrayKeySC));
            MovieValue sfEffectEntriesArray, sfEffectEntryObj;
            for (uint32_t j=0; j<PipboyArray_GetSize(children); ++j) {
                PipObject* child = children->objects[j];
                if (!child->Get(PipboyStatsData_ActiveEffectEntryActiveKeySC)->data.boolean) continue;
                Scaleform_GFx_Movie_CreateObject(movie,&sfEffectEntryObj,0,0,0);
                {
                    const char* label = child->Get(PipboyStatsData_ActiveEffectEntryNameKeySC)->data.string.text;
                    BSString text;
                    BSStringT_char_1_DynamicMemoryManagementPol_Set(&text, label ? label : "", 0);
                    char* data = TakeText(text);
                    MovieValue name(data ? data : "");
                    sfEffectEntryObj.Set("text", name);
                    name.Clear();
                    FreeText(data);
                }
                {
                    MovieValue value(child->Get(PipboyStatsData_ActiveEffectEntryValueKeySC)->data.floating);
                    sfEffectEntryObj.Set("value", value);
                    value.Release();
                }
                if (child->Get(PipboyStatsData_ActiveEffectEntryDurationKeySC)) {
                    MovieValue duration(child->Get(PipboyStatsData_ActiveEffectEntryDurationKeySC)->data.floating);
                    sfEffectEntryObj.Set("duration", duration);
                    duration.Release();
                }
                SetProperty(sfEffectEntryObj,"showAsPercent",child->Get(PipboyStatsData_ActiveEffectEntryShowPercentKeySC)->data.boolean);
                if (PipValue* custom = child->Get(PipboyStatsData_ActiveEffectEntryCustomDescKeySC))
                    SetProperty(sfEffectEntryObj,"usesCustomDesc",custom->data.boolean);
                if (!(sfEffectEntriesArray.type & MovieValue::Mask)) Scaleform_GFx_Movie_CreateArray(movie,&sfEffectEntriesArray);
                Scaleform_GFx_Value_ObjectInterface_PushBack(sfEffectEntriesArray.objectInterface,sfEffectEntriesArray.data.object,&sfEffectEntryObj);
            }
            if (sfEffectEntriesArray.type & MovieValue::Mask) {
                Scaleform_GFx_Movie_CreateObject(movie,&sfActiveEffectObj,0,0,0);
                {
                    const char* label = record->Get(PipboyStatsData_ActiveEffectSourceNameKeySC)->data.string.text;
                    BSString text;
                    BSStringT_char_1_DynamicMemoryManagementPol_Set(&text, label ? label : "", 0);
                    char* data = TakeText(text);
                    MovieValue name(data ? data : "");
                    sfActiveEffectObj.Set("text", name);
                    name.Clear();
                    FreeText(data);
                }
                SetProperty(sfActiveEffectObj,"type",type);
                sfActiveEffectObj.Set("effects",sfEffectEntriesArray);
                Scaleform_GFx_Value_ObjectInterface_PushBack(sfEffectsArrayObj.objectInterface,sfEffectsArrayObj.data.object,&sfActiveEffectObj);
            }
            sfEffectEntryObj.Clear();
            sfEffectEntriesArray.Clear();
        }
        sfActiveEffectObj.Clear();
    }
    sfEffectsArrayObj.Clear();
    allocation.Leave();
}
}   // namespace ns_PipboyStatsMenu_UpdateActiveEffects

// @f4 0x140b9f8c0  game/interface/menus/PipboyStatsMenu.cpp:137
namespace ns_PipboyStatsMenu_UseStimpak {
class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm
{
public:
    unsigned GetInventoryObjectCount(const TESBoundObject* object) const;
};

class Actor : public TESObjectREFR
{
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long m_uiRefCount;
};


class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* instance);
    TESForm* pForm;
    TBO_InstanceData* pInstanceData;
};

class ActorEquipManager
{
public:
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, unsigned int auiStackCount, unsigned int auiQueueMode,
                     const BGSEquipSlot* equipSlot, bool a6, bool a7, bool a8, bool a9, bool a10);
};

namespace UIUtils
{
void PlayPipboySound(const char* name);
}

extern Actor* pPlayer_2;
extern TESBoundObject* StimpakObject_pForm;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

class PipboyStatsMenu
{
public:
    void UseStimpak();
};

// src: PC_PDB_2019 0x140b9f8c0
void PipboyStatsMenu::UseStimpak()
{
    if (pPlayer_2->GetInventoryObjectCount(StimpakObject_pForm) > 0)
    {
        BGSObjectInstance object(StimpakObject_pForm, 0);
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(pPlayer_2, object, 0, 1, 0, false, false, true, false, false);
        TBO_InstanceData* instanceData = object.pInstanceData;
        if (instanceData && _InterlockedDecrement(&instanceData->m_uiRefCount) == 0)
            delete instanceData;
    }
    else
    {
        UIUtils::PlayPipboySound("UIMenuCancel");
    }
}
}   // namespace ns_PipboyStatsMenu_UseStimpak

// @f4 0x140b9f970  game/interface/menus/PipboyStatsMenu.cpp:150
namespace ns_PipboyStatsMenu_UseRadaway {
void BGSObjectInstance_ctor_TESForm(void*, char*, uint32_t);
void ActorEquipManager_EquipObject(char*, char*, void*, uint32_t, uint32_t, uint64_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t);
extern char* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern char* RadAwayObject_pForm;
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyStatsMenu_UseRadaway()
{
    struct Local60 {
        uint64_t f0;
        char* f8;
    };
    Local60 out1;
    char* value1 = RadAwayObject_pForm;
    BGSObjectInstance_ctor_TESForm(&out1, value1, 0);
    char* value3 = pPlayer_2;
    char* value4 = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
    ActorEquipManager_EquipObject(value4, value3, &out1, 0, 0x1, 0x0, 0x0, 0x0, 0x1, 0x0, 0x0);
    char* value6 = out1.f8;
    if (value6 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value6 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value8 = *reinterpret_cast<char**>(value6);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value6))[0](value6, 1);
        }
    }
}
}   // namespace ns_PipboyStatsMenu_UseRadaway

// @f4 0x140b9fa00  game/interface/menus/PipboyStatsMenu.cpp:156
namespace ns_PipboyStatsMenu_PlayPerkSound {

struct BGSSoundDescriptor {
    BSISoundDescriptor* GetInterface() { return reinterpret_cast<BSISoundDescriptor*>(reinterpret_cast<uint8_t*>(this) + 0x20); }
};

class TESFileArray;
class TESForm {
public:
    const void* const* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BGSSoundDescriptorForm : public TESForm {
public:
    BGSSoundDescriptor* GetDescriptor() { return *reinterpret_cast<BGSSoundDescriptor**>(reinterpret_cast<uint8_t*>(this) + 0x88); }
};

struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint32_t state;

    bool BSSoundHandle_Stop();
    bool Play();
};

struct BSAudioManager {
    bool GetSoundHandle(BSSoundHandle* handle, BSISoundDescriptor* descriptor, float delay, uint32_t flags, void* source);
};

BSAudioManager* BSAudioManager_QInstance();
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

struct PipboyStatsMenu {
    void* unk00;
    void* rDataObj;
    void* rMenuObj;
    BSSoundHandle sound;

    void PipboyStatsMenu_PlayPerkSound(uint32_t formID);
};

// Replaces the emitter's sound with the sound descriptor form of the given ID and starts it.
void PipboyStatsMenu::PipboyStatsMenu_PlayPerkSound(uint32_t aPerkID)
{
    BGSSoundDescriptor* descriptor = 0;
    TESForm* form = TESForm_GetFormByNumericID(aPerkID);
    if (form && form->formType == 0x5f) {
        descriptor = static_cast<BGSSoundDescriptorForm*>(form)->GetDescriptor();
    }
    sound.BSSoundHandle_Stop();
    if (descriptor) {
        BSAudioManager_QInstance()->GetSoundHandle(&sound, descriptor->GetInterface(), 0.0f, 0x10, 0);
        sound.Play();
    }
}
}   // namespace ns_PipboyStatsMenu_PlayPerkSound

// @f4 0x140b9fa80  game/interface/menus/PipboyStatsMenu.cpp:175
namespace ns_PipboyStatsMenu_StopPerkSound {
struct PipboyStatsMenu;

struct PipboyStatsMenu
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void StopPerkSound();
};

void BSSoundHandle_Stop(void*);

void PipboyStatsMenu::StopPerkSound()
{
    BSSoundHandle_Stop(&m18);
}
}   // namespace ns_PipboyStatsMenu_StopPerkSound

// @f4 0x140b9fa90  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* PipboyStatsMenu_lambda_4fde7147_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140b9faa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatsMenu_lambda_4fde7147_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatsMenu_lambda_4fde7147_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatsMenu_lambda_4fde7147_operator_call

// @f4 0x140b9fb20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatsMenu_lambda_d1b6a301_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatsMenu_lambda_d1b6a301_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatsMenu_lambda_d1b6a301_operator_call

// @f4 0x140b9fba0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatsMenu_lambda_23f0b500_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatsMenu_lambda_23f0b500_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatsMenu_lambda_23f0b500_operator_call

// @f4 0x140b9fc30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsMenu_lambda_86e93fdf_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyStatsMenu_lambda_86e93fdf_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyStatsMenu_lambda_86e93fdf_operator_call

// @f4 0x140b9fc50  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyStatsMenu_lambda_86e93fdf_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}

// @f4 0x140b9fca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsMenu_lambda_0edc3a3e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatsMenu_lambda_0edc3a3e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatsMenu_lambda_0edc3a3e_operator_call

// @f4 0x140b9fcf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsMenu_lambda_0edc3a3e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatsMenu_lambda_0edc3a3e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatsMenu_lambda_0edc3a3e_helper_func_cdecl

// @f4 0x140b9fd50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsMenu_lambda_e94d7415_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatsMenu_lambda_e94d7415_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatsMenu_lambda_e94d7415_operator_call

// @f4 0x140b9fda0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsMenu_lambda_e94d7415_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatsMenu_lambda_e94d7415_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatsMenu_lambda_e94d7415_helper_func_cdecl

// @f4 0x140b9fe00
namespace ns_PipboyStatsMenu_scalar_deleting_dtor {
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

// src: RTTI (.?AVPipboyStatsMenu@@)
class PipboyStatsMenu : public PipboySubMenu {
public:
    virtual ~PipboyStatsMenu() {}
};

// src: RTTI (slot 0 of PipboyStatsMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatsMenu* object, unsigned int flags)
{
    object->PipboyStatsMenu::~PipboyStatsMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyStatsMenu_scalar_deleting_dtor

// @f4 0x142a895f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsMenu

// @f4 0x142a89620  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyStatsMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a89630  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a89680  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyStatsMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyStatsMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyStatsMenu);
}

// @f4 0x142a89690  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyStatsMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyStatsMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyStatsMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyStatsMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyStatsMenu

// @f4 0x142a896a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyStatsMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyStatsMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyStatsMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyStatsMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyStatsMenu

// @f4 0x142a896b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyStatsMenu {
extern float DEG_1_PipboyStatsMenu;
extern float DEG_15_PipboyStatsMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyStatsMenu()
{
    DEG_15_PipboyStatsMenu = DEG_1_PipboyStatsMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyStatsMenu

// @f4 0x142a896d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyStatsMenu {
extern float DEG_TO_RAD_PipboyStatsMenu;
extern float DEG_1_PipboyStatsMenu;

void init_DEG_1_PipboyStatsMenu()
{
    DEG_1_PipboyStatsMenu = DEG_TO_RAD_PipboyStatsMenu;
}
}   // namespace ns_init_DEG_1_PipboyStatsMenu

// @f4 0x142a896f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyStatsMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyStatsMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyStatsMenu, 0);
}

// @f4 0x142a89700  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatsMenu {
extern float fHk2BSScaleSC_PipboyStatsMenu;
extern float fBS2HkScaleSC_PipboyStatsMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyStatsMenu()
{
    fBS2HkScaleSC_PipboyStatsMenu = 1.0f / fHk2BSScaleSC_PipboyStatsMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatsMenu

// @f4 0x142a89720  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatsMenu {
extern float DEG_15_PipboyStatsMenu;
extern float fMaxAngleToConsiderForwardC_PipboyStatsMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatsMenu()
{
    fMaxAngleToConsiderForwardC_PipboyStatsMenu = DEG_15_PipboyStatsMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatsMenu

// @f4 0x142a89740  bspathfinding/MovementDefines.h:205
extern float DEG_1_PipboyStatsMenu;
extern float fSmallAngleS_PipboyStatsMenu;

void init_Movement_Constants_fSmallAngleS_PipboyStatsMenu()
{
    fSmallAngleS_PipboyStatsMenu = DEG_1_PipboyStatsMenu;
}

// @f4 0x142a89760  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyStatsMenu {
extern float DEG_1_PipboyStatsMenu;
extern float fSmallAngleSpeedS_PipboyStatsMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyStatsMenu()
{
    fSmallAngleSpeedS_PipboyStatsMenu = DEG_1_PipboyStatsMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyStatsMenu

// @f4 0x142a89780  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatsMenu {
extern float fBS2HkScaleSC_PipboyStatsMenu;
extern float vBS2HkScaleSC_PipboyStatsMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboyStatsMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboyStatsMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyStatsMenu()
{
    vBS2HkScaleSC_PipboyStatsMenu = fBS2HkScaleSC_PipboyStatsMenu;
    vBS2HkScaleSC_m128_f32_1_PipboyStatsMenu = fBS2HkScaleSC_PipboyStatsMenu;
    vBS2HkScaleSC_m128_f32_2_PipboyStatsMenu = fBS2HkScaleSC_PipboyStatsMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatsMenu

// @f4 0x142a897b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatsMenu {
extern float fHk2BSScaleSC_PipboyStatsMenu;
extern float vHk2BSScaleSC_PipboyStatsMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyStatsMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyStatsMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyStatsMenu()
{
    vHk2BSScaleSC_PipboyStatsMenu = fHk2BSScaleSC_PipboyStatsMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyStatsMenu = fHk2BSScaleSC_PipboyStatsMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyStatsMenu = fHk2BSScaleSC_PipboyStatsMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatsMenu

// @f4 0x142bcf830
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsMenu {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsMenu()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsMenu

// @f4 0x142bcf890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyStatsMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyStatsMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyStatsMenu

// @f4 0x142bcf8a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyStatsMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyStatsMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyStatsMenu

// @f4 0x142bcf8b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyStatsMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyStatsMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyStatsMenu

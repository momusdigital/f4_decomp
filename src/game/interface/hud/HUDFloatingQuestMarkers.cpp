// Functions of game/interface/hud/HUDFloatingQuestMarkers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "shared/ArrayCount.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "BSTArray_inst.h"
#include "types/HUDMarkerData.h"
#include "types/BSFixedStringCS.h"
#include "types/ScrapHeap.h"

// @f4 0x140a36c20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDFloatingQuestMarkers_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDFloatingQuestMarkers_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDFloatingQuestMarkers_lambda_3917b636_operator_call

// @f4 0x140a36c70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFloatingQuestMarkers_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDFloatingQuestMarkers_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDFloatingQuestMarkers_lambda_4b841932_operator_call

// @f4 0x140a36cc0  game/interface/hud/HUDFloatingQuestMarkers.cpp:77
namespace ns_HUDFloatingQuestMarkers_ctor {
struct HUDFloatingQuestMarkers;

struct Memberf8_Object
{
	char data[0x10];
};

struct Member108_Object
{
	char data[0x8];
};

struct HUDFloatingQuestMarkers
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	Memberf8_Object FloatingQuestMarkersA;
	Member108_Object k108;
	unsigned char ShowFQMSettingEnabled;
};

extern unsigned char bShowFloatingQuestMarkers_uValue_str;
extern void* HUDFloatingQuestMarkers_vftable_BSGFxDisplayObject[];
extern void* HUDFloatingQuestMarkers_vftable_BSTEventSink[];
unsigned __int64 nsHUDModes_QFQMModesA();
void HUDComponentBase_ctor(HUDFloatingQuestMarkers*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void HUDComponentBase_SetWidgetDisplayEnabled(HUDFloatingQuestMarkers*, unsigned int);

HUDFloatingQuestMarkers* HUDFloatingQuestMarkers_ctor(HUDFloatingQuestMarkers* apThis, unsigned __int64 arFlashObject, unsigned __int64 apMemberName)
{
	unsigned __int64 fQMModesA = nsHUDModes_QFQMModesA();
	unsigned __int64 v0 = fQMModesA;
	HUDComponentBase_ctor(apThis, arFlashObject, apMemberName, v0);
	apThis->pVtable = HUDFloatingQuestMarkers_vftable_BSGFxDisplayObject;
	apThis->pVtable50 = HUDFloatingQuestMarkers_vftable_BSTEventSink;
	BSTArrayHeapAllocator_ctor(&apThis->FloatingQuestMarkersA);
	BSTArrayBase_ctor(&apThis->k108);
	apThis->ShowFQMSettingEnabled = (unsigned char)bShowFloatingQuestMarkers_uValue_str;
	HUDComponentBase_SetWidgetDisplayEnabled(apThis, bShowFloatingQuestMarkers_uValue_str);
	return apThis;
}
}   // namespace ns_HUDFloatingQuestMarkers_ctor

// @f4 0x140a36d50  game/interface/hud/HUDFloatingQuestMarkers.cpp:142
namespace ns_HUDFloatingQuestMarkers_UpdateDisplayObject {
extern "C" uint8_t bShowFloatingQuestMarkers_uValue_str;
extern "C" void HUDComponentBase_SetWidgetDisplayEnabled(void* self, uint8_t value);
extern "C" void HUDFloatingQuestMarkers_UpdateFloatingQuestMarkers(void* self);
extern "C" void HUDComponentBase_UpdateDisplayObject(void* self);

struct HUDFloatingQuestMarkers {
    void** vtable;
    uint8_t unk08[0x108];
    uint8_t ShowFQMSettingEnabled;
};

extern "C" void HUDFloatingQuestMarkers_UpdateDisplayObject(HUDFloatingQuestMarkers* self)
{
    uint8_t value = bShowFloatingQuestMarkers_uValue_str;
    if (self->ShowFQMSettingEnabled != value) {
        self->ShowFQMSettingEnabled = value;
        HUDComponentBase_SetWidgetDisplayEnabled(self, bShowFloatingQuestMarkers_uValue_str);
    }
    void** vt = self->vtable;
    typedef bool (*Fn38)(void*);
    if (reinterpret_cast<Fn38>(vt[7])(self)) {
        HUDFloatingQuestMarkers_UpdateFloatingQuestMarkers(self);
    }
    HUDComponentBase_UpdateDisplayObject(self);
}
}   // namespace ns_HUDFloatingQuestMarkers_UpdateDisplayObject

// @f4 0x140a36db0  game/interface/hud/HUDFloatingQuestMarkers.cpp:82
namespace ns_HUDFloatingQuestMarkers_SetColor {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The HUD colors.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum HUDColorTypes {
    HUDColorTypes_0,
    HUDColorTypes_1,
    HUDColorTypes_2,
    HUDColorTypes_3,
    HUDColorTypes_4,
    HUDColorTypes_5
};

// A HUD movie clip whose color follows the HUD color setting.  src: RTTI
class BSGFxShaderFXTarget {
public:
    // BSGFxShaderFXTarget::SetToHUDColor  // src: modding community (Buffout 4 PDB)
    void SetToHUDColor(bool useAltColor);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  // src: modding community (Buffout 4 PDB)
    void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(HUDColorTypes color, float strength);

    uint8_t pad000[0xf0];
    bool useAltColor;  // src: reasoned (+0xf0)
    uint8_t pad0f1[0xbf];  // src: reasoned (the size is 0xb0 in the meters)
};

// A BSTArray of HUD clips.  src: modding community (Buffout 4 PDB, name); layout src: shared header
struct FXTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BSGFxShaderFXTarget** begin() { return empty() ? 0 : static_cast<BSGFxShaderFXTarget**>(data); }
    BSGFxShaderFXTarget** end() { return empty() ? 0 : static_cast<BSGFxShaderFXTarget**>(data) + size; }
};

// The quest markers floating over the world.  src: RTTI
class HUDFloatingQuestMarkers {
public:
    // HUDFloatingQuestMarkers::SetColor  // src: modding community (Buffout 4 PDB)
    void SetColor();

    uint8_t pad000[0xf8];  // src: reasoned (the markers start at +0xf8)
    FXTargetArray markers;
};

// Gives every marker the HUD color.
void HUDFloatingQuestMarkers::SetColor()
{
    for (BSGFxShaderFXTarget* marker : markers) {
        marker->SetToHUDColor(marker->useAltColor);
    }
}
}   // namespace ns_HUDFloatingQuestMarkers_SetColor

// @f4 0x140a37360  game/interface/hud/HUDFloatingQuestMarkers.cpp:31
namespace ns_HUDFloatingQuestMarkers_QuestMarker_ctor {
struct QuestMarker;



struct QuestMarker
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x58];
	HUDMarkerData CompassMarkerData;
	BSFixedStringCS MajorFrameLabel;
	unsigned char bShowHUDWarningColor;
};

extern void* HUDFloatingQuestMarkers_QuestMarker_vftable_BSGFxDisplayObject[];
extern void* HUDFloatingQuestMarkers_QuestMarker_vftable_BSTEventSink[];
void BSGFxShaderFXTarget_ctor_BSGFxDisplayObject();
void HUDMarkerData_ctor(void*);
void BSFixedStringCS_ctor(void*);
void BSGFxShaderFXTarget_SetToHUDColor(QuestMarker*, unsigned int);

QuestMarker* HUDFloatingQuestMarkers_QuestMarker_ctor(QuestMarker* apThis)
{
	BSGFxShaderFXTarget_ctor_BSGFxDisplayObject();
	apThis->pVtable = HUDFloatingQuestMarkers_QuestMarker_vftable_BSGFxDisplayObject;
	apThis->pVtable50 = HUDFloatingQuestMarkers_QuestMarker_vftable_BSTEventSink;
	HUDMarkerData_ctor(&apThis->CompassMarkerData);
	BSFixedStringCS_ctor(&apThis->MajorFrameLabel);
	apThis->bShowHUDWarningColor = 0;
	BSGFxShaderFXTarget_SetToHUDColor(apThis, 0);
	return apThis;
}
}   // namespace ns_HUDFloatingQuestMarkers_QuestMarker_ctor

// @f4 0x140a37520  game/interface/hud/HUDFloatingQuestMarkers.cpp:67
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it

void BSGFxDisplayObjectScopedUpdate_SetAlpha(DisplayObjectView* view, float alpha);  // sets its alpha

// src: reasoned name. A display object with a fade counter at +0xd4.
struct FadedDisplay {
    char unk000[0xd4];
    uint32_t fadeTicks;  // D4
};

// src: reasoned name. Resets the fade and makes the display fully transparent through a temporary view.
void HUDFloatingQuestMarkers_QuestMarker_SetCompassMarkerDataInvalid(FadedDisplay* display)
{
    display->fadeTicks = 0;
    DisplayObjectView view;
    BSGFxDisplayObjectScopedUpdate_ctor(&view, display);
    BSGFxDisplayObjectScopedUpdate_SetAlpha(&view, 0.0f);
    BSGFxDisplayObjectScopedUpdate_dtor(&view);
}

// @f4 0x140a375a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDFloatingQuestMarkers_lambda_cc8ffeeb_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDFloatingQuestMarkers_lambda_cc8ffeeb_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDFloatingQuestMarkers_lambda_cc8ffeeb_operator_call

// @f4 0x140a37620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDFloatingQuestMarkers_lambda_b0fa6e12_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDFloatingQuestMarkers_lambda_b0fa6e12_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDFloatingQuestMarkers_lambda_b0fa6e12_operator_call

// @f4 0x140a376b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFloatingQuestMarkers_lambda_fe708001_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDFloatingQuestMarkers_lambda_fe708001_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDFloatingQuestMarkers_lambda_fe708001_operator_call

// @f4 0x140a37700  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFloatingQuestMarkers_lambda_fe708001_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDFloatingQuestMarkers_lambda_fe708001_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDFloatingQuestMarkers_lambda_fe708001_helper_func_cdecl

// @f4 0x140a37780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFloatingQuestMarkers_lambda_ffe156b6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDFloatingQuestMarkers_lambda_ffe156b6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDFloatingQuestMarkers_lambda_ffe156b6_operator_call

// @f4 0x140a377a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFloatingQuestMarkers_lambda_ffe156b6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDFloatingQuestMarkers_lambda_ffe156b6_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDFloatingQuestMarkers_lambda_ffe156b6_helper_func_cdecl

// @f4 0x140a377d0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSGFxShaderFXTarget_HUDFloatingQuestMarkers_QuestMarker {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSGFxShaderFXTarget_HUDFloatingQuestMarkers_QuestMarker(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSGFxShaderFXTarget_HUDFloatingQuestMarkers_QuestMarker

// @f4 0x140a37830  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_unique_ptr_HUDFloatingQuestMarkers_QuestMarker {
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

    uint32_t BSTArray_Add_unique_ptr_HUDFloatingQuestMarkers_QuestMarker(ArrayEntry* entry);
};

uint32_t EntryArray::BSTArray_Add_unique_ptr_HUDFloatingQuestMarkers_QuestMarker(ArrayEntry* aP0)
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
}   // namespace ns_BSTArray_Add_unique_ptr_HUDFloatingQuestMarkers_QuestMarker

// @f4 0x140a37890  bsmenu/components/BSGFxDisplayObject.h:72
namespace ns_BSGFxDisplayObject_AddChild_HUDFloatingQuestMarkers {
// Globals used by the function.
extern "C" unsigned int MemoryManager_Instance_uiinitFence;            // MemoryManager init fence
extern "C" unsigned char MemoryManager_Instance_cbuffer[];         // MemoryManager instance
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];   // allocator functor vtable
extern "C" const unsigned char HUDFloatingQuestMarkers_QuestMarker_vftable_BSGFxDisplayObject[];   // QuestMarker display-object vtable
extern "C" const unsigned char HUDFloatingQuestMarkers_QuestMarker_vftable_BSTEventSink[];   // QuestMarker event-sink vtable

// Callees.  src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* instance, unsigned int* pFence);            // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(unsigned char* instance, uint32_t size, uint32_t align, bool zeroed);  // MemoryManager::Allocate
void BSGFxShaderFXTarget_ctor_BSGFxDisplayObject(void* object, void* parent, const void* arInit);           // BSGFxShaderFXTarget::BSGFxShaderFXTarget
void HUDMarkerData_ctor(void* markerData);                                        // HUDMarkerData::HUDMarkerData
void BSFixedStringCS_ctor(void* string);                                            // BSFixedStringCS::BSFixedStringCS
void BSGFxShaderFXTarget_SetToHUDColor(void* object, bool useHUDColor);                          // BSGFxShaderFXTarget::SetToHUDColor



// HUDFloatingQuestMarkers::QuestMarker: a shader FX target with marker data, a frame label and a colour flag.
// src: PDB 1.10.155
struct QuestMarker {
    const void* pVtblDisplayObject;   // +0x00  BSGFxDisplayObject vtable
    unsigned char pad008[0x48];       // +0x08  Scaleform value and display state
    const void* pVtblEventSink;       // +0x50  BSTEventSink<ApplyColorUpdateEvent> vtable
    unsigned char pad058[0x58];       // +0x58  shader colours and child array
    HUDMarkerData CompassMarkerData;  // +0xB0
    BSFixedStringCS MajorFrameLabel;  // +0xE8
    bool bShowHUDWarningColor;        // +0xF0
};


// Creates a quest marker, appends it to the array and returns the array's last marker.
// BSGFxDisplayObject::AddChild<...>  src: PDB 1.10.155
QuestMarker* BSGFxDisplayObject_AddChild_HUDFloatingQuestMarkers(void* parent, BSTArray<QuestMarker*, BSTArrayHeapAllocator>* arArray, const void* arInit)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    QuestMarker* marker = (QuestMarker*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xF8, 0, false);
    if (marker != nullptr)
    {
        BSGFxShaderFXTarget_ctor_BSGFxDisplayObject(marker, parent, arInit);
        marker->pVtblDisplayObject = HUDFloatingQuestMarkers_QuestMarker_vftable_BSGFxDisplayObject;
        marker->pVtblEventSink = HUDFloatingQuestMarkers_QuestMarker_vftable_BSTEventSink;
        HUDMarkerData_ctor(&marker->CompassMarkerData);
        BSFixedStringCS_ctor(&marker->MajorFrameLabel);
        marker->bShowHUDWarningColor = false;
        BSGFxShaderFXTarget_SetToHUDColor(marker, false);
    }
    else
    {
        marker = nullptr;
    }

    unsigned int capacity = arArray->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> arFunctor(arArray);
    unsigned int index = arArray->AddUninitialized(arFunctor, capacity, 8);
    if (index != 0xFFFFFFFF)
    {
        QuestMarker** slot = (QuestMarker**)arArray->data + index;
        if (slot != nullptr)
            *slot = marker;
    }

    unsigned int count = arArray->size;
    QuestMarker** pBuffer = (QuestMarker**)arArray->data;
    return pBuffer[count - 1];
}
}   // namespace ns_BSGFxDisplayObject_AddChild_HUDFloatingQuestMarkers

// @f4 0x140a37a20  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_HUDMarkerData_ctor_HUDFloatingQuestMarkers {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_HUDMarkerData_ctor_HUDFloatingQuestMarkers(ScrapArray8* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_HUDMarkerData_ctor_HUDFloatingQuestMarkers

// @f4 0x140a37a90  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_HUDFloatingQuestMarkers_QuestMarker_ctor {
// Scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray of pointers.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
    ScrapPointerArray* BSScrapArray_HUDFloatingQuestMarkers_QuestMarker_ctor(uint32_t count);
};

// Builds an empty array, then sizes it to count pointers.
ScrapPointerArray* ScrapPointerArray::BSScrapArray_HUDFloatingQuestMarkers_QuestMarker_ctor(uint32_t auiReserveSize)
{
    allocator = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(void*));
    return this;
}
}   // namespace ns_BSScrapArray_HUDFloatingQuestMarkers_QuestMarker_ctor

// @f4 0x140a37b00  bscore/BSTArray.inl:56
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_ctor_HUDFloatingQuestMarkers {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_HUDMarkerData_BSScrapArrayAllocator_ctor_HUDFloatingQuestMarkers(ScrapArray8* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_ctor_HUDFloatingQuestMarkers

// @f4 0x140a37b70  bscore/BSTArray.inl:56
namespace ns_BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_ctor {
// Constructors and array helpers that are not declared in the shared headers yet.
void BSTArrayBase_ctor(BSTArrayBase* array);
uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                       uint32_t capacity, uint32_t itemSize);

// Scrap allocator with an embedded array of eight-byte elements.
class BSScrapArrayAllocator {
public:
    uint64_t pScrapHeap;
    uint64_t pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    BSTArrayBase array;
};

// Constructs a scrap allocator with room for capacity elements.  src: RTTI
BSScrapArrayAllocator* BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_ctor(BSScrapArrayAllocator* self, uint32_t aiReserveSize) {
    self->pScrapHeap = 0;
    self->pBuffer = 0;
    self->uiAllocSize = 0;
    BSTArrayBase_ctor(&self->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    BSTArrayBase_InitialReserve(&self->array, functor, aiReserveSize, 8);
    return self;
}
}   // namespace ns_BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_ctor

// @f4 0x140a37be0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDFloatingQuestMarkers {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDFloatingQuestMarkers(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HUDFloatingQuestMarkers

// @f4 0x140a37c90
namespace ns_BSScrapArray_HUDMarkerData_dtor_HUDFloatingQuestMarkers {
struct HUDMarkerData;  // HUDMarkerData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<HUDMarkerData*, BSScrapArrayAllocator>
struct HUDMarkerDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_HUDMarkerData_dtor_HUDFloatingQuestMarkers();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDMarkerDataPtrArrayScrap::BSScrapArray_HUDMarkerData_dtor_HUDFloatingQuestMarkers()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_HUDMarkerData_dtor_HUDFloatingQuestMarkers

// @f4 0x140a37cc0
namespace ns_BSScrapArray_HUDFloatingQuestMarkers_QuestMarker_dtor {
struct HUDFloatingQuestMarkers_QuestMarker;  // HUDFloatingQuestMarkers::QuestMarker
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<HUDFloatingQuestMarkers::QuestMarker*, BSScrapArrayAllocator>
struct HUDFloatingQuestMarkers_QuestMarkerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_HUDFloatingQuestMarkers_QuestMarker_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDFloatingQuestMarkers_QuestMarkerPtrArrayScrap::BSScrapArray_HUDFloatingQuestMarkers_QuestMarker_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_HUDFloatingQuestMarkers_QuestMarker_dtor

// @f4 0x140a37cf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_dtor_HUDFloatingQuestMarkers {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_HUDMarkerData_BSScrapArrayAllocator_dtor_HUDFloatingQuestMarkers();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_HUDMarkerData_BSScrapArrayAllocator_dtor_HUDFloatingQuestMarkers()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_dtor_HUDFloatingQuestMarkers

// @f4 0x140a37d20  bscore/BSTArray.inl:155
namespace ns_BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_dtor

// @f4 0x140a37d50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDFloatingQuestMarkers {
struct QuestMarker
{
    virtual ~QuestMarker();
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// An array of owned objects.
struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor_HUDFloatingQuestMarkers();
};

// Destructor: deletes every element and frees the storage.
void Array::BSTArray_dtor_HUDFloatingQuestMarkers()
{
    if (data)
    {
        QuestMarker** element = static_cast<QuestMarker**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (*element)
                {
                    delete *element;
                }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDFloatingQuestMarkers

// @f4 0x140a37e40
// src: reasoned name. A part embedded at +0xf8 that is handled first.
class EmbeddedPartF8 {
public:
    void BSTArray_dtor_HUDFloatingQuestMarkers();
};

// src: reasoned name. An object that handles its embedded part and then itself.
class PartOwnerF8 {
public:
    void HUDComponentBase_dtor();  // handles the object itself
    void HUDFloatingQuestMarkers_dtor();

    char unk00[0xf8];
    EmbeddedPartF8 part;  // f8
};

// Handles the part at +0xf8, then the object.
void PartOwnerF8::HUDFloatingQuestMarkers_dtor()
{
    part.BSTArray_dtor_HUDFloatingQuestMarkers();
    HUDComponentBase_dtor();
}

// @f4 0x140a37e70
namespace ns_HUDFloatingQuestMarkers_QuestMarker_dtor {
// HUDFloatingQuestMarkers_QuestMarker_dtor: runs BSFixedStringCS_dtor on its part at +0xE8, then BSGFxShaderFXTarget_dtor on itself.
// src: reasoned (name unknown)
struct BSFixedStringCS {
    uint64_t pData;  // 00

    void BSFixedStringCS_dtor();
};

struct QuestMarker {
    uint64_t unk00;  // 00
    uint64_t pObjectInterface;  // 08
    uint64_t unk10;  // 10
    uint64_t mValue;  // 18
    uint64_t DataAux;  // 20
    uint64_t pFunctionsA_pBuffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t pParentDisplayObject;  // 40
    uint64_t InitialState;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t ShaderFXObjectsA_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t CompassMarkerData_MovieCoords;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    BSFixedStringCS part;  // E8

    void BSGFxShaderFXTarget_dtor();
    void HUDFloatingQuestMarkers_QuestMarker_dtor();
};

void QuestMarker::HUDFloatingQuestMarkers_QuestMarker_dtor()
{
    part.BSFixedStringCS_dtor();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace ns_HUDFloatingQuestMarkers_QuestMarker_dtor

// @f4 0x140a37f70
namespace ns_std_unique_ptr_scalar_deleting_dtor_HUDFloatingQuestMarkers {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class QuestMarker {
public:
    virtual ~QuestMarker();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    QuestMarker* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_dtor_HUDFloatingQuestMarkers(OwnedObjectHolder* holder, uint32_t flags)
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
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_HUDFloatingQuestMarkers

// @f4 0x140a37fe0
namespace ns_HUDFloatingQuestMarkers_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (HUDFloatingQuestMarkers), seen only as the member destroyed at +0xf8.
struct HUDFloatingQuestMarkers {
    char unk000[0xf8];
    char member[8];  // f8
};

void BSTArray_dtor_HUDFloatingQuestMarkers(void* member);  // the member's destructor
void HUDComponentBase_dtor(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDFloatingQuestMarkers's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xf8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDFloatingQuestMarkers_scalar_deleting_dtor(HUDFloatingQuestMarkers* object, unsigned int flags)
{
    BSTArray_dtor_HUDFloatingQuestMarkers(object->member);
    HUDComponentBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HUDFloatingQuestMarkers_scalar_deleting_dtor

// @f4 0x140a38050
namespace ns_HUDFloatingQuestMarkers_QuestMarker_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (HUDFloatingQuestMarkers::QuestMarker), seen only as the member destroyed at +0xe8.
struct QuestMarker {
    char unk000[0xe8];
    char member[8];  // e8
};

void BSFixedStringCS_dtor(void* member);  // the member's destructor
void BSGFxShaderFXTarget_dtor(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDFloatingQuestMarkers::QuestMarker's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xe8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDFloatingQuestMarkers_QuestMarker_scalar_deleting_dtor(QuestMarker* object, unsigned int flags)
{
    BSFixedStringCS_dtor(object->member);
    BSGFxShaderFXTarget_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HUDFloatingQuestMarkers_QuestMarker_scalar_deleting_dtor

// @f4 0x140a380c0  bscore/BSTArray.inl:602
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_Add {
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
uint32_t BSTArray_HUDMarkerData_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& amValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->elements + index) void*(amValue);
    return index;
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_Add

// @f4 0x140a38120  bscore/BSTArray.inl:602
namespace ns_BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_Add {
class ArrayItem;

// BSTArray<ArrayItem*, BSScrapArrayAllocator>
struct ScrapItemArray : BSScrapArrayAllocator, BSTArrayBase
{
    uint32_t BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_Add(ArrayItem* const& item);
};

// Appends one pointer, growing the scrap block when needed, and returns its index.
uint32_t ScrapItemArray::BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_Add(ArrayItem* const& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(ArrayItem*));
    new (static_cast<ArrayItem**>(data) + index) ArrayItem*(amValue);
    return index;
}
}   // namespace ns_BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_Add

// @f4 0x140a38180  bscore/BSTArray.inl:731
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_AddUninitialized_HUDFloatingQuestMarkers {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_HUDMarkerData_BSScrapArrayAllocator_AddUninitialized_HUDFloatingQuestMarkers(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_AddUninitialized_HUDFloatingQuestMarkers

// @f4 0x140a381c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_HUDFloatingQuestMarkers(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator

// @f4 0x140a38200  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_unique_ptr_HUDFloatingQuestMarkers_QuestMarker {
struct Std_unique_ptrHUDFloatingQuestMarkers_QuestMarker;  // std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker>

// BSTArray<std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker>, BSTArrayHeapAllocator>
struct Std_unique_ptrHUDFloatingQuestMarkers_QuestMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrHUDFloatingQuestMarkers_QuestMarkerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<HUDFloatingQuestMarkers::QuestMarker>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_unique_ptr_HUDFloatingQuestMarkers_QuestMarker

// @f4 0x140a38240  bscore/BSTArray.inl:1188
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_Clear_HUDFloatingQuestMarkers {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_HUDMarkerData_BSScrapArrayAllocator_Clear_HUDFloatingQuestMarkers(bool enable);
};

void NiCamera::BSTArray_HUDMarkerData_BSScrapArrayAllocator_Clear_HUDFloatingQuestMarkers(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_Clear_HUDFloatingQuestMarkers

// @f4 0x140a38270  bscore/BSTArray.inl:1188
namespace ns_BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_Clear {
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_Clear(bool freeMemory);
};

// Empties the array, optionally releasing its block.
void ScrapArray::BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_HUDFloatingQuestMarkers_QuestMarker_BSScrapArrayAllocator_Clear

// @f4 0x140a382a0  bscore/BSTArray.inl:1188
struct OwnedObject
{
    virtual ~OwnedObject();
};

struct OwnedObjectArray
{
    OwnedObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void BSTArray_Clear_HUDFloatingQuestMarkers(bool releaseStorage);
};

void BSTArrayHeapAllocator_Deallocate(OwnedObjectArray* array);

void OwnedObjectArray::BSTArray_Clear_HUDFloatingQuestMarkers(bool releaseStorage)
{
    OwnedObject** entry = entries;
    if (entry)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                delete *entry;
                ++entry;
            }
            while (--remaining);
        }

        if (releaseStorage)
        {
            BSTArrayHeapAllocator_Deallocate(this);
        }
        count = 0;
    }
}

// @f4 0x140a38340  bscore/BSTArray.inl:1452
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void BSTArray_DestructItems_HUDFloatingQuestMarkers(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}

// @f4 0x140a383b0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_InitialReserve_HUDFloatingQuestMarkers {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_HUDMarkerData_BSScrapArrayAllocator_InitialReserve_HUDFloatingQuestMarkers(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_HUDMarkerData_BSScrapArrayAllocator_InitialReserve_HUDFloatingQuestMarkers(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_HUDMarkerData_BSScrapArrayAllocator_InitialReserve_HUDFloatingQuestMarkers

// @f4 0x140a383f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_HUDFloatingQuestMarkers {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_HUDFloatingQuestMarkers(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_HUDFloatingQuestMarkers(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_HUDFloatingQuestMarkers

// @f4 0x142a7a500  bscore/bscoremath.h:47
extern float DEG_1_HUDFloatingQuestMarkers;
extern float real_41700000;
extern float DEG_15_HUDFloatingQuestMarkers;

void init_DEG_15_HUDFloatingQuestMarkers()
{
	DEG_15_HUDFloatingQuestMarkers = real_41700000 * DEG_1_HUDFloatingQuestMarkers;
}

// @f4 0x142a7a520  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDFloatingQuestMarkers {
extern float DEG_TO_RAD_HUDFloatingQuestMarkers;
extern float DEG_1_HUDFloatingQuestMarkers;

void init_DEG_1_HUDFloatingQuestMarkers()
{
    DEG_1_HUDFloatingQuestMarkers = DEG_TO_RAD_HUDFloatingQuestMarkers;
}
}   // namespace ns_init_DEG_1_HUDFloatingQuestMarkers

// @f4 0x142a7a540  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDFloatingQuestMarkers[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDFloatingQuestMarkers()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDFloatingQuestMarkers, 0);
}

// @f4 0x142a7a550  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDFloatingQuestMarkers {
extern float fHk2BSScaleSC_HUDFloatingQuestMarkers;
extern float fBS2HkScaleSC_HUDFloatingQuestMarkers;

float init_bhkConvert_fBS2HkScaleSC_HUDFloatingQuestMarkers()
{
    fBS2HkScaleSC_HUDFloatingQuestMarkers = 1.0f / fHk2BSScaleSC_HUDFloatingQuestMarkers;
    return 1.0f / fHk2BSScaleSC_HUDFloatingQuestMarkers;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDFloatingQuestMarkers

// @f4 0x142a7a570  bspathfinding/MovementDefines.h:247
extern float DEG_15_HUDFloatingQuestMarkers;
extern float fMaxAngleToConsiderForwardC_HUDFloatingQuestMarkers;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDFloatingQuestMarkers()
{
    fMaxAngleToConsiderForwardC_HUDFloatingQuestMarkers = DEG_15_HUDFloatingQuestMarkers;
}

// @f4 0x142a7a590  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDFloatingQuestMarkers {
extern float DEG_1_HUDFloatingQuestMarkers;
extern float fSmallAngleS_HUDFloatingQuestMarkers;

void init_Movement_Constants_fSmallAngleS_HUDFloatingQuestMarkers()
{
    fSmallAngleS_HUDFloatingQuestMarkers = DEG_1_HUDFloatingQuestMarkers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDFloatingQuestMarkers

// @f4 0x142a7a5b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDFloatingQuestMarkers {
extern float DEG_1_HUDFloatingQuestMarkers;
extern float fSmallAngleSpeedS_HUDFloatingQuestMarkers;

void init_Movement_Constants_fSmallAngleSpeedS_HUDFloatingQuestMarkers()
{
    fSmallAngleSpeedS_HUDFloatingQuestMarkers = DEG_1_HUDFloatingQuestMarkers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDFloatingQuestMarkers

// @f4 0x142a7a5d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDFloatingQuestMarkers {
extern float fBS2HkScaleSC_HUDFloatingQuestMarkers;
extern float vBS2HkScaleSC_HUDFloatingQuestMarkers;
extern float vBS2HkScaleSC_m128_f32_1_HUDFloatingQuestMarkers;
extern float vBS2HkScaleSC_m128_f32_2_HUDFloatingQuestMarkers;

void init_bhkConvert_vBS2HkScaleSC_HUDFloatingQuestMarkers()
{
	vBS2HkScaleSC_HUDFloatingQuestMarkers = fBS2HkScaleSC_HUDFloatingQuestMarkers;
	vBS2HkScaleSC_m128_f32_1_HUDFloatingQuestMarkers = fBS2HkScaleSC_HUDFloatingQuestMarkers;
	vBS2HkScaleSC_m128_f32_2_HUDFloatingQuestMarkers = fBS2HkScaleSC_HUDFloatingQuestMarkers;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDFloatingQuestMarkers

// @f4 0x142a7a600  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_HUDFloatingQuestMarkers;
extern float vHk2BSScaleSC_HUDFloatingQuestMarkers;
extern float vHk2BSScaleSC_m128_f32_1_HUDFloatingQuestMarkers;
extern float vHk2BSScaleSC_m128_f32_2_HUDFloatingQuestMarkers;

void init_bhkConvert_vHk2BSScaleSC_HUDFloatingQuestMarkers()
{
	vHk2BSScaleSC_HUDFloatingQuestMarkers = fHk2BSScaleSC_HUDFloatingQuestMarkers;
	vHk2BSScaleSC_m128_f32_1_HUDFloatingQuestMarkers = fHk2BSScaleSC_HUDFloatingQuestMarkers;
	vHk2BSScaleSC_m128_f32_2_HUDFloatingQuestMarkers = fHk2BSScaleSC_HUDFloatingQuestMarkers;
}

// @f4 0x142bc8d10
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

// Functions of game/interface/hud/HUDPlayerHealthMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/EntryManager.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/BSGFxShaderFXTarget.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a816a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDPlayerHealthMeter_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDPlayerHealthMeter_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDPlayerHealthMeter_lambda_3917b636_operator_call

// @f4 0x140a816f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPlayerHealthMeter_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDPlayerHealthMeter_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDPlayerHealthMeter_lambda_4b841932_operator_call

// @f4 0x140a81770  game/interface/hud/HUDPlayerHealthMeter.cpp:41
namespace ns_HUDPlayerHealthMeter_ctor {
// Scaleform::GFx::Value  // src: PDB 1.10.155
struct GFxValue
{
    void* pObjectInterface; // +0
    uint32_t Type;          // +8
    uint32_t pad;           // +0xc
    void* value;            // +0x10
};

// The singleton that holds the player's ActorValue table.  // src: PDB 1.10.155
struct ActorValueSingleton
{
    char pad[0xd8];
    void* pHEALTH; // +0xd8
};

// BSTArray<BSGFxShaderFXTarget*,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ShaderFXArray
{
    BSTArrayHeapAllocator allocator; // +0
    BSTArrayBase base;               // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AllocFunctor
{
    const void* vftable; // +0
    void* owner;         // +8
};

// BSGFxShaderFXTarget  // src: PDB 1.10.155
struct BSGFxShaderFXTarget
{
    void* vftable;   // +0
    GFxValue object; // +8
    char rest[0xb0 - 0x20];
};

// The value returned by GetMember shares its stack slot with the allocator functor.
union ScratchValue
{
    GFxValue value;
    AllocFunctor functor;
};

// HUDPlayerHealthMeter  // src: PDB 1.10.155
struct HUDPlayerHealthMeter
{
    const void* displayVftable;    // +0x000
    GFxValue flashObject;          // +0x008
    char pad0[0x050 - 0x020];
    const void* sinkVftable;       // +0x050
    char pad1[0x090 - 0x058];
    ShaderFXArray shaderFXObjects; // +0x090
    char pad2[0x328 - 0x0a8];
    int eHUDMeterType;             // +0x328
    char pad3[0x408 - 0x32c];
    BSGFxShaderFXTarget radsBar;          // +0x408
    char showingWideSubtitle[0x18];  // +0x4b8
    char radsPercentOfLethal[0x18];  // +0x4d0

    HUDPlayerHealthMeter(const GFxValue* arFlashObject, const char* apMemberName); // src: PDB 1.10.155
};

extern "C" {
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[]; // allocator functor vftable
extern const char str_Percent[];          // "Percent"
extern const unsigned char HUDPlayerHealthMeter_vftable_BSGFxDisplayObject[]; // display object vftable
extern const unsigned char HUDPlayerHealthMeter_vftable_BSTEventSink[]; // event sink vftable
extern const char str_RadsBar_mc[];          // "RadsBar_mc"
extern const char str_HP[];          // "$HP"

ActorValueSingleton* BSTSingletonImplicit_ActorValue_QInstance();
void BSTValueEventSink_ShowingWideSubtitleEvent_ctor(void*);
void HUDActorValueMeterBase_ctor(HUDPlayerHealthMeter*, void*, const GFxValue*, const char*, const void*);
void HUDMeterBase_SetLabel(HUDPlayerHealthMeter*, const char*, bool);
void* nsHUDModes_QHealthMeterModesA();
void BSTValueEventSink_CurrentRadsPercentOfLethal_ctor(void*);
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase*, const AllocFunctor*, uint32_t, uint32_t);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, GFxValue*, void*);
GFxValue* BSGFxObject_GetMember(void*, GFxValue*, const char*);
void BSGFxObject_SetMemberFloat(void*, const char*, double);
void BSGFxShaderFXTarget_ctor_Scaleform_Value(void*, GFxValue*);
}

// src: PDB 1.10.155
HUDPlayerHealthMeter::HUDPlayerHealthMeter(const GFxValue* arFlashObject, const char* apMemberName)
{
    ActorValueSingleton* singleton = BSTSingletonImplicit_ActorValue_QInstance();
    void* pHEALTH = singleton->pHEALTH;
    const void* initParams = nsHUDModes_QHealthMeterModesA();
    HUDActorValueMeterBase_ctor(this, pHEALTH, arFlashObject, apMemberName, initParams);

    displayVftable = HUDPlayerHealthMeter_vftable_BSGFxDisplayObject;
    sinkVftable = HUDPlayerHealthMeter_vftable_BSTEventSink;

    BSGFxShaderFXTarget* radsTarget = &radsBar;
    ScratchValue scratch;
    GFxValue* radsMember = BSGFxObject_GetMember(&flashObject, &scratch.value, str_RadsBar_mc);
    BSGFxShaderFXTarget_ctor_Scaleform_Value(radsTarget, radsMember);
    uint32_t valueType = scratch.value.Type;
    if ((unsigned char)(valueType >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(scratch.value.pObjectInterface, &scratch.value, scratch.value.value);

    BSTValueEventSink_ShowingWideSubtitleEvent_ctor(showingWideSubtitle);
    BSTValueEventSink_CurrentRadsPercentOfLethal_ctor(radsPercentOfLethal);
    HUDMeterBase_SetLabel(this, str_HP, false);

    eHUDMeterType = 4;
    BSGFxObject_SetMemberFloat(&this->radsBar.object, str_Percent, 0.0);

    ShaderFXArray* array = &shaderFXObjects;
    uint32_t allocSize = array->allocator.capacity;
    scratch.functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    scratch.functor.owner = array;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &scratch.functor, allocSize, 8u);
    BSGFxShaderFXTarget** buffer = (BSGFxShaderFXTarget**)array->allocator.data;
    BSGFxShaderFXTarget** slot = &buffer[index];
    HUDPlayerHealthMeter* result = this;
    if (slot != nullptr)
        *slot = radsTarget;
    (void)result;
}
}   // namespace ns_HUDPlayerHealthMeter_ctor

// @f4 0x140a818c0  game/interface/hud/HUDPlayerHealthMeter.cpp:54
void HUDMeter_UpdateDisplayObject(void*);
void HUDPlayerHealthMeter_UpdateRadsBar(void*);

void HUDPlayerHealthMeter_UpdateDisplayObject(void* apArg1)
{
    HUDPlayerHealthMeter_UpdateRadsBar(apArg1);
    HUDMeter_UpdateDisplayObject(apArg1);
}

// @f4 0x140a818f0  game/interface/hud/HUDPlayerHealthMeter.cpp:61
namespace ns_HUDPlayerHealthMeter_SetColor {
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
    void BSGFxShaderFXTarget_SetToHUDColor(bool useAltColor);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  // src: modding community (Buffout 4 PDB)
    void CreateAndSetFiltersToHUD(HUDColorTypes color, float strength);

    uint8_t pad000[0xb0];  // src: reasoned (0xb0 bytes in the meter)

};

// The strength of the HUD color filter.  src: reasoned
extern const float real_3f800000;

// The player's health meter.  src: RTTI
class HUDPlayerHealthMeter {
public:
    // HUDPlayerHealthMeter::SetColor  // src: modding community (Buffout 4 PDB)
    void SetColor();

    uint8_t pad000[0xf8];  // src: reasoned (the first clip starts at +0xf8)
    BSGFxShaderFXTarget bar;
    BSGFxShaderFXTarget radsBar;
    BSGFxShaderFXTarget frame;
    BSGFxShaderFXTarget* label;  // src: reasoned (+0x308)
    uint8_t pad310[0xf8];  // src: reasoned (the last clip starts at +0x408)
    BSGFxShaderFXTarget warning;
};

// Sets the HUD color filters of the meter's clips.
void HUDPlayerHealthMeter::SetColor()
{
    float strength = real_3f800000;
    bar.CreateAndSetFiltersToHUD(HUDColorTypes_2, strength);
    radsBar.CreateAndSetFiltersToHUD(HUDColorTypes_2, strength);
    frame.CreateAndSetFiltersToHUD(HUDColorTypes_2, strength);
    label->CreateAndSetFiltersToHUD(HUDColorTypes_2, strength);
    warning.CreateAndSetFiltersToHUD(HUDColorTypes_5, strength);
}
}   // namespace ns_HUDPlayerHealthMeter_SetColor

// @f4 0x140a81980  game/interface/hud/HUDPlayerHealthMeter.cpp:93
namespace ns_HUDPlayerHealthMeter_CanBeVisible {
// addr: 0x140a81980
// src: public symbol name, PC_PDB_2019 0x140a81980
// HUDPlayerHealthMeter::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

class HUDPlayerHealthMeter
{
public:
    bool HUDPlayerHealthMeter_CanBeVisible();

    char base[0x4c0];
    bool showingWideSubtitles;
    bool ShowingWideSubtitle_EventDataStruct_OptionalValue_hasValue;
    char pad[2];
    BSSpinLock dataLock;
};

bool HUDComponentBase_CanBeVisible(HUDPlayerHealthMeter* self);

// Reads the subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByWideSubtitles(HUDPlayerHealthMeter* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->ShowingWideSubtitle_EventDataStruct_OptionalValue_hasValue)
    {
        hidden = self->showingWideSubtitles == true;
    }
    return hidden;
}

bool HUDPlayerHealthMeter::HUDPlayerHealthMeter_CanBeVisible()
{
    return HUDComponentBase_CanBeVisible(this) && !IsHiddenByWideSubtitles(this);
}
}   // namespace ns_HUDPlayerHealthMeter_CanBeVisible

// @f4 0x140a81a10  game/interface/hud/HUDPlayerHealthMeter.cpp:102
namespace ns_HUDPlayerHealthMeter_SetPercent {
struct HealthMeterValues {
    char unknown[0xd8];
    void* values;
};

struct HUDPlayerHealthMeter {
    char unknown[0x320];
    float additionalHealthPercent;

    void SetPercent(bool forceVisible);
};

float UIUtils_GetPlayerHPGain();
HealthMeterValues* BSTSingletonImplicit_ActorValue_QInstance();
float HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(void* values);
void HUDMeter_SetPercent(HUDPlayerHealthMeter* meter, bool visible);
void HUDMeterBase_SetBackgroundPercent(HUDPlayerHealthMeter* meter, float percent);

void HUDPlayerHealthMeter::SetPercent(bool abForce)
{
    float percent = UIUtils_GetPlayerHPGain() * 100.0f;
    if (percent > 100.0f)
        percent = 100.0f;
    else if (!(percent >= 0.0f))
        percent = 0.0f;

    bool visible = abForce;
    if (!visible && !(percent > 0.0f))
    {
        if (!(HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(BSTSingletonImplicit_ActorValue_QInstance()->values) >= 100.0f))
            visible = true;
    }
    else
        visible = true;
    HUDMeter_SetPercent(this, visible);

    if (visible)
    {
        percent += additionalHealthPercent;
        HUDMeterBase_SetBackgroundPercent(this, percent > 100.0f ? 100.0f : percent);
    }
}
}   // namespace ns_HUDPlayerHealthMeter_SetPercent

// @f4 0x140a81ba0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDPlayerHealthMeter_lambda_1e107457_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDPlayerHealthMeter_lambda_1e107457_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDPlayerHealthMeter_lambda_1e107457_operator_call

// @f4 0x140a81c20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDPlayerHealthMeter_lambda_cca7edef_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDPlayerHealthMeter_lambda_cca7edef_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDPlayerHealthMeter_lambda_cca7edef_operator_call

// @f4 0x140a81cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPlayerHealthMeter_lambda_498d1d91_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDPlayerHealthMeter_lambda_498d1d91_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDPlayerHealthMeter_lambda_498d1d91_operator_call

// @f4 0x140a81d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPlayerHealthMeter_lambda_498d1d91_helper_func_cdecl {
// HUDPlayerHealthMeter_lambda_498d1d91_helper_func_cdecl: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(a_object);
        state = a_object->stateFlags;
    }
}

bool HUDPlayerHealthMeter_lambda_498d1d91_helper_func_cdecl(StatefulObject** aHandle)
{
    QueueIfPending(*aHandle, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    return true;
}
}   // namespace ns_HUDPlayerHealthMeter_lambda_498d1d91_helper_func_cdecl

// @f4 0x140a81d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPlayerHealthMeter_lambda_952509a8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDPlayerHealthMeter_lambda_952509a8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDPlayerHealthMeter_lambda_952509a8_operator_call

// @f4 0x140a81da0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPlayerHealthMeter_lambda_952509a8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDPlayerHealthMeter_lambda_952509a8_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDPlayerHealthMeter_lambda_952509a8_helper_func_cdecl

// @f4 0x140a81e50  bscore/bstarrayalg.h:197
namespace ns_Find_CurrentRadsPercentOfLethal_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_CurrentRadsPercentOfLethal_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CurrentRadsPercentOfLethal_ArrayEqualFunctor

// @f4 0x140a81ea0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_CurrentRadsPercentOfLethal {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_CurrentRadsPercentOfLethal(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_CurrentRadsPercentOfLethal

// @f4 0x140a81ef0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_CurrentRadsPercentOfLethal_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_CurrentRadsPercentOfLethal_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_CurrentRadsPercentOfLethal_ArrayEqualFunctor

// @f4 0x140a81f40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_CurrentRadsPercentOfLethal(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a81f90  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;
void* BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_CurrentRadsPercentOfLethal(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal, apArg1);
    }
}

// @f4 0x140a81fc0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;
void* BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a81ff0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CurrentRadsPercentOfLethal {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;
void* BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_CurrentRadsPercentOfLethal(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CurrentRadsPercentOfLethal

// @f4 0x140a82020  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;
void* BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a82050  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CurrentRadsPercentOfLethal_ArrayEqualFunctor {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTEventSink<CurrentRadsPercentOfLethal>*>: tells whether two items are the same.
struct BSTEventSinkCurrentRadsPercentOfLethalEqualFunctor {
    bool operator()(const BSTEventSinkCurrentRadsPercentOfLethal* a, const BSTEventSinkCurrentRadsPercentOfLethal* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCurrentRadsPercentOfLethalPtrArray& arArray, BSTEventSinkCurrentRadsPercentOfLethal*& arValue, BSTEventSinkCurrentRadsPercentOfLethalEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkCurrentRadsPercentOfLethal**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_CurrentRadsPercentOfLethal_ArrayEqualFunctor

// @f4 0x140a820b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_CurrentRadsPercentOfLethal {
// Private type for IsInArray_CurrentRadsPercentOfLethal (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_CurrentRadsPercentOfLethal(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_CurrentRadsPercentOfLethal

// @f4 0x140a82110  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_CurrentRadsPercentOfLethal_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal* a, const BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray& arArray, BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*& arValue, BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_CurrentRadsPercentOfLethal_ArrayEqualFunctor

// @f4 0x140a82170  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray& arArray, BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a821d0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal;
Owner* BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_CurrentRadsPercentOfLethal(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a82290  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_CurrentRadsPercentOfLethal {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_CurrentRadsPercentOfLethal(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_CurrentRadsPercentOfLethal

// @f4 0x140a822b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_CurrentRadsPercentOfLethal(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a82300  bscore/bstevent.h:126
namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_ctor {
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
struct LockedLists140A82300 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A82300();
};

// Starts unlocked with empty lists.
LockedLists140A82300::LockedLists140A82300() : flag(false)
{
}
}   // namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_ctor

// @f4 0x140a82370  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_ctor {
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
struct LockedLists140A82370 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A82370();
};

// Starts unlocked with empty lists.
LockedLists140A82370::LockedLists140A82370() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_ctor

// @f4 0x140a824e0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_ctor {
// Value event CurrentRadsPercentOfLethal.  src: RTTI
struct CurrentRadsPercentOfLethal {
    int value;
};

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

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal(void* buffer, void* manager);
void BSTEventSource_CurrentRadsPercentOfLethal_RegisterSink(void* source, BSTEventSink<CurrentRadsPercentOfLethal>* sink);
void BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_Notify(void* source, BSTValueRequestEvent<CurrentRadsPercentOfLethal>* event);

template <>
BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsPercentOfLethal, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = holder;
    }
    BSTEventSource_CurrentRadsPercentOfLethal_RegisterSink(holder->source, this);

    BSTValueRequestEvent<CurrentRadsPercentOfLethal> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_CurrentRadsPercentOfLethal(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_ctor

// @f4 0x140a82730  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_CurrentRadsPercentOfLethal {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_CurrentRadsPercentOfLethal();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCurrentRadsPercentOfLethalPtrArray::BSTArray_dtor_BSTEventSink_CurrentRadsPercentOfLethal()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_CurrentRadsPercentOfLethal

// @f4 0x140a82770  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_CurrentRadsPercentOfLethal();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::BSTArray_dtor_BSTValueRequestEvent_CurrentRadsPercentOfLethal()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a827e0
namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_CurrentRadsPercentOfLethal_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_dtor

// @f4 0x140a82880
namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_dtor

// @f4 0x140a82980  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_dtor {
// BSTValueEventSink<CurrentRadsPercentOfLethal>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CurrentRadsPercentOfLethal {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CurrentRadsPercentOfLethal> and of its base BSTEventSink<CurrentRadsPercentOfLethal> (src: RTTI)
extern const void* const BSTValueEventSink_CurrentRadsPercentOfLethal_vftable[];
extern const void* const BSTEventSink_CurrentRadsPercentOfLethal_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;
// BSTEventSource<CurrentRadsPercentOfLethal>::UnregisterSink
void BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CurrentRadsPercentOfLethal> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CurrentRadsPercentOfLethal(BSTValueEventSink_CurrentRadsPercentOfLethal* sink)
{
    sink->vtable = BSTValueEventSink_CurrentRadsPercentOfLethal_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal) {
        BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_CurrentRadsPercentOfLethal_vftable;
}
}   // namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_dtor

// @f4 0x140a829d0
namespace ns_BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_CurrentRadsPercentOfLethal_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_dtor()
{
    BSTEventSource_CurrentRadsPercentOfLethal_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_dtor

// @f4 0x140a82a00
namespace ns_BSTGlobalEvent_EventSource_dtor_CurrentRadsPercentOfLethal {
void BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;

void BSTGlobalEvent_EventSource_dtor_CurrentRadsPercentOfLethal(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_CurrentRadsPercentOfLethal

// @f4 0x140a82a40
namespace ns_HUDPlayerHealthMeter_dtor {
// addr: 0x140a82a40
// src: PC_PDB_2019 0x140a82a40

struct HUDPlayerHealthMeter;

extern "C" {
    void HUDMeterBase_dtor(HUDPlayerHealthMeter* thisPtr);
    void BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink(void* apSource, void* apSink);
    void BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink(void* apSource, void* apSink);
    void BSGFxShaderFXTarget_dtor(void* thisPtr);
    void BSFixedString_dtor(void* thisPtr);
}

extern const unsigned char BSTEventSink_ShowingWideSubtitleEvent_vftable[];
extern const unsigned char BSTValueEventSink_ShowingWideSubtitleEvent_vftable[];
extern const unsigned char BSTEventSink_CurrentRadsPercentOfLethal_vftable[];
extern const unsigned char BSTValueEventSink_CurrentRadsPercentOfLethal_vftable[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;


struct BSTValueEventSink_ShowingWideSubtitleEvent { // src: PC_PDB_2019 0x140a82a40
    void* __vftable;
    bool value;
    bool hasValue;
    unsigned __int64 dataLock;
};

struct BSTValueEventSink_CurrentRadsPercentOfLethal { // src: PC_PDB_2019 0x140a82a40
    void* __vftable;
    float value;
    bool hasValue;
    unsigned __int64 dataLock;
};

struct HUDPlayerHealthMeter { // src: PC_PDB_2019 0x140a82a40
    unsigned char meterBase[0x330];
    BSGFxShaderFXTarget Bar_mc;
    const char* BarFlashStartSound;
    const char* BarFlashedBrightSound;
    const char* BarFlashedDarkSound;
    unsigned __int64 pActorValue;
    unsigned __int64 unk400;
    BSGFxShaderFXTarget RadsBar_mc;
    BSTValueEventSink_ShowingWideSubtitleEvent ShowingWideSubtitle;
    BSTValueEventSink_CurrentRadsPercentOfLethal RadsPercentOfLethal;
};

// src: RTTI HUDPlayerHealthMeter::~HUDPlayerHealthMeter
void HUDPlayerHealthMeter_dtor(HUDPlayerHealthMeter* thisPtr)
{
    BSTValueEventSink_CurrentRadsPercentOfLethal* radsSink = &thisPtr->RadsPercentOfLethal;
    radsSink->__vftable = (void*)BSTValueEventSink_CurrentRadsPercentOfLethal_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal != 0) {
        BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink((void*)(BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal + 0x10), radsSink);
    }
    if (radsSink->hasValue) {
        radsSink->hasValue = false;
    }
    radsSink->__vftable = (void*)BSTEventSink_CurrentRadsPercentOfLethal_vftable;
    BSTValueEventSink_ShowingWideSubtitleEvent* subtitleSink = &thisPtr->ShowingWideSubtitle;
    subtitleSink->__vftable = (void*)BSTValueEventSink_ShowingWideSubtitleEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent != 0) {
        BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink((void*)(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent + 0x10), subtitleSink);
    }
    if (subtitleSink->hasValue) {
        subtitleSink->hasValue = false;
    }
    subtitleSink->__vftable = (void*)BSTEventSink_ShowingWideSubtitleEvent_vftable;
    BSGFxShaderFXTarget_dtor(&thisPtr->RadsBar_mc);
    BSFixedString_dtor(&thisPtr->BarFlashedDarkSound);
    BSFixedString_dtor(&thisPtr->BarFlashedBrightSound);
    BSFixedString_dtor(&thisPtr->BarFlashStartSound);
    BSGFxShaderFXTarget_dtor(&thisPtr->Bar_mc);
    HUDMeterBase_dtor(thisPtr);
}
}   // namespace ns_HUDPlayerHealthMeter_dtor

// @f4 0x140a82bb0
namespace ns_BSTEventSink_CurrentRadsPercentOfLethal_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct CurrentRadsPercentOfLethal;

// src: RTTI (BSTEventSink<CurrentRadsPercentOfLethal>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_CurrentRadsPercentOfLethal_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<CurrentRadsPercentOfLethal>::BSTEventSink_CurrentRadsPercentOfLethal_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_CurrentRadsPercentOfLethal_scalar_deleting_dtor

// @f4 0x140a82c00
namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_scalar_deleting_dtor {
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

// src: RTTI (CurrentRadsPercentOfLethal): the event; its value is four bytes.
struct CurrentRadsPercentOfLethal {
    uint32_t value;
};

extern BSTValueEventSourceSingleton<CurrentRadsPercentOfLethal>* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;  // the event's value source

void BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CurrentRadsPercentOfLethal>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal) {
        BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CurrentRadsPercentOfLethal>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CurrentRadsPercentOfLethal>* BSTValueEventSink_CurrentRadsPercentOfLethal_scalar_deleting_dtor(BSTValueEventSink<CurrentRadsPercentOfLethal>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CurrentRadsPercentOfLethal>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_scalar_deleting_dtor

// @f4 0x140a82c90
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CurrentRadsPercentOfLethal {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_CurrentRadsPercentOfLethal(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_CurrentRadsPercentOfLethal_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_CurrentRadsPercentOfLethal(uint32_t flags)
{
    BSTEventSource_CurrentRadsPercentOfLethal_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CurrentRadsPercentOfLethal

// @f4 0x140a82d00
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsPercentOfLethal; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsPercentOfLethal(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a82d70
namespace ns_HUDPlayerHealthMeter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDPlayerHealthMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDPlayerHealthMeter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDPlayerHealthMeter_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDPlayerHealthMeter_scalar_deleting_dtor

// @f4 0x140a82dd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_CurrentRadsPercentOfLethal {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_CurrentRadsPercentOfLethal(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_CurrentRadsPercentOfLethal

// @f4 0x140a82e30  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_CurrentRadsPercentOfLethal(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a82e90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_CurrentRadsPercentOfLethal {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCurrentRadsPercentOfLethalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCurrentRadsPercentOfLethal*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_CurrentRadsPercentOfLethal

// @f4 0x140a82ed0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a82f10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_CurrentRadsPercentOfLethal {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCurrentRadsPercentOfLethalPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_CurrentRadsPercentOfLethal

// @f4 0x140a82f40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a83050  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CurrentRadsPercentOfLethal {
// BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal_global->~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CurrentRadsPercentOfLethal

// @f4 0x140a83080  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a830b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CurrentRadsPercentOfLethal {
// BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsPercentOfLethal>>>>
struct BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethalSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal_global->~BSTGlobalEvent_EventSourceCurrentRadsPercentOfLethal();
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CurrentRadsPercentOfLethal

// @f4 0x140a830e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethalSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsPercentOfLethal();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a83110  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_CurrentRadsPercentOfLethal {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCurrentRadsPercentOfLethalPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkCurrentRadsPercentOfLethal*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_CurrentRadsPercentOfLethal

// @f4 0x140a83140  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CurrentRadsPercentOfLethal {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CurrentRadsPercentOfLethal

// @f4 0x140a83170  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsPercentOfLethal_Notify

// @f4 0x140a83470  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_OnEventReceived {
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

// src: RTTI (CurrentRadsPercentOfLethal): the event; its value is four bytes.
struct CurrentRadsPercentOfLethal {
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<CurrentRadsPercentOfLethal>, called from its ProcessEvent at 0x140a83510). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_CurrentRadsPercentOfLethal_OnEventReceived(ValueEventSinkFields<CurrentRadsPercentOfLethal>* sink, const OptionalEventValue<CurrentRadsPercentOfLethal>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_OnEventReceived

// @f4 0x140a83510  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_ProcessEvent {
void BSTValueEventSink_CurrentRadsPercentOfLethal_OnEventReceived();

int BSTValueEventSink_CurrentRadsPercentOfLethal_ProcessEvent()
{
    BSTValueEventSink_CurrentRadsPercentOfLethal_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_CurrentRadsPercentOfLethal_ProcessEvent

// @f4 0x140a83520  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ProcessEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ProcessEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CurrentRadsPercentOfLethal_ProcessEvent

// @f4 0x140a83560  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CurrentRadsPercentOfLethal {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



struct CurrentRadsPercentOfLethal;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CurrentRadsPercentOfLethal

// @f4 0x140a83670  bscore/bstevent.h:131
namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_RegisterSink {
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
void BSTEventSource_CurrentRadsPercentOfLethal_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_RegisterSink

// @f4 0x140a83820  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_CurrentRadsPercentOfLethal {
void BSTArray_RemoveFast_BSTEventSink_CurrentRadsPercentOfLethal(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_CurrentRadsPercentOfLethal

// @f4 0x140a83880  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadsPercentOfLethal(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a838e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_CurrentRadsPercentOfLethal(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_CurrentRadsPercentOfLethal(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink

// @f4 0x142a80580  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPlayerHealthMeter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPlayerHealthMeter();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPlayerHealthMeter() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPlayerHealthMeter);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPlayerHealthMeter

// @f4 0x142a805b0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDPlayerHealthMeter()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a805c0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a80610  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPlayerHealthMeter {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPlayerHealthMeter;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPlayerHealthMeter()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPlayerHealthMeter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPlayerHealthMeter

// @f4 0x142a80620  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPlayerHealthMeter {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPlayerHealthMeter;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPlayerHealthMeter()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPlayerHealthMeter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPlayerHealthMeter

// @f4 0x142a80630  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDPlayerHealthMeter {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDPlayerHealthMeter;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDPlayerHealthMeter()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDPlayerHealthMeter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDPlayerHealthMeter

// @f4 0x142a80640  bscore/bscoremath.h:47
extern float DEG_1_HUDPlayerHealthMeter;
extern float DEG_15_HUDPlayerHealthMeter;

// Derives one global setting from another at startup.
void init_DEG_15_HUDPlayerHealthMeter()
{
    DEG_15_HUDPlayerHealthMeter = DEG_1_HUDPlayerHealthMeter * 15.0f;
}

// @f4 0x142a80660  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDPlayerHealthMeter {
extern float DEG_TO_RAD_HUDPlayerHealthMeter;
extern float DEG_1_HUDPlayerHealthMeter;

void init_DEG_1_HUDPlayerHealthMeter()
{
    DEG_1_HUDPlayerHealthMeter = DEG_TO_RAD_HUDPlayerHealthMeter;
}
}   // namespace ns_init_DEG_1_HUDPlayerHealthMeter

// @f4 0x142a80680  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDPlayerHealthMeter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDPlayerHealthMeter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDPlayerHealthMeter, 0);
}

// @f4 0x142a80690  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDPlayerHealthMeter {
extern float fHk2BSScaleSC_HUDPlayerHealthMeter;
extern float fBS2HkScaleSC_HUDPlayerHealthMeter;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HUDPlayerHealthMeter()
{
    fBS2HkScaleSC_HUDPlayerHealthMeter = 1.0f / fHk2BSScaleSC_HUDPlayerHealthMeter;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDPlayerHealthMeter

// @f4 0x142a806b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDPlayerHealthMeter {
extern float DEG_15_HUDPlayerHealthMeter;
extern float fMaxAngleToConsiderForwardC_HUDPlayerHealthMeter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDPlayerHealthMeter()
{
    fMaxAngleToConsiderForwardC_HUDPlayerHealthMeter = DEG_15_HUDPlayerHealthMeter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDPlayerHealthMeter

// @f4 0x142a806d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDPlayerHealthMeter {
extern float DEG_1_HUDPlayerHealthMeter;
extern float fSmallAngleS_HUDPlayerHealthMeter;

void init_Movement_Constants_fSmallAngleS_HUDPlayerHealthMeter()
{
    fSmallAngleS_HUDPlayerHealthMeter = DEG_1_HUDPlayerHealthMeter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDPlayerHealthMeter

// @f4 0x142a806f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDPlayerHealthMeter {
extern float DEG_1_HUDPlayerHealthMeter;
extern float fSmallAngleSpeedS_HUDPlayerHealthMeter;

void init_Movement_Constants_fSmallAngleSpeedS_HUDPlayerHealthMeter()
{
    fSmallAngleSpeedS_HUDPlayerHealthMeter = DEG_1_HUDPlayerHealthMeter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDPlayerHealthMeter

// @f4 0x142a80710  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDPlayerHealthMeter {
extern float fBS2HkScaleSC_HUDPlayerHealthMeter;
extern float vBS2HkScaleSC_HUDPlayerHealthMeter;
extern float vBS2HkScaleSC_m128_f32_1_HUDPlayerHealthMeter;
extern float vBS2HkScaleSC_m128_f32_2_HUDPlayerHealthMeter;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_HUDPlayerHealthMeter()
{
    vBS2HkScaleSC_HUDPlayerHealthMeter = fBS2HkScaleSC_HUDPlayerHealthMeter;
    vBS2HkScaleSC_m128_f32_1_HUDPlayerHealthMeter = fBS2HkScaleSC_HUDPlayerHealthMeter;
    vBS2HkScaleSC_m128_f32_2_HUDPlayerHealthMeter = fBS2HkScaleSC_HUDPlayerHealthMeter;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDPlayerHealthMeter

// @f4 0x142a80740  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_HUDPlayerHealthMeter;
extern float vHk2BSScaleSC_HUDPlayerHealthMeter;
extern float vHk2BSScaleSC_m128_f32_1_HUDPlayerHealthMeter;
extern float vHk2BSScaleSC_m128_f32_2_HUDPlayerHealthMeter;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_HUDPlayerHealthMeter()
{
    vHk2BSScaleSC_HUDPlayerHealthMeter = fHk2BSScaleSC_HUDPlayerHealthMeter;
    vHk2BSScaleSC_m128_f32_1_HUDPlayerHealthMeter = fHk2BSScaleSC_HUDPlayerHealthMeter;
    vHk2BSScaleSC_m128_f32_2_HUDPlayerHealthMeter = fHk2BSScaleSC_HUDPlayerHealthMeter;
}

// @f4 0x142bca880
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

// @f4 0x142bca8e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPlayerHealthMeter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPlayerHealthMeter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPlayerHealthMeter

// @f4 0x142bca8f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPlayerHealthMeter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPlayerHealthMeter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPlayerHealthMeter

// @f4 0x142bca900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDPlayerHealthMeter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDPlayerHealthMeter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDPlayerHealthMeter

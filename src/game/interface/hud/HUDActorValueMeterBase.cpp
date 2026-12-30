// Functions of game/interface/hud/HUDActorValueMeterBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "enums/HUDDataClass.h"

// @f4 0x140a0d990  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDActorValueMeterBase_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActorValueMeterBase_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActorValueMeterBase_lambda_3917b636_operator_call

// @f4 0x140a0d9e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActorValueMeterBase_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDActorValueMeterBase_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDActorValueMeterBase_lambda_4b841932_operator_call

// @f4 0x140a0dcf0  game/interface/hud/HUDActorValueMeterBase.cpp:59
class ProvidedObject;

void* HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(ProvidedObject* object);  // works on the provided object

// src: reasoned name. An object whose virtual at slot 0xe (+0x70) provides another object.
class ProviderObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual ProvidedObject* Provide();  // slot 0xe

    void* HUDActorValueMeterBase_CalculatePercent();
};

// Forwards the provided object.
void* ProviderObject::HUDActorValueMeterBase_CalculatePercent()
{
    return HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(Provide());
}

// @f4 0x140a0dd10  game/interface/hud/HUDActorValueMeterBase.cpp:66
namespace ns_HUDActorValueMeterBase_BeginFlashingMeterBar {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback1V)(uint64_t);
extern void UIUtils_PlayMenuSound_char(uint64_t);
extern uint64_t BSFixedString_QString(uint64_t);
extern uint64_t BSFixedString_QLength(uint64_t);
extern void BSGFxDisplayObject_GotoAndPlay(uint64_t, uint64_t);

void HUDActorValueMeterBase_BeginFlashingMeterBar(int64_t *self)
{
  char value1;
  int value2;
  uint64_t value3;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*self + 0x78)))());
  if ((value1 != '\0') && (value2 = (int)BSFixedString_QLength((uint64_t)(self + 0x7c)), value2 != 0)) {
    value3 = BSFixedString_QString((uint64_t)(self + 0x7c));
    UIUtils_PlayMenuSound_char((uint64_t)(value3));
  }
  if ((char)self[0x80] == '\0') {
    BSGFxDisplayObject_GotoAndPlay((uint64_t)(self + 0x66), (uint64_t)("Start"));
  }
                     ((Callback1V)(*(uint64_t *)(*self + 0x60)))((uint64_t)(self));
  return;
}
}   // namespace ns_HUDActorValueMeterBase_BeginFlashingMeterBar

// @f4 0x140a0dd90  game/interface/hud/HUDActorValueMeterBase.cpp:80
namespace ns_HUDActorValueMeterBase_OnBeginFlashingMeter {
struct HUDActorValueMeterBase
{
    void HUDActorValueMeterBase_OnBeginFlashingMeter();

    uint8_t unk00[0x400];
    uint8_t MeterBarFlashing; // 0x400
};

// Sets the field at 0x400 to 1.
void HUDActorValueMeterBase::HUDActorValueMeterBase_OnBeginFlashingMeter()
{
    MeterBarFlashing = 1;
}
}   // namespace ns_HUDActorValueMeterBase_OnBeginFlashingMeter

// @f4 0x140a0dda0  game/interface/hud/HUDActorValueMeterBase.cpp:86
// src: REASONED sets the field to the observed constant.
void SetByteAt400To0(uint8_t* fields) {
    fields[1024] = 0x0;
}

// @f4 0x140a0ddb0  game/interface/hud/HUDActorValueMeterBase.cpp:99
namespace ns_HUDActorValueMeterBase_onBarFlashedDark {
class HUDActorValueMeterBase {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t CanPlaySoundEffects() = 0;
};
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSFixedString_QString(uint64_t);
uint64_t UIUtils_PlayMenuSound_char(uint64_t);

uint64_t HUDActorValueMeterBase_onBarFlashedDark(uint64_t self)
{
    const uint64_t callResult1 = reinterpret_cast<HUDActorValueMeterBase*>(self)->CanPlaySoundEffects();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = BSFixedString_QLength(self + 0x3f0);
    if (static_cast<uint32_t>(callResult2) == 0) {
        return callResult2;
    }
    const uint64_t callResult3 = BSFixedString_QString(self + 0x3f0);
    return UIUtils_PlayMenuSound_char(callResult3);
}
}   // namespace ns_HUDActorValueMeterBase_onBarFlashedDark

// @f4 0x140a0de00  game/interface/hud/HUDActorValueMeterBase.cpp:108
namespace ns_HUDActorValueMeterBase_onBarFlashedBright {
int BSFixedString_QLength(void* name);
const char* BSFixedString_QString(void* name);
void UIUtils_PlayMenuSound_char(const char* name);

class HUDActorValueMeterBase
{
public:
    virtual void v0();
    virtual void AppendShaderFXInfos();
    virtual void ProcessHUDMessage();
    virtual void Reinitialize();
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode();
    virtual void SetColor();
    virtual void CanBeVisible();
    virtual void IsValidHUDMode();
    virtual void SetPercent();
    virtual void SetForceVisible();
    virtual void CalculatePercent();
    virtual void OnBeginFlashingMeter();
    virtual void OnFinishedFlashingMeter();
    virtual void GetValueInfo();
    virtual bool IsEnabled();

    void HUDActorValueMeterBase_onBarFlashedBright();

    char pad08[0x3E8 - 0x8];
    char name[8];               // 0x3E8
};

void HUDActorValueMeterBase::HUDActorValueMeterBase_onBarFlashedBright()
{
    if (IsEnabled() && BSFixedString_QLength(name))
        UIUtils_PlayMenuSound_char(BSFixedString_QString(name));
}
}   // namespace ns_HUDActorValueMeterBase_onBarFlashedBright

// @f4 0x140a0de50  game/interface/hud/HUDActorValueMeterBase.cpp:117
namespace ns_HUDActorValueMeterBase_onBarFlashingDone {
// Same code as 0x140024db0 (matched). Original name unknown.
struct HUDActorValueMeterBase {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};

void HUDActorValueMeterBase_onBarFlashingDone(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((HUDActorValueMeterBase*)((__int64)(self)))->s13();
    return;
}
}   // namespace ns_HUDActorValueMeterBase_onBarFlashingDone

// @f4 0x140a0de60  game/interface/hud/HUDActorValueMeterBase.cpp:126
namespace ns_HUDActorValueMeterBase_ProcessHUDMessage {
extern const void* HUDCRC32_HDT_HIDE_METER;
extern const void* HUDCRC32_HDT_REFRESH_METERS;
extern const void* HUDCRC32_HDT_FLASH_METER;
struct FormLike { char unk00[0x14]; unsigned int m_id; };
class HUDDataBase { public: void* vtbl; char unk08[0x10]; const void* MessageType; int eClassType; char unk24[0x1c]; unsigned int m_value; };
class HUDMeter
{
public:
    virtual void v00(); virtual void AppendShaderFXInfos(); virtual void v02(); virtual void Reinitialize(); virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode(); virtual void SetColor(); virtual void CanBeVisible(); virtual void IsValidHUDMode();
    virtual void SetFlag(bool b);
    virtual void SetForceVisible(); virtual void CalculatePercent(); virtual void OnBeginFlashingMeter(); virtual void OnFinishedFlashingMeter();
    virtual FormLike* GetForm();
protected:
    virtual bool ProcessHUDMessage(const HUDDataBase& d);
public:
    char unk08[0x318];
    float m_pct;
};
class HUDActorValueMeterBase : public HUDMeter
{
protected:
    void BeginFlashingMeterBar();
    virtual bool ProcessHUDMessage(const HUDDataBase& d);
};
// src: PC_PDB_2019 0x140a0de60
bool HUDActorValueMeterBase::ProcessHUDMessage(const HUDDataBase& arHUDDataBase)
{
    bool r = HUDMeter::ProcessHUDMessage(arHUDDataBase);
    if (!r && arHUDDataBase.eClassType == HUD_DATA)
    {
        FormLike* f = GetForm();
        unsigned int val = arHUDDataBase.m_value;
        if (val == f->m_id || arHUDDataBase.MessageType == HUDCRC32_HDT_HIDE_METER || arHUDDataBase.MessageType == HUDCRC32_HDT_REFRESH_METERS)
        {
            if (arHUDDataBase.MessageType == HUDCRC32_HDT_HIDE_METER)
            {
                m_pct = (float)(unsigned long long)val;
            }
            else if (arHUDDataBase.MessageType == HUDCRC32_HDT_FLASH_METER)
            {
                BeginFlashingMeterBar();
                r = true;
            }
            else if (arHUDDataBase.MessageType == HUDCRC32_HDT_REFRESH_METERS)
            {
                SetFlag(true);
                r = false;
            }
        }
    }
    return r;
}
}   // namespace ns_HUDActorValueMeterBase_ProcessHUDMessage

// @f4 0x140a0df40  game/interface/hud/HUDActorValueMeterBase.cpp:157
// src: reasoned name. An object with a void* field at +0x3f8.
struct FieldHolder_ptr_3f8 {
    char unk00[0x3f8];
    void* field;  // 3f8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* HUDActorValueMeterBase_GetValueInfo(const FieldHolder_ptr_3f8* holder)
{
    return holder->field;
}

// @f4 0x140a0df50  game/interface/hud/HUDActorValueMeterBase.cpp:93
namespace ns_HUDActorValueMeterBase_CanPlaySoundEffects {
struct HUDComponentBase {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void HUDActorValueMeterBase_CanPlaySoundEffects(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((HUDComponentBase*)((__int64)(self)))->s7();
    return;
}
}   // namespace ns_HUDActorValueMeterBase_CanPlaySoundEffects

// @f4 0x140a0df60  bsmain/BSQueuedResourceCollection.h:216
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& HUDActorValueMeterBase_lambda_db0d8d6c_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::HUDActorValueMeterBase_lambda_db0d8d6c_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x140a0df70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDActorValueMeterBase_lambda_db0d8d6c_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActorValueMeterBase_lambda_db0d8d6c_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActorValueMeterBase_lambda_db0d8d6c_operator_call

// @f4 0x140a0dff0  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActorValueMeterBase_lambda_c0e7150d_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x140a0e080  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActorValueMeterBase_lambda_adc91ed2_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDActorValueMeterBase_lambda_adc91ed2_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDActorValueMeterBase_lambda_adc91ed2_operator_call

// @f4 0x140a0e0d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActorValueMeterBase_lambda_adc91ed2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActorValueMeterBase_lambda_adc91ed2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDActorValueMeterBase_lambda_adc91ed2_helper_func_cdecl

// @f4 0x140a0e150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActorValueMeterBase_lambda_c8de4002_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDActorValueMeterBase_lambda_c8de4002_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDActorValueMeterBase_lambda_c8de4002_operator_call

// @f4 0x140a0e170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActorValueMeterBase_lambda_c8de4002_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDActorValueMeterBase_lambda_c8de4002_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDActorValueMeterBase_lambda_c8de4002_helper_func_cdecl

// @f4 0x140a0e1a0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_HUDActorValueMeterBase {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_HUDActorValueMeterBase(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_HUDActorValueMeterBase

// @f4 0x140a0e200  bsmenu/components/BSGFxFunctionHandler.h:122
namespace ns_UsesBSGFXFunctionHandler_AddFunction_HUDActorValueMeterBase {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

// First base of the meter: 0x28 bytes with its own vtable.
struct MeterPrimaryBase {
    virtual void Unk00();
    uint8_t unk08[0x20];
};

// Second base of the meter at +0x28; the callback base keeps a pointer to it.
struct MeterCallbackTarget {
    uint64_t unk00;
};

// src: RTTI
class HUDActorValueMeterBase : public MeterPrimaryBase, public MeterCallbackTarget {
};

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase {
    uint8_t unk08[0x18];
};

void BSGFxFunctionBase_ctor(void* function, MeterCallbackTarget* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<HUDActorValueMeterBase> MeterFunction;

// Builds the shared part with its constructor, then the bound method on top of it.
inline MeterFunction* ConstructMeterFunction(void* memory, HUDActorValueMeterBase* meter, MeterFunction::Method method, void* arg1, void* arg2)
{
    BSGFxFunctionBase_ctor(memory, meter, arg1, arg2);
    return new (memory) MeterFunction(meter, method);
}

// Array of the meter's bound callbacks.
struct UsesBSGFXFunctionHandler : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(MeterFunction* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(MeterFunction*));
        if (index != 0xFFFFFFFF)
            new (static_cast<MeterFunction**>(data) + index) MeterFunction*(function);
    }

    void UsesBSGFXFunctionHandler_AddFunction_HUDActorValueMeterBase(HUDActorValueMeterBase* meter, MeterFunction::Method method, void* arg1, void* arg2);
};

// Binds a method of the meter into a new callback and appends it to the array (a null entry when allocation fails).
void UsesBSGFXFunctionHandler::UsesBSGFXFunctionHandler_AddFunction_HUDActorValueMeterBase(HUDActorValueMeterBase* arOwner, MeterFunction::Method pMemberFunc, void* arFuncName, void* arFlashTarget)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), sizeof(MeterFunction), 0, false);
    MeterFunction* function = memory ? ConstructMeterFunction(memory, arOwner, pMemberFunc, arFuncName, arFlashTarget) : 0;
    PushBack(function);
}
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_HUDActorValueMeterBase

// @f4 0x140a0e330  bsmenu/components/BSGFxFunctionHandler.h:88
extern uint8_t BSTFunction_HUDActorValueMeterBase_vftable[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_HUDActorValueMeterBase_ctor(uint64_t *self,int64_t arParentObject,uint64_t *apMemberFunc,uint64_t arFuncName,
             uint64_t arFlashTarget)

{
  int64_t value1;

  value1 = arParentObject;
  if (arParentObject != 0) {
    value1 = arParentObject + 0x28;
  }
  BSGFxFunctionBase_ctor((uint64_t)(self),(uint64_t)(value1),(uint64_t)(arFuncName),(uint64_t)(arFlashTarget));
  *self = (uint64_t)BSTFunction_HUDActorValueMeterBase_vftable;
  self[4] = *apMemberFunc;
  self[5] = apMemberFunc[1];
  self[6] = arParentObject;
  return self;
}

// @f4 0x140a0e3c0
namespace ns_BSTFunction_HUDActorValueMeterBase_scalar_deleting_dtor {
extern const void* const BSTFunction_HUDActorValueMeterBase_vftable[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfHUDActorValueMeterBase; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfHUDActorValueMeterBase(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSTFunction_HUDActorValueMeterBase_vftable;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTFunction_HUDActorValueMeterBase_scalar_deleting_dtor

// @f4 0x140a0e420
namespace ns_HUDActorValueMeterBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (HUDActorValueMeterBase), seen only as the parts its destructor destroys.
struct HUDActorValueMeterBase {
    char unk000[0x330];
    char part330[8];  // 330
    char unk338[0xa8];
    char part3E0[8];  // 3E0
    char part3E8[8];  // 3E8
    char part3F0[8];  // 3F0
};

void BSFixedString_dtor(void* part);  // destroys a member
void BSGFxShaderFXTarget_dtor(void* part);  // destroys a member
void HUDMeterBase_dtor(void* object);  // a base part's destructor

// src: RTTI (slot 0 of HUDActorValueMeterBase's vtable: its scalar deleting destructor, written out). Destroys the member at +0x3f0, the member at +0x3e8, the member at +0x3e0, the member at +0x330, the base part,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDActorValueMeterBase_scalar_deleting_dtor(HUDActorValueMeterBase* object, unsigned int flags)
{
    BSFixedString_dtor(object->part3F0);
    BSFixedString_dtor(object->part3E8);
    BSFixedString_dtor(object->part3E0);
    BSGFxShaderFXTarget_dtor(object->part330);
    HUDMeterBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HUDActorValueMeterBase_scalar_deleting_dtor

// @f4 0x140a0e4b0  bsmenu/components/BSGFxFunctionHandler.h:98
struct VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int32_t unk28;
    void* unk30;
};

void BSTFunction_HUDActorValueMeterBase_CallFlashFunction(void* self)
{
    VirtualTable* vtable = static_cast<VirtualTable*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}

// @f4 0x140a0e4c0  game/interface/UIMessageData.h:56
// An object that holds a handle-like value at +0x18 (its earlier fields are not known here).
struct HandleOwner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_handle;  // 18

	bool HUDDataBase_IsType(void* const& a_handle) const;
};

// Whether the value held at +0x18 equals the one passed by reference.
bool HandleOwner::HUDDataBase_IsType(void* const& a_handle) const
{
	return m_handle == a_handle;
}

// @f4 0x142a782b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActorValueMeterBase {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActorValueMeterBase();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActorValueMeterBase() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActorValueMeterBase);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActorValueMeterBase

// @f4 0x142a782e0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDActorValueMeterBase()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a782f0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a78340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActorValueMeterBase {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActorValueMeterBase;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActorValueMeterBase()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActorValueMeterBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActorValueMeterBase

// @f4 0x142a78350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActorValueMeterBase {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActorValueMeterBase;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActorValueMeterBase()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActorValueMeterBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActorValueMeterBase

// @f4 0x142a78360  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActorValueMeterBase {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActorValueMeterBase;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActorValueMeterBase()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActorValueMeterBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActorValueMeterBase

// @f4 0x142a78370  bscore/bscoremath.h:47
extern float DEG_1_HUDActorValueMeterBase;
extern float real_41700000;
extern float DEG_15_HUDActorValueMeterBase;

void init_DEG_15_HUDActorValueMeterBase()
{
	DEG_15_HUDActorValueMeterBase = real_41700000 * DEG_1_HUDActorValueMeterBase;
}

// @f4 0x142a78390  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDActorValueMeterBase {
extern float DEG_TO_RAD_HUDActorValueMeterBase;
extern float DEG_1_HUDActorValueMeterBase;

void init_DEG_1_HUDActorValueMeterBase()
{
    DEG_1_HUDActorValueMeterBase = DEG_TO_RAD_HUDActorValueMeterBase;
}
}   // namespace ns_init_DEG_1_HUDActorValueMeterBase

// @f4 0x142a783b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDActorValueMeterBase[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDActorValueMeterBase()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDActorValueMeterBase, 0);
}

// @f4 0x142a783c0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDActorValueMeterBase {
extern float fHk2BSScaleSC_HUDActorValueMeterBase;
extern float fBS2HkScaleSC_HUDActorValueMeterBase;

float init_bhkConvert_fBS2HkScaleSC_HUDActorValueMeterBase()
{
    fBS2HkScaleSC_HUDActorValueMeterBase = 1.0f / fHk2BSScaleSC_HUDActorValueMeterBase;
    return 1.0f / fHk2BSScaleSC_HUDActorValueMeterBase;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDActorValueMeterBase

// @f4 0x142a783e0  bspathfinding/MovementDefines.h:247
extern float DEG_15_HUDActorValueMeterBase;
extern float fMaxAngleToConsiderForwardC_HUDActorValueMeterBase;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActorValueMeterBase()
{
    fMaxAngleToConsiderForwardC_HUDActorValueMeterBase = DEG_15_HUDActorValueMeterBase;
}

// @f4 0x142a78400  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDActorValueMeterBase {
extern float DEG_1_HUDActorValueMeterBase;
extern float fSmallAngleS_HUDActorValueMeterBase;

void init_Movement_Constants_fSmallAngleS_HUDActorValueMeterBase()
{
    fSmallAngleS_HUDActorValueMeterBase = DEG_1_HUDActorValueMeterBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDActorValueMeterBase

// @f4 0x142a78420  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDActorValueMeterBase {
extern float DEG_1_HUDActorValueMeterBase;
extern float fSmallAngleSpeedS_HUDActorValueMeterBase;

void init_Movement_Constants_fSmallAngleSpeedS_HUDActorValueMeterBase()
{
    fSmallAngleSpeedS_HUDActorValueMeterBase = DEG_1_HUDActorValueMeterBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDActorValueMeterBase

// @f4 0x142a78440  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDActorValueMeterBase {
extern float fBS2HkScaleSC_HUDActorValueMeterBase;
extern float vBS2HkScaleSC_HUDActorValueMeterBase;
extern float vBS2HkScaleSC_m128_f32_1_HUDActorValueMeterBase;
extern float vBS2HkScaleSC_m128_f32_2_HUDActorValueMeterBase;

void init_bhkConvert_vBS2HkScaleSC_HUDActorValueMeterBase()
{
	vBS2HkScaleSC_HUDActorValueMeterBase = fBS2HkScaleSC_HUDActorValueMeterBase;
	vBS2HkScaleSC_m128_f32_1_HUDActorValueMeterBase = fBS2HkScaleSC_HUDActorValueMeterBase;
	vBS2HkScaleSC_m128_f32_2_HUDActorValueMeterBase = fBS2HkScaleSC_HUDActorValueMeterBase;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDActorValueMeterBase

// @f4 0x142a78470  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_HUDActorValueMeterBase;
extern float vHk2BSScaleSC_HUDActorValueMeterBase;
extern float vHk2BSScaleSC_m128_f32_1_HUDActorValueMeterBase;
extern float vHk2BSScaleSC_m128_f32_2_HUDActorValueMeterBase;

void init_bhkConvert_vHk2BSScaleSC_HUDActorValueMeterBase()
{
	vHk2BSScaleSC_HUDActorValueMeterBase = fHk2BSScaleSC_HUDActorValueMeterBase;
	vHk2BSScaleSC_m128_f32_1_HUDActorValueMeterBase = fHk2BSScaleSC_HUDActorValueMeterBase;
	vHk2BSScaleSC_m128_f32_2_HUDActorValueMeterBase = fHk2BSScaleSC_HUDActorValueMeterBase;
}

// @f4 0x142bc7fa0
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

// @f4 0x142bc8000
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActorValueMeterBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActorValueMeterBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActorValueMeterBase

// @f4 0x142bc8010
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActorValueMeterBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActorValueMeterBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActorValueMeterBase

// @f4 0x142bc8020
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActorValueMeterBase()
{
}

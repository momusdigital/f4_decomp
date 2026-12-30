// Functions of game/interface/components/ButtonHintBar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/UsesBSGFXFunctionHandler.h"

// @f4 0x140a013e0  game/interface/components/ButtonHintBar.cpp:39
namespace ns_ButtonHintBar_ctor {
struct ButtonHintBar
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x58];
	unsigned __int64 SourceButtons_pObjectInterface;
	unsigned int SourceButtons_Type;
	char padbc[0x14];
	unsigned short ud0;
};
extern void* ButtonHintBar_vftable_BSGFxDisplayObject[];
void BSGFxShaderFXTarget_ctor_Scaleform_Value(ButtonHintBar* apThis);
extern void* ButtonHintBar_vftable_BSTEventSink[];

ButtonHintBar* ButtonHintBar_ctor(ButtonHintBar* apThis)
{
	BSGFxShaderFXTarget_ctor_Scaleform_Value(apThis);
	apThis->pVtable = ButtonHintBar_vftable_BSGFxDisplayObject;
	apThis->pVtable50 = ButtonHintBar_vftable_BSTEventSink;
	apThis->SourceButtons_pObjectInterface = 0;
	apThis->SourceButtons_Type = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace ns_ButtonHintBar_ctor

// @f4 0x140a01510  game/interface/components/ButtonHintBar.cpp:63
// src: reasoned name. An object with an active flag at +0xd0 and a requested state at +0xd1.
class SwitchedObject {
public:
    void nsButtonBarMenu_SetButtonHintData();  // switches on
    void nsButtonBarMenu_HideButtons();  // switches off
    void ButtonHintBar_SetIsTopButtonBar(bool on);

    char unk00[0xd0];
    bool active;     // d0
    bool requested;  // d1
};

// Records the requested state and, while active, switches on or off accordingly.
void SwitchedObject::ButtonHintBar_SetIsTopButtonBar(bool on)
{
    requested = on;
    if (active) {
        if (on) {
            nsButtonBarMenu_SetButtonHintData();
        } else {
            nsButtonBarMenu_HideButtons();
        }
    }
}

// @f4 0x140a01540  game/interface/components/ButtonHintBar.cpp:48
namespace ns_ButtonHintBar_Redirect_SetButtonHintData {
// src: reasoned name. What arrives: a value at +0x20.
struct Params {
    char unk00[0x20];
    void* pArgs;  // 20
};

// src: reasoned name. An object with a part at +0xb0 and a mode byte at +0xd1.
struct ButtonHintBar {
    char unk00[0xb0];
    char part[0x21];  // B0
    bool bIsTopButtonBar;   // D1
    void Redirect_SetButtonHintData(const Params* event);
};

void Scaleform_GFx_Value_operator_assign(void* part, void* value);  // updates the part
void nsButtonBarMenu_SetButtonHintData(ButtonHintBar* updater);   // the alternate step
void nsButtonBarMenu_HideButtons(ButtonHintBar* updater);   // the normal step

// src: reasoned name. Updates the part with the event's value, then runs the alternate or the normal step.
void ButtonHintBar::Redirect_SetButtonHintData(const Params* arParams)
{
    Scaleform_GFx_Value_operator_assign(part, arParams->pArgs);
    if (bIsTopButtonBar) {
        nsButtonBarMenu_SetButtonHintData(this);
    } else {
        nsButtonBarMenu_HideButtons(this);
    }
}
}   // namespace ns_ButtonHintBar_Redirect_SetButtonHintData

// @f4 0x140a01590  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ButtonHintBar_lambda_bb21bc51_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ButtonHintBar_lambda_bb21bc51_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ButtonHintBar_lambda_bb21bc51_operator_call

// @f4 0x140a01610  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ButtonHintBar_lambda_ef3cb788_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool ButtonHintBar_lambda_ef3cb788_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ButtonHintBar_lambda_ef3cb788_operator_call

// @f4 0x140a016a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ButtonHintBar_lambda_288d2e18_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ButtonHintBar_lambda_288d2e18_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_ButtonHintBar_lambda_288d2e18_operator_call

// @f4 0x140a016f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ButtonHintBar_lambda_288d2e18_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ButtonHintBar_lambda_288d2e18_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ButtonHintBar_lambda_288d2e18_helper_func_cdecl

// @f4 0x140a01770  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ButtonHintBar_lambda_14eecfb3_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140a01790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ButtonHintBar_lambda_14eecfb3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool ButtonHintBar_lambda_14eecfb3_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ButtonHintBar_lambda_14eecfb3_helper_func_cdecl

// @f4 0x140a017c0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ButtonHintBar {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ButtonHintBar(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ButtonHintBar

// @f4 0x140a01950  bsmenu/components/BSGFxFunctionHandler.h:88
namespace ns_BSTFunction_ButtonHintBar_ctor {
class BSGFxShaderFXTarget
{
public:
    virtual ~BSGFxShaderFXTarget();

    void* objectInterface;
    uint32_t type;
    uint64_t value;
    uint64_t extra;
};


class ButtonHintBar : public BSGFxShaderFXTarget, public UsesBSGFXFunctionHandler
{
public:
};

typedef void (ButtonHintBar::*ButtonHintBarCallback)(const void* params);

extern const void* BSTFunction_ButtonHintBar_vftable[];

void* BSGFxFunctionBase_ctor(void* self, UsesBSGFXFunctionHandler* handler, const char* name, void* target);

struct ButtonHintBarFunction
{
    const void* const* vtable;
    void* handler;
    void* name;
    void* owner;
    ButtonHintBarCallback callback;
    ButtonHintBar* object;
};

// Constructor of BSTFunction<ButtonHintBar>: builds the BSGFxFunctionBase part, then stores the bound
// member function and its object.
ButtonHintBarFunction* BSTFunction_ButtonHintBar(ButtonHintBarFunction* self, ButtonHintBar* arParentObject, const ButtonHintBarCallback& apMemberFunc, const char* arFuncName, void* arFlashTarget)  // src: RTTI
{
    BSGFxFunctionBase_ctor(self, arParentObject, arFuncName, arFlashTarget);
    self->vtable = BSTFunction_ButtonHintBar_vftable;
    self->callback = apMemberFunc;
    self->object = arParentObject;
    return self;
}
}   // namespace ns_BSTFunction_ButtonHintBar_ctor

// @f4 0x140a01a10
namespace ns_ButtonHintBar_dtor {
struct GFxValue;
struct ObjectInterface { void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GFxValue*, void*); };
struct GFxValue {
    ObjectInterface* objectInterface; unsigned int type; char pad[4]; void* data;
    void Release() {
        if (static_cast<unsigned char>(type >> 6) & 1) {
            objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, data);
            objectInterface = 0;
        }
        type = 0;
    }
};
struct ButtonHintBar {
    char pad[0xb0]; GFxValue value;
    void BSGFxShaderFXTarget_dtor();
    void ButtonHintBar_dtor();
};
void ButtonHintBar::ButtonHintBar_dtor() {
    value.Release();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace ns_ButtonHintBar_dtor

// @f4 0x140a01a60  Scaleform/src/gfx/gfx_player.h:851
namespace ns_Scaleform_GFx_Value_dtor {
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* manager, void* value, void* data);  // releases a managed value

// src: reasoned name (a Scaleform GFx::Value-like holder: its manager, a type word and its data). The type's bit 6
// marks a managed value.
struct Value {
    void* manager;  // 00
    uint32_t type;  // 08
    char unk0C[4];
    void* data;     // 10

    bool IsManaged() const { return (type >> 6) & 1; }
};

// src: reasoned name. Releases the value if it is managed, then makes it undefined.
void Scaleform_GFx_Value_dtor(Value* value)
{
    if (value->IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value->manager, value, value->data);
        value->manager = 0;
    }
    value->type = 0;
}
}   // namespace ns_Scaleform_GFx_Value_dtor

// @f4 0x140a01aa0  Scaleform/src/gfx/gfx_player.h:857
namespace ns_Scaleform_GFx_Value_operator_assign {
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
        VT_DisplayObject = 10,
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
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void ObjectAddRef(Value* value, void* data);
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

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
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
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    // Scaleform::GFx::Value::operator=  // src: modding community (Buffout 4 PDB)
    Value& Scaleform_GFx_Value_operator_assign(const Value& src);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// Copies a value; a managed value takes a reference.  src: modding community (Buffout 4 PDB)
Scaleform::GFx::Value& Scaleform::GFx::Value::Scaleform_GFx_Value_operator_assign(const Value& src)
{
    if (this != &src) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = src.Type;
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    return *this;
}
}   // namespace ns_Scaleform_GFx_Value_operator_assign

// @f4 0x140a01b30
namespace ns_BSTFunction_ButtonHintBar_scalar_deleting_dtor {
extern const void* const BSTFunction_ButtonHintBar_vftable[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfButtonHintBar; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfButtonHintBar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSTFunction_ButtonHintBar_vftable;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTFunction_ButtonHintBar_scalar_deleting_dtor

// @f4 0x140a01b90
namespace ns_ButtonHintBar_scalar_deleting_dtor {
struct LocalObject;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct Value
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    void* mValue;
};

struct ButtonHintBar
{
    uint64_t unk000;
    uint64_t pObjectInterface;
    uint64_t unk010;
    uint64_t mValue;
    uint64_t DataAux;
    uint64_t pFunctionsA_pBuffer;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t pParentDisplayObject;
    uint64_t InitialState;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    Value SourceButtons;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, ButtonHintBar* object, int mode);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* target, Value* sub, void* context);
void BSGFxShaderFXTarget_dtor(LocalObject*);

void* ButtonHintBar_scalar_deleting_dtor(ButtonHintBar* object, uint32_t flags)
{
    Value* sub = &object->SourceButtons;
    uint32_t state = sub->Type;

    if (((uint8_t)(state >> 6) & 1) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sub->pObjectInterface, sub, sub->mValue);
        sub->pObjectInterface = 0;
    }

    sub->Type = 0;
    BSGFxShaderFXTarget_dtor((LocalObject*)object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ButtonHintBar_scalar_deleting_dtor

// @f4 0x140a01c50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSGFxFunctionBase {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSGFxFunctionBase(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSGFxFunctionBase

// @f4 0x140a01ca0  bsmenu/components/BSGFxFunctionHandler.h:98
// src: reasoned name. A bound member call: the function at +0x20, the object at +0x30 and its adjustment at +0x28.
struct BoundMemberCall {
    char unk00[0x20];
    void (*function)(void* object);  // 20
    int32_t adjustment;              // 28
    char unk2C[4];                   // 2C
    char* object;                    // 30
};

// src: reasoned name (one instance of a delegate template). Calls the bound function on the adjusted object.
void BSTFunction_ButtonHintBar_CallFlashFunction(BoundMemberCall* call)
{
    call->function(call->object + call->adjustment);
}

// @f4 0x140a01cb0  Scaleform/src/gfx/gfx_player.h:1375
namespace ns_Scaleform_GFx_Value_IsManagedValue {
struct Value
{
    uint32_t Scaleform_GFx_Value_IsManagedValue() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 6; // 0x08
    uint32_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Value::Scaleform_GFx_Value_IsManagedValue() const
{
    return flag;
}
}   // namespace ns_Scaleform_GFx_Value_IsManagedValue

// @f4 0x140a01cc0  game/interface/components/ButtonHintBar.h:38
// src: reasoned name. An object with a uint8_t field at +0xd1.
struct FieldHolder_u8_d1 {
    char unk00[0xd1];
    uint8_t field;  // d1
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t ButtonHintBar_QIsTopButtonBar(const FieldHolder_u8_d1* holder)
{
    return holder->field;
}

// @f4 0x140a01cd0  Scaleform/src/gfx/gfx_player.h:1396
namespace ns_Scaleform_GFx_Value_ReleaseManagedValue {
// src: reasoned name. The fields this function touches.
struct Value {
    void* pObjectInterface;  // 0
    char unk8[0x8];
    void* mValue;  // 10
    void ReleaseManagedValue();
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* handle, Value* record, void* context);  // closes the handle

// src: reasoned name. Closes the handle with the record and its context, then forgets it.
void Value::ReleaseManagedValue()
{
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue);
    pObjectInterface = 0;
}
}   // namespace ns_Scaleform_GFx_Value_ReleaseManagedValue

// @f4 0x142a77790  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonHintBar {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonHintBar();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonHintBar() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonHintBar);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonHintBar

// @f4 0x142a777c0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ButtonHintBar()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a777d0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a77820  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonHintBar {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonHintBar;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonHintBar()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonHintBar);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonHintBar

// @f4 0x142a77830  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonHintBar {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonHintBar;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonHintBar()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonHintBar);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonHintBar

// @f4 0x142a77840  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ButtonHintBar[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ButtonHintBar()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ButtonHintBar, 0);
}

// @f4 0x142bc7af0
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

// @f4 0x142bc7b50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonHintBar {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonHintBar()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonHintBar

// @f4 0x142bc7b60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonHintBar {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonHintBar()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonHintBar
